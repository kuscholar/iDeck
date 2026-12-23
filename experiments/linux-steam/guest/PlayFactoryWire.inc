/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Linux thread only. No Wine pointer, handle or interface name on the wire. */
#ifdef IDECK_LAB_PIPE_EVENTS
/* Same Linux callback ABI as the dedicated-pipe lifetime control. An
 * unsupported event fails this attempt. Never skip it to report empty. */
static unsigned poll_pipe_event(struct play_factory_calls *s) {
    struct play_rounds *r=&s->rounds;
    struct event_message msg={0};
    _Static_assert(sizeof msg==24 && __builtin_offsetof(struct event_message,size)==16,
                   "Linux arm64 callback ABI");
    int8_t (*get)(int32_t,struct event_message *,int32_t *)=
        dlsym(r->factory.module,"Steam_BGetCallback");
    int8_t (*release)(int32_t)=dlsym(r->factory.module,"Steam_FreeLastCallback");
    if (!get || !release) return 0;
    int8_t got=get(r->pipe,&msg,NULL);
    if (!got) return IDECK_NO_EVENT;
    /* Copy only the ID of a fieldless event and retire the Linux
     * borrow immediately. No SDK memory survives a descriptor write. */
    unsigned id=got==1 && msg.user==r->user && msg.size==1 && msg.payload &&
        session_event(msg.kind) ? (unsigned)msg.kind : 0;
    if (release(r->pipe)!=1) {
#ifdef IDECK_LAB_PLAY_RETIREMENT
        s->owner->release_failed=1;
#endif
        return 0;
    }
    return id;
}
#endif
static bool factory_round(struct play_factory_calls *s,struct ideck_play_sdk_scope *sdk,
                          const struct ideck_play_query *q,struct ideck_play_query *r) {
    static const char name[]="SteamClient023";
    unsigned i=s->rounds.next;
    if (!r || !sdk || !round_request(q,i) || (i!=IDECK_OPEN && s->owner!=sdk)) {
        end_factory_calls(s);
        return false;
    }
    if (i>=IDECK_CONNECT) {
        if (s->phase!=CALLS_PIPE_CREATED || !factory_owner_matches(s,sdk)) {
            end_factory_calls(s);
            *r=(struct ideck_play_query){1,i,q->kind-0xc0000u,21};
            return true;
        }
#if defined(IDECK_LAB_REPEAT_FACTORY) || defined(IDECK_LAB_APPS_SESSION)
        /* factory_owner_matches just required the original SDK and an
         * actual CreateInterface("SteamClient023") on the retained module.
         * No new SDK initialization, user connection or pipe on re-entry. */
        bool recheck=i==IDECK_RECHECK || i==IDECK_RESELECT;
#ifdef IDECK_LAB_APPS_SESSION
        recheck=recheck || session_query(i);
#ifdef IDECK_LAB_PIPE_EVENTS
        recheck=recheck || i==IDECK_POLL;
#endif
#elif defined(IDECK_LAB_KNOWN_INTERFACE)
        recheck=recheck || i==IDECK_VERSION_OPEN || i==IDECK_KNOWN_APPS;
#endif
        if (recheck) {
            bool ok=s->rounds.user>0 && s->rounds.apps009 &&
                s->rounds.factory.client==s->client;
            uint32_t value=q->appid;
#ifdef IDECK_LAB_PIPE_EVENTS
            if (ok && i==IDECK_POLL) {
                value=poll_pipe_event(s);
                ok=value && factory_owner_matches(s,sdk);
            }
#endif
#ifdef IDECK_LAB_PIPE_VIEWS
            /* factory_owner_matches resolves both typed interfaces through
             * the SDK on our dedicated pipe and checks identity against
             * CONNECT. Repeat before acknowledging. Neither pointer leaves. */
            if (session_view(i)) {
                void *view=i==IDECK_GET_USER ? s->rounds.bound_user : s->rounds.bound_utils;
                ok=ok && view && factory_owner_matches(s,sdk);
                value=ok;
            }
#endif
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
            /* The original factory owns the version query. Never pass a
             * caller's string or a client pointer across the wire. */
#ifdef IDECK_LAB_VERSION_VIEWS
            if (ok && session_version(i)) {
                const char *version=i==IDECK_KNOWN_USER ? "SteamUser023" :
                                    i==IDECK_KNOWN_UTILS ? "SteamUtils011" :
                                    "STEAMAPPS_INTERFACE_VERSION009";
#else
            if (ok && i==IDECK_KNOWN_APPS) {
#endif
                bool (*known)(const char *)=dlsym(s->rounds.factory.module,"Steam_IsKnownInterface");
#ifdef IDECK_LAB_VERSION_VIEWS
                value=known && known(version);
#else
                value=known && known("STEAMAPPS_INTERFACE_VERSION009");
#endif
                ok=value && factory_owner_matches(s,sdk);
            }
#endif
            if (ok) ++s->rounds.next;
            else end_factory_calls(s);
            *r=(struct ideck_play_query){1,i,ok ? q->kind+0x10000u : q->kind-0xc0000u,ok ? value : 22u};
            return round_reply(r,i);
        }
#endif
        bool sent=play_round(&s->rounds,sdk,q,r);
        if (!s->rounds.next) end_factory_calls(s);
        return sent;
    }
    bool ok=i==IDECK_OPEN ? init_play_factory(s,sdk,q->appid) :
        i==IDECK_FACTORY ? resolve_play_factory(s,sdk,name,sizeof name) :
        create_play_pipe(s,sdk);
    if (ok) s->rounds.next=i+1;
    else end_factory_calls(s);
    *r=(struct ideck_play_query){1,i,ok ? q->kind+0x10000u : q->kind-0xc0000u,
                                 ok ? q->appid : 21+i};
    return round_reply(r,i);
}
#ifdef IDECK_LAB_APPS_SESSION
/* Reuse the original Linux SDK operations, including their before/after
 * ownership checks. Only the method varies once the pipe is connected. */
static bool apps_session_round(struct play_factory_calls *s,struct ideck_play_sdk_scope *sdk,
                               const struct ideck_play_query *q,struct ideck_play_query *r) {
    unsigned seq=s->received+1, op=session_method(q,seq);
    /* Never accept a naked lookup, two opens, an intervening read or a
     * close with a half-finished lookup, even from a stale native peer. */
    bool lookup=op==IDECK_RESELECT || session_version(op);
#ifdef IDECK_LAB_PIPE_EVENTS
    lookup=lookup || op==IDECK_POLL;
#endif
    if (!op || !r || !s->rounds.next || lookup!=s->lookup_pending ||
        (seq<=IDECK_CONNECT ? op!=s->rounds.next :
        (s->phase!=CALLS_PIPE_CREATED || !s->rounds.apps009 || s->rounds.user<=0))) {
        end_factory_calls(s);
        return false;
    }
    struct ideck_play_query logical=*q;
    logical.sequence=op;
    s->rounds.next=op;
    if (!factory_round(s,sdk,&logical,r) || !round_reply(r,op)) {
        end_factory_calls(s);
        return false;
    }
    if (s->rounds.next) {
        s->received=seq;
        s->lookup_pending=op==IDECK_RECHECK;
    }
    r->sequence=seq;
    return true;
}
#endif
