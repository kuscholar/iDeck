/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_QUERY_H
#define IDECK_PLAY_QUERY_H
#include <stdint.h>
#include <stdbool.h>

/* One read-only diagnostic across little-endian Windows x64 and Linux arm64.
 * The channel owner supplies the generation and sequence independently.
 * These fields correlate a request. They convey no authority. */
#define IDECK_QUERY_APP_ID 0x31515149u
#define IDECK_REPLY_APP_ID 0x31525149u
struct ideck_play_query {
    uint64_t generation, sequence;
    uint32_t kind, appid;
};
_Static_assert(sizeof(struct ideck_play_query) == 24, "Play query ABI");

static inline bool ideck_play_query_matches(const struct ideck_play_query *frame,
                                            uint64_t generation, uint64_t sequence,
                                            uint32_t kind, uint32_t appid) {
    return frame && generation && sequence && appid &&
           frame->generation == generation && frame->sequence == sequence &&
           frame->kind == kind && frame->appid == appid;
}
#endif
