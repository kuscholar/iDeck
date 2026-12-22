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
        if (i==IDECK_RECHECK || i==IDECK_RESELECT) {
            if (s->rounds.user<=0 || !s->rounds.apps009 ||
                s->rounds.factory.client!=s->client) {
                end_factory_calls(s);
                *r=(struct ideck_play_query){1,i,q->kind-0xc0000u,22};
            } else {
                ++s->rounds.next;
                *r=(struct ideck_play_query){1,i,q->kind+0x10000u,q->appid};
            }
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
