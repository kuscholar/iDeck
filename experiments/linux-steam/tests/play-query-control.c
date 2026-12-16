/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "SteamPlaySDK.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>
enum test { OK, WRONG_GENERATION, WRONG_SEQUENCE, WRONG_APP, WRONG_KIND, SHORT_FRAME,
            CLOSED_CLIENT, CLIENT_CHANGED, CLIENT_MISSING, NO_VIEW, UNSUBSCRIBED, ENDED };
static enum test scenario;
static const uint32_t appid = 1879048193u;
static bool active, querying;
static int view;
static unsigned shutdowns, closes, calls;
static bool running(void) { return !(querying && scenario == CLOSED_CLIENT); }
static void *access_view(void) {
    assert(active);
    return querying && scenario == NO_VIEW ? NULL : &view;
}
static bool subscribed(void *v) {
    assert(active && v == &view);
    return scenario != UNSUBSCRIBED;
}
static uint32_t get_id(void *v) {
    assert(active && v == &view);
    if (querying) calls++;
    return appid + (querying && scenario == CLIENT_CHANGED);
}
static int init(char (*error)[1024]) {
    assert(!active && !error);
    active = true;
    return 0;
}
static void shutdown_client(void) {
    assert(active);
    shutdowns++;
    active = false;
}
void *control_dlopen(const char *name, int mode) {
    assert(!strcmp(name, "/ideck-diagnostics/play-sdk/libsteam_api.so") && mode == 2);
    return &view;
}
int control_dlclose(void *h) {
    assert(h == &view && !active);
    closes++;
    return 0;
}
void *control_dlsym(void *h, const char *name) {
    assert(h == &view && !closes);
    if (querying && scenario == CLIENT_MISSING) return NULL;
    if (!strcmp(name, "SteamAPI_InitFlat")) return (void *)init;
    if (!strcmp(name, "SteamAPI_Shutdown")) return (void *)shutdown_client;
    if (!strcmp(name, "SteamAPI_IsSteamRunning")) return (void *)running;
    if (!strcmp(name, "SteamAPI_SteamUtils_v011")) return (void *)access_view;
    if (!strcmp(name, "SteamAPI_ISteamUtils_GetAppID")) return (void *)get_id;
    if (!strcmp(name, "SteamAPI_SteamApps_v009")) return (void *)access_view;
    assert(!strcmp(name, "SteamAPI_ISteamApps_BIsSubscribed"));
    return (void *)subscribed;
}
typedef size_t (*exchange_once)(const void *, size_t, void *, size_t);
extern bool ideck_owned_x64_appid(uint64_t, uint64_t, uint32_t, exchange_once);
static struct ideck_play_sdk_scope *bound;
static int corrupt;
static size_t exchange(const void *request, size_t length, void *out, size_t capacity) {
    assert(length==24 && capacity==24 && bound);
    struct ideck_play_query reply;
    if (!ideck_play_sdk_query(bound,11,22,request,length,&reply)) return 0;
    if (corrupt==1) reply.sequence++;
    if (corrupt==2) reply.generation++;
    if (corrupt==3) reply.kind=IDECK_QUERY_APP_ID;
    if (corrupt==4) reply.appid++;
    memcpy(out,&reply,sizeof reply);
    return sizeof reply-(corrupt==5);
}
int main(void) {
    for (scenario=OK; scenario<=ENDED; ++scenario) {
        querying=false;
        calls=closes=shutdowns=0;
        struct ideck_play_sdk_scope scope={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC, appid, 0, -1};
        ideck_play_sdk_begin(&scope, &receipt, appid);
        if (scenario==ENDED) ideck_play_sdk_end(&scope);
        querying=true;
        struct ideck_play_query req={11,22,IDECK_QUERY_APP_ID,appid}, reply=req;
        if (scenario==WRONG_GENERATION) req.generation++;
        if (scenario==WRONG_SEQUENCE) req.sequence++;
        if (scenario==WRONG_APP) req.appid++;
        if (scenario==WRONG_KIND) req.kind=IDECK_REPLY_APP_ID;
        bool ok=ideck_play_sdk_query(&scope,11,22,&req,sizeof(req)-(scenario==SHORT_FRAME),&reply);
        assert(ok==(scenario==OK));
        assert(ideck_play_query_matches(&reply,11,22,IDECK_REPLY_APP_ID,appid)==ok);
        if (!ok) assert(!reply.appid && !reply.kind && !reply.sequence && !reply.generation);
        assert(!ideck_play_sdk_query(&scope,11,22,&req,sizeof req,&reply));
        assert(calls==(scenario==OK || scenario==CLIENT_CHANGED));
        ideck_play_sdk_end(&scope);
        assert(!active && shutdowns==1 && closes==1);
    }
    puts("12 host controls passed including replay after each case");
    scenario=OK;
    for (corrupt=0; corrupt<=5; ++corrupt) {
        querying=false;
        calls=closes=shutdowns=0;
        struct ideck_play_sdk_scope scope={0};
        struct ideck_play_sdk_receipt receipt={IDECK_PLAY_SDK_MAGIC, appid, 0, -1};
        ideck_play_sdk_begin(&scope,&receipt,appid);
        bound=&scope;
        querying=true;
        assert(ideck_owned_x64_appid(11,22,appid,exchange)==!corrupt);
        assert(!ideck_owned_x64_appid(11,22,appid,exchange));
        assert(calls==1);
        ideck_play_sdk_end(&scope);
        bound=NULL;
        assert(!active && shutdowns==1 && closes==1);
    }
    puts("6 paired request/reply controls passed");
}
