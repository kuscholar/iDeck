/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PlayPipe.h"
#include "PlayClientViews.inc"

/* Only the thread inside the original Linux Play wrapper may use this.
 * Both pipes use the same loaded Valve library. The SDK's original
 * pipe and user are borrowed. Never release or replace them. */
struct play_rounds {
    unsigned next;
    void *sdk, *apps009;
#ifdef IDECK_LAB_CURRENT_VIEWS
    void *bound_utils, *bound_user;
#endif
    struct loaded_client_factory factory;
    int32_t owner_pipe, owner_user, pipe, user;
    /* Linux only. A matching user never replaces the game license check. */
    uint64_t owner_account;
    uint64_t (*account)(void *);
    bool (*release)(void *,int32_t);
    int32_t (*connect)(void *,int32_t);
};
static bool close_pipe(struct play_rounds *s) {
    int32_t p=s->pipe;
    /* Invalidate the borrowed interface before releasing its pipe. */
    s->apps009=NULL;
#ifdef IDECK_LAB_CURRENT_VIEWS
    s->bound_utils=s->bound_user=NULL;
#endif
    s->pipe=0;
    s->user=0;
    /* ConnectToGlobalUser borrows the existing global user. As in Valve's
     * lsteamclient initialization, close just the new communication pipe. */
    bool ok=!p || (p!=s->owner_pipe && s->release && s->release(s->factory.client,p));
#ifdef IDECK_LAB_PLAY_RETIREMENT
    if (!ok && s->factory.release_failed) *s->factory.release_failed=1;
#endif
    return ok;
}
static void end_play_rounds(struct play_rounds *s) {
    close_pipe(s);
    release_factory(&s->factory);
    *s=(struct play_rounds){0};
}
static bool owner_live(struct play_rounds *s) {
    int32_t (*p)(void)=dlsym(s->sdk,"SteamAPI_GetHSteamPipe");
    int32_t (*u)(void)=dlsym(s->sdk,"SteamAPI_GetHSteamUser");
    bool (*running)(void)=dlsym(s->sdk,"SteamAPI_IsSteamRunning");
    return p && u && running && running() && s->owner_pipe>0 &&
        s->owner_user>0 && p()==s->owner_pipe && u()==s->owner_user;
}
static uint64_t current_account(struct play_rounds *s,int32_t user,int32_t pipe) {
    void *(*view)(void *,int32_t,int32_t,const char *)=
        dlsym(s->sdk,"SteamAPI_ISteamClient_GetISteamUser");
    if (!view || !s->account || user<=0 || pipe<=0) return 0;
    void *v=view(s->factory.client,user,pipe,"SteamUser023");
    return v ? s->account(v) : 0;
}
static inline unsigned allocate_play_pipe(struct play_rounds *s,
                                          struct ideck_play_sdk_scope *sdk,bool pinned) {
    int32_t (*p)(void)=dlsym(s->sdk,"SteamAPI_GetHSteamPipe");
    int32_t (*u)(void)=dlsym(s->sdk,"SteamAPI_GetHSteamUser");
    int32_t (*create)(void *)=dlsym(s->sdk,"SteamAPI_ISteamClient_CreateSteamPipe");
    s->release=dlsym(s->sdk,"SteamAPI_ISteamClient_BReleaseSteamPipe");
    s->connect=dlsym(s->sdk,"SteamAPI_ISteamClient_ConnectToGlobalUser");
    if (!p || !u || !create || !s->release || !s->connect) return 2;
    if (!pinned) {
        s->owner_pipe=p();
        s->owner_user=u();
    }
    if (!owner_live(s)) return 3;
    if (!same_factory(&s->factory,s->sdk)) return 19;
    s->account=dlsym(s->sdk,"SteamAPI_ISteamUser_GetSteamID");
    s->owner_account=current_account(s,s->owner_user,s->owner_pipe);
    if (!s->owner_account) return 13;
    /* Wine setup may have taken place since the original subscription.
     * Never rebase this attempt onto a newly logged-in user. */
    if (s->owner_account!=sdk->subscription_owner) return 15;
    int32_t fresh=create(s->factory.client);
    if (fresh<=0 || fresh==s->owner_pipe) return 4;
    s->pipe=fresh;
    return 0;
}
static unsigned open_pipe(struct play_rounds *s,struct ideck_play_sdk_scope *sdk,
                          const struct ideck_play_query *q) {
    struct ideck_play_query original=*q, reply={0};
    original.kind=IDECK_QUERY_APP_ID;
    if (!ideck_play_sdk_query(sdk,1,1,&original,sizeof original,&reply) ||
        !ideck_play_query_matches(&reply,1,1,IDECK_REPLY_APP_ID,q->appid)) return 1;
    s->sdk=sdk->library;
    void *verified=NULL;
    if (checked_views(s->sdk,q->appid,&verified)) return 1;
    /* Keep the exact factory result that matched the initialized SDK.
     * Never reacquire a different client to allocate the pipe. */
#ifdef IDECK_LAB_PLAY_RETIREMENT
    s->factory.release_failed=&sdk->release_failed;
#endif
    if (bind_factory(&s->factory,verified)) return 19;
    return allocate_play_pipe(s,sdk,false);
}
#ifdef IDECK_LAB_CURRENT_VIEWS
#if !defined(IDECK_LAB_PAIRED_METHODS) || !defined(IDECK_LAB_CLIENT_UNIX)
#error Current views require the paired Linux methods and private Wine client
#endif
extern unsigned ideck_play_current(struct play_rounds *,void *,void *,void *,void *,
                                   int32_t,int32_t,uint32_t,uint32_t *);
