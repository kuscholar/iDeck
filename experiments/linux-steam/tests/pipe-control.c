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
static int secondary_key, secondary_reads;
static int failure, scope_key, utils_key, user_key, apps_key, consumed;
static int32_t pipe_key(void) {return failure==3 ? 0 : 22;}
static int32_t user_key_fn(void) {return 77;}
#ifdef IDECK_LAB_LOADED_FACTORY
static void *client(const char *version_name) {
    assert(!strcmp(version_name,"SteamClient023"));
    return failure==2 ? NULL : &scope_key;
}
#else
static void *client(void) {return failure==2 ? NULL : &scope_key;}
#endif
static void *utils(void *c,int32_t p,const char *version) {
    assert(c==&scope_key && (p==22 || p==33) && !strcmp(version,"SteamUtils011"));
    return failure==4 ? NULL : &utils_key;
}
static uint32_t observed(void *v) {assert(v==&utils_key); return mode==7 && connected && !closed_pipe ? 1 : 2949320;}
static void *apps(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==&scope_key && ((u==77 && p==22) || (u==88 && p==33)) && !strcmp(version,"STEAMAPPS_INTERFACE_VERSION009"));
    return failure==6 ? NULL : &apps_key;
}
static bool entitled(void *v) {assert(v==&apps_key); return mode!=9 || !connected || closed_pipe;}
static void *user(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==&scope_key && ((u==77 && p==22) || (u==88 && p==33)) && !strcmp(version,"SteamUser023"));
    return failure==8 ? NULL : p==33 ? &secondary_key : &user_key;
}
static uint64_t account_of(void *v) {
    assert(v==&user_key || v==&secondary_key);
    if (v==&secondary_key) {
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
static bool logged_in(void *v) {assert(v==&user_key || v==&secondary_key); return mode!=8 || !connected || closed_pipe;}
#ifdef IDECK_LAB_LOADED_FACTORY
static int module_key,opened,closed,requested;
void *local_open(const char *path,int flags) {
    assert(!strcmp(path,"/Steam/linuxarm64/steamclient.so") && flags==5);
    ++opened;
    return failure==10 ? NULL : &module_key;
}
int local_close(void *module) {
    assert(module==&module_key);
    ++closed;
    return failure==16;
}
static void *version(const char *name, int *rc) {
    assert(*rc==-1);
    ++requested;
    if (!strcmp(name,"SteamClient023")) {
        *rc=failure==13;
        return failure==14 ? &module_key : &scope_key;
    }
    assert(!strcmp(name,"SteamClient017"));
    *rc=0;
    return failure==15 ? NULL : &module_key;
}
#endif
void *local_lookup(void *sdk,const char *key) {
#ifdef IDECK_LAB_LOADED_FACTORY
    if (sdk==&module_key) {
        if (!strcmp(key,"CreateInterface")) return failure==11 ? NULL : (void *)version;
        if (!strcmp(key,"Steam_FreeLastCallback") && failure==12) return NULL;
        return &module_key;
    }
#endif
    assert(sdk==&scope_key);
#define CASE(k,f) if (!strcmp(key,k)) return (void *)(f)
#ifdef IDECK_LAB_LOADED_FACTORY
    assert(strcmp(key,"SteamClient"));
    if (failure!=1) {CASE("SteamInternal_CreateInterface",client);}
#else
    CASE("SteamClient",client);
#endif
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
    if (failure!=1) {CASE("SteamAPI_ISteamUser_BLoggedOn",logged_in);}
    return NULL;
}
bool ideck_play_sdk_query(struct ideck_play_sdk_scope *sdk,uint64_t gen,uint64_t seq,
                          const void *frame,size_t size,struct ideck_play_query *reply) {
    if (!sdk->observed_appid || size!=sizeof *reply ||
        !ideck_play_query_matches(frame,gen,seq,IDECK_QUERY_APP_ID,sdk->observed_appid)) return false;
    *reply=(struct ideck_play_query){gen,seq,IDECK_REPLY_APP_ID,sdk->observed_appid};
    sdk->observed_appid=0;
    ++consumed;
    return true;
}
static void done(void) {assert(0);}
int main(void) {
    unsigned modes[]={0,2,4,5,7,8,9,10,12,14,20,21,22,23,30,31,32,33,34,35,36,37};
    for (unsigned t=0;t<sizeof(modes)/sizeof(*modes);t++) {
        mode=modes[t];
        struct play_rounds session={.next=1};
        struct ideck_play_sdk_scope sdk={.library=&scope_key,.shutdown=done,.observed_appid=2949320};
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
            assert(!round_reply(&r,i+1));
        }
        if (mode>=30) {
            assert(error==(mode<=31 ? 13 : mode<=35 ? 14 : 15));
            assert(opened_pipe==(mode>31));
        } else assert(error==(mode==14?4:mode>=20?0:mode));
        if (!mode) assert(secondary_reads==3);
        assert(!session.owner_account && !session.account);
        assert(!session.next && !session.pipe && !session.user);
        end_play_rounds(&session);
        assert(closed_pipe==(opened_pipe && mode!=4 && mode!=14));
        assert(opened==closed);
    }
    puts("22 scoped lifecycle cases passed");
    return 0;
}
