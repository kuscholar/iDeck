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
#ifdef IDECK_LAB_PLAY_RETIREMENT
/* Pending 0, unconfirmed -1, consumed diagnostic 125, aborted wait 126.
 * Only use to sequence return of input after native shutdown. */
int ideck_air_retirement(void);
#endif
#ifdef IDECK_LAB_CLIENT_UNIX
int ideck_wine_client_caller(void);
int ideck_air_client_step(unsigned step,uint32_t *value);
#endif
#ifdef IDECK_LAB_WINE_ROUND_TABLE
int ideck_air_round_service(const char *path,unsigned step);
int ideck_wine_round_prepare(const char *path,const char *token);
unsigned ideck_wine_round_counter(unsigned key);
#endif
#endif