#endif
static unsigned read_pipe_apps(struct play_rounds *s,uint32_t appid,bool bind,uint32_t *result) {
    typedef void *(*view)(void *,int32_t,int32_t,const char *);
    view user=dlsym(s->sdk,"SteamAPI_ISteamClient_GetISteamUser");
    view apps=dlsym(s->sdk,"SteamAPI_ISteamClient_GetISteamApps");
    void *(*utils)(void *,int32_t,const char *)=dlsym(s->sdk,"SteamAPI_ISteamClient_GetISteamUtils");
    bool (*online)(void *)=dlsym(s->sdk,"SteamAPI_ISteamUser_BLoggedOn");
    bool (*subscribed)(void *)=dlsym(s->sdk,"SteamAPI_ISteamApps_BIsSubscribed");
    uint32_t (*id)(void *)=dlsym(s->sdk,"SteamAPI_ISteamUtils_GetAppID");
    if (!user || !apps || !utils || !online || !subscribed || !id) return 6;
    void *v=utils(s->factory.client,s->pipe,"SteamUtils011");
    if (!v || id(v)!=appid) return 7;
#ifdef IDECK_LAB_CURRENT_VIEWS
    void *utils_view=v;
#endif
    v=user(s->factory.client,s->user,s->pipe,"SteamUser023");
    if (!v || !online(v)) return 8;
#ifdef IDECK_LAB_CURRENT_VIEWS
    void *user_view=v;
#endif
    v=apps(s->factory.client,s->user,s->pipe,"STEAMAPPS_INTERFACE_VERSION009");
    if (!v || (bind ? s->apps009!=NULL : v!=s->apps009)) return 18;
    bool active=subscribed(v);
    if (!active) return 9;
    if (bind) s->apps009=v;
#ifdef IDECK_LAB_CURRENT_VIEWS
    if (bind) {
        s->bound_utils=utils_view;
        s->bound_user=user_view;
    } else if (s->bound_utils!=utils_view || s->bound_user!=user_view) return 31;
    /* Only the explicit subscription read collects a result. The
     * owner checks on either side never recurse into this method. */
    if (result) return ideck_play_current(s,s->factory.client,utils_view,user_view,v,
                                         s->user,s->pipe,appid,result);
#else
    if (result) *result=(uint32_t)active;
#endif
    return 0;
}
static unsigned pipe_apps_view(struct play_rounds *s,uint32_t appid,bool bind) {
    return read_pipe_apps(s,appid,bind,NULL);
}
#ifdef IDECK_LAB_CLIENT017
#if !defined(IDECK_LAB_FACTORY_CALLS) || !defined(IDECK_LAB_LOADED_FACTORY)
#error Requires the retained factory for the current Play
#endif
extern unsigned ideck_play_check_017(void *,int32_t,int32_t,uint32_t,int32_t);
static bool retained_017(struct play_rounds *s) {
    int rc=-1;
    return s->factory.client017 && s->factory.create &&
        s->factory.create("SteamClient017",&rc)==s->factory.client017 && !rc;
}
#endif
#ifdef IDECK_LAB_PAIRED_METHODS
#ifndef IDECK_LAB_CLIENT017
#error Requires the original retained 017 and 023 factory views
#endif
extern unsigned ideck_play_paired(struct play_rounds *,void *,void *,int32_t,int32_t,
                                  uint32_t,int32_t,uint32_t *);
/* Resolve the owner again between methods. A revoked view may no longer
 * participate, even if its last call returned a plausible value. */
