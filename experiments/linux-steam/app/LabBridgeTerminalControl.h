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
int ideck_lab_terminal_control_complete(uint64_t sequence, unsigned result);
/* Read the real native initial-thread observer, matching all three fields
 * before delivering an owned host fixture result. Control only. An initial
 * body result cannot represent a child game or authorize a runtime return.
 */
int ideck_lab_terminal_control_complete_initial(uint64_t sequence, const char *token,
                                               uint64_t generation);
#endif
