/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PlayClientViews.h"
extern void *dlsym(void *, const char *);

#ifdef IDECK_LAB_LOADED_FACTORY
#include "LoadedClientFactory.inc"
#endif

/* Borrow the original wrapper's initialized Steamworks interfaces on the
 * SDK thread. SteamAPI_Shutdown owns release of its existing pipe and user. */
static inline unsigned checked_views_for(void *sdk,uint32_t expected,
                                         void *retained,void **verified) {
#ifdef IDECK_LAB_LOADED_FACTORY
    /* The SDK's inline SteamClient accessor requests the named version.
     * A bare symbol of the same name need not implement that accessor. */
    void *(*client)(const char *)=dlsym(sdk,"SteamInternal_CreateInterface");
#else
    void *(*client)(void)=dlsym(sdk,"SteamClient");
#endif
    int32_t (*pipe_id)(void)=dlsym(sdk,"SteamAPI_GetHSteamPipe");
    int32_t (*user_id)(void)=dlsym(sdk,"SteamAPI_GetHSteamUser");
    typedef void *(*user_view)(void *,int32_t,int32_t,const char *);
    user_view user=dlsym(sdk,"SteamAPI_ISteamClient_GetISteamUser");
    user_view apps=dlsym(sdk,"SteamAPI_ISteamClient_GetISteamApps");
    void *(*utils)(void *,int32_t,const char *)=dlsym(sdk,"SteamAPI_ISteamClient_GetISteamUtils");
    bool (*online)(void *)=dlsym(sdk,"SteamAPI_ISteamUser_BLoggedOn");
    bool (*subscribed)(void *)=dlsym(sdk,"SteamAPI_ISteamApps_BIsSubscribed");
    uint32_t (*app_id)(void *)=dlsym(sdk,"SteamAPI_ISteamUtils_GetAppID");
    if (!client || !pipe_id || !user_id || !user || !apps || !utils ||
        !online || !subscribed || !app_id) return 1;
#ifdef IDECK_LAB_LOADED_FACTORY
    void *c=client("SteamClient023");
#else
    void *c=client();
#endif
    /* A caller that already retained a view must reject a different
     * client before invoking methods through the replacement. */
    if (!c || (retained && retained!=c)) return 2;
    int32_t p=pipe_id(), u=user_id();
    if (p<=0 || u<=0) return 3;
    void *v=utils(c,p,"SteamUtils011");
    if (!v) return 4;
    if (app_id(v)!=expected) return 5;
    v=apps(c,u,p,"STEAMAPPS_INTERFACE_VERSION009");
    if (!v) return 6;
    if (!subscribed(v)) return 7;
    v=user(c,u,p,"SteamUser023");
    if (!v) return 8;
    if (!online(v)) return 9;
    *verified=c;
    return 0;
}

static inline unsigned checked_views(void *sdk,uint32_t expected,void **verified) {
    return checked_views_for(sdk,expected,NULL,verified);
}

#ifndef IDECK_LAB_GLOBAL_PIPE
static unsigned client_views(void *sdk,uint32_t expected) {
    void *c=NULL;
    unsigned error=checked_views(sdk,expected,&c);
    if (error) return error;
#ifdef IDECK_LAB_LOADED_FACTORY
    return check_loaded_factory(c);
#else
    return 0;
#endif
}

static bool query_views(struct ideck_play_sdk_scope *sdk, const struct ideck_play_query *q,
                        struct ideck_play_query *reply) {
    if (!sdk || !reply || !ideck_play_query_matches(q,1,1,IDECK_QUERY_VIEWS,2949320))
        return false;
    struct ideck_play_query check=*q;
    check.kind=IDECK_QUERY_APP_ID;
    if (!ideck_play_sdk_query(sdk,1,1,&check,sizeof check,reply)) return false;
    unsigned status=client_views(sdk->library,q->appid);
    reply->kind=status ? IDECK_ERROR_VIEWS : IDECK_REPLY_VIEWS;
    if (status) reply->appid=status;
    return true;
}
#endif
