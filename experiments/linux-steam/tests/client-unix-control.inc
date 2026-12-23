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
static int readable;
static int virtual_check_buffer_for_read(const void *p,size_t n) {
    return p && readable && n==0xe2d16;
}
#define STATUS_IMAGE_NOT_AT_BASE 0x40000003U
#include "WineClientMap.inc"
static union {
    struct image image;
    unsigned char bytes[CLIENT_PE_SIZE];
} mapping;
static const void *selected;
static void map_client(const char *path) {
    struct stat stamp, stale;
    int fd=open(path,O_RDONLY);
    assert(fd>=0 && lseek(fd,19,SEEK_SET)==19);
    assert(client_pin_file(fd,&stamp) && lseek(fd,0,SEEK_CUR)==19);
    int tmp=open("wrong",O_CREAT|O_EXCL|O_RDWR,0600);
    assert(tmp>=0 && !ftruncate(tmp,CLIENT_PE_BYTES));
    assert(!client_pin_file(tmp,&stale));
    assert(!close(tmp));
    tmp=open("wrong",O_RDONLY);
    assert(tmp>=0 && !client_pin_file(tmp,&stale));
    assert(!close(tmp) && !unlink("wrong"));
    assert(!client_pin_file(-1,&stale));
    void *base=&mapping.image;
    readable=1;
    assert(!client_publish_view(base,sizeof mapping,fd,&stamp,0));
    assert(pread(fd,mapping.bytes+CLIENT_TEXT_RVA,CLIENT_TEXT_BYTES,0x400)==CLIENT_TEXT_BYTES);
    mapping.image=(struct image){"lsteamclient.dll",{NULL}};
    assert(!client_publish_view(base,sizeof mapping-1,fd,&stamp,0));
    readable=0;
    assert(!client_publish_view(base,sizeof mapping,fd,&stamp,0));
    readable=1;
    stale=stamp;
    ++stale.st_ino;
    assert(!client_publish_view(base,sizeof mapping,fd,&stale,0));
    assert(!ideck_client_mapped(base));
    assert(!client_publish_view(base,sizeof mapping,fd,&stamp,0x4000000eU));
    assert(client_publish_view(base,sizeof mapping,fd,&stamp,mode%2 ? STATUS_IMAGE_NOT_AT_BASE : 0));
    assert(!client_publish_view(base,sizeof mapping,fd,&stamp,0));
    client_unmap(&stamp);
    assert(ideck_client_mapped(base));
    assert(!close(fd));
}
static _Atomic int ready;
static int factory_rc=-1;
static int *allowed_rc=&factory_rc;
static const char exact_name[]="SteamClient023";
static const char exact_apps[]="STEAMAPPS_INTERFACE_VERSION009";
static void *allowed_block;
static size_t allowed_size;
#ifdef IDECK_LAB_PIPE_EVENTS
static w_CallbackMsg_t event_msg;
static uint8_t event_byte;
#endif
int ideck_client_region(const void *p,size_t n,int write) {
#ifdef IDECK_LAB_PIPE_EVENTS
    if (write && p==&event_msg && n==sizeof event_msg) return mode!=386;
    if ((mode==393 || mode==394) && write && n==1) abort();
    if (write && p==&event_byte && n==1) return mode!=388;
#endif
    if (mode==144 && write && p==&factory_rc) return 0;
    if (write) return (p==allowed_block && n==allowed_size) ||
        (p==allowed_rc && n==sizeof factory_rc);
#ifdef IDECK_LAB_VERSION_VIEWS
    if (n==7) return mode!=335;
    if (n==sizeof "SteamUser023" || n==sizeof "SteamUtils011") return mode!=336;
#endif
    return n==8 || n==sizeof exact_name || n==sizeof exact_apps;
}
static int32_t status;
static unsigned dispatched;
static int dispatch(unsigned code,void *p,size_t n) {
    assert(code<4096 && ideck_wine_client_table[code]);
    if (code==4 && (mode==153 || mode==192))
        allowed_rc=((struct steamclient_CreateInterface_params *)p)->return_code;
#ifdef IDECK_LAB_REPEAT_FACTORY
    if (dispatched==7 && code==0 && mode==185)
        ((struct steamclient_init_params *)p)->steam_app_id="2949321";
    if (dispatched==8 && code==4 && mode==195) views.pipe=0;
    if (dispatched==8 && code==4 && mode==190) client_unmap(&mapping.image);
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (code==10 && mode==205) client_unmap(&mapping.image);
    if (code==10 && mode==206) views.user=0;
    if (code==0 && dispatched==9 && mode==208) views.apps=0;
#endif
#ifdef IDECK_LAB_APPS_SESSION
#ifdef IDECK_LAB_VERSION_VIEWS
    if (code==10 && mode==341) client_unmap(&mapping.image);
    if (code==10 && mode==342)
        ((struct steamclient_Steam_IsKnownInterface_params *)p)->version=NULL;
#endif
    if (code==10 && mode==317) client_unmap(&mapping.image);
    if (code==0 && dispatched==4 && mode==322)
        ((struct steamclient_init_params *)p)->steam_app_id="2949321";
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
    if (code==7 && mode==387) ++((struct steamclient_callback_message_receive_params *)p)->cookie;
    if (code==7 && mode==389) event_msg.m_iCallback=703;
    if (code==7 && mode==393) event_msg.m_pubParam=(uint8_t *)&event_msg.m_iCallback;
    if (code==7 && mode==394) event_msg.m_pubParam=(uint8_t *)p;
#endif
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
#if defined(IDECK_LAB_REPEAT_FACTORY) || defined(IDECK_LAB_APPS_SESSION)
#define TRACE(...) ((void)0)
#include "client-cache-host.inc"
#undef TRACE
#else
static struct w_iface *create_win_interface(const char *version,struct u_iface u) {
    if (!u.handle) return NULL;
    struct w_iface *w=!strcmp(version,exact_name) ? &wclient : &wapps;
    assert(!w->u_iface.handle && (!strcmp(version,exact_name) || !strcmp(version,exact_apps)));
    w->u_iface=u;
    return w;
}
#endif
static BOOL wsa_initialized;
static char temp_path_buffer[4096];
#define TRACE(...) ((void)0)
#define IsBadStringPtrA(a,n) ((void)0)
#define STEAMCLIENT_CALL(f,p) dispatch(unix_##f,p,sizeof *(p))
#ifdef IDECK_LAB_PIPE_EVENTS
/* The original PE functions allocate one byte for these events.
 * Overlay input and the separate hook queue are outside this fixture. */
#define HeapAlloc(h,f,n) (assert((n)==1),&event_byte)
#define HeapFree(h,f,p) assert((p)==&event_byte)
#define execute_pending_callbacks() ((void)0)
#define FIXME(...) abort()
#define SetEvent(e) abort()
#define keybd_event(a,b,c,d) abort()
#define WaitForSingleObject(h,t) (abort(),0)
#define WAIT_TIMEOUT 258
#define ResetEvent(h) abort()
#endif
#include "ClientEntryCalls.inc"
#ifdef IDECK_LAB_PIPE_EVENTS
#undef HeapAlloc
#undef HeapFree
#undef execute_pending_callbacks
#undef FIXME
#undef SetEvent
#undef keybd_event
#undef WaitForSingleObject
#undef WAIT_TIMEOUT
#undef ResetEvent
#endif
#undef STEAMCLIENT_CALL

#include "WindowsClientView.inc"
static int seen_build;
static int probe_observe(uint32_t build) {
    assert(build==8675309 && !seen_build && views.apps && views.pipe);
    seen_build=1;
    return 1;
}
static int run_vtable(void) {
    void *client[16]={[0]=winISteamClient_SteamClient023_CreateSteamPipe,
        [1]=winISteamClient_SteamClient023_BReleaseSteamPipe,
        [2]=winISteamClient_SteamClient023_ConnectToGlobalUser,
        [15]=winISteamClient_SteamClient023_GetISteamApps};
    void *apps[24]={[0]=winISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed,
        [23]=winISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId};
    wclient.vtable=client;
    wapps.vtable=apps;
    known_interface_fn known=NULL;
#ifdef IDECK_LAB_KNOWN_INTERFACE
    assert(probe_client(CreateInterface,probe_observe,NULL)==92);
    known=Steam_IsKnownInterface;
#endif
    assert(probe_client(NULL,probe_observe,known)==80);
    assert(probe_client(CreateInterface,NULL,known)==80);
    unsigned result=probe_client(CreateInterface,probe_observe,known);
#ifdef IDECK_LAB_REPEAT_FACTORY
    if (mode==192) {
        assert(result==91 && !seen_build && dispatched==9 && client_constructions==2);
        return 91;
    }
#endif
    assert(result==0 && seen_build);
#ifdef IDECK_LAB_APPS_SESSION
    assert(dispatched==8);
#else
    assert(dispatched==IDECK_ROUNDS+1);
#endif
    wclient.vtable=wapps.vtable=NULL;
    return 0;
}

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
#ifdef IDECK_LAB_APPS_SESSION
        assert(n==24);
        unsigned op=session_method(&q,calls.received+1);
        assert(op);
#ifdef IDECK_LAB_PIPE_VIEWS
        if (session_view(op)) {
            assert(calls.rounds.pipe==33 && calls.rounds.user==88);
            assert(calls.rounds.bound_user && calls.rounds.bound_utils);
            if (mode==358 || (mode==365 && q.sequence==6)) switched=true;
            if (mode==359 || (mode==366 && q.sequence==6)) deny_subscription=true;
            if (mode==360) calls.rounds.bound_utils=NULL;
            if (mode==361) calls.rounds.bound_user=NULL;
            if (mode==362) client_unmap(&mapping.image);
        }
#endif
        if (op==IDECK_KNOWN_APPS && mode==318) switched=true;
        if (op==IDECK_RESELECT && mode==320) calls.rounds.factory.client=&other_client;
        if (q.sequence==8 && mode==302) switched=true;
        if (q.sequence==8 && mode==303) deny_subscription=true;
        if (q.sequence==8 && mode==304) client_unmap(&mapping.image);
        if (q.sequence==8 && mode==305) {
            --q.sequence;
            assert(!apps_session_round(&calls,&session,&q,&r));
            air_retire(&probe);
            break;
        }
        assert(apps_session_round(&calls,&session,&q,&r));
        assert(session_reply(&r,q.sequence,op,false));
        struct ideck_play_query wrong=r;
        wrong.kind=round_kind(op==IDECK_CONNECT ? IDECK_CREATE : IDECK_CONNECT)+0x10000u;
        wrong.appid=2949320;
        assert(air_io(&probe,NULL,&wrong)==_EINVAL);
#else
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
        if (q.sequence==IDECK_APP_SUBSCRIBED) {
            if (mode==154) switched=true;
            if (mode==155) deny_subscription=true;
            if (mode==156) client_unmap(&mapping.image);
        }
#ifdef IDECK_LAB_REPEAT_FACTORY
        if (q.sequence==IDECK_RECHECK || q.sequence==IDECK_RESELECT) {
            assert(connected==1 && opened_pipe==1 && !closed_pipe);
            if (q.sequence==IDECK_RECHECK && mode==180) switched=true;
            if (q.sequence==IDECK_RECHECK && mode==181) deny_subscription=true;
            if (q.sequence==IDECK_RESELECT && mode==182) switched=true;
            if (q.sequence==IDECK_RESELECT && mode==183) deny_subscription=true;
            if (q.sequence==IDECK_RESELECT && mode==191) calls.rounds.factory.client=&other_client;
        }
#ifdef IDECK_LAB_KNOWN_INTERFACE
        if (q.sequence==IDECK_KNOWN_APPS && mode==209) switched=true;
        if (q.sequence==IDECK_VERSION_OPEN && mode==210) deny_subscription=true;
#endif
        unsigned lookups=factory_calls;
#endif
        assert(factory_round(&calls,&session,&q,&r));
#ifdef IDECK_LAB_REPEAT_FACTORY
        if ((q.sequence==IDECK_RECHECK || q.sequence==IDECK_RESELECT) && round_success(&r,q.sequence)) {
            assert(factory_calls>lookups && calls.rounds.factory.client==TEST_CLIENT);
            assert(calls.rounds.user==88 && calls.rounds.pipe==33 && opened_pipe==1 && connected==1);
        }
#endif
        if (q.sequence==IDECK_APP_SUBSCRIBED) {
            if (mode==154 || mode==155 || (mode>=160 && mode<=175)) assert(!round_success(&r,q.sequence));
            else assert(round_success(&r,q.sequence) && r.appid==1);
            for (unsigned i=0;i<4;++i) {
                struct ideck_play_query invalid={1,q.sequence,q.kind+0x10000u,
                    (uint32_t[]){0,2,2949320,UINT32_MAX}[i]};
                assert(air_io(&probe,NULL,&invalid)==_EINVAL);
            }
        }
#endif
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
    if (mode==150) client_unmap(&mapping.image);
    if (mode==147) ++state.generation;
    const char *name=mode==140 ? "SteamClient017" : exact_name;
    struct w_iface *client=CreateInterface(name,&factory_rc);
    if (!client) {assert(factory_rc==-1 && status!=0);return dispatched;}
    assert(factory_rc==0 && client==&wclient && !status);
    if (mode==151) client_unmap(&mapping.image);
    int pipe=winISteamClient_SteamClient023_CreateSteamPipe(client);
    if (!pipe) return 3;
    assert(pipe!=33 && !status);
    int user=winISteamClient_SteamClient023_ConnectToGlobalUser(client,pipe+(mode==141));
    if (!user) return 4;
    assert(user!=88 && !status);
#ifdef IDECK_LAB_APPS_SESSION
#ifdef IDECK_LAB_VERSION_VIEWS
#ifdef IDECK_LAB_PIPE_VIEWS
#ifdef IDECK_LAB_PIPE_EVENTS
    if (mode>=370 && mode<=394) {
        for (unsigned t=0;t<(mode==374 ? 2u : 1u);t++) {
            event_byte=0xa5;
            int hit=Steam_BGetCallback(pipe+(mode==385),&event_msg,NULL);
            /* Upstream ignores the receive status. Never score the PE
             * boolean without the status and the paired release. */
            if (status) return dispatched;
            if (mode==370) { assert(!hit && !last_callback_data); break; }
            assert(hit && !event_byte && event_msg.m_pubParam==&event_byte &&
                   event_msg.m_hSteamUser==user && event_msg.m_cubParam==1 &&
                   event_msg.m_iCallback==(mode==372 ? 704 : mode==373 ? 738 : 736));
            if (mode==390) {
                assert(!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
                return dispatched;
            }
            if (mode==392) {
                struct steamclient_callback_message_receive_params again={.w_msg=&event_msg};
                assert(dispatch(7,&again,sizeof again)==CLIENT_DENIED);
                return dispatched;
            }
            if (!Steam_FreeLastCallback(pipe+(mode==391))) return dispatched;
            assert(!status && !views.event && !last_callback_data);
        }
        assert(winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 0;
    }
#endif
    if (mode>=350 && mode<=366) {
        /* Repeated calls must recheck Linux even on a Windows cache hit. */
        if (mode==363) client->u_iface.handle=IDECK_APP_BUILD;
        if (mode==364) assert(load_steamclient());
        for (unsigned i=0;i<(mode==352 ? 4u : 2u);i++) {
            bool want_user=mode==351 || mode==353 || mode==354 || mode==355 ||
                           mode==358 || mode==361 || mode==365;
            if (i%2 && mode<353) want_user=!want_user;
            if (want_user) {
                struct w_iface *view=winISteamClient_SteamClient023_GetISteamUser(
                    client,user+(mode==353),pipe+(mode==354),
                    mode==355 ? "SteamUser022" : "SteamUser023");
                if (!view) return dispatched;
                assert(view==&wuser);
            } else {
                struct w_iface *view=winISteamClient_SteamClient023_GetISteamUtils(
                    client,pipe+(mode==356),mode==357 ? "SteamUtils010" : "SteamUtils011");
                if (!view) return dispatched;
                assert(view==&wutils);
            }
            assert(!status);
        }
        assert(mode<=352);
    }
#endif
    if (mode>=330 && mode<=343) {
        const char *version=mode==333 ? "SteamUtils010" : mode==334 ? "SteamUser023x" :
            mode==343 ? "SteamClient023" :
            mode==331 || mode==338 || mode==340 ? "SteamUser023" : "SteamUtils011";
        if (!Steam_IsKnownInterface(version)) return dispatched;
        assert(!status && mode<=332);
        if (mode==332) assert(Steam_IsKnownInterface("SteamUser023")==1 && !status);
    }
#endif
    if (mode==310 || mode==312 || (mode>=313 && mode<=319)) {
        if (!Steam_IsKnownInterface(mode==313 ? "STEAMAPPS_INTERFACE_VERSION008" : exact_apps))
            return dispatched;
        assert(!status);
    }
    if (mode==311 || mode==320 || mode==321 || mode==322) {
        factory_rc=-1;
        struct w_iface *again=CreateInterface(mode==321 ? "SteamClient017" : exact_name,&factory_rc);
        if (!again) {assert(factory_rc==-1); return dispatched;}
        assert(!status && again==client && !factory_rc);
    }
    if (mode==323 || mode==324) {
        assert(load_steamclient());
        if (mode==323) assert(!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        else assert(!load_steamclient());
        assert(status==CLIENT_DENIED);
        return dispatched;
    }
    if (mode==300) {
        assert(winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 0;
    }
#endif
    struct w_iface *apps=winISteamClient_SteamClient023_GetISteamApps(
        client,user+(mode==142),pipe,mode==143 ? "STEAMAPPS_INTERFACE_VERSION008" : exact_apps);
    if (!apps) return 5;
    assert(apps==&wapps && !status);
#ifdef IDECK_LAB_APPS_SESSION
    if (mode==325 || mode==326) {
        for (unsigned i=0;i<4;i++) assert(Steam_IsKnownInterface(exact_apps)==1 && !status);
        if (mode==326) {
            assert(!load_steamclient() && status);
            return dispatched;
        }
        assert(winISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed(apps));
        assert(winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 0;
    }
    if (mode>=301 && mode<=308) {
        unsigned n=mode==306 ? 10 : mode==307 ? 9 : 4;
        for (unsigned i=0;i<n;i++) {
            if (mode==308 || i==0 || i==3) {
                if (!winISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed(apps))
                    return dispatched;
            } else if (winISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(apps)!=8675309)
                return dispatched;
            assert(!status);
        }
        assert(winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 0;
    }
#endif
    if (mode==152) client_unmap(&mapping.image);
    if (mode==148) apps->u_iface.handle=client->u_iface.handle;
    int build=winISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(apps);
    if (!build) return 6;
    assert(build==8675309 && !status);
#ifdef IDECK_LAB_APPS_SESSION
    if (mode==312) {
        factory_rc=-1;
        assert(CreateInterface(exact_name,&factory_rc)==client && !factory_rc && !status);
    }
#endif
    if (mode==157) apps->u_iface.handle=client->u_iface.handle;
    if (mode==158) {
        assert(!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        assert(status==CLIENT_DENIED);
        return 7;
    }
    if (!winISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed(apps)) return 7;
    assert(!status);
    if (mode==159) {
        assert(!winISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed(apps));
        assert(status==CLIENT_DENIED);
        return 8;
    }
#ifdef IDECK_LAB_REPEAT_FACTORY
    if (mode==188) {
        assert(!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 8;
    }
    if (mode==189) {
        assert(!winISteamClient_SteamClient023_CreateSteamPipe(client));
        return 8;
    }
    if (mode==186) client_unmap(&mapping.image);
    if (mode==193) views.user=IDECK_CREATE;
    if (mode==194) views.apps=0;
    factory_rc=-1;
    struct w_iface *again=CreateInterface(mode==184 ? "SteamClient017" : exact_name,&factory_rc);
    if (!again) {assert(factory_rc==-1 && status!=0); return dispatched;}
    assert(again==client && factory_rc==0 && !status && dispatched==9);
    if (mode==187) {
        assert(!CreateInterface(exact_name,NULL));
        return 10;
    }
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (mode==207) {
        assert(!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe));
        return 10;
    }
    if (!Steam_IsKnownInterface(mode==204 ? "STEAMAPPS_INTERFACE_VERSION008" : exact_apps)) return 11;
    assert(!status);
#endif
    if (!winISteamClient_SteamClient023_BReleaseSteamPipe(client,pipe+(mode==149))) return dispatched;
    assert(!status);
#ifndef IDECK_LAB_APPS_SESSION
    assert(dispatched==IDECK_ROUNDS+1);
#endif
    return 0;
}
int main(int argc,char **argv) {
    assert(argc==4);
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
    struct image other={"lsteamclient.dll",{NULL}};
    mapping.image=other;
    struct image *accepted=&mapping.image;
    struct image metal={"winemetal.dll",{NULL}};
    assert(choose(accepted,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    map_client(argv[3]);
    assert(!ideck_client_mapped(&other));
    assert(choose(&other,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    assert(choose(accepted,1,&selected)==STATUS_NOT_SUPPORTED && !selected);
    assert(!choose(&metal,0,&selected) && selected==dxmt_winemetal_unix_call_funcs);
    accepted->builtin.unix_path="other.so";
    assert(!choose(accepted,0,&selected) && selected==ios_stub_unix_call_table);
    accepted->builtin.unix_path=mode%2 ? "lsteamclient.so" : NULL;
    assert(!choose(accepted,0,&selected) && selected==ideck_wine_client_table);
    unsigned used=0;
    for (unsigned i=0;i<4096;i++) used+=!!ideck_wine_client_table[i];
    for (unsigned i=1;i<=6;i++) {
        struct ideck_play_query old={1,i,0x47515149u+(i<<24),2949320};
        assert(!round_request(&old,i));
        old.kind+=0x10000u;
        assert(!round_reply(&old,i));
    }
#ifdef IDECK_LAB_REPEAT_FACTORY
    for (unsigned i=1;i<=7;i++) {
        struct ideck_play_query old={1,i,0x50515149u+(i<<24),2949320};
        assert(!round_request(&old,i));
        old.kind+=0x10000u;
        assert(!round_reply(&old,i));
    }
#endif
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
    for (unsigned i=1;i<=9;i++) {
        struct ideck_play_query old={1,i,0x60515149u+(i<<24),2949320};
        assert(!round_request(&old,i));
        old.kind+=0x10000u;
        assert(!round_reply(&old,i));
    }
#ifdef IDECK_LAB_VERSION_VIEWS
    struct ideck_play_query old_open={1,1,0xa1515149u,2949320};
    assert(!session_method(&old_open,1));
    assert(!session_allowed(14,IDECK_KNOWN_USER));
    assert(!session_allowed(14,IDECK_KNOWN_UTILS));
    struct ideck_play_query reply={1,6,round_kind(IDECK_KNOWN_USER)+0x10000u,1};
    assert(session_reply(&reply,6,IDECK_KNOWN_USER,true));
    assert(!session_reply(&reply,6,IDECK_KNOWN_UTILS,true));
    reply.appid=2949320;
    assert(!session_reply(&reply,6,IDECK_KNOWN_USER,true));
#endif
#ifdef IDECK_LAB_PIPE_VIEWS
    old_open.kind=0xb1515149u;
    assert(!session_method(&old_open,1));
    assert(!session_allowed(14,IDECK_GET_USER) && !session_allowed(14,IDECK_GET_UTILS));
    reply.kind=round_kind(IDECK_GET_USER)+0x10000u;
    assert(!session_reply(&reply,6,IDECK_GET_USER,true));
    reply.appid=1;
    assert(session_reply(&reply,6,IDECK_GET_USER,true));
    assert(!session_reply(&reply,6,IDECK_GET_UTILS,true));
    assert(!session_reply(&reply,6,IDECK_KNOWN_USER,true));
#ifdef IDECK_LAB_PIPE_EVENTS
    old_open.kind=0xc1515149u;
    assert(!session_method(&old_open,1));
    assert(used==14 && ideck_wine_client_table[6] && ideck_wine_client_table[7] &&
           ideck_wine_client_table[8] && !ideck_wine_client_table[5]);
    assert(session_allowed(12,IDECK_POLL) && !session_allowed(13,IDECK_POLL));
    reply.kind=round_kind(IDECK_POLL)+0x10000u;
    reply.appid=703;
    assert(!session_reply(&reply,6,IDECK_POLL,true));
    reply.appid=2949320;
    assert(!session_reply(&reply,6,IDECK_POLL,true));
#else
    assert(used==11);
#endif
    assert(ideck_wine_client_table[3462] && ideck_wine_client_table[3466]);
#else
    assert(used==9);
#endif
    assert(ideck_wine_client_table[10] && !ideck_wine_client_table[1]);
#else
    assert(used==8 && !ideck_wine_client_table[1]);
#endif
    assert(ideck_air_exchange(dir)<0);
    pthread_t worker;
    assert(!pthread_create(&worker,NULL,linux_worker,NULL));
    while (!atomic_load(&ready)) usleep(1000);
    int step=(mode==153 || mode==192) ? run_vtable() : run_entry();
    assert(step==atoi(argv[2]) && (step && step!=91 ? status!=0 : status==0));
    if (!step) {
        assert(air.phase==AIR_DELIVERED && lab_calls.completed==IDECK_CLOSE && lab_calls.done);
        assert(!views.client && !views.apps && !views.pipe && !views.user);
        assert(!winISteamClient_SteamClient023_CreateSteamPipe(&wclient));
        assert(status==CLIENT_DENIED);
    }
    ideck_air_finish();
    assert(!pthread_join(worker,NULL));
#ifdef IDECK_LAB_VERSION_VIEWS
#ifdef IDECK_LAB_PIPE_VIEWS
    if (mode>=350 && mode<=366) {
        assert(opened_pipe==1 && connected==1 && closed_pipe==1 && stopped==1);
        if (mode>=353 && mode<=364) assert(!wuser.u_iface.handle && !wutils.u_iface.handle);
    }
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
    if (mode>=370 && mode<=394) {
        unsigned polls=mode==374 ? 2 : (mode<383 || mode>386);
        assert(event_polls==polls && event_frees==(mode==370 ? 0 : polls));
        assert(closed_pipe==1 && opened_pipe==1 && stopped==1);
    }
#endif
    if (mode>=333 && mode<=343) assert(known_queries==(mode>=337 && mode<=340));
#endif
#ifdef IDECK_LAB_CURRENT_VIEWS
    extern unsigned calls_017(void);
#ifdef IDECK_LAB_APPS_SESSION
    if (!step) {
        assert(initialized==1 && stopped==1 && opened_pipe==1 && connected==1 && closed_pipe==1);
        assert(lab_calls.calls==(mode==370 ? 7 : mode==374 ? 15 : mode==300 ? 5 : mode==307 || mode==325 ? 15 :
                                 mode==312 || mode==332 || mode==352 ? 12 : mode==0 ? 8 : 10));
        assert(known_queries==(mode==325 ? 4 : mode==332 ? 2 : mode==310 || mode==312 || mode==330 || mode==331));
        assert(client_constructions==1 && app_constructions==(mode!=300 && mode<370));
        assert(dispatched==lab_calls.calls+1);
    }
#else
    if (!step) assert(calls_017()==11);
#endif
#ifdef IDECK_LAB_APPS_SESSION
    free_fixture_cache();
#endif
    if (mode>=169 && mode<=173) assert(calls_017()==mode-162);
    if (mode==174 || mode==175) assert(calls_017()==(mode==174 ? 7u : 9u));
#endif
#ifdef IDECK_LAB_REPEAT_FACTORY
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (!step || (mode>=200 && mode<=202)) assert(known_queries==1);
    else if (mode>=203 && mode<=210) assert(!known_queries);
#endif
    if (!step) assert(client_constructions==1 && app_constructions==1);
    free_fixture_cache();
    if (!step || (mode>=180 && mode<=195) || (mode>=200 && mode<=210)) {
        assert(connected==1 && opened_pipe==1 && closed_pipe==1 && starts==1);
        assert(initialized==1 && stopped==1);
    }
#endif
    assert(!calls.owner && !calls.rounds.next && opened==closed && opened_pipe==closed_pipe);
    assert(!ideck_wine_client_caller());
    selected=NULL;
    assert(choose(accepted,0,&selected)==STATUS_ACCESS_DENIED && !selected);
    client_unmap(accepted);
    assert(!ideck_client_mapped(accepted));
    int fd=open(argv[3],O_RDONLY);
    struct stat stamp;
    assert(fd>=0 && !fstat(fd,&stamp) && !client_pin_file(fd,&stamp));
    assert(!client_publish_view(accepted,sizeof mapping,fd,&stamp,0));
    assert(!close(fd));
    air_retire(&probe);
    printf("stage=%d calls=%u finished=%u released=%u\n",step,dispatched,lab_calls.completed,closed_pipe);
    return 0;
}
