/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifdef IDECK_LAB_GLOBAL_PIPE
#include "PlayPipe.inc"
#else
#include "PlayRounds.h"
#include "PlayClientViews.inc"
#include "PlayDispatch.inc"

/* Thread-local by construction. The original wrapper calls this in its
 * single wait loop and owns SteamAPI_Shutdown on every return path. */
struct play_rounds {
    unsigned next;
    void *library;
    int32_t pipe, user;
    struct pending_players pending;
};
_Static_assert(PLAYERS_RESULT==IDECK_EVENT_TYPE,"callback type mismatch");
static void end_play_rounds(struct play_rounds *s) {
    drop_players(&s->pending);
    *s=(struct play_rounds){0};
}
static bool same_play(struct play_rounds *s, void *lib, bool opening) {
    if (!lib || (!opening && lib!=s->library)) return false;
    int32_t (*pipe_id)(void)=dlsym(lib,"SteamAPI_GetHSteamPipe");
    int32_t (*user_id)(void)=dlsym(lib,"SteamAPI_GetHSteamUser");
    bool (*running)(void)=dlsym(lib,"SteamAPI_IsSteamRunning");
    if (!pipe_id || !user_id || !running || !running()) return false;
    int32_t p=pipe_id(),u=user_id();
    if (p<=0 || u<=0) return false;
    if (opening) { s->library=lib; s->pipe=p; s->user=u; }
    return p==s->pipe && u==s->user;
}
static bool play_round(struct play_rounds *s,struct ideck_play_sdk_scope *sdk,
                       const struct ideck_play_query *q,struct ideck_play_query *r) {
    if (!s) return false;
    if (!sdk || !r) goto invalid;
    unsigned step=s->next;
    s->next=0; /* A failed or malformed operation terminates this exchange. */
    if (!round_request(q,step) || !sdk->shutdown || !sdk->library) goto invalid;
    if (step==IDECK_OPEN) {
        if (!query_views(sdk,q,r)) goto invalid;
        if (r->kind==IDECK_REPLY_VIEWS && !same_play(s,sdk->library,true)) goto invalid;
    } else if (step==IDECK_STATS) {
        unsigned error=same_play(s,sdk->library,false) ? borrow_players(sdk->library,&s->pending) : 10;
        if (!error && (s->pending.pipe!=s->pipe || !same_play(s,sdk->library,false))) error=10;
        *r=(struct ideck_play_query){1,step,error?IDECK_ERROR_EVENT:IDECK_REPLY_EVENT,
                                    error?error:IDECK_EVENT_TYPE};
    } else if (step==IDECK_RESULT) {
        uint32_t count=0;
        unsigned error=same_play(s,sdk->library,false) ? read_players(&s->pending,&count) : 10;
        if (!error && !same_play(s,sdk->library,false)) error=10;
        *r=(struct ideck_play_query){1,step,error?IDECK_ERROR_PLAYERS:IDECK_REPLY_PLAYERS,
                                    error?error:count};
    } else {
        if (!s->pending.release || s->pending.result) goto invalid;
        drop_players(&s->pending);
        unsigned error=same_play(s,sdk->library,false) ? client_views(sdk->library,q->appid) : 17;
        if (!error && !same_play(s,sdk->library,false)) error=17;
        *r=(struct ideck_play_query){1,step,error?IDECK_ERROR_CLOSE:IDECK_REPLY_CLOSE,
                                    error?error:q->appid};
    }
    if (round_success(r,step) && step<IDECK_ROUNDS) s->next=step+1;
    else end_play_rounds(s);
    return round_reply(r,step);
invalid:
    end_play_rounds(s);
    return false;
}
#endif
