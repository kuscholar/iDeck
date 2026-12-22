/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only. One SDK fixture thread, one Wine fixture thread. The actual
 * pipe, factory and descriptor code handles every request and response. */
#include <stdlib.h>
#define GetLastError() errno
#include "entry-host.h"
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
#define dprintf(...) ((void)0)
#include "selector.inc"
#undef dprintf
#pragma clang diagnostic pop
static const void *selected;
static _Atomic int ready;
static int factory_rc=-1;
static const char exact_name[]="SteamClient023";
static const char exact_apps[]="STEAMAPPS_INTERFACE_VERSION009";
static void *allowed_block;
static size_t allowed_size;
int ideck_client_region(const void *p,size_t n,int write) {
    if (mode==144 && write && p==&factory_rc) return 0;
    if (write) return (p==allowed_block && n==allowed_size) ||
        (p==&factory_rc && n==sizeof factory_rc);
    return n==8 || n==sizeof exact_name || n==sizeof exact_apps;
}
static int32_t status;
static unsigned dispatched;
static int dispatch(unsigned code,void *p,size_t n) {
    assert(code<4096 && ideck_wine_client_table[code]);
    ++dispatched;
    allowed_block=p;
    allowed_size=n;
    assert(selected==ideck_wine_client_table);
    int32_t (*const *table)(void *)=selected;
    status=table[code](p);
    allowed_block=NULL;
    return status;
}
struct w_iface { void *vtable; struct u_iface u_iface; };
static struct w_iface wclient,wapps;
static struct w_iface *create_win_interface(const char *version,struct u_iface u) {
    if (!u.handle) return NULL;
    struct w_iface *w=version==exact_name ? &wclient : &wapps;
    assert(!w->u_iface.handle && (version==exact_name || version==exact_apps));
    w->u_iface=u;
    return w;
}
static BOOL wsa_initialized;
static char temp_path_buffer[4096];
#define TRACE(...) ((void)0)
#define IsBadStringPtrA(a,n) ((void)0)
#define STEAMCLIENT_CALL(f,p) dispatch(unix_##f,p,sizeof *(p))
#include "ClientEntryCalls.inc"
#undef STEAMCLIENT_CALL

