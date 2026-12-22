/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Opt-in lifetime control on the original Linux SDK thread. Only used by
 * offline controls. Never poll the SDK owner's pipe. No payload access,
 * callback forwarding, or claim that Windows callbacks are implemented. */
struct play_callback_msg {
    int32_t user,kind;
    void *payload;
    int32_t size;
};
_Static_assert(sizeof(struct play_callback_msg)==24 &&
               offsetof(struct play_callback_msg,payload)==8 &&
               offsetof(struct play_callback_msg,size)==16,"64-bit callback ABI");

enum callback_result { CALLBACK_REFUSED, CALLBACK_EMPTY, CALLBACK_RELEASED };
static enum callback_result check_play_callback(struct play_factory_calls *s,
                                                 struct ideck_play_sdk_scope *sdk) {
    struct play_rounds *r=&s->rounds;
    if (s->phase!=CALLS_PIPE_CREATED || r->next!=IDECK_APP_BUILD ||
        r->user<=0 || !factory_owner_matches(s,sdk)) goto fail;
    int32_t pipe=r->pipe;
    int8_t (*get)(int32_t,struct play_callback_msg *,int32_t *)=
        dlsym(r->factory.module,"Steam_BGetCallback");
    int8_t (*release)(int32_t)=dlsym(r->factory.module,"Steam_FreeLastCallback");
    if (!get || !release) goto fail;
    struct play_callback_msg msg={0};
    int8_t got=get(pipe,&msg,NULL);
    /* Run the matching release before any failure can tear down the
     * pipe, including owner loss while polling. Never retry a free. */
    if (got) {
        bool valid=got==1 && msg.user==r->user && msg.kind>0 &&
                   msg.size>=0 && (!msg.size || msg.payload);
        if (release(pipe)!=1 || !valid) goto fail;
    }
    if (!factory_owner_matches(s,sdk)) goto fail;
    return got ? CALLBACK_RELEASED : CALLBACK_EMPTY;
fail:
    end_factory_calls(s);
    return CALLBACK_REFUSED;
}
