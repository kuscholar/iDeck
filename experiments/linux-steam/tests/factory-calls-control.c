/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Offline Linux owner lifecycle, no installed client or Wine registration. */
#define main standalone_pipe_suite
#include "pipe-control.c"
#undef main
#include "PlayFactoryCalls.inc"

int main(void) {
    static const char version[]="SteamClient023";
    for (unsigned i=0;i<29;i++) {
        mode=failure=opened_pipe=closed_pipe=connected=factory_calls=app_reads=builds=0;
        switched=false;
        struct play_factory_calls s={0};
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&receipt,2949320);
        assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
        struct ideck_play_sdk_scope copy=sdk;
        int modules=opened;
        if (i==1) {
            assert(!resolve_play_factory(&s,&sdk,version,sizeof version));
        } else if (i==2) {
            assert(!init_play_factory(&s,&sdk,1));
        } else {
            assert(init_play_factory(&s,&sdk,2949320));
            assert(!sdk.observed_appid && !opened_pipe && opened==modules);
            copy=sdk;
            if (i==3) assert(!init_play_factory(&s,&sdk,2949320));
            else if (i==4) assert(!create_play_pipe(&s,&sdk));
            else {
                if (i==5) switched=true;
                if (i==6) mode=59; /* Missing callback release. */
                if (i==7) failure=14; /* Different factory view. */
                bool resolved=resolve_play_factory(&s,i==8 ? &copy : &sdk,
                    i==9 ? "SteamClient017" : version,sizeof version-(i==10));
                assert(resolved==(i==0 || i>10));
                assert(!opened_pipe);
                if (resolved && i==11) assert(!resolve_play_factory(&s,&sdk,version,sizeof version));
                else if (resolved && i!=12) {
                    if (i==13) switched=true;
                    if (i==14) mode=45; /* Lost subscription. */
                    if (i==15) mode=42; /* Logged off. */
                    if (i==16) mode=53; /* SDK object changed. */
                    if (i==17) mode=57; /* Factory changed during allocation. */
                    if (i==18) mode=36; /* User changed during allocation. */
                    if (i==19) sdk.subscription_owner=1;
                    if (i==22) mode=60; /* Changes between two client lookups. */
                    bool created=create_play_pipe(&s,i==20 ? &copy : &sdk);
                    assert(created==(i==0 || i==21 || i>=23));
                    if (i==21) assert(!create_play_pipe(&s,&sdk));
                    if (!i || i>=23) {
                        assert(init_play_factory(&s,&sdk,2949320));
                        for (unsigned step=IDECK_CONNECT;step<=IDECK_CLOSE;step++) {
                            struct ideck_play_query q={1,step,round_kind(step),2949320},r={0};
                            assert(play_round(&s.rounds,&sdk,&q,&r) && round_success(&r,step));
                            if (step==IDECK_CONNECT) {
                                if (i==23) switched=true;
                                if (i==24) mode=9;
                                if (i==25) mode=8;
                                if (i==26) mode=52;
                                assert(init_play_factory(&s,i==27 ? &copy : &sdk,
                                                         i==28 ? 1 : 2949320)==(!i));
                                if (i) break;
                                assert(init_play_factory(&s,&sdk,2949320));
                            }
                            if (step==IDECK_APP_BUILD) assert(r.appid==8675309);
                        }
                        assert(connected==1 && builds==(!i));
                        if (!i) assert(!init_play_factory(&s,&sdk,2949320));
                    }
                }
            }
        }
        if (i && i!=12) assert(s.phase==CALLS_ENDED);
        end_factory_calls(&s);
        assert(!init_play_factory(&s,&sdk,2949320));
        assert(!s.owner && !s.account && !s.client && !s.rounds.factory.module);
        assert(opened_pipe==(!i || i==17 || i==18 || i==21 || i>=23));
        assert(closed_pipe==opened_pipe && opened==closed && opened-modules<=1);
        ideck_play_sdk_end(&sdk);
        assert(initialized==i+1 && stopped==i+1 && unloaded==i+1);
    }
    puts("29 separate init, factory, allocation and teardown controls passed");
    return 0;
}
