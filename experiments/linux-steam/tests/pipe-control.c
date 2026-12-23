/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only contract tests. No guest, network, Steam client or launch. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#define IDECK_COMPAT_PLAY_QUERY 1
#include "SteamPlaySDK.h"
#define dlsym local_lookup
#ifdef IDECK_LAB_LOADED_FACTORY
#define dlopen local_open
#define dlclose local_close
#endif
#include "PlayPipe.inc"
static unsigned mode,opened_pipe,connected,closed_pipe;
static unsigned factory_calls;
static int other_client;
static bool running(void){return !(mode==12 && opened_pipe);}
static int32_t create(void *c) {
    assert(c && !opened_pipe++);
    return mode==4 ? 0 : mode==14 ? 22 : 33;
}
static int32_t connect_global(void *c,int32_t pipe) {
    assert(c && pipe==33 && !connected++);
    return mode==5 ? 0 : 88;
}
static bool release_pipe(void *c,int32_t pipe) {
    assert(c && pipe==33 && !closed_pipe++);
    return mode!=10;
}
static int secondary_reads, failure, user_key;
#ifdef IDECK_LAB_CURRENT_VIEWS
extern void *current_client(void), *current_utils(void), *current_user(void);
#define TEST_CLIENT current_client()
#define TEST_UTILS current_utils()
#define TEST_USER current_user()
#else
static int scope_key, utils_key, secondary_key;
#define TEST_CLIENT (&scope_key)
#define TEST_UTILS (&utils_key)
#define TEST_USER (&secondary_key)
#endif
#ifdef IDECK_LAB_PAIRED_METHODS
extern void *test_apps009(void);
#define APPS_OBJECT test_apps009()
#else
static int apps_key;
#define APPS_OBJECT (&apps_key)
#endif
static unsigned initialized, stopped, unloaded;
static bool switched;
#ifdef IDECK_LAB_PIPE_EVENTS
static unsigned event_polls,event_frees;
static int8_t event_poll(int32_t pipe,struct event_message *msg,int32_t *ignored) {
    assert(pipe==33 && connected && !closed_pipe && !ignored);
    ++event_polls;
    if (mode==370) return 0;
    if (mode==380) switched=true;
    *msg=(struct event_message){.user=mode==375 ? 77 : 88,.size=mode==376 ? 2 : 1,
        .kind=mode==377 ? 703 : mode==372 ? 704 : mode==373 ? 738 : 736,
        .payload=mode==378 ? NULL : (void *)(uintptr_t)1};
    return mode==379 ? -1 : 1;
}
static int8_t event_free(int32_t pipe) {
    assert(pipe==33 && !closed_pipe && ++event_frees==event_polls);
    if (mode==381) switched=true;
    return mode!=382;
}
#endif
static int initialize(char (*err)[1024]) { assert(!err); ++initialized; return 0; }
static void stop(void) { ++stopped; }
static void *get_apps(void) { return APPS_OBJECT; }
static void *get_utils(void) { return TEST_UTILS; }
static void *get_user(void) { return mode==41 ? NULL : &user_key; }
static int32_t pipe_key(void) {return failure==3 ? 0 : 22;}
static int32_t user_key_fn(void) {return 77;}
#ifdef IDECK_LAB_LOADED_FACTORY
static void *client(const char *version_name) {
    assert(!strcmp(version_name,"SteamClient023"));
    if ((mode==53 && factory_calls) || (mode==60 && factory_calls==3))
        return &other_client;
    return failure==2 ? NULL : TEST_CLIENT;
}
#else
static void *client(void) {return failure==2 ? NULL : TEST_CLIENT;}
#endif
static void *utils(void *c,int32_t p,const char *version) {
    assert(c==TEST_CLIENT && (p==22 || p==33) && !strcmp(version,"SteamUtils011"));
    return failure==4 ? NULL : TEST_UTILS;
}
static uint32_t observed(void *v) {assert(v==TEST_UTILS); return mode==7 && connected && !closed_pipe ? 1 : 2949320;}
static unsigned app_reads;
static int changed_view;
static void *apps(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==TEST_CLIENT && ((u==77 && p==22) || (u==88 && p==33)) && !strcmp(version,"STEAMAPPS_INTERFACE_VERSION009"));
    if (p==33) {
        ++app_reads;
        if (mode==50 && app_reads==1) return NULL;
        if (mode==51 && app_reads==2) return NULL;
        if (mode==52 && app_reads==2) return &changed_view;
    }
    return failure==6 ? NULL : APPS_OBJECT;
}
#ifdef IDECK_LAB_CLIENT_UNIX
static bool deny_subscription;
#endif
static bool entitled(void *v) {
#ifdef IDECK_LAB_CLIENT_UNIX
    if (deny_subscription) return false;
#endif
    assert(v==APPS_OBJECT);
    if (mode==43) switched=true;
    return mode!=45 && (mode!=9 || !connected || closed_pipe);
}
static void *user(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==TEST_CLIENT && ((u==77 && p==22) || (u==88 && p==33)) && !strcmp(version,"SteamUser023"));
    return failure==8 ? NULL : p==33 ? TEST_USER : &user_key;
}
static uint64_t account_of(void *v) {
    assert(v==&user_key || v==TEST_USER);
    if (switched) return 1;
    if (v==TEST_USER) {
        assert(connected && !closed_pipe);
        ++secondary_reads;
        if (mode==32) return 0;
        if (mode>=33 && mode<=35 && secondary_reads==(int)mode-32) return 1;
    } else {
        if (mode==31) return 0;
        if (mode==36 && opened_pipe) return 1;
        if (mode==37 && closed_pipe) return 1;
    }
    return UINT64_C(0x100000001); /* Same low word as 1: compare all 64 bits. */
}
static unsigned builds;
static int32_t get_build(void *v) {
    assert(v==APPS_OBJECT && connected==1 && !closed_pipe);
    ++builds;
    if (mode==48) switched=true;
    return mode==46 ? 0 : mode==47 ? -1 : 8675309;
}
static bool logged_in(void *v) {
    assert(v==&user_key || v==TEST_USER);
    return mode!=42 && (mode!=8 || !connected || closed_pipe);
}
#ifdef IDECK_LAB_LOADED_FACTORY
static int module_key,opened,closed,requested;
void *local_open(const char *path,int flags) {
    if (!strcmp(path,"/ideck-diagnostics/play-sdk/libsteam_api.so")) {
        assert(flags==2);
        return TEST_CLIENT;
    }
    assert(!strcmp(path,"/Steam/linuxarm64/steamclient.so") && flags==5);
    ++opened;
    return failure==10 ? NULL : &module_key;
}
int local_close(void *module) {
    if (module==TEST_CLIENT) { ++unloaded; return 0; }
    assert(module==&module_key);
    ++closed;
    if (opened_pipe && mode!=4 && mode!=14) assert(closed_pipe==1);
    return failure==16 || mode==58;
}
static void *version(const char *name, int *rc) {
    assert(*rc==-1);
    ++requested;
    if (!strcmp(name,"SteamClient023")) {
        ++factory_calls;
        if ((mode==54 && connected && !builds) || (mode==55 && builds) ||
            (mode==56 && closed_pipe)) {
            *rc=0;
            return &other_client;
        }
        *rc=failure==13 || (mode==57 && opened_pipe);
        return failure==14 ? &module_key : TEST_CLIENT;
    }
    assert(!strcmp(name,"SteamClient017"));
    *rc=0;
#ifdef IDECK_LAB_CLIENT017
    extern void *test_client017(unsigned);
    return failure==15 ? NULL : test_client017(mode);
#else
    return failure==15 ? NULL : &module_key;
#endif
}
#endif
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
static unsigned known_queries,known_resolves;
static bool known_apps(const char *name) {
#ifdef IDECK_LAB_VERSION_VIEWS
    if (mode>=330 && mode<=343) {
        assert(connected && !closed_pipe);
        const char *expected=mode==332 ? (known_queries ? "SteamUser023" : "SteamUtils011") :
            mode==331 || mode==338 || mode==340 ? "SteamUser023" : "SteamUtils011";
        assert(!strcmp(name,expected));
        ++known_queries;
        if (mode==337) switched=true;
        if (mode==338) deny_subscription=true;
        return mode!=339 && mode!=340;
    }
#endif
    assert(!strcmp(name,"STEAMAPPS_INTERFACE_VERSION009"));
    assert(connected && !closed_pipe);
    ++known_queries;
#ifdef IDECK_LAB_APPS_SESSION
    if (mode==315) switched=true;
    if (mode==316) deny_subscription=true;
    return mode!=314;
#else
    assert(known_queries==1);
    if (mode==201) switched=true;
    if (mode==202) deny_subscription=true;
    return mode!=200;
#endif
}
#endif
void *local_lookup(void *sdk,const char *key) {
#ifdef IDECK_LAB_LOADED_FACTORY
    if (sdk==&module_key) {
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
        if (!strcmp(key,"Steam_IsKnownInterface"))
            return (++known_resolves==2 && mode==203) || (mode==319 && connected) ?
                NULL : (void *)known_apps;
#endif
        if (!strcmp(key,"CreateInterface")) return failure==11 ? NULL : (void *)version;
        if (!strcmp(key,"Steam_FreeLastCallback") && (failure==12 || mode==59)) return NULL;
#ifdef IDECK_LAB_PIPE_EVENTS
        if (!strcmp(key,"Steam_BGetCallback")) return mode==383 && connected ? NULL : (void *)event_poll;
        if (!strcmp(key,"Steam_FreeLastCallback")) return mode==384 && connected ? NULL : (void *)event_free;
#endif
        return &module_key;
    }
#endif
    assert(sdk==TEST_CLIENT);
#define CASE(k,f) if (!strcmp(key,k)) return (void *)(f)
#ifdef IDECK_LAB_LOADED_FACTORY
    assert(strcmp(key,"SteamClient"));
    if (failure!=1) {CASE("SteamInternal_CreateInterface",client);}
#else
    CASE("SteamClient",client);
#endif
    CASE("SteamAPI_InitFlat",initialize);
    CASE("SteamAPI_Shutdown",stop);
    CASE("SteamAPI_SteamUtils_v011",get_utils);
    CASE("SteamAPI_SteamApps_v009",get_apps);
    if (mode!=40) {CASE("SteamAPI_SteamUser_v023",get_user);}
    CASE("SteamAPI_IsSteamRunning",running);
    CASE("SteamAPI_ISteamClient_CreateSteamPipe",create);
    CASE("SteamAPI_ISteamClient_ConnectToGlobalUser",connect_global);
    if (mode!=2) {CASE("SteamAPI_ISteamClient_BReleaseSteamPipe",release_pipe);}
    if (mode!=30) {CASE("SteamAPI_ISteamUser_GetSteamID",account_of);}
    CASE("SteamAPI_GetHSteamPipe",pipe_key);
    CASE("SteamAPI_GetHSteamUser",user_key_fn);
    CASE("SteamAPI_ISteamClient_GetISteamUtils",utils);
    CASE("SteamAPI_ISteamClient_GetISteamApps",apps);
    CASE("SteamAPI_ISteamClient_GetISteamUser",user);
    CASE("SteamAPI_ISteamUtils_GetAppID",observed);
    CASE("SteamAPI_ISteamApps_BIsSubscribed",entitled);
    if (mode!=49) {CASE("SteamAPI_ISteamApps_GetAppBuildId",get_build);}
    if (failure!=1) {CASE("SteamAPI_ISteamUser_BLoggedOn",logged_in);}
    return NULL;
}
/* Use the actual begin, one-shot query and teardown with the local lookup above. */
#define IDECK_COMPAT_STEAM_SDK_PROBE 1
#include "steam-launch-sdk-observer.c"
static void done(void) {assert(0);}
int main(void) {
    struct ideck_play_query prior={1,3,0x43525149u,2949320};
    assert(!round_reply(&prior,3));
    prior.kind=round_kind(3)+0x10000u;
    prior.appid=0;
    assert(!round_reply(&prior,3));
    prior.appid=0x80000000u;
    assert(!round_reply(&prior,3));
    struct ideck_play_query plain={1,2,0x42515149u,2949320};
    assert(!round_request(&plain,2));
    plain.kind+=0x10000u;
    assert(!round_reply(&plain,2));
    struct ideck_play_query old={1,1,0x41515149u,2949320};
    assert(!round_request(&old,1));
    old.kind+=0x10000u;
    assert(!round_reply(&old,1));
    unsigned modes[]={53,54,55,56,57,58,59,50,51,52,0,46,47,48,49,2,4,5,7,8,9,10,12,14,20,21,22,23,30,31,32,33,34,35,36,37};
    for (unsigned t=0;t<sizeof(modes)/sizeof(*modes);t++) {
        mode=modes[t];
        app_reads=builds=factory_calls=0; switched=false;
        int before=opened;
        struct play_rounds session={.next=1};
        struct ideck_play_sdk_scope sdk={.library=TEST_CLIENT,.shutdown=done,.observed_appid=2949320,
            .subscription_owner=UINT64_C(0x100000001)};
        secondary_reads=opened_pipe=connected=closed_pipe=0;
        unsigned error=0;
        for (unsigned i=1;i<=4;i++) {
            struct ideck_play_query q={1,i,round_kind(i),2949320},r={0};
            if (mode>=20 && mode-20==i-1) {
                if (i==1) q.appid++;
                if (i==2) q.sequence--;
                if (i==3) q.kind=round_kind(4);
                if (i==4) q.generation++;
                assert(!play_round(&session,&sdk,&q,&r));
                break;
            }
            assert(play_round(&session,&sdk,&q,&r) && round_reply(&r,i));
            if (!round_success(&r,i)) {error=r.appid;break;}
            assert(r.appid==(i==IDECK_APP_BUILD ? 8675309 : 2949320));
            assert(!round_reply(&r,i+1));
            if (i!=IDECK_CLOSE) {
                assert(opened==before+1 && closed==before);
                assert(session.factory.module==&module_key && session.factory.client==TEST_CLIENT);
            }
        }
        if (mode>=53) {
            assert(error==(mode==58 ? 20u : 19u));
            assert(opened_pipe==(mode!=53 && mode!=59));
            assert(builds==(mode==55 || mode==56 || mode==58));
            assert(opened==before+1);
        } else if (mode>=50) {
            assert(error==18 && !builds && app_reads==(mode==50 ? 1u : 2u));
        } else if (mode>=46) {
            assert(error==(mode==49 ? 16 : mode==48 ? 15 : 17));
            assert(builds==(mode!=49));
        } else if (mode>=30) {
            assert(error==(mode<=31 ? 13 : mode<=35 ? 14 : 15));
            assert(opened_pipe==(mode>31));
        } else assert(error==(mode==14?4:mode>=20?0:mode));
        if (!mode) assert(secondary_reads==4 && app_reads==2 && builds==1);
        if (mode==7 || mode==8 || mode==9) assert(!builds);
        assert(!session.owner_account && !session.account && !session.apps009);
        assert(!session.next && !session.pipe && !session.user);
        assert(!session.factory.module && !session.factory.create && !session.factory.client);
        end_play_rounds(&session);
        assert(closed_pipe==(opened_pipe && mode!=4 && mode!=14));
        assert(opened==closed);
    }
    puts("36 scoped lifecycle cases and 7 malformed or obsolete frames passed");
    /* Same low 32 bits, distinct accounts. Exercise real SDK scope
     * initialization before the first request, including a login change
     * during the subscription call and one while Wine prepares. */
    const unsigned scenarios[]={0,30,31,40,41,42,43,44,45};
    for (unsigned i=0;i<sizeof scenarios/sizeof *scenarios;i++) {
        mode=scenarios[i];
        switched=false;
        opened_pipe=connected=closed_pipe=0;
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&receipt,2949320);
        if (mode==0 || mode==44) {
            assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
            assert(sdk.subscription_owner==UINT64_C(0x100000001));
            switched=mode==44;
            struct play_rounds state={.next=1};
            struct ideck_play_query q={1,1,round_kind(1),2949320},r={0};
            assert(play_round(&state,&sdk,&q,&r));
            if (switched) {
                assert(!round_success(&r,1) && r.appid==15 && !opened_pipe);
                assert(!state.next && !sdk.observed_appid);
            } else assert(round_success(&r,1) && opened_pipe==1);
            end_play_rounds(&state);
        } else {
            assert(receipt.stage==(mode==45 ? IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED :
                                             IDECK_PLAY_SDK_APPID_MATCHES));
            assert(!sdk.library && !sdk.shutdown && !sdk.observed_appid);
            assert(!sdk.subscription_owner && !opened_pipe);
        }
        ideck_play_sdk_end(&sdk);
        assert(!sdk.subscription_owner && stopped==i+1 && unloaded==i+1);
        assert(initialized==i+1 && closed_pipe==opened_pipe);
    }
    puts("9 subscription-to-open lifecycle cases passed");
    return 0;
}
