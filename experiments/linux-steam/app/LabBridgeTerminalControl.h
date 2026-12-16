/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_LAB_BRIDGE_TERMINAL_CONTROL_H
#define IDECK_LAB_BRIDGE_TERMINAL_CONTROL_H
#include <stdbool.h>
#include <errno.h>
#include <stdint.h>

/* macOS fixture API. A sequence identifies one waiting shared-file capture.
 * It is not a Steam license, a Wine admission decision or a game launch.
 */
uint64_t ideck_lab_terminal_control_sequence(void);
/* Legacy status injection is limited to unclaimed host fixtures. */
int ideck_lab_terminal_control_complete(uint64_t sequence, unsigned result);
/* One serialized host launch coordinator claims before attempting creation.
 * descriptor close then retains the shared capture until this native owner
 * becomes terminal. This records identity only and grants no launch authority.
 */
int ideck_lab_terminal_control_claim(uint64_t sequence, const char *token, uint64_t *generation);
int ideck_lab_terminal_control_abort_unstarted(uint64_t sequence, const char *token,
                                               uint64_t generation);
/* Read the real native initial-thread observer only for a capture claimed
 * before creation. The sequence, token and generation must match both the
 * claim and the observer. Control only. An initial
 * body result cannot represent a child game or authorize a runtime return.
 */
int ideck_lab_terminal_control_complete_initial(uint64_t sequence, const char *token,
                                               uint64_t generation);

#if IDECK_LAB_HOST_PLAY_QUERY
struct ideck_wine_report_identity;
struct ideck_play_query;
/* One read-only exchange per claim. Both calls check the same live
 * descriptor, report identity and generation before using the mailbox. */
int ideck_query_offer(const struct ideck_wine_report_identity *, uint64_t generation,
                      const struct ideck_play_query *query);
int ideck_query_take(const struct ideck_wine_report_identity *, uint64_t generation,
                     struct ideck_play_query *reply);
#endif
#endif
