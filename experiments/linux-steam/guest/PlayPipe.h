/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_PIPE_H
#define IDECK_PLAY_PIPE_H
#include "PlayQuery.h"
/* Four private calls. An AppID scopes a request, never grants access.
 * The Windows process cannot pass a pipe, user, SDK pointer or version. */
enum { IDECK_OPEN=1, IDECK_CONNECT, IDECK_VIEWS, IDECK_CLOSE, IDECK_ROUNDS=4 };
static inline uint32_t round_kind(unsigned i) {
    return i && i<=IDECK_ROUNDS ? 0x40515149u+(i<<24) : 0;
}
static inline bool round_request(const struct ideck_play_query *q,unsigned i) {
    return round_kind(i) && ideck_play_query_matches(q,1,i,round_kind(i),2949320);
}
static inline bool round_success(const struct ideck_play_query *r,unsigned i) {
    return round_kind(i) && ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,2949320);
}
static inline bool round_reply(const struct ideck_play_query *r,unsigned i) {
    return round_success(r,i) || (r && round_kind(i) && r->generation==1 &&
        r->sequence==i && r->kind==round_kind(i)-0xc0000u && r->appid && r->appid<=32);
}
#endif
