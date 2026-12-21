/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifdef IDECK_LAB_GLOBAL_PIPE
#include "PlayPipe.h"
#else
#ifndef IDECK_PLAY_ROUNDS_H
#define IDECK_PLAY_ROUNDS_H
#include "PlayClientViews.h"
#include "PlayDispatch.h"
#ifndef IDECK_LAB_LOADED_FACTORY
#error The four-message check requires the versioned factory and its original Play.
#endif

/* All four operations are fixed. No function names, SDK handles, account
 * data, filenames or commands are read from the Windows guest. */
enum { IDECK_OPEN=1, IDECK_STATS=2, IDECK_RESULT=3, IDECK_CLOSE=4, IDECK_ROUNDS=4 };
/* The only event permitted across this channel is NumberOfCurrentPlayers_t.
 * The reply reports its type. Reading the payload is a separate operation. */
#define IDECK_EVENT_TYPE 1107u
#define IDECK_QUERY_EVENT 0x36515149u
#define IDECK_REPLY_EVENT 0x36525149u
#define IDECK_ERROR_EVENT 0x36455149u
#define IDECK_QUERY_CLOSE 0x35515149u
#define IDECK_REPLY_CLOSE 0x35525149u
#define IDECK_ERROR_CLOSE 0x35455149u
static inline uint32_t round_kind(unsigned step) {
    switch (step) {
    case IDECK_OPEN: return IDECK_QUERY_VIEWS;
    case IDECK_STATS: return IDECK_QUERY_EVENT;
    case IDECK_RESULT: return IDECK_QUERY_PLAYERS;
    case IDECK_CLOSE: return IDECK_QUERY_CLOSE;
    default: return 0;
    }
}
static inline bool round_request(const struct ideck_play_query *q, unsigned step) {
    return round_kind(step) && ideck_play_query_matches(q,1,step,round_kind(step),2949320);
}
static inline bool round_reply(const struct ideck_play_query *r, unsigned step) {
    if (!r || r->generation!=1 || r->sequence!=step) return false;
    if (step==IDECK_OPEN) return ideck_views_reply(r);
    if (step==IDECK_STATS)
        return (r->kind==IDECK_REPLY_EVENT && r->appid==IDECK_EVENT_TYPE) ||
               (r->kind==IDECK_ERROR_EVENT && r->appid>=1 && r->appid<=10);
    if (step==IDECK_RESULT)
        return (r->kind==IDECK_REPLY_PLAYERS && r->appid<=INT32_MAX) ||
               (r->kind==IDECK_ERROR_PLAYERS && r->appid>=1 && r->appid<=10);
    if (step==IDECK_CLOSE)
        return (r->kind==IDECK_REPLY_CLOSE && r->appid==2949320) ||
               (r->kind==IDECK_ERROR_CLOSE && r->appid>=1 && r->appid<=17);
    return false;
}
static inline bool round_success(const struct ideck_play_query *r, unsigned step) {
    return round_reply(r,step) && (r->kind==IDECK_REPLY_VIEWS || r->kind==IDECK_REPLY_EVENT ||
        r->kind==IDECK_REPLY_PLAYERS || r->kind==IDECK_REPLY_CLOSE);
}
#endif
#endif
