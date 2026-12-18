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
#if IDECK_LAB_PLAY_ROUNDS
#include "play-rounds-control.inc"
#else
#include "PlayClientViews.inc"
#endif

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
    assert(c==&scope_key && p==22 && !strcmp(version,"SteamUtils011"));
    return failure==4 ? NULL : &utils_key;
}
static uint32_t observed(void *v) {assert(v==&utils_key); return failure==5 ? 1 : 2949320;}
static void *apps(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==&scope_key && u==77 && p==22 && !strcmp(version,"STEAMAPPS_INTERFACE_VERSION009"));
    return failure==6 ? NULL : &apps_key;
}
static bool entitled(void *v) {assert(v==&apps_key); return failure!=7;}
static void *user(void *c,int32_t u,int32_t p,const char *version) {
    assert(c==&scope_key && u==77 && p==22 && !strcmp(version,"SteamUser023"));
    return failure==8 ? NULL : &user_key;
}
static bool logged_in(void *v) {assert(v==&user_key); return failure!=9;}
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
#if IDECK_LAB_PLAY_ROUNDS
    CASE("SteamAPI_IsSteamRunning",running);
    CASE("SteamAPI_ManualDispatch_Init",start_dispatch);
    CASE("SteamAPI_SteamUserStats_v013",stats);
    CASE("SteamAPI_ISteamUserStats_GetNumberOfCurrentPlayers",request);
    CASE("SteamAPI_ManualDispatch_RunFrame",run_frame);
    CASE("SteamAPI_ManualDispatch_GetNextCallback",next_event);
    CASE("SteamAPI_ManualDispatch_GetAPICallResult",get_result);
    CASE("SteamAPI_ManualDispatch_FreeLastCallback",free_event);
#endif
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
int main(void) {
    for (failure=0;failure<=IDECK_VIEWS_MAX_ERROR;++failure) {
        struct ideck_play_sdk_scope sdk={.library=&scope_key,.observed_appid=2949320};
        struct ideck_play_query q={1,2,IDECK_QUERY_VIEWS,2949320},reply={0};
        assert(!query_views(&sdk,&q,&reply));
        q.sequence=1; ++q.appid;
        assert(!query_views(&sdk,&q,&reply));
        --q.appid;
#ifdef IDECK_LAB_LOADED_FACTORY
        q.kind=0x33515149u;
        assert(!query_views(&sdk,&q,&reply));
        q.kind=IDECK_QUERY_VIEWS;
        opened=closed=requested=0;
#endif
        assert(query_views(&sdk,&q,&reply) && ideck_views_reply(&reply));
        assert(reply.kind==(failure ? IDECK_ERROR_VIEWS : IDECK_REPLY_VIEWS));
        assert(reply.appid==(failure ? (uint32_t)failure : 2949320));
        assert(!query_views(&sdk,&q,&reply));
#ifdef IDECK_LAB_LOADED_FACTORY
        assert(opened==(!failure || failure>=10));
        assert(closed==(!failure || failure>=11));
        assert(requested==(!failure || failure>=15 ? 2 : failure>=13 ? 1 : 0));
        struct ideck_play_query bad={1,1,IDECK_ERROR_VIEWS,17};
        assert(!ideck_views_reply(&bad));
#endif
        ++reply.generation;
        assert(!ideck_views_reply(&reply));
    }
    assert(consumed==IDECK_VIEWS_MAX_ERROR+1);
    printf("PASS one query, %d failure categories, wrong sequence, wrong app, stale reply and replay refusal\n",
           IDECK_VIEWS_MAX_ERROR);
#if IDECK_LAB_PLAY_ROUNDS
    failure=0;
    exercise_rounds(&scope_key);
#endif
}
