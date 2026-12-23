/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "LaunchProtocol.h"
#if IDECK_LAB_HOST_PLAY_QUERY
#if !IDECK_LAB_TERMINAL_CONTROL || !IDECK_LAB_NATIVE_LOG
#error The query fixture requires the macOS terminal control with SDK receipts
#endif
#include "../guest/PlayQuery.h"
#endif
#if IDECK_LAB_OWNED_HTTP
#include "LabOwnedHTTP.h"
#endif
#include "fs/dev.h"
#include "kernel/errno.h"
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#include <pthread.h>
#if IDECK_LAB_TERMINAL_CONTROL
#include <TargetConditionals.h>
#if !TARGET_OS_OSX || !IDECK_LAB_GAME_FILE_POLICY || !IDECK_LAB_CAPTURE_LAUNCH
#error Deferred terminal control requires the macOS host and shared capture
#endif
#include "LabBridgeTerminalControl.h"
#include "WineInitialJoin.h"
#include "fs/poll.h"
#endif
#if IDECK_LAB_GAME_FILE_POLICY
#include "GameFilePolicy.h"
#if IDECK_LAB_NATIVE_LOG
#include "NativeKernelLog.h"
#include <stdio.h>
#endif
#endif

#define LAB_BRIDGE_MAJOR 242
#define IDECK_LAB_LOG_PLAY_SDK (IDECK_LAB_GAME_FILE_POLICY && IDECK_LAB_CAPTURE_LAUNCH && IDECK_LAB_NATIVE_LOG)
struct transaction {
    struct ideck_launch_response response;
    size_t offset;
    int consumed;
    pthread_mutex_t lock;
#if IDECK_LAB_LOG_PLAY_SDK
    uint64_t inspected_sequence;
    uint64_t sdk_waiter_sequence;
    bool sdk_reported;
#endif
#if IDECK_LAB_OWNED_HTTP
    bool owned_http;
#endif
#if IDECK_LAB_TERMINAL_CONTROL
    uint64_t terminal_sequence;
    atomic_uint ready;
#endif
};
#if IDECK_LAB_TERMINAL_CONTROL
/* The optional poll notification uses a borrowed descriptor under
 * terminal_lock. LinuxRunner runs close_bridge before freeing the fd.
 * The poll callback reads an atomic and never takes either Lab lock.
 */
static pthread_mutex_t terminal_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    uint64_t sequence, generation;
    struct fd *waiter;
    char report_token[37];
    unsigned result;
    bool complete, guest_closed, native_finished;
#if IDECK_LAB_HOST_PLAY_QUERY
    struct ideck_play_query query;
    enum { QUERY_IDLE, QUERY_OFFERED, QUERY_IN_FLIGHT, QUERY_ANSWERED, QUERY_RETIRED } query_state;
#endif
} terminal;

static void notify_bridge(struct fd *fd, unsigned events) {
    if (!fd) return;
    struct transaction *t = fd->data;
    atomic_store_explicit(&t->ready, events, memory_order_release);
    poll_wakeup(fd, (int)events);
}

static int poll_bridge(struct fd *fd) {
    struct transaction *t = fd->data;
    return (int)atomic_load_explicit(&t->ready, memory_order_acquire);
}

static void clear_terminal_locked(void) {
    ideck_game_file_policy_discard(terminal.sequence);
    memset(&terminal, 0, sizeof terminal);
}

static bool owner_matches_locked(const struct ideck_wine_report_identity *owner, uint64_t generation) {
    return terminal.sequence == owner->capture_sequence && terminal.generation == generation &&
           !memcmp(terminal.report_token, owner->report_token, sizeof terminal.report_token);
}

#if IDECK_LAB_HOST_PLAY_QUERY
/* Host exercise only. All state belongs to the one live terminal and is
 * protected by terminal_lock. No arbitrary buffers or foreign callbacks. */
static int check_query_owner(const struct ideck_wine_report_identity *identity, uint64_t generation) {
    if (!generation || !owner_matches_locked(identity,generation) ||
        !terminal.waiter || terminal.guest_closed || terminal.native_finished ||
        terminal.complete) return -ESTALE;
    return 0;
}

