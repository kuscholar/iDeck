/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_DISPATCH_H
#define IDECK_PLAY_DISPATCH_H
#include "PlayQuery.h"
/* Keep the fixed ABI. On a request the last word is AppID. For the
 * reply only, it is an aggregate player count or a diagnostic stage. */
#define IDECK_QUERY_PLAYERS 0x32515149u
#define IDECK_REPLY_PLAYERS 0x32525149u
#define IDECK_ERROR_PLAYERS 0x32455149u
static inline bool ideck_players_reply(const struct ideck_play_query *r) {
    return r && r->generation == 1 && r->sequence == 1 &&
        ((r->kind == IDECK_REPLY_PLAYERS && r->appid <= INT32_MAX) ||
         (r->kind == IDECK_ERROR_PLAYERS && r->appid >= 1 && r->appid <= 9));
}
#endif
