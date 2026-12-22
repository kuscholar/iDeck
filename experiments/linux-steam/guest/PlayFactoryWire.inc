/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Linux thread only. No Wine pointer, handle or interface name on the wire. */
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
#ifdef IDECK_LAB_REPEAT_FACTORY
        /* factory_owner_matches just required the original SDK and an
         * actual CreateInterface("SteamClient023") on the retained module.
         * No new SDK initialization, user connection or pipe on re-entry. */
        bool recheck=i==IDECK_RECHECK || i==IDECK_RESELECT;
#ifdef IDECK_LAB_KNOWN_INTERFACE
        recheck=recheck || i==IDECK_VERSION_OPEN || i==IDECK_KNOWN_APPS;
#endif
        if (recheck) {
            bool ok=s->rounds.user>0 && s->rounds.apps009 &&
                s->rounds.factory.client==s->client;
            uint32_t value=q->appid;
#ifdef IDECK_LAB_KNOWN_INTERFACE
            /* The original factory owns the version query. Never pass a
             * caller's string or a client pointer across the wire. */
            if (ok && i==IDECK_KNOWN_APPS) {
                bool (*known)(const char *)=dlsym(s->rounds.factory.module,"Steam_IsKnownInterface");
                value=known && known("STEAMAPPS_INTERFACE_VERSION009");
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
