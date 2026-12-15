/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_STEAM_PLAY_SDK_H
#define IDECK_STEAM_PLAY_SDK_H
#include "../app/LaunchProtocol.h"

/* In-process only. The Play wrapper creates a zero-initialized scope and
 * finishes it on the same thread. No SDK handles enter a bridge message. */
struct ideck_play_sdk_scope {
    void *library;
    void (*shutdown)(void);
};
void ideck_play_sdk_begin(struct ideck_play_sdk_scope *,
                          struct ideck_play_sdk_receipt *, uint32_t inherited_steam_id);
void ideck_play_sdk_end(struct ideck_play_sdk_scope *);
#endif
