/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Include after the host SDK and app transport fixtures. Only process and
 * SDK state are local fixtures. Use the actual staged Wine table and PE I/O. */
#include "PlayFactoryCalls.inc"
#include "PlayFactoryWire.inc"
#include <windows.h>

static struct transaction probe={1,1};
static struct play_factory_calls calls={.rounds={.next=IDECK_OPEN}};
static struct ideck_play_sdk_scope session;
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static pthread_t initial_thread;
static pid_t owner;
enum { IDECK_WINE_INITIAL_ACTIVE=1 };
struct ideck_wine_report_identity {
    char report_token[37];
    unsigned capture_sequence;
};
static struct {
    unsigned phase,generation,initial_created,initial_joined,body_result_source;
    struct ideck_wine_report_identity report;
} state;
static const char token[]="12345678-1234-1234-1234-123456789abc";
static int ideck_lab_wine_report_identity(struct ideck_wine_report_identity *r,
                                           unsigned sequence,const char *name) {
    if (sequence!=1 || strcmp(token,name)) return -1;
    memcpy(r->report_token,token,sizeof token);
    r->capture_sequence=sequence;
    return 0;
}
int ideck_title_storage_active(void) {return 1;}
#include "WinePlayTable.inc"
static int lab_attach(void) {return !ideck_wine_round_caller();}
static int lab_sdk_observe(uint32_t value) {
    assert(value==8675309 && opened==1 && !closed && calls.rounds.factory.client==&scope_key);
    return 1;
}
static unsigned pump(unsigned step) {
    struct ideck_play_query q={0},r={0};
    assert(step>=1 && step<=6 && ideck_wine_round_table[step-1](NULL)==0x103);
    assert(air_io(&probe,&q,NULL)==24);
    if (mode==61 && step==1) switched=true;
    if (mode==62 && step==3) switched=true;
    assert(factory_round(&calls,&session,&q,&r));
    assert(air_io(&probe,NULL,&r)==24);
    assert(!ideck_wine_round_table[step-1](NULL));
    return 0;
}
static void Sleep(int ms){(void)ms;abort();}
static void cleanup(void) {
#ifdef IDECK_LAB_PE_ENTRY
    /* Early PE failures stop requesting frames. Retire an interrupted
     * transaction explicitly, as the original owner must on disconnect. */
    if (mode>=130 && mode<=134) {
        assert(!opened_pipe && !connected && !calls.rounds.factory.module);
        assert(ideck_wine_round_counter(0)==(mode==134 ? 1 : 0));
        assert(mode==134 ? calls.phase==CALLS_INITIALIZED : calls.phase==CALLS_EMPTY);
        end_factory_calls(&calls);
        ideck_play_sdk_end(&session);
        assert(!session.library && !session.subscription_owner);
        air_retire(&probe);
        return;
    }
#endif
    assert(air.phase==AIR_DELIVERED && !calls.rounds.next && !calls.owner);
    assert(closed_pipe==opened_pipe && !calls.rounds.factory.module && opened==closed);
    assert(ideck_wine_round_counter(0)==air.step && ideck_wine_round_counter(1)==air.step*2);
    assert(!ideck_wine_round_counter(2));
    assert(!ideck_wine_round_caller() || air.step<6);
    end_factory_calls(&calls);
    ideck_play_sdk_end(&session);
    assert(!session.library && !session.subscription_owner);
    air_retire(&probe);
}
#ifdef IDECK_LAB_PE_ENTRY
#include "entry-file.h"
#endif
#include "factory-entry.inc"
#ifdef IDECK_LAB_PE_ENTRY
static void entry_cleanup(void) {
    int sockets=mode<130 || mode>=134;
    assert(starts==sockets && stops==(sockets && mode!=134));
    assert(!entry.next && !entry.apps.local_view);
    assert(entry_run()==73 && starts==sockets && stops==(sockets && mode!=134));
}
#endif
int main(int argc,char **argv) {
    assert(argc==2);
    mode=atoi(argv[1]);
    struct ideck_play_sdk_receipt sdk={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
    ideck_play_sdk_begin(&session,&sdk,2949320);
    assert(sdk.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(ideck_air_arm());
    air_bind(&probe,&match);
    assert(ideck_air_claim()==1);
    char dir[PATH_MAX];
    assert(getcwd(dir,sizeof dir) && ideck_wine_round_prepare(dir,token));
    assert(!ideck_wine_round_prepare(dir,token));
    owner=getpid();
    initial_thread=pthread_self();
    state.phase=IDECK_WINE_INITIAL_ACTIVE;
    state.generation=state.initial_created=1;
    assert(!ideck_lab_wine_report_identity(&state.report,1,token));
    for (unsigned i=6;i<4096;i++) assert(!ideck_wine_round_table[i]);
    assert(!atexit(cleanup));
#ifdef IDECK_LAB_PE_ENTRY
    assert(!atexit(entry_cleanup));
#endif
    mainCRTStartup();
}