int ideck_query_offer(const struct ideck_wine_report_identity *identity,
                      uint64_t generation, const struct ideck_play_query *query) {
    if (!identity || !query) return -EINVAL;
    pthread_mutex_lock(&terminal_lock);
    int error = check_query_owner(identity, generation);
    struct ideck_play_sdk_receipt receipt = {0};
    if (!error) error = ideck_game_file_policy_read_sdk_waiter(terminal.sequence, &receipt);
    if (!error && (receipt.stage != IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED ||
                   receipt.init_result || !ideck_play_query_matches(query, generation,
                   terminal.sequence, IDECK_QUERY_APP_ID, receipt.appid))) error = -EINVAL;
    if (!error && terminal.query_state) error = -EALREADY;
    if (!error) {
        terminal.query = *query;
        terminal.query_state = QUERY_OFFERED;
    }
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

int ideck_query_take(const struct ideck_wine_report_identity *identity,
                     uint64_t generation, struct ideck_play_query *reply) {
    if (!reply || !identity) return -EINVAL;
    *reply = (struct ideck_play_query){0};
    pthread_mutex_lock(&terminal_lock);
    int error = check_query_owner(identity,generation);
    if (!error && terminal.query_state != QUERY_ANSWERED) error = terminal.query_state == QUERY_RETIRED ? -EALREADY : -EAGAIN;
    if (!error) {
        *reply = terminal.query;
        terminal.query_state = QUERY_RETIRED;
    }
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

static ssize_t query_transfer(struct fd *fd, void *out, const void *in) {
    pthread_mutex_lock(&terminal_lock);
    ssize_t result = _EINVAL;
    if (terminal.waiter == fd && terminal.generation && !terminal.guest_closed &&
        !terminal.complete && !terminal.native_finished) {
        if (out && terminal.query_state == QUERY_OFFERED) {
            memcpy(out,&terminal.query,sizeof terminal.query);
            terminal.query_state = QUERY_IN_FLIGHT;
            result = sizeof terminal.query;
        } else if (in && terminal.query_state == QUERY_IN_FLIGHT) {
            struct ideck_play_query reply;
            memcpy(&reply,in,sizeof reply);
            if (ideck_play_query_matches(&reply,terminal.generation,terminal.sequence,
                                         IDECK_REPLY_APP_ID,terminal.query.appid)) {
                terminal.query = reply;
                terminal.query_state = QUERY_ANSWERED;
                result = sizeof reply;
            }
        } else if (out && !terminal.query_state) result = _EAGAIN;
    } else if (out && terminal.waiter == fd && !terminal.generation && !terminal.complete)
        result = _EAGAIN;
    pthread_mutex_unlock(&terminal_lock);
    return result;
}
#endif

uint64_t ideck_lab_terminal_control_sequence(void) {
    pthread_mutex_lock(&terminal_lock);
    uint64_t sequence = terminal.sequence;
    pthread_mutex_unlock(&terminal_lock);
    return sequence;
}

int ideck_lab_terminal_control_claim(uint64_t sequence, const char *token, uint64_t *generation) {
    struct ideck_wine_report_identity identity;
    if (!generation || ideck_lab_wine_report_identity(&identity, sequence, token)) return -EINVAL;
    pthread_mutex_lock(&terminal_lock);
    int error = 0;
    struct ideck_wine_initial_snapshot observed;
    if (terminal.sequence != sequence) error = -ESTALE;
    else if (terminal.generation || terminal.complete) error = -EBUSY;
    else if ((error = -ideck_lab_wine_initial_snapshot(&observed)) == 0) {
        if (observed.phase == IDECK_WINE_INITIAL_ACTIVE ||
            observed.phase == IDECK_WINE_INITIAL_OBSERVER_FAILED) error = -EBUSY;
        else if (observed.generation == UINT64_MAX) error = -EOVERFLOW;
        else {
            terminal.generation = observed.generation + 1;
            memcpy(terminal.report_token, identity.report_token, sizeof terminal.report_token);
            *generation = terminal.generation;
        }
    }
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

/* Only for the single launch coordinator before it has attempted native
 * creation. An attempted creation must be resolved through its own observer.
 */
int ideck_lab_terminal_control_abort_unstarted(uint64_t sequence, const char *token,
                                               uint64_t generation) {
    struct ideck_wine_report_identity identity;
    if (!generation || ideck_lab_wine_report_identity(&identity, sequence, token)) return -EINVAL;
    pthread_mutex_lock(&terminal_lock);
    int error = 0;
    struct ideck_wine_initial_snapshot observed;
    if (!owner_matches_locked(&identity, generation)) error = -ESTALE;
    else if (terminal.native_finished) error = -EALREADY;
    else if ((error = -ideck_lab_wine_initial_snapshot(&observed)) == 0 &&
             observed.generation >= generation) error = -EBUSY;
    if (!error) {
        if (terminal.guest_closed) clear_terminal_locked();
        else {
            terminal.native_finished = true;
            terminal.result = 125;
            terminal.complete = true;
            notify_bridge(terminal.waiter, POLL_READ);
        }
    }
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

int ideck_lab_terminal_control_complete(uint64_t sequence, unsigned result) {
    if (!sequence || result > 255) return -EINVAL;
    pthread_mutex_lock(&terminal_lock);
    int error = terminal.sequence != sequence ? -ESTALE :
        terminal.generation ? -EPERM : (terminal.complete || terminal.native_finished) ? -EALREADY : 0;
    if (!error) {
        terminal.complete = true;
        terminal.result = result;
        notify_bridge(terminal.waiter, POLL_READ);
    }
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

int ideck_lab_terminal_control_complete_initial(uint64_t sequence, const char *token,
                                               uint64_t generation) {
    struct ideck_wine_report_identity expected;
    if (!generation || ideck_lab_wine_report_identity(&expected, sequence, token)) return -EINVAL;

    struct ideck_wine_initial_snapshot observed;
    int error = ideck_lab_wine_initial_snapshot(&observed);
    if (error) return -error;
    if (observed.generation != generation || observed.report.capture_sequence != sequence ||
        memcmp(observed.report.report_token, expected.report_token, sizeof expected.report_token))
        return -ESTALE;

    /* An observer error never proves a started thread has stopped. A failed
     * create with no thread, or an exact native join, is terminal even when
     * there is no exit status the guest wrapper can represent. */
    int result = 0;
    if (observed.observer_error || observed.phase == IDECK_WINE_INITIAL_OBSERVER_FAILED) return -EIO;
    if (observed.phase == IDECK_WINE_INITIAL_START_FAILED && observed.create_error &&
        !observed.initial_created && !observed.initial_joined) {
        result = -EIO;
    } else {
        if (observed.create_error) return -EIO;
        if (observed.phase != IDECK_WINE_INITIAL_JOINED ||
            observed.initial_created != 1 || observed.initial_joined != 1)
            return -EAGAIN;
        if (observed.body_result_source != IDECK_WINE_BODY_NORMAL_RETURN &&
            observed.body_result_source != IDECK_WINE_BODY_LONGJMP) result = -ENODATA;
        else if (observed.body_exit_code > 255) result = -ERANGE;
    }

    pthread_mutex_lock(&terminal_lock);
    if (!owner_matches_locked(&expected, generation)) {
        result = -ESTALE;
    } else if (terminal.complete || terminal.native_finished) {
        result = -EALREADY;
    } else {
        terminal.native_finished = true;
        if (terminal.guest_closed) {
            clear_terminal_locked();
            if (!result) result = -ECANCELED;
        } else if (!result) {
            terminal.complete = true;
            terminal.result = observed.body_exit_code;
            notify_bridge(terminal.waiter, POLL_READ);
        } else {
            notify_bridge(terminal.waiter, POLL_ERR);
        }
    }
    pthread_mutex_unlock(&terminal_lock);
    return result;
}

static void bind_terminal(struct fd *fd, struct transaction *t, uint64_t sequence) {
    if (!sequence) return;
    pthread_mutex_lock(&terminal_lock);
    if (!terminal.sequence) {
        terminal.sequence = sequence;
        terminal.waiter = fd;
        t->terminal_sequence = sequence;
    } else {
        ideck_game_file_policy_discard(sequence);
    }
    pthread_mutex_unlock(&terminal_lock);
}

static int collect_terminal(struct transaction *t) {
    if (!t->terminal_sequence) return 0;
    pthread_mutex_lock(&terminal_lock);
    int error;
    if (terminal.sequence != t->terminal_sequence || (terminal.native_finished && !terminal.complete))
        error = _EIO;
    else
        error = terminal.complete ? 0 : _EAGAIN;
    if (!error) t->response.result = terminal.result;
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

static void retire_terminal(uint64_t sequence) {
    if (!sequence) return;
    pthread_mutex_lock(&terminal_lock);
    if (terminal.sequence == sequence) {
        if (terminal.generation && !terminal.native_finished) {
            terminal.guest_closed = true;
            terminal.waiter = NULL;
        }
        else clear_terminal_locked();
    }
    pthread_mutex_unlock(&terminal_lock);
}
#endif
#if IDECK_LAB_OWNED_HTTP
_Static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__, "owned Steam HTTP wire layout");

static pthread_mutex_t owned_http_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    enum { HTTP_UNUSED, HTTP_ARMED, HTTP_STARTED, HTTP_COMPLETED, HTTP_ABANDONED } state;
    enum ideck_lab_http_phase next;
    bool origin_closed;
    uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES];
    uint8_t submission[IDECK_LAB_HTTP_SUBMISSION_BYTES];
    uint8_t result[IDECK_LAB_HTTP_RESULT_BYTES];
} owned_http;

int ideck_lab_owned_http_arm(const uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES]) {
    static const uint8_t empty[IDECK_LAB_HTTP_TOKEN_BYTES];
    if (!token || !memcmp(token, empty, sizeof empty)) return _EINVAL;
    pthread_mutex_lock(&owned_http_lock);
    int error = owned_http.state == HTTP_UNUSED ? 0 : _EBUSY;
    if (!error) {
        memcpy(owned_http.token, token, sizeof owned_http.token);
        owned_http.next = IDECK_LAB_HTTP_SUBMISSION;
        owned_http.state = HTTP_ARMED;
    }
    pthread_mutex_unlock(&owned_http_lock);
    return error;
}

int ideck_lab_owned_http_pending(void) {
    pthread_mutex_lock(&owned_http_lock);
    int pending = owned_http.state == HTTP_ARMED && !owned_http.origin_closed;
    pthread_mutex_unlock(&owned_http_lock);
    return pending;
}

void ideck_lab_owned_http_origin_closed(int succeeded) {
    pthread_mutex_lock(&owned_http_lock);
    owned_http.origin_closed = true;
    // A successful response can arrive before the guest publishes its
    // submission. Preserve that delivery but never start a second producer.
    if (!succeeded && owned_http.state == HTTP_ARMED) owned_http.state = HTTP_ABANDONED;
    pthread_mutex_unlock(&owned_http_lock);
}

int ideck_lab_owned_http_take(const uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES],
                             enum ideck_lab_http_phase phase, void *out, size_t size) {
    if (!token || !out ||
        (phase == IDECK_LAB_HTTP_SUBMISSION && size != sizeof owned_http.submission) ||
        (phase == IDECK_LAB_HTTP_RESULT && size != sizeof owned_http.result) ||
        (phase != IDECK_LAB_HTTP_SUBMISSION && phase != IDECK_LAB_HTTP_RESULT)) return _EINVAL;

    pthread_mutex_lock(&owned_http_lock);
    int error = 0;
    if (owned_http.state == HTTP_UNUSED || memcmp(owned_http.token, token, sizeof owned_http.token)) {
        error = _ESTALE;
    } else if (owned_http.state == HTTP_ABANDONED) {
        error = _ECANCELED;
    } else if (phase < owned_http.next) {
        error = _EALREADY;
    } else if (phase != owned_http.next || owned_http.state == HTTP_ARMED ||
               (phase == IDECK_LAB_HTTP_RESULT && owned_http.state != HTTP_COMPLETED)) {
        error = _EAGAIN;
    } else {
        memcpy(out, phase == IDECK_LAB_HTTP_SUBMISSION ? owned_http.submission : owned_http.result, size);
        owned_http.next++;
    }
    pthread_mutex_unlock(&owned_http_lock);
    return error;
}

static int begin_owned_http(const uint8_t *bytes) {
    const uint8_t *submission = bytes + IDECK_LAB_HTTP_TOKEN_BYTES;
    uint64_t call, context;
    uint32_t request;
    memcpy(&call, submission, sizeof call);
    memcpy(&request, submission + 8, sizeof request);
    memcpy(&context, submission + 12, sizeof context);
    if (owned_http.state == HTTP_UNUSED || memcmp(owned_http.token, bytes, sizeof owned_http.token))
        return _EACCES;
    if (owned_http.state != HTTP_ARMED) return _EBUSY;
    if (!call || !request || context != UINT64_C(0x696465636b6c6162)) return _EINVAL;
    memcpy(owned_http.submission, submission, sizeof owned_http.submission);
    owned_http.state = HTTP_STARTED;
    return 0;
}

static int collect_owned_http(const uint8_t *bytes, size_t size) {
    if (owned_http.state != HTTP_STARTED) return _EALREADY;
    if (size != sizeof owned_http.result) return _EINVAL;
    uint32_t callback_id, nested_size, status, body_size;
    memcpy(&callback_id, bytes + 8, sizeof callback_id);
    memcpy(&nested_size, bytes + 12, sizeof nested_size);
    memcpy(&status, bytes + 32, sizeof status);
    memcpy(&body_size, bytes + 36, sizeof body_size);
    if (callback_id != 2101 || nested_size != 24 || bytes[28] != 1 || status != 200 ||
        body_size != sizeof "iDeck-owned HTTP result\n" - 1) return _EINVAL;
    if (memcmp(bytes, owned_http.submission, 8) ||
        memcmp(bytes + 16, owned_http.submission + 8, 12)) return _ESTALE;
    memcpy(owned_http.result, bytes, sizeof owned_http.result);
    memset(owned_http.result + 29, 0, 3); /* Linux SDK alignment padding. */
    owned_http.state = HTTP_COMPLETED;
    return 0;
}

static ssize_t write_owned_http(struct transaction *t, const void *bytes, size_t size) {
    /* The caller holds the descriptor lock. Native readers take only the
     * mailbox lock and never execute guest/UI work under it. */
    if (!bytes) return _EINVAL;
    if (t->consumed) return _EBUSY;
    pthread_mutex_lock(&owned_http_lock);
    int result = t->owned_http ? collect_owned_http(bytes, size) : begin_owned_http(bytes);
    if (!result) t->owned_http = true;
    pthread_mutex_unlock(&owned_http_lock);
    return result ? result : (ssize_t)size;
}

static void close_owned_http(void) {
    pthread_mutex_lock(&owned_http_lock);
    if (owned_http.state == HTTP_STARTED) owned_http.state = HTTP_ABANDONED;
    pthread_mutex_unlock(&owned_http_lock);
}
#endif
static atomic_uint requests;
unsigned ideck_lab_bridge_requests(void) { return atomic_load(&requests); }
static int open_bridge(int major, int minor, struct fd *fd) {
    (void)major;
    if (minor) return _ENODEV;
    fd->data = calloc(1, sizeof(struct transaction));
    if (!fd->data) return _ENOMEM;
    struct transaction *t = fd->data;
    if (pthread_mutex_init(&t->lock, NULL)) { free(t); fd->data = NULL; return _ENOMEM; }
#if IDECK_LAB_TERMINAL_CONTROL
    atomic_init(&t->ready, 0);
#endif
    return 0;
}
#if IDECK_LAB_LOG_PLAY_SDK
#if IDECK_LAB_AIR_PLAY_QUERY
#include "AirPlayQuery.inc"
#endif
static ssize_t write_play_sdk(struct transaction *t, const void *bytes) {
    struct ideck_play_sdk_receipt receipt;
    memcpy(&receipt, bytes, sizeof receipt);
    if (receipt.magic != IDECK_PLAY_SDK_MAGIC ||
        receipt.stage < IDECK_PLAY_SDK_NO_MATCHING_APPID ||
        receipt.stage > IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED) return _EINVAL;
    if (receipt.stage < IDECK_PLAY_SDK_INIT_FAILED && receipt.init_result != -1) return _EINVAL;
    if (receipt.stage == IDECK_PLAY_SDK_INIT_FAILED &&
        (receipt.init_result < 1 || receipt.init_result > 4)) return _EINVAL;
    if (receipt.stage > IDECK_PLAY_SDK_INIT_FAILED && receipt.init_result != 0) return _EINVAL;

    pthread_mutex_lock(&t->lock);
    ssize_t result = _EINVAL;
    if (t->inspected_sequence && t->response.appid == receipt.appid &&
        !t->sdk_reported && !t->offset) {
        t->sdk_reported = true;
        ideck_game_file_policy_note_sdk(t->inspected_sequence, &receipt);
#if IDECK_LAB_AIR_PLAY_QUERY
        air_bind(t,&receipt);
#endif
        char line[144];
        snprintf(line, sizeof line,
                 "IDECK_PLAY_SDK_OBSERVATION_V1 submitted=%llu appid=%u stage=%u init_result=%d",
                 (unsigned long long)t->inspected_sequence, receipt.appid, receipt.stage, receipt.init_result);
        ideck_native_log_line(line);
        result = sizeof receipt;
    }
    pthread_mutex_unlock(&t->lock);
    return result;
}
#endif
static ssize_t write_bridge(struct fd *fd, const void *bytes, size_t size) {
#if IDECK_LAB_HOST_PLAY_QUERY
    if (bytes && size == sizeof(struct ideck_play_query))
        return query_transfer(fd, NULL,bytes);
#endif
    struct transaction *t = fd->data;
#if IDECK_LAB_AIR_PLAY_QUERY
    if (bytes && size == sizeof(struct ideck_play_query)) return air_io(t,NULL,bytes);
#ifdef IDECK_LAB_PLAY_RETIREMENT
    if (bytes && size == sizeof(struct ideck_play_release)) return air_release(t,bytes);
#endif
#endif
#if IDECK_LAB_LOG_PLAY_SDK
    if (bytes && size == sizeof(struct ideck_play_sdk_receipt)) return write_play_sdk(t, bytes);
#endif
#if IDECK_LAB_OWNED_HTTP
    pthread_mutex_lock(&t->lock);
    if (t->owned_http || size == IDECK_LAB_HTTP_TOKEN_BYTES + IDECK_LAB_HTTP_SUBMISSION_BYTES) {
        ssize_t result = write_owned_http(t, bytes, size);
        pthread_mutex_unlock(&t->lock);
        return result;
    }
    pthread_mutex_unlock(&t->lock);
#endif
    struct ideck_launch_request r;
    if(!bytes||size!=sizeof r)return _EINVAL;
    memcpy(&r, bytes, sizeof r);
    if (ideck_launch_validate(&r, sizeof r)) return _EINVAL;
    pthread_mutex_lock(&t->lock);
    if (t->consumed) { pthread_mutex_unlock(&t->lock); return _EBUSY; }
#if IDECK_LAB_OWNED_HTTP
    if (t->owned_http) { pthread_mutex_unlock(&t->lock); return _EBUSY; }
#endif
#if IDECK_LAB_GAME_FILE_POLICY
#if IDECK_LAB_CAPTURE_LAUNCH && (IDECK_LAB_NATIVE_LOG || IDECK_LAB_TERMINAL_CONTROL)
    struct ideck_game_file_observation observation;
#if IDECK_LAB_TERMINAL_CONTROL
    ideck_game_file_policy_inspect_with_receipt(&r,true,&observation);
    bind_terminal(fd, t, observation.pending_shared_sequence);
#else
    ideck_game_file_policy_inspect_with_receipt(&r,false,&observation);
#endif
#if IDECK_LAB_NATIVE_LOG
    if (observation.status == 0 && observation.submitted == observation.completed_sequence)
        t->inspected_sequence = observation.completed_sequence;
    if (observation.pending_shared_sequence &&
        !ideck_game_file_policy_bind_sdk_waiter(observation.pending_shared_sequence))
        t->sdk_waiter_sequence = observation.pending_shared_sequence;
    char category[180];
    snprintf(category,sizeof category,"IDECK_NATIVE_LAUNCH_CAPTURE_V1 submitted=%llu completed=%llu status=%d library=%d machine=%u wrapper_result=125 game_started=0",
        (unsigned long long)observation.submitted,(unsigned long long)observation.completed_sequence,observation.status,observation.library,observation.machine);
    ideck_native_log_line(category);
#endif
#else
    ideck_game_file_policy_inspect(&r);
#endif
#endif
    /* Diagnostic handler only: 125 means NOT launched. Never pretend a game ran. */
    t->response = (struct ideck_launch_response){IDECK_LAUNCH_MAGIC, IDECK_LAUNCH_VERSION, r.appid, 125};
    t->consumed = 1;
#if IDECK_LAB_TERMINAL_CONTROL
    if (!t->terminal_sequence) notify_bridge(fd, POLL_READ);
#endif
    atomic_fetch_add(&requests, 1);
    pthread_mutex_unlock(&t->lock);
    return (ssize_t)size;
}
static ssize_t read_bridge(struct fd *fd, void *bytes, size_t size) {
#if IDECK_LAB_HOST_PLAY_QUERY
    if (bytes && size == sizeof(struct ideck_play_query))
        return query_transfer(fd, bytes,NULL);
#endif
    struct transaction *t = fd->data;
#if IDECK_LAB_AIR_PLAY_QUERY
    if (bytes && size == sizeof(struct ideck_play_query)) return air_io(t,bytes,NULL);
#endif
    pthread_mutex_lock(&t->lock);
#if IDECK_LAB_OWNED_HTTP
    if (t->owned_http) { pthread_mutex_unlock(&t->lock); return _EBADF; }
#endif
    if (!t->consumed) { pthread_mutex_unlock(&t->lock); return _EAGAIN; }
#if IDECK_LAB_TERMINAL_CONTROL
    int terminal_error = collect_terminal(t);
    if (terminal_error) { pthread_mutex_unlock(&t->lock); return terminal_error; }
#endif
    size_t left = sizeof t->response - t->offset;
    if (size > left) size = left;
#if IDECK_LAB_LOG_PLAY_SDK
    if (size && !t->offset)
        ideck_game_file_policy_retire_sdk_waiter(t->sdk_waiter_sequence);
#endif
    memcpy(bytes, (const char *)&t->response + t->offset, size);
    t->offset += size;
#if IDECK_LAB_TERMINAL_CONTROL
    if (t->offset == sizeof t->response) notify_bridge(fd, POLL_HUP);
#endif
    pthread_mutex_unlock(&t->lock);
    return (ssize_t)size;
}
static int close_bridge(struct fd *fd) {
    struct transaction *t = fd->data;
#if IDECK_LAB_AIR_PLAY_QUERY && !defined(IDECK_LAB_PLAY_RETIREMENT)
    air_retire(t);
#endif
#if IDECK_LAB_OWNED_HTTP
    if (t->owned_http) close_owned_http();
#endif
#if IDECK_LAB_LOG_PLAY_SDK
    ideck_game_file_policy_retire_sdk_waiter(t->sdk_waiter_sequence);
#endif
#if IDECK_LAB_TERMINAL_CONTROL
    retire_terminal(t->terminal_sequence);
#endif
#if IDECK_LAB_AIR_PLAY_QUERY && defined(IDECK_LAB_PLAY_RETIREMENT)
    /* Publish the close only once the original waiter has retired. */
    air_retire(t);
#endif
    pthread_mutex_destroy(&t->lock);
    free(t); fd->data = NULL; return 0;
}
static struct dev_ops bridge = {.open=open_bridge, .fd={.read=read_bridge, .write=write_bridge, .close=close_bridge,
#if IDECK_LAB_TERMINAL_CONTROL
    .poll=poll_bridge,
#endif
}};
int ideck_lab_bridge_install(void) {
    if (char_devs[LAB_BRIDGE_MAJOR]) return _EBUSY;
    char_devs[LAB_BRIDGE_MAJOR] = &bridge;
    return 0;
}
int ideck_lab_bridge_major(void) { return LAB_BRIDGE_MAJOR; }
