/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only. Never linked into the wrapper, PE, or Lab. */
struct guest_timespec { int64_t sec,nsec; };
static int64_t clock_tick;
static int64_t monotonic_ns(void) { return clock_tick; }
static long call(long n,long a,long b,long c,long d) {
    assert(n==101 && a && !b && !c && !d);
    clock_tick+=50000000;
    return 0;
}
#include "PlayRounds.inc"
static unsigned mode,held,released,issued;
static struct completed_call event;
static bool running(void) { return mode!=1; }
static void start_dispatch(void) { assert(!held); }
static void *stats(void) { return &event; }
static uint64_t request(void *v) {
    assert(v==&event && !issued++);
    return 0x100000017ULL;
}
static void run_frame(int p) { assert(p==22 && !held); }
static bool next_event(int p,struct dispatch_message *msg) {
    assert(p==22 && !held);
    if (mode==2) return false;
    event=(struct completed_call){released ? 0x100000017ULL : 23, mode==3 ? 1108:1107,8};
    *msg=(struct dispatch_message){77,703,&event,16};
    held=1;
    return true;
}
static bool get_result(int p,uint64_t h,void *data,int size,int type,bool *err) {
    assert(held && released==1 && p==22 && h==0x100000017ULL && size==8 && type==1107);
    *(struct players_result *)data=(struct players_result){1,37};
    *err=mode==4;
    return true;
}
static void free_event(int p) { assert(p==22 && held); held=0; ++released; }
static void no_shutdown(void) { assert(0); }
static void exercise_rounds(int *key) {
    for (unsigned test=0;test<=13;++test) {
        mode=held=released=issued=0;
        struct play_rounds state={.next=IDECK_OPEN};
        struct ideck_play_sdk_scope sdk={.library=key,.observed_appid=2949320,.shutdown=no_shutdown};
        struct ideck_play_query q={1,1,IDECK_QUERY_VIEWS,2949320}, r={0};
        assert(play_round(&state,&sdk,&q,&r) && round_success(&r,1) && !sdk.observed_appid);
        mode=test;
        if (test==5) { assert(!play_round(&state,&sdk,&q,&r)); assert(!state.next); continue; }
        q=(struct ideck_play_query){1,2,IDECK_QUERY_EVENT,2949320};
        if (test==6) ++q.appid;
        if (test==7) ++state.user;
        if (test==8) ++q.generation;
        if (test==6 || test==8) {
            assert(!play_round(&state,&sdk,&q,&r) && !state.next && !issued);
            continue;
        }
        assert(play_round(&state,&sdk,&q,&r));
        if (test==1 || test==2 || test==3 || test==7) {
            assert(!held && released==(test==3 ? 2u : 0u));
            assert(r.kind==IDECK_ERROR_EVENT && !state.next && !state.library);
            assert(r.appid==((test==1 || test==7)?10:test==2?5:7));
            continue;
        }
        assert(round_success(&r,2) && r.appid==1107 && held && released==1);
        if (test==9) {
            end_play_rounds(&state);
            end_play_rounds(&state);
        } else if (test==10) {
            q=(struct ideck_play_query){1,4,IDECK_QUERY_CLOSE,2949320};
            assert(!play_round(&state,&sdk,&q,&r));
        } else {
            if (test==11) state.user++;
            q=(struct ideck_play_query){1,3,IDECK_QUERY_PLAYERS,2949320};
            assert(play_round(&state,&sdk,&q,&r));
            if (test==4 || test==11) {
                assert(r.kind==IDECK_ERROR_PLAYERS && r.appid==(test==4 ? 8u:10u));
            } else {
                assert(round_success(&r,3) && r.appid==37 && held && released==1);
                if (test==12) assert(!play_round(&state,&sdk,&q,&r));
                else if (test==13) end_play_rounds(&state);
                else {
                    q=(struct ideck_play_query){1,4,IDECK_QUERY_CLOSE,2949320};
                    assert(play_round(&state,&sdk,&q,&r) && round_success(&r,4));
                }
            }
        }
        assert(!held && released==2 && !state.library && !state.next);
        assert(!play_round(&state,&sdk,&q,&r) && released==2);
    }
    puts("PASS event loan, loss, early release, duplicate read, changed user, failed result and close");
}
