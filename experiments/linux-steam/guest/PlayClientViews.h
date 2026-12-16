/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_CLIENT_VIEWS_H
#define IDECK_PLAY_CLIENT_VIEWS_H
#include "PlayQuery.h"

/* The app field carries either a checked AppID or the local failure stage.
 * No account identifiers, SDK handles, tickets or authorization cross here. */
#define IDECK_QUERY_VIEWS 0x33515149u
#define IDECK_REPLY_VIEWS 0x33525149u
#define IDECK_ERROR_VIEWS 0x33455149u
static inline bool ideck_views_reply(const struct ideck_play_query *r) {
    return ideck_play_query_matches(r,1,1,IDECK_REPLY_VIEWS,2949320) ||
        (r && r->sequence==1 && r->generation==1 && r->kind==IDECK_ERROR_VIEWS &&
         r->appid>=1 && r->appid<=9);
}
#endif
