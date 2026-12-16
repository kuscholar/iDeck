/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_AIR_PLAY_QUERY_H
#define IDECK_AIR_PLAY_QUERY_H
#include <stdint.h>
/* Dedicated diagnostic fixture. No launch or ownership decision is derived
 * from this channel. Only the first physical shared-library request fits. */
int ideck_air_arm(void);
int ideck_air_claim(void);
int ideck_air_live(void);
int ideck_air_exchange(const char *data_path);
unsigned ideck_air_finish(void);
#endif