bool ideck_play_still_bound(struct play_rounds *s) {
    return s->owner_account && s->pipe>0 && s->pipe!=s->owner_pipe &&
        owner_live(s) && same_factory(&s->factory,s->sdk) && retained_017(s) &&
        current_account(s,s->owner_user,s->owner_pipe)==s->owner_account &&
        current_account(s,s->user,s->pipe)==s->owner_account &&
        !pipe_apps_view(s,2949320,false);
}
#endif
static unsigned pipe_app_build(struct play_rounds *s,uint32_t appid,uint32_t *value) {
    unsigned error=pipe_apps_view(s,appid,false);
    if (error) return error;
    /* Use the real Apps009 instance from this pipe only. Do not send
     * a client object, account or handle across the Wine boundary. */
    int32_t (*get_build)(void *)=dlsym(s->sdk,"SteamAPI_ISteamApps_GetAppBuildId");
    if (!get_build) return 16;
    int32_t build=get_build(s->apps009);
    if (build<=0) return 17;
#ifdef IDECK_LAB_PAIRED_METHODS
    return ideck_play_paired(s,s->factory.client017,s->apps009,s->user,s->pipe,
                             appid,build,value);
#elif defined(IDECK_LAB_CLIENT017)
    /* Both interface versions belong to this already loaded client.
     * A changed owner invalidates the result before it can reach Wine. */
    if (s->pipe<=0 || s->pipe==s->owner_pipe || !owner_live(s) ||
        !same_factory(&s->factory,s->sdk) || !retained_017(s) ||
        current_account(s,s->user,s->pipe)!=s->owner_account) return 24;
    error=ideck_play_check_017(s->factory.client017,s->user,s->pipe,appid,build);
    if (error) return error;
    if (!retained_017(s)) return 29;
#endif
    *value=(uint32_t)build;
    return 0;
}
static bool play_round(struct play_rounds *s,struct ideck_play_sdk_scope *sdk,
                       const struct ideck_play_query *q,struct ideck_play_query *r) {
    if (!s) return false;
    unsigned i=s->next;
    s->next=0;
    if (!sdk || !r || !sdk->library || !sdk->shutdown || !round_request(q,i) ||
        (i==IDECK_OPEN ? sdk->observed_appid!=q->appid : sdk->observed_appid!=0) || (i>IDECK_OPEN &&
        (s->sdk!=sdk->library || !s->pipe || !owner_live(s)))) {
        end_play_rounds(s);
        return false;
    }
    unsigned error=0;
    uint32_t value=q->appid;
    if (i==IDECK_OPEN) error=open_pipe(s,sdk,q);
    else if (!same_factory(&s->factory,s->sdk)) error=19;
    else if (i==IDECK_CONNECT) {
        s->user=s->connect(s->factory.client,s->pipe);
        if (s->user<=0) error=5;
        else if (current_account(s,s->user,s->pipe)!=s->owner_account) error=14;
        else error=pipe_apps_view(s,q->appid,true);
    } else if (i==IDECK_APP_BUILD) error=s->user>0 ? pipe_app_build(s,q->appid,&value) : 5;
#ifdef IDECK_LAB_CLIENT_UNIX
    /* Repeat the SDK query on this dedicated pipe for the Windows call.
     * Return its value only after the normal post-call owner checks. */
    else if (i==IDECK_APP_SUBSCRIBED)
        error=s->user>0 ? read_pipe_apps(s,q->appid,false,&value) : 5;
#endif
    else if (current_account(s,s->user,s->pipe)!=s->owner_account) error=14;
    else if (!close_pipe(s)) error=10;
    else {
        void *verified=NULL;
        if (checked_views(s->sdk,q->appid,&verified) || verified!=s->factory.client) error=11;
    }
    if (!error && !same_factory(&s->factory,s->sdk)) error=19;
    if (!error && !owner_live(s)) error=12;
    /* Handles can be stable while the account changes. Recheck the
     * original login even after releasing our dedicated pipe. */
    if (!error && current_account(s,s->owner_user,s->owner_pipe)!=s->owner_account) error=15;
    if (!error && s->user && current_account(s,s->user,s->pipe)!=s->owner_account) error=14;
    if (error || i==IDECK_CLOSE) {
        if (!close_pipe(s)) error=10;
        if (!release_factory(&s->factory) && !error) error=20;
        end_play_rounds(s);
    } else s->next=i+1;
    *r=(struct ideck_play_query){1,i,error?q->kind-0xc0000u:q->kind+0x10000u,
                                  error?error:value};
    return round_reply(r,i);
}
