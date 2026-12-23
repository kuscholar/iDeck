/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Linux side only, after PlayPipe.inc. Exercise initialization, factory
 * lookup and pipe creation separately on the original SDK thread.
 * Arguments here are bounded local values, never PE pointers or a way
 * to establish a login. No client registration or Wine export. */
struct play_factory_calls {
    struct play_rounds rounds;
#ifdef IDECK_LAB_APPS_SESSION
    unsigned received;
    bool lookup_pending;
#endif
    struct ideck_play_sdk_scope *owner;
    uint64_t account;
    void *client;
    enum { CALLS_EMPTY, CALLS_INITIALIZED, CALLS_BOUND, CALLS_PIPE_CREATED,
           CALLS_ENDED } phase;
};

static void end_factory_calls(struct play_factory_calls *s) {
    end_play_rounds(&s->rounds);
    *s=(struct play_factory_calls){.phase=CALLS_ENDED};
}

static bool factory_owner_matches(struct play_factory_calls *s,
                                  struct ideck_play_sdk_scope *sdk) {
    struct play_rounds *r=&s->rounds;
    void *v=NULL;
    if (!(sdk && sdk==s->owner && sdk->library && sdk->library==r->sdk &&
        sdk->shutdown && !sdk->observed_appid && s->account &&
        sdk->subscription_owner==s->account && owner_live(r) &&
        same_factory(&r->factory,r->sdk) &&
        !checked_views_for(r->sdk,2949320,s->client,&v) &&
        current_account(r,r->owner_user,r->owner_pipe)==s->account)) return false;
    return !r->user || (r->pipe>0 && r->pipe!=r->owner_pipe &&
        current_account(r,r->user,r->pipe)==s->account &&
        !pipe_apps_view(r,2949320,false));
}

static bool init_play_factory(struct play_factory_calls *s,
                              struct ideck_play_sdk_scope *sdk,uint32_t appid) {
    struct play_rounds *r=&s->rounds;
    /* The upstream PE calls load_steamclient again before callback
     * polling and release. These calls may only revalidate a live
     * binding. They cannot consume another Play or allocate a pipe. */
    if (s->phase==CALLS_BOUND || s->phase==CALLS_PIPE_CREATED) {
        if (appid!=2949320 || !factory_owner_matches(s,sdk)) goto fail;
        return true;
    }
    struct ideck_play_query q={1,1,IDECK_QUERY_APP_ID,appid},reply={0};
    if (s->phase!=CALLS_EMPTY || appid!=2949320 || !sdk ||
        !sdk->subscription_owner ||
        !ideck_play_sdk_query(sdk,1,1,&q,sizeof q,&reply) ||
        !ideck_play_query_matches(&reply,1,1,IDECK_REPLY_APP_ID,appid)) goto fail;
    s->owner=sdk;
    s->account=sdk->subscription_owner;
    r->sdk=sdk->library;
    int32_t (*pipe_id)(void)=dlsym(r->sdk,"SteamAPI_GetHSteamPipe");
    int32_t (*user_id)(void)=dlsym(r->sdk,"SteamAPI_GetHSteamUser");
    if (!pipe_id || !user_id || checked_views(r->sdk,appid,&s->client)) goto fail;
    r->owner_pipe=pipe_id();
    r->owner_user=user_id();
    if (!owner_live(r)) goto fail;
    s->phase=CALLS_INITIALIZED;
    return true;
fail:
    end_factory_calls(s);
    return false;
}

static bool resolve_play_factory(struct play_factory_calls *s,
                                 struct ideck_play_sdk_scope *sdk,
                                 const char *name,size_t bytes) {
    static const char version[]="SteamClient023";
    struct play_rounds *r=&s->rounds;
    if (s->phase!=CALLS_INITIALIZED || !name || bytes!=sizeof version ||
        !sdk || s->owner!=sdk || r->sdk!=sdk->library || !sdk->shutdown ||
        !r->sdk || !owner_live(r)) goto fail;
    for (size_t i=0;i<sizeof version;i++) if (name[i]!=version[i]) goto fail;
#ifdef IDECK_LAB_PLAY_RETIREMENT
    /* Register before bind, which can release a partially bound module. */
    r->factory.release_failed=&sdk->release_failed;
#endif
    if (bind_factory(&r->factory,s->client)) goto fail;
    r->account=dlsym(r->sdk,"SteamAPI_ISteamUser_GetSteamID");
    if (!factory_owner_matches(s,sdk)) goto fail;
    s->phase=CALLS_BOUND;
    return true;
fail:
    end_factory_calls(s);
    return false;
}

static bool create_play_pipe(struct play_factory_calls *s,struct ideck_play_sdk_scope *sdk) {
    struct play_rounds *r=&s->rounds;
    if (s->phase!=CALLS_BOUND || !factory_owner_matches(s,sdk)) goto fail;
    if (allocate_play_pipe(r,sdk,true) || !factory_owner_matches(s,sdk)) goto fail;
    r->next=IDECK_CONNECT;
    s->phase=CALLS_PIPE_CREATED;
    return true;
fail:
    end_factory_calls(s);
    return false;
}
