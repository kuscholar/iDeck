/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PlayDispatch.h"
extern void *dlsym(void *, const char *);
/* Linux ARM64 SDK 1.63 layout. Only these two public event payloads
 * are interpreted. Never marshal SDK pointers, user IDs or call handles. */
struct dispatch_message { int32_t user, type; const void *data; int32_t size; };
struct completed_call { uint64_t handle; int32_t type; uint32_t size; };
struct players_result { uint8_t success; int32_t players; };
_Static_assert(__builtin_offsetof(struct dispatch_message,size)==16, "callback ABI");
_Static_assert(sizeof(struct completed_call)==16 && sizeof(struct players_result)==8, "result ABI");
enum { CALL_COMPLETE = 703, PLAYERS_RESULT = 1107 };

/* A single SDK-owned event can be borrowed on the original Play thread.
 * Nothing in this structure is exposed to the Windows process. */
struct pending_players {
    int pipe;
    uint64_t handle;
    bool (*result)(int,uint64_t,void *,int,int,bool *);
    void (*release)(int);
};
static void drop_players(struct pending_players *event) {
    if (event->release) event->release(event->pipe);
    *event=(struct pending_players){0};
}
static unsigned read_players(struct pending_players *event, uint32_t *value) {
    if (!event->result || !event->release) return 8;
    struct players_result data = {0};
    bool failed=true;
    if (!event->result(event->pipe,event->handle,&data,sizeof data,PLAYERS_RESULT,&failed) ||
        failed) return 8;
    event->result=NULL;
    if (data.success!=1 || data.players<0) return 9;
    *value=(uint32_t)data.players;
    return 0;
}
static unsigned borrow_players(void *lib, struct pending_players *pending) {
    if (pending->release) return 1;
    void (*init)(void) = dlsym(lib,"SteamAPI_ManualDispatch_Init");
    int (*pipe_id)(void) = dlsym(lib,"SteamAPI_GetHSteamPipe");
    void *(*stats)(void) = dlsym(lib,"SteamAPI_SteamUserStats_v013");
    uint64_t (*players)(void *) = dlsym(lib,"SteamAPI_ISteamUserStats_GetNumberOfCurrentPlayers");
    void (*frame)(int) = dlsym(lib,"SteamAPI_ManualDispatch_RunFrame");
    bool (*next)(int,struct dispatch_message *) = dlsym(lib,"SteamAPI_ManualDispatch_GetNextCallback");
    bool (*result)(int,uint64_t,void *,int,int,bool *) = dlsym(lib,"SteamAPI_ManualDispatch_GetAPICallResult");
    void (*release)(int) = dlsym(lib,"SteamAPI_ManualDispatch_FreeLastCallback");
    if (!init || !pipe_id || !stats || !players || !frame || !next || !result || !release) return 1;
    init();
    int pipe = pipe_id();
    void *view = stats();
    if (pipe <= 0 || !view) return 2;
    int64_t start = monotonic_ns();
    if (start < 0) return 3;
    uint64_t handle = players(view);
    if (!handle) return 4;
    for (unsigned i=0; i<300; ++i) {
        int64_t now = monotonic_ns();
        if (now < start || now-start >= 15000000000LL) return 5;
        frame(pipe);
        for (unsigned j=0; j<32; ++j) {
            struct dispatch_message msg = {0};
            if (!next(pipe,&msg)) break;
            unsigned status = 0;
            if (msg.type == CALL_COMPLETE) {
                struct completed_call event;
                if (!msg.data || msg.size != sizeof event) status = 6;
                else {
                    __builtin_memcpy(&event,msg.data,sizeof event);
                    if (event.handle == handle) {
                        if (event.type!=PLAYERS_RESULT || event.size!=sizeof(struct players_result))
                            status=7;
                        else {
                            *pending=(struct pending_players){pipe,handle,result,release};
                            return 0;
                        }
                    }
                }
            }
            release(pipe);
            if (status) return status;
        }
        const struct guest_timespec delay = {0,50000000};
        long rc = call(101,(long)&delay,0,0,0);
        if (rc && rc != -4) return 3;
    }
    return 5;
}

#ifndef IDECK_LAB_PLAY_ROUNDS
static bool dispatch_once(struct ideck_play_sdk_scope *sdk, const struct ideck_play_query *q,
                          struct ideck_play_query *reply) {
    if (!ideck_play_query_matches(q,1,1,IDECK_QUERY_PLAYERS,sdk->observed_appid)) return false;
    struct ideck_play_query check = *q;
    check.kind = IDECK_QUERY_APP_ID;
    if (!ideck_play_sdk_query(sdk,1,1,&check,sizeof check,reply)) return false;
    uint32_t count = 0;
    struct pending_players pending={0};
    unsigned error=borrow_players(sdk->library,&pending);
    if (!error) error=read_players(&pending,&count);
    drop_players(&pending);
    reply->kind = error ? IDECK_ERROR_PLAYERS : IDECK_REPLY_PLAYERS;
    reply->appid = error ? error : count;
    return true;
}
#endif
