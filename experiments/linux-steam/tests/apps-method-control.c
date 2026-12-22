/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Offline frame test only. A receipt is never sent to the guest. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "PlayAppsMethod.h"

static struct ideck_play_query request = {1, 3, 0x45515149, 2949320};
static struct ideck_play_query reply = {1, 3, 0x45525149, 1234};
static struct ideck_apps_binding owner;
static unsigned char storage[14];
static unsigned calls, fault;

static unsigned send_frame(unsigned step, uint32_t *out) {
    struct ideck_play_query query = {1, step, round_kind(step), 2949320}, input = reply;
    const struct ideck_play_query *q = &query;
    struct ideck_play_query *r = &input;
    assert(step == IDECK_APP_BUILD && round_request(q, step));
    assert(++calls == 1 && !memcmp(q, &request, sizeof request));
    assert(!ideck_apps_method(&owner, 5, 174, storage + 1, 12, send_frame));
    assert(!ideck_apps_close(&owner, 5, send_frame));
    switch (fault) {
    case 1: return 14;
    case 2: r->generation++; break;
    case 3: r->sequence++; break;
    case 4: r->kind = round_kind(IDECK_CLOSE) + 0x10000u; break;
    case 5: r->appid = 0; break;
    case 6: r->appid = (uint32_t)INT32_MAX + 1; break;
    case 7: r->kind = q->kind - 0xc0000u; r->appid = 15; break;
    case 8: owner.thread = 0; break;
    case 9: owner.local_view = 0; break;
    case 10: *out = 0; return 0;
    case 11: *out = UINT32_MAX; return 0;
    }
    if (!round_success(r, step)) return 14;
    *out = r->appid;
    return 0;
}

static void read_frame(const char *path, struct ideck_play_query *frame) {
    FILE *f = fopen(path, "rb");
    assert(f && fread(frame, sizeof *frame, 1, f) == 1);
    assert(fgetc(f) == EOF && !ferror(f));
    assert(!fclose(f));
}

static unsigned connections, releases;
static unsigned scope_exchange(unsigned step,uint32_t *out) {
    if (step==IDECK_CONNECT) ++connections;
    else {
        assert(step==IDECK_CLOSE && !owner.thread && !owner.local_view && owner.phase==IDECK_APPS_CLOSED);
        ++releases;
    }
    *out=fault==1 ? 42 : 2949320;
    return fault==2 ? 14 : 0;
}
static void scope_tests(void) {
    const char *version="STEAMAPPS_INTERFACE_VERSION009";
    for (fault=0;fault<=2;fault++) {
        owner=(struct ideck_apps_binding){0};
        connections=releases=0;
        assert(!ideck_apps_connect(&owner,5,"STEAMAPPS_INTERFACE_VERSION008",scope_exchange));
        assert(!ideck_apps_connect(&owner,5,"STEAMAPPS_INTERFACE_VERSION009x",scope_exchange));
        assert(!ideck_apps_connect(&owner,0,version,scope_exchange));
        assert(!ideck_apps_connect(&owner,5,NULL,scope_exchange));
        assert(ideck_apps_connect(&owner,5,version,scope_exchange)==!fault);
        assert(!ideck_apps_connect(&owner,5,version,scope_exchange));
        assert(connections==1 && !releases);
        if (fault) {
            assert(owner.phase==IDECK_APPS_CLOSED && !owner.local_view && !owner.thread);
            continue;
        }
        struct ideck_apps_binding copy=owner;
        assert(!ideck_apps_close(&copy,5,scope_exchange));
        assert(!ideck_apps_close(&owner,6,scope_exchange));
        assert(!ideck_apps_close(&owner,5,scope_exchange));
        assert(!releases && owner.phase==IDECK_APPS_BOUND);
    }
    fault=0;
}

int main(int argc, char **argv) {
    scope_tests();
    assert(argc == 1 || argc == 3);
    if (argc == 3) {
        read_frame(argv[1], &request);
        read_frame(argv[2], &reply);
    }
    assert(round_request(&request, 3) && round_success(&reply, 3));
    unsigned char *args = storage + 1;
    uint64_t view = (uintptr_t)&owner;
    storage[0] = storage[13] = 0xaa;
    memcpy(args, &view, sizeof view);
    owner = (struct ideck_apps_binding){view, 5, IDECK_APPS_BOUND};
    for (unsigned i = 0; i < 6556; ++i)
        if (i != 174) assert(!ideck_apps_method(&owner, 5, i, args, 12, send_frame));
    assert(!ideck_apps_method(&owner, 5, UINT32_MAX, args, 12, send_frame));
    assert(!ideck_apps_method(&owner, 4, 174, args, 12, send_frame));
    assert(!ideck_apps_method(&owner, 5, 174, args, 11, send_frame));
    assert(!ideck_apps_method(&owner, 5, 174, args, 13, send_frame));
    assert(!ideck_apps_method(&owner, 5, 174, NULL, 12, send_frame));
    args[0] ^= 1;
    assert(!ideck_apps_method(&owner, 5, 174, args, 12, send_frame));
    args[0] ^= 1;
    args[8] = 1;
    assert(!ideck_apps_method(&owner, 5, 174, args, 12, send_frame));
    args[8] = 0;
    assert(!calls && owner.phase==IDECK_APPS_BOUND);
    /* Fail the method in 1..11. In 12 and 13 fail only the close. */
    for (fault = 0; fault <= 13; ++fault) {
        releases=0;
        owner = (struct ideck_apps_binding){0};
        unsigned failure=fault;
        fault=0;
        assert(ideck_apps_connect(&owner,5,"STEAMAPPS_INTERFACE_VERSION009",scope_exchange));
        fault=failure;
        calls = 0;
        bool success=!fault || fault>11;
        assert(ideck_apps_method(&owner, 5, 174, args, 12, send_frame) == success);
        uint32_t value;
        memcpy(&value, args + 8, sizeof value);
        assert(value == (success ? reply.appid : 0));
        assert(storage[0] == 0xaa && storage[13] == 0xaa && !memcmp(args, &view, 8));
        memset(args + 8, 0, 4);
        assert(!ideck_apps_method(&owner, 5, 174, args, 12, send_frame));
        assert(calls == 1);
        if (success) {
            struct ideck_apps_binding copy=owner;
            assert(!ideck_apps_close(&copy,5,scope_exchange));
            assert(!ideck_apps_close(&owner,6,scope_exchange));
            assert(!releases && owner.phase==IDECK_APPS_RESULT);
            fault=failure ? failure-11 : 0;
            assert(ideck_apps_close(&owner,5,scope_exchange)==!fault);
            fault=failure;
        }
        assert(owner.phase==IDECK_APPS_CLOSED && !owner.thread && !owner.local_view);
        assert(!ideck_apps_close(&owner,5,scope_exchange));
        assert(!ideck_apps_method(&owner,5,174,args,12,send_frame));
        assert(!ideck_apps_connect(&owner,5,"STEAMAPPS_INTERFACE_VERSION009",scope_exchange));
        assert(releases==(unsigned)success);
    }
    printf("offline Apps009 result %u, 6555 other ordinals refused, 11 failed methods, 2 failed closes\n",
           reply.appid);
}