static void *linux_worker(void *arg) {
    (void)arg;
    struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
    ideck_play_sdk_begin(&session,&receipt,2949320);
    assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(!ideck_wine_client_caller());
    assert(ideck_wine_client_table[0](NULL)==CLIENT_DENIED);
    atomic_store(&ready,1);
    for (unsigned i=0;i<16000;i++) {
        struct ideck_play_query q={0},r={0};
        ssize_t n=air_io(&probe,&q,NULL);
        if (!n) break;
        if (n==_EAGAIN) { usleep(1000); continue; }
        assert(n==24 && round_request(&q,calls.rounds.next));
        if (mode==145 && q.sequence==3) {
            air_retire(&probe);
            break;
        }
        if (mode==146 && q.sequence==3) {
            while (ideck_air_live()) usleep(5000);
            assert(air_io(&probe,NULL,&q)==_EINVAL);
            break;
        }
        if ((mode==61 && q.sequence==1) || (mode==62 && q.sequence==3)) switched=true;
        assert(factory_round(&calls,&session,&q,&r));
        struct transaction other={1,1};
        assert(air_io(&other,NULL,&r)==_EINVAL);
        struct ideck_play_query stale=r;
        ++stale.sequence;
        assert(air_io(&probe,NULL,&stale)==_EINVAL);
        assert(air_io(&probe,NULL,&r)==24);
        if (!calls.rounds.next) break;
    }
    end_factory_calls(&calls);
    ideck_play_sdk_end(&session);
    assert(!session.library && !session.subscription_owner);
    return NULL;
}
static int run_entry(void) {
    if (mode==147) ++state.generation;
    const char *name=mode==140 ? "SteamClient017" : exact_name;
    struct w_iface *client=CreateInterface(name,&factory_rc);
    if (!client) {assert(factory_rc==-1 && status!=0);return dispatched;}
    assert(factory_rc==0 && client==&wclient && !status);
    int pipe=winISteamClient_SteamClient023_CreateSteamPipe(client);
    if (!pipe) return 3;
    assert(pipe!=33 && !status);
    int user=winISteamClient_SteamClient023_ConnectToGlobalUser(client,pipe+(mode==141));
    if (!user) return 4;
    assert(user!=88 && !status);
    struct w_iface *apps=winISteamClient_SteamClient023_GetISteamApps(
        client,user+(mode==142),pipe,mode==143 ? "STEAMAPPS_INTERFACE_VERSION008" : exact_apps);
    if (!apps) return 5;
    assert(apps==&wapps && !status);
    if (mode==148) apps->u_iface.handle=client->u_iface.handle;
    int build=winISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(apps);
    if (!build) return 6;
    assert(build==8675309 && !status);
    if (!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe+(mode==149))) return 7;
    assert(!status && dispatched==7);
    return 0;
}
int main(int argc,char **argv) {
    assert(argc==3);
    mode=atoi(argv[1]);
    assert(ideck_air_arm());
    air_bind(&probe,&match);
    assert(ideck_air_claim()==1);
    char dir[PATH_MAX];
    assert(getcwd(dir,sizeof dir) && ideck_wine_round_prepare(dir,token));
    owner=getpid();
    initial_thread=pthread_self();
    state.phase=IDECK_WINE_INITIAL_ACTIVE;
    state.generation=state.initial_created=1;
    assert(!ideck_lab_wine_report_identity(&state.report,1,token));
    struct image accepted={"lsteamclient.dll",{NULL}}, other=accepted;
    struct image metal={"winemetal.dll",{NULL}};
    assert(choose(&accepted,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    assert(!ideck_wine_client_admit(NULL) && ideck_wine_client_admit(&accepted));
    assert(!ideck_wine_client_admit(&other));
    assert(choose(&other,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    assert(choose(&accepted,1,&selected)==STATUS_NOT_SUPPORTED && !selected);
    assert(!choose(&metal,0,&selected) && selected==dxmt_winemetal_unix_call_funcs);
    accepted.builtin.unix_path="other.so";
    assert(!choose(&accepted,0,&selected) && selected==ios_stub_unix_call_table);
    accepted.builtin.unix_path=mode%2 ? "lsteamclient.so" : NULL;
    assert(!choose(&accepted,0,&selected) && selected==ideck_wine_client_table);
    unsigned used=0;
    for (unsigned i=0;i<4096;i++) used+=!!ideck_wine_client_table[i];
    assert(used==7 && !ideck_wine_client_table[1]);
    assert(ideck_air_exchange(dir)<0);
    pthread_t worker;
    assert(!pthread_create(&worker,NULL,linux_worker,NULL));
    while (!atomic_load(&ready)) usleep(1000);
    int step=run_entry();
    assert(step==atoi(argv[2]) && (step ? status!=0 : status==0));
    if (!step) {
        assert(air.phase==AIR_DELIVERED && lab_calls.completed==6 && lab_calls.done);
        assert(!views.client && !views.apps && !views.pipe && !views.user);
        assert(!winISteamClient_SteamClient023_CreateSteamPipe(&wclient));
        assert(status==CLIENT_DENIED);
    }
    ideck_air_finish();
    assert(!pthread_join(worker,NULL));
    assert(!calls.owner && !calls.rounds.next && opened==closed && opened_pipe==closed_pipe);
    assert(!ideck_wine_client_caller());
    selected=NULL;
    assert(choose(&accepted,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    air_retire(&probe);
    printf("stage=%d calls=%u finished=%u released=%u\n",step,dispatched,lab_calls.completed,closed_pipe);
    return 0;
}
