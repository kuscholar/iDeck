/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Offline fixture. The driver appends the actual Linux wrapper wait loop. */
#include "PlayFactoryCalls.inc"
#include "PlayFactoryWire.inc"
static unsigned fault, seq, writes;
static int64_t ticks;
struct guest_timespec { int64_t sec,nsec; };
static int64_t monotonic_ns(void) { return ticks; }
static const unsigned reads[]={0,IDECK_OPEN,IDECK_FACTORY,IDECK_CREATE,IDECK_CONNECT,
    IDECK_APP_SUBSCRIBED,IDECK_APP_BUILD,IDECK_APP_SUBSCRIBED,IDECK_CLOSE};
static const unsigned lookups[]={0,IDECK_OPEN,IDECK_FACTORY,IDECK_CREATE,IDECK_CONNECT,
    IDECK_RECHECK,IDECK_KNOWN_APPS,IDECK_RECHECK,IDECK_RESELECT,IDECK_APP_SUBSCRIBED,IDECK_CLOSE};
static long transport(long op,long fd,long data,long size,long extra) {
    if (op==101) { ticks+=50000000; return 0; }
    assert(fd==17 && size==24 && !extra);
    struct ideck_play_query *m=(void *)data;
    const unsigned *steps=fault>=17 ? lookups : reads;
#ifdef IDECK_LAB_PIPE_VIEWS
    static const unsigned views[]={0,IDECK_OPEN,IDECK_FACTORY,IDECK_CREATE,IDECK_CONNECT,
        IDECK_GET_USER,IDECK_GET_UTILS,IDECK_GET_USER,IDECK_GET_UTILS,IDECK_APP_SUBSCRIBED,IDECK_CLOSE};
    if (fault>=31) steps=views;
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
    static const unsigned events[]={0,IDECK_OPEN,IDECK_FACTORY,IDECK_CREATE,IDECK_CONNECT,
        IDECK_RECHECK,IDECK_POLL,IDECK_GET_USER,IDECK_GET_UTILS,IDECK_APP_SUBSCRIBED,IDECK_CLOSE};
    if (fault>=39) steps=events;
#endif
    if (op==64) {
        ++writes;
        unsigned expected=steps[seq];
#ifdef IDECK_LAB_PIPE_VIEWS
        if (fault==37 && seq==5) expected=IDECK_RECHECK;
#endif
        assert(session_reply(m,seq,expected,false));
#ifdef IDECK_LAB_PIPE_VIEWS
        if (fault==36 && seq==6) return 8;
        if (fault==31 && session_view(steps[seq])) assert(m->appid==1);
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
        if (seq==6 && fault>=39) {
            if (fault==39 || fault>=46) assert(m->appid==736);
            if (fault==40) assert(m->appid==IDECK_NO_EVENT);
            if (fault==47) return 8;
        }
#endif
        if (fault==11 && seq==8) return 8;
        if (fault==12 && seq==6) return 0;
        if (fault==13 && seq==8) assert(!session_reply(m,seq,IDECK_CLOSE,true));
        return 24;
    }
    assert(op==63);
    if (seq==(fault>=17 ? 10 : 8)) {
        if (fault==14) return 24;
        return 0;
    }
    if (seq==5) {
        if (fault==1) return 0;
        if (fault==2) return -11;
        if (fault==3) return 8;
    }
    ++seq;
    *m=(struct ideck_play_query){1,seq,round_kind(steps[seq]),2949320};
    if (seq==6) {
        if (fault==4) --m->sequence;
        if (fault==5) ++m->sequence;
        if (fault==6) ++m->generation;
        if (fault==7) m->appid=1;
        if (fault==8) m->kind=round_kind(IDECK_CREATE);
        if (fault==9) switched=true;
        if (fault==10) deny_subscription=true;
    }
#ifdef IDECK_LAB_VERSION_VIEWS
    if (fault==26 && seq==1) m->kind=0xa1515149u; /* earlier Apps session */
    if (fault==27 && seq==5) m->kind=round_kind(IDECK_KNOWN_UTILS);
    if (fault==28 && seq==5) m->kind=round_kind(IDECK_KNOWN_USER);
    if (fault==29 && seq==6) m->kind=0xa9515149u; /* earlier KnownApps */
    if (fault==30 && seq==6) m->kind=round_kind(IDECK_KNOWN_USER)+0x1000000u;
#endif
#ifdef IDECK_LAB_PIPE_VIEWS
    if (fault==32 && seq==1) m->kind=0xb1515149u;
    if (fault==33 && seq==6) switched=true;
    if (fault==34 && seq==7) deny_subscription=true;
    if (fault==35 && seq==7) return 0;
    if (fault==37 && seq==5) m->kind=round_kind(IDECK_RECHECK);
    if (fault==38 && seq==6) --m->sequence;
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
    if (fault==41 && seq==1) m->kind=0xc1515149u;
    if (fault==42 && seq==5) m->kind=round_kind(IDECK_POLL);
    if (fault==46 && seq==7) return 0;
#endif
    if (fault==15 && seq==1) m->kind=0x81515149u;
    if (fault==17 && seq==1) m->kind=0x91515149u; /* previous Apps session */
    if (seq==5 && fault==18) m->kind=round_kind(IDECK_RESELECT);
    if (seq==5 && fault==19) m->kind=round_kind(IDECK_KNOWN_APPS);
    if (seq==6) {
        if (fault==20) m->kind=round_kind(IDECK_CLOSE);
        if (fault==21) m->kind=round_kind(IDECK_RECHECK);
        if (fault==22) m->kind=round_kind(IDECK_APP_BUILD);
        if (fault==23) return 0;
    }
    if (seq==8 && fault==24) deny_subscription=true;
    return 24;
}
#define call transport
#define AIR_DISPATCH(s,q,r) apps_session_round(&calls,s,q,r)
static int wait_air_query(long fd,struct ideck_play_sdk_scope *sdk);
void change_owner(void) { switched=true; }
extern void reset_017(void);
int main(void) {
    static const unsigned expected[]={8,5,5,5,5,5,5,5,5,6,6,8,6,8,8,0,0,0,4,4,5,5,5,5,8,10,
#ifdef IDECK_LAB_VERSION_VIEWS
        0,4,4,5,5,
#ifdef IDECK_LAB_PIPE_VIEWS
        10,0,6,7,6,6,5,5,
#ifdef IDECK_LAB_PIPE_EVENTS
        10,10,0,4,6,6,6,6,6,
#endif
#endif
#endif
    };
    for (fault=0;fault<sizeof expected/sizeof *expected;fault++) {
        seq=writes=ticks=0;
        mode=fault==13 ? 10 : 0;
#ifdef IDECK_LAB_PIPE_EVENTS
        event_polls=event_frees=0;
        if (fault>=39) mode=fault==40 ? 370 : fault==43 ? 377 : fault==44 ? 382 : fault==45 ? 381 : 371;
#endif
        known_queries=known_resolves=0;
        switched=deny_subscription=false;
        opened_pipe=connected=closed_pipe=app_reads=builds=factory_calls=0;
        reset_017();
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&receipt,2949320);
        assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
        if (fault==16) sdk.observed_appid=0;
        assert(wait_air_query(17,&sdk)==(!fault || fault==25 || fault==31 || fault==39 || fault==40 ? 0 : -1));
        assert(opened_pipe==(fault<15 || (fault>=18 && fault!=26 && fault!=32 && fault!=41)) && opened_pipe==closed_pipe && opened==closed);
#ifdef IDECK_LAB_PIPE_EVENTS
        assert(event_polls==(unsigned)(fault==39 || fault==40 || fault>=43));
        assert(event_frees==(unsigned)(fault==39 || fault>=43));
#endif
        assert(writes==expected[fault]);
        assert(known_queries==(fault==24 || fault==25));
        ideck_play_sdk_end(&sdk);
        assert(!sdk.library && !sdk.subscription_owner && stopped==fault+1 && stopped==unloaded);
    }
    printf("%u Apps session wrapper lifetime checks passed\n",fault);
    return 0;
}
