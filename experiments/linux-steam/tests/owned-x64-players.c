/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PlayDispatch.h"
#include <stddef.h>

/* The Lab must provide the existing bounded request channel. This fixture
 * has no networking, SDK substitution, file scanning or launch behavior. */
typedef size_t (*exchange_once)(const void *, size_t, void *, size_t);
bool ideck_owned_x64_appid(uint64_t generation, uint64_t sequence, uint32_t appid,
                          exchange_once exchange) {
    if (!exchange || !generation || !sequence || !appid) return false;
    const struct ideck_play_query request = {generation, sequence, IDECK_QUERY_PLAYERS, appid};
    struct ideck_play_query response = {0};
    if (exchange(&request, sizeof request, &response, sizeof response) != sizeof response)
        return false;
    return generation == 1 && sequence == 1 && ideck_players_reply(&response) && response.kind == IDECK_REPLY_PLAYERS;
}
