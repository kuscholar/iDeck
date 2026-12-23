/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_STEAM_PLAY_SDK_H
#define IDECK_STEAM_PLAY_SDK_H
#include "../app/LaunchProtocol.h"

/* In-process only. The Play wrapper creates a zero-initialized scope and
 * finishes it on the same thread. No SDK handles enter a bridge message. */
struct ideck_play_sdk_scope {
    void *library;
    void (*shutdown)(void);
#ifdef IDECK_LAB_PLAY_RETIREMENT
    /* Local to this wait. A failed child release survives cleanup of
     * the client's transient views and prevents a retirement receipt. */
    int release_failed;
#endif
#ifdef IDECK_COMPAT_PLAY_QUERY
    uint32_t observed_appid;
#ifdef IDECK_LAB_GLOBAL_PIPE
    /* Local to the original Linux SDK thread. Never serialized. */
    uint64_t subscription_owner;
#endif
#endif
};
void ideck_play_sdk_begin(struct ideck_play_sdk_scope *,
                          struct ideck_play_sdk_receipt *, uint32_t inherited_steam_id);
#ifdef IDECK_LAB_PLAY_RETIREMENT
int ideck_play_sdk_release(struct ideck_play_sdk_scope *);
#endif
void ideck_play_sdk_end(struct ideck_play_sdk_scope *);
#ifdef IDECK_COMPAT_PLAY_QUERY
#include "PlayQuery.h"
bool ideck_play_sdk_query(struct ideck_play_sdk_scope *, uint64_t generation,
                          uint64_t sequence, const void *, size_t, struct ideck_play_query *);
#endif
#endif
