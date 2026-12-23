/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "AirPlayQuery.h"
#include "PlayQuery.h"
#if IDECK_LAB_PLAY_ROUNDS
#include "PlayRounds.h"
#ifdef IDECK_LAB_APPS_SESSION
#define AIR_REPLY_VALID(r) session_reply(r,air.step,session_method(&air.message,air.step),false)
#else
#define AIR_REPLY_VALID(r) round_reply(r,air.step)
#endif
#elif IDECK_LAB_CLIENT_VIEWS
#include "PlayClientViews.h"
#define AIR_QUERY_KIND IDECK_QUERY_VIEWS
#define AIR_REPLY_VALID(r) ideck_views_reply(r)
#elif defined(IDECK_LAB_AIR_DISPATCH)
#include "PlayDispatch.h"
#define AIR_QUERY_KIND IDECK_QUERY_PLAYERS
#define AIR_REPLY_VALID(r) ideck_players_reply(r)
#else
#define AIR_QUERY_KIND IDECK_QUERY_APP_ID
#define AIR_REPLY_VALID(r) ideck_play_query_matches(r,1,1,IDECK_REPLY_APP_ID,2949320)
#endif
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

enum air_phase { AIR_IDLE, AIR_ARMED, AIR_BOUND, AIR_CLAIMED, AIR_SENT,
                 AIR_READ, AIR_ACK, AIR_DELIVERED, AIR_DONE, AIR_CLOSED };
static struct {
    pthread_mutex_t lock;
    enum air_phase phase;
    struct transaction *owner;
#ifdef IDECK_LAB_PLAY_RETIREMENT
    int observed_done, release;
#endif
#if IDECK_LAB_PLAY_ROUNDS
    unsigned step;
#endif
    struct ideck_play_query message;
} air = { .lock = PTHREAD_MUTEX_INITIALIZER };

int ideck_air_arm(void) {
    pthread_mutex_lock(&air.lock);
    int ok = air.phase == AIR_IDLE;
    if (ok) air.phase = AIR_ARMED;
    pthread_mutex_unlock(&air.lock);
    return ok;
}

static void air_bind(struct transaction *t, const struct ideck_play_sdk_receipt *r) {
    if (r->appid != 2949320 || r->stage != IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED ||
        r->init_result || t->sdk_waiter_sequence != 1 || t->inspected_sequence != 1) return;
    struct ideck_play_sdk_receipt seen = {0};
    if (ideck_game_file_policy_read_sdk_waiter(1, &seen) || memcmp(&seen,r,sizeof seen)) return;
    struct ideck_game_file_observation observation;
    if (ideck_game_file_policy_observation(&observation) || observation.status ||
        observation.completed_sequence!=1 || observation.submitted!=1 ||
        observation.machine!=0x8664 || observation.appid!=2949320) return;
    pthread_mutex_lock(&air.lock);
    if (air.phase == AIR_ARMED) {
        air.owner = t;
#if IDECK_LAB_PLAY_ROUNDS
        air.step = IDECK_OPEN;
#endif
        air.phase = AIR_BOUND;
    }
    pthread_mutex_unlock(&air.lock);
}

int ideck_air_claim(void) {
    pthread_mutex_lock(&air.lock);
    int status = air.phase == AIR_BOUND ? 1 : air.phase == AIR_ARMED ? 0 : -1;
    if (status == 1) air.phase = AIR_CLAIMED;
    pthread_mutex_unlock(&air.lock);
    return status;
}

int ideck_air_live(void) {
    pthread_mutex_lock(&air.lock);
    int live = air.owner && air.phase >= AIR_CLAIMED && air.phase < AIR_DONE;
    pthread_mutex_unlock(&air.lock);
    return live;
}

unsigned ideck_air_finish(void) {
    pthread_mutex_lock(&air.lock);
    unsigned prior = air.phase;
    if (air.phase < AIR_DONE) air.phase = AIR_DONE;
    pthread_mutex_unlock(&air.lock);
    return prior;
}

#ifdef IDECK_LAB_PLAY_RETIREMENT
/* Preserve the same lock order as write_play_sdk. The descriptor is
 * pinned by the current write. Closing without this message (e.g. a
 * killed wrapper) is never evidence that SDK shutdown returned. */
static ssize_t air_release(struct transaction *t, const void *bytes) {
    struct ideck_play_release r;
    memcpy(&r, bytes, sizeof r);
    pthread_mutex_lock(&t->lock);
    pthread_mutex_lock(&air.lock);
    ssize_t result = _EINVAL;
    if (air.owner == t && air.phase == AIR_DONE && air.observed_done &&
        !air.release && r.magic == IDECK_PLAY_RELEASE_MAGIC &&
        r.version == IDECK_LAUNCH_VERSION && r.appid == 2949320 &&
        r.sequence == 1 && t->inspected_sequence == r.sequence &&
        t->sdk_waiter_sequence == r.sequence && t->sdk_reported &&
        t->response.appid == r.appid && t->response.result == 125 &&
        ((r.outcome == 126 && !t->offset) ||
         (r.outcome == 125 && t->offset == sizeof t->response))) {
        air.release = (int)r.outcome;
        result = sizeof r;
    }
    pthread_mutex_unlock(&air.lock);
    pthread_mutex_unlock(&t->lock);
    return result;
}

