/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host fixture. Connect both ends of one method through their real wire
 * frames. No Steam session, prefix or game is used. */
#define main standalone_pipe_suite
#include "pipe-control.c"
#undef main
#include "PlayAppsMethod.h"

static struct play_rounds peer;
static struct ideck_play_sdk_scope scope;
static unsigned sent;

static unsigned transfer(unsigned step, uint32_t *result) {
    struct ideck_play_query q={1,step,round_kind(step),2949320}, r={0};
    assert(step==++sent && step==peer.next);
    assert(round_request(&q,step));
    assert(play_round(&peer,&scope,&q,&r) && round_reply(&r,step));
    if (!round_success(&r,step)) return 40*step+r.appid;
    *result=r.appid;
    return 0;
}

int main(void) {
    /* Linux misses the lookup, changes its view, loses the account
     * during the method, or fails while releasing the borrowed pipe. */
    const unsigned modes[]={0,50,51,52,48,10};
    for (unsigned i=0; i<sizeof modes/sizeof *modes; ++i) {
        mode=modes[i];
        switched=false;
        connected=opened_pipe=closed_pipe=secondary_reads=0;
        sent=app_reads=builds=0;
        peer=(struct play_rounds){.next=IDECK_OPEN};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&scope,&receipt,2949320);
        assert(receipt.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
        uint32_t title=0;
        assert(!transfer(IDECK_OPEN,&title) && title==2949320);
        struct ideck_apps_binding binding={0};
        assert(!ideck_apps_connect(&binding,7,"STEAMAPPS_INTERFACE_VERSION008",transfer));
        assert(sent==1 && !connected);
        bool bound=ideck_apps_connect(&binding,7,"STEAMAPPS_INTERFACE_VERSION009",transfer);
        assert(bound==(mode!=50) && sent==2);
        if (bound) {
            assert(peer.apps009==&apps_key);
            unsigned char args[IDECK_APPS009_BUILD_BYTES]={0};
            memcpy(args,&binding.local_view,8);
            assert(!ideck_apps_method(&binding,8,174,args,sizeof args,transfer));
            assert(!ideck_apps_method(&binding,7,174+4096,args,sizeof args,transfer));
            assert(!ideck_apps_close(&binding,7,transfer));
            assert(sent==2);
            bool ok=ideck_apps_method(&binding,7,174,args,sizeof args,transfer);
            assert(ok==(!mode || mode==10) && sent==3);
            uint32_t returned;
            memcpy(&returned,args+8,4);
            assert(returned==(ok ? 8675309u : 0u));
            memset(args+8,0,4);
            assert(!ideck_apps_method(&binding,7,174,args,sizeof args,transfer));
            if (ok) {
                assert(ideck_apps_close(&binding,7,transfer)==(mode==0));
                assert(!ideck_apps_close(&binding,7,transfer));
                assert(!ideck_apps_method(&binding,7,174,args,sizeof args,transfer));
                assert(sent==4);
            } else {
                assert(!ideck_apps_close(&binding,7,transfer));
                assert(!binding.thread && !binding.local_view && sent==3);
            }
        }
        assert(!peer.next && !peer.pipe && !peer.apps009 && closed_pipe==1);
        end_play_rounds(&peer);
        ideck_play_sdk_end(&scope);
        assert(closed_pipe==1 && !scope.subscription_owner);
    }
    puts("6 joined PE and Linux method lifecycle cases passed");
    return 0;
}
