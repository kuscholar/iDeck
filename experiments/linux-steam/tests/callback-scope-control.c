/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#define main standalone_pipe_suite
#include "pipe-control.c"
#undef main
#include "PlayFactoryCalls.inc"
#undef dlsym
static void *callback_export(void *,const char *);
#define dlsym callback_export
#include "PlayCallbackScope.inc"
#undef dlsym

static unsigned scenario, polls, frees;
static int8_t get_callback(int32_t pipe,struct play_callback_msg *msg,int32_t *ignored) {
    assert(pipe==33 && connected && !closed_pipe && !ignored && polls++==0);
    if (scenario==1) return 0;
    if (scenario==2) switched=true;
    *msg=(struct play_callback_msg){.user=scenario==3 ? 77 : 88,
           .kind=scenario==4 ? 0 : 1,.size=scenario==5 ? -1 : scenario==6 ? 1 : 0};
    return scenario==7 ? -1 : 1;
}
static int8_t free_callback(int32_t pipe) {
    assert(pipe==33 && polls==1 && !closed_pipe && frees++==0 && opened==closed+1);
    if (scenario==8) switched=true;
    return scenario!=9;
}
static void *callback_export(void *module,const char *name) {
    assert(module==&module_key);
    if (!strcmp(name,"Steam_BGetCallback")) return scenario==10 ? NULL : (void *)get_callback;
    assert(!strcmp(name,"Steam_FreeLastCallback"));
    return scenario==11 ? NULL : (void *)free_callback;
}
int main(void) {
    static const char version[]="SteamClient023";
    for (scenario=0;scenario<15;scenario++) {
        switched=false;
        polls=frees=opened_pipe=closed_pipe=connected=app_reads=builds=factory_calls=0;
        struct play_factory_calls s={0};
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&receipt,2949320);
        assert(init_play_factory(&s,&sdk,2949320));
        assert(resolve_play_factory(&s,&sdk,version,sizeof version));
        assert(create_play_pipe(&s,&sdk));
        if (scenario!=12) {
            struct ideck_play_query q={1,2,round_kind(2),2949320},r={0};
            assert(play_round(&s.rounds,&sdk,&q,&r) && round_success(&r,2));
        }
        if (scenario==13) switched=true;
        struct ideck_play_sdk_scope copy=sdk;
        enum callback_result result=check_play_callback(&s,scenario==14 ? &copy : &sdk);
        assert(result==(scenario==0 ? CALLBACK_RELEASED :
                        scenario==1 ? CALLBACK_EMPTY : CALLBACK_REFUSED));
        assert(polls==(scenario<10) && frees==(scenario<10 && scenario!=1));
        if (scenario>=2) assert(!s.owner && closed_pipe==1);
        end_factory_calls(&s);
        assert(closed_pipe==1 && opened==closed);
        ideck_play_sdk_end(&sdk);
        assert(stopped==scenario+1 && unloaded==scenario+1);
    }
    puts("15 dedicated callback lifetime controls passed");
    return 0;
}
