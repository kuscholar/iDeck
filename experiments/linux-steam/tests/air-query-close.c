/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only check for exact descriptor ownership and late writes. */
#include "PlayQuery.h"
#include "AirPlayQuery.h"
#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "LaunchProtocol.h"
#include "GameFilePolicy.h"
#define _EINVAL (-22)
#define _EAGAIN (-11)
struct transaction { uint64_t inspected_sequence,sdk_waiter_sequence; };
static struct ideck_play_sdk_receipt match={IDECK_PLAY_SDK_MAGIC,2949320,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,0};
int ideck_game_file_policy_read_sdk_waiter(uint64_t seq,struct ideck_play_sdk_receipt *out) {
    assert(seq==1); *out=match; return 0;
}
int ideck_game_file_policy_observation(struct ideck_game_file_observation *o) {
    *o=(struct ideck_game_file_observation){.submitted=1,.completed_sequence=1,.machine=0x8664,.appid=2949320};return 0;
}
#include "AirPlayQuery.inc"
#if IDECK_LAB_PLAY_ROUNDS
#include "air-rounds-control.inc"
#else
int main(void){
    struct transaction other={0},actual={1,1};
    struct ideck_play_query query={0};
    assert(ideck_air_arm());
    air_bind(&other,&match);
    assert(!ideck_air_claim());
    air_bind(&actual,&match);
    assert(ideck_air_claim()==1);
    assert(air_io(&other,&query,NULL)==0);
    air_retire(&other);
    assert(ideck_air_live() && air_io(&actual,&query,NULL)==_EAGAIN);
    air_retire(&actual);
    assert(!ideck_air_live() && ideck_air_finish()==AIR_CLOSED);
    assert(air_io(&actual,NULL,&query)==_EINVAL && !ideck_air_arm());
    return 0;
}
#endif