int ideck_air_retirement(void) {
    pthread_mutex_lock(&air.lock);
    int result = air.phase == AIR_CLOSED ? (air.release ? air.release : -1) : 0;
    pthread_mutex_unlock(&air.lock);
    return result;
}
#endif

static void air_retire(struct transaction *t) {
    pthread_mutex_lock(&air.lock);
    if (air.owner == t) { air.owner = NULL; air.phase = AIR_CLOSED; }
    pthread_mutex_unlock(&air.lock);
}

/* Only accessed by the original descriptor. A 24-byte operation is never
 * interpreted as a terminal response. After ACK the guest waits for DONE. */
static ssize_t air_io(struct transaction *t, void *out, const void *in) {
    ssize_t result = _EINVAL;
    pthread_mutex_lock(&air.lock);
    if (t == air.owner && air.phase < AIR_DONE) {
        if (out && air.phase == AIR_SENT) {
            memcpy(out, &air.message, sizeof air.message);
            air.phase = AIR_READ;
            result = sizeof air.message;
        } else if (in && air.phase == AIR_READ) {
            struct ideck_play_query reply;
            memcpy(&reply, in, sizeof reply);
            if (AIR_REPLY_VALID(&reply)) {
                air.message = reply;
                air.phase = AIR_ACK;
                result = sizeof reply;
            }
        } else if (out) result = _EAGAIN;
    } else if (out) {
#ifdef IDECK_LAB_PLAY_RETIREMENT
        if (t == air.owner && air.phase == AIR_DONE) air.observed_done = 1;
#endif
        result = 0;
    }
    pthread_mutex_unlock(&air.lock);
    return result;
}

#ifdef IDECK_LAB_CLIENT_UNIX
/* One transport per build. The file pump cannot consume a native ACK. */
#include "AirClientService.inc"
int ideck_air_exchange(const char *path) { (void)path; return -1; }
#else
/* Only the native caller knows this fresh owned prefix. No game paths,
 * save data or client credentials are accepted as transport. */
int ideck_air_exchange(const char *path) {
    if (!path || !ideck_air_live()) return -1;
    int dir = open(path,O_DIRECTORY|O_RDONLY|O_NOFOLLOW|O_CLOEXEC);
    if (dir<0) return -2;
    int status=0;
    struct ideck_play_query frame;
    pthread_mutex_lock(&air.lock);
#if IDECK_LAB_PLAY_ROUNDS
    static const char *const queries[]={
#ifdef IDECK_LAB_FACTORY_CALLS
        "x64-init.bin","x64-view.bin",
#endif
        "x64-query.bin","x64-stats.bin","x64-result.bin","x64-close.bin"};
    static const char *const temps[]={
#ifdef IDECK_LAB_FACTORY_CALLS
        "linux-init.tmp","linux-view.tmp",
#endif
        "linux-reply.tmp","linux-stats.tmp","linux-result.tmp","linux-close.tmp"};
    static const char *const replies[]={
#ifdef IDECK_LAB_FACTORY_CALLS
        "linux-init.bin","linux-view.bin",
#endif
        "linux-reply.bin","linux-stats.bin","linux-result.bin","linux-close.bin"};
    unsigned idx=air.step-1;
    if (idx>=IDECK_ROUNDS) {
        pthread_mutex_unlock(&air.lock);
        close(dir);
        return -8;
    }
    const char *query=queries[idx], *temp=temps[idx], *answer=replies[idx];
#else
    const char *query="x64-query.bin", *temp="linux-reply.tmp", *answer="linux-reply.bin";
#endif
    if (air.phase == AIR_CLAIMED) {
        int fd=openat(dir,query,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC);
        if (fd >= 0) {
            struct stat st;
            if (fstat(fd,&st) || !S_ISREG(st.st_mode) || st.st_nlink!=1 ||
                st.st_uid!=geteuid() || st.st_size!=sizeof frame ||
                read(fd,&frame,sizeof frame)!=sizeof frame ||
#if IDECK_LAB_PLAY_ROUNDS
                !round_request(&frame,air.step)) status=-3;
#else
                !ideck_play_query_matches(&frame,1,1,AIR_QUERY_KIND,2949320)) status=-3;
#endif
            else { air.message=frame; air.phase=AIR_SENT; }
            close(fd);
        } else if (errno!=ENOENT) status=-4;
    } else if (air.phase == AIR_ACK) {
        int fd=openat(dir,temp,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600);
        if (fd<0) status=-5;
        else {
            ssize_t n=write(fd,&air.message,sizeof air.message);
            if (close(fd) || n!=sizeof air.message ||
                linkat(dir,temp,dir,answer,0)) status=-6;
#if IDECK_LAB_PLAY_ROUNDS
            else if (air.step<IDECK_ROUNDS && round_success(&air.message,air.step)) {
                ++air.step;
                air.phase=AIR_CLAIMED;
            }
#endif
            else { air.phase=AIR_DELIVERED; status=1; }
        }
    } else if (air.phase == AIR_DELIVERED) status=1;
    else if (air.phase >= AIR_DONE) status=-7;
    pthread_mutex_unlock(&air.lock);
    close(dir);
    return status;
}

#endif
#ifdef IDECK_LAB_WINE_ROUND_TABLE
#include "WineRoundService.inc"
#endif
