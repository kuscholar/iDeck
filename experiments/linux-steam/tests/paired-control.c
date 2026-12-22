/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Local fixtures only, never link these into an application. */
#define main original_pipe_suite
#include "pipe-control.c"
#undef main
#include "PlayFactoryCalls.inc"
#include "PlayFactoryWire.inc"

extern void reset_017(void);
extern unsigned calls_017(void);
void change_owner(void) { switched=true; }
int main(void) {
    static const unsigned errors[]={0,24,26,26,27,27,27,28,28,29,29,30,30,30,
        29,29,29,29,29,29,29,29,29,29,29};
    static const unsigned calls[]={6,0,1,2,3,4,4,5,5,1,5,6,6,6,
        1,2,3,4,5,6,2,3,4,5,6};
    _Static_assert(sizeof calls==sizeof errors,"missing expectation");
    for (unsigned k=0;k<sizeof errors/sizeof errors[0];++k) {
        reset_017();
        mode=100+k;
        switched=false;
        failure=opened_pipe=closed_pipe=connected=factory_calls=app_reads=builds=secondary_reads=0;
        struct play_factory_calls s={.rounds={.next=IDECK_OPEN}};
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&receipt,2949320);
        assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
        for (unsigned i=1;i<=IDECK_ROUNDS;i++) {
            struct ideck_play_query q={1,i,round_kind(i),2949320},r={0};
            assert(factory_round(&s,&sdk,&q,&r));
            if (i==IDECK_APP_BUILD && errors[k]) {
                assert(!round_success(&r,i) && r.appid==errors[k]);
                assert(!s.rounds.next && !s.owner && !s.rounds.factory.client017);
                assert(!factory_round(&s,&sdk,&q,&r));
                break;
            }
            assert(round_success(&r,i));
            if (i==IDECK_APP_BUILD) assert(r.appid==8675309);
        }
        assert(calls_017()==calls[k]);
        assert(closed_pipe==1 && connected==1 && opened_pipe==1 && opened==closed);
        assert(!s.rounds.factory.client017 && !s.rounds.pipe && !s.owner);
        end_factory_calls(&s);
        ideck_play_sdk_end(&sdk);
        assert(!sdk.library && stopped==k+1 && unloaded==k+1);
    }
    puts("25 paired method lifecycle cases passed");
}
