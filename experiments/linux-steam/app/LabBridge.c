/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "LaunchProtocol.h"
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
#endif
#if IDECK_LAB_GAME_FILE_POLICY
#include "GameFilePolicy.h"
#if IDECK_LAB_NATIVE_LOG
#include "NativeKernelLog.h"
#include <stdio.h>
#endif
#endif

#define LAB_BRIDGE_MAJOR 242
struct transaction {
    struct ideck_launch_response response;
    size_t offset;
    int consumed;
    pthread_mutex_t lock;
#if IDECK_LAB_TERMINAL_CONTROL
    uint64_t terminal_sequence;
#endif
};
#if IDECK_LAB_TERMINAL_CONTROL
/* The fixture retains a capture sequence, never a guest fd or pointer.
 * Finish takes only terminal_lock. The fd paths may take it with t->lock held.
 */
static pthread_mutex_t terminal_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    uint64_t sequence;
    unsigned result;
    bool complete;
} terminal;

uint64_t ideck_lab_terminal_control_sequence(void) {
    pthread_mutex_lock(&terminal_lock);
    uint64_t sequence = terminal.sequence;
    pthread_mutex_unlock(&terminal_lock);
    return sequence;
}

int ideck_lab_terminal_control_complete(uint64_t sequence, unsigned result) {
    if (!sequence || result > 255) return -EINVAL;
    pthread_mutex_lock(&terminal_lock);
    int error = terminal.sequence != sequence ? -ESTALE : terminal.complete ? -EALREADY : 0;
    if (!error) {
        terminal.complete = true;
        terminal.result = result;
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
    if (observed.create_error || observed.observer_error ||
        observed.phase == IDECK_WINE_INITIAL_START_FAILED ||
        observed.phase == IDECK_WINE_INITIAL_OBSERVER_FAILED)
        return -EIO;
    if (observed.phase != IDECK_WINE_INITIAL_JOINED ||
        observed.initial_created != 1 || observed.initial_joined != 1)
        return -EAGAIN;
    if (observed.body_result_source != IDECK_WINE_BODY_NORMAL_RETURN &&
        observed.body_result_source != IDECK_WINE_BODY_LONGJMP)
        return -ENODATA;
    if (observed.body_exit_code > 255) return -ERANGE;
    return ideck_lab_terminal_control_complete(sequence, observed.body_exit_code);
}

static void bind_terminal(struct transaction *t, uint64_t sequence) {
    if (!sequence) return;
    pthread_mutex_lock(&terminal_lock);
    if (!terminal.sequence) {
        terminal.sequence = sequence;
        t->terminal_sequence = sequence;
    } else {
        ideck_game_file_policy_discard(sequence);
    }
    pthread_mutex_unlock(&terminal_lock);
}

static int collect_terminal(struct transaction *t) {
    if (!t->terminal_sequence) return 0;
    pthread_mutex_lock(&terminal_lock);
    int error = terminal.sequence != t->terminal_sequence ? _EIO :
        terminal.complete ? 0 : _EAGAIN;
    if (!error) t->response.result = terminal.result;
    pthread_mutex_unlock(&terminal_lock);
    return error;
}

static void retire_terminal(uint64_t sequence) {
    if (!sequence) return;
    pthread_mutex_lock(&terminal_lock);
    if (terminal.sequence == sequence) {
        ideck_game_file_policy_discard(sequence);
        terminal.sequence = 0;
        terminal.complete = false;
    }
    pthread_mutex_unlock(&terminal_lock);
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
    return 0;
}
static ssize_t write_bridge(struct fd *fd, const void *bytes, size_t size) {
    struct transaction *t = fd->data;
    struct ideck_launch_request r;
    if(!bytes||size!=sizeof r)return _EINVAL;
    memcpy(&r, bytes, sizeof r);
    if (ideck_launch_validate(&r, sizeof r)) return _EINVAL;
    pthread_mutex_lock(&t->lock);
    if (t->consumed) { pthread_mutex_unlock(&t->lock); return _EBUSY; }
#if IDECK_LAB_GAME_FILE_POLICY
#if IDECK_LAB_CAPTURE_LAUNCH && (IDECK_LAB_NATIVE_LOG || IDECK_LAB_TERMINAL_CONTROL)
    struct ideck_game_file_observation observation;
#if IDECK_LAB_TERMINAL_CONTROL
    ideck_game_file_policy_inspect_with_receipt(&r,true,&observation);
    bind_terminal(t, observation.pending_shared_sequence);
#else
    ideck_game_file_policy_inspect_with_receipt(&r,false,&observation);
#endif
#if IDECK_LAB_NATIVE_LOG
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
    atomic_fetch_add(&requests, 1);
    pthread_mutex_unlock(&t->lock);
    return (ssize_t)size;
}
static ssize_t read_bridge(struct fd *fd, void *bytes, size_t size) {
    struct transaction *t = fd->data;
    pthread_mutex_lock(&t->lock);
    if (!t->consumed) { pthread_mutex_unlock(&t->lock); return _EAGAIN; }
#if IDECK_LAB_TERMINAL_CONTROL
    int terminal_error = collect_terminal(t);
    if (terminal_error) { pthread_mutex_unlock(&t->lock); return terminal_error; }
#endif
    size_t left = sizeof t->response - t->offset;
    if (size > left) size = left;
    memcpy(bytes, (const char *)&t->response + t->offset, size);
    t->offset += size;
    pthread_mutex_unlock(&t->lock);
    return (ssize_t)size;
}
static int close_bridge(struct fd *fd) {
    struct transaction *t = fd->data;
#if IDECK_LAB_TERMINAL_CONTROL
    retire_terminal(t->terminal_sequence);
#endif
    pthread_mutex_destroy(&t->lock);
    free(t); fd->data = NULL; return 0;
}
static struct dev_ops bridge = {.open=open_bridge, .fd={.read=read_bridge, .write=write_bridge, .close=close_bridge}};
int ideck_lab_bridge_install(void) {
    if (char_devs[LAB_BRIDGE_MAJOR]) return _EBUSY;
    char_devs[LAB_BRIDGE_MAJOR] = &bridge;
    return 0;
}
int ideck_lab_bridge_major(void) { return LAB_BRIDGE_MAJOR; }
