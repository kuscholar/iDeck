/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PairedMethods.h"
#include "Client017Fixtures.h"
#include <cassert>
#include <cstring>
extern "C" void change_owner();
static unsigned state,reads,actions;
static void event(unsigned expected) {
    assert(++actions==expected);
    if (state==113+expected) change_owner();
}
struct Current final : Fixture3 {
    int32_t GetAppBuildId() override {
        event(6);
        return state==111 ? 0 : state==112 ? 123 : state==113 ? -1 : 8675309;
    }
};
extern "C" void *test_apps009() {
    static Current current,other;
    // A new Apps009 pointer with the same owner and return value is stale.
    return state==110 && actions==5 ? &other : &current;
}
struct Utils final : Fixture1 {
    uint32_t GetAppID() override {
        event(2);
        return state==103 ? 1 : 2949320;
    }
};
struct Apps final : Fixture2 {
    int8_t BIsSubscribed() override {
        event(4);
        return state==105 ? 0 : state==106 ? -1 : 1;
    }
    int32_t GetAppBuildId() override {
        event(5);
        return state==107 ? -1 : state==108 ? 123 : 8675309;
    }
};
struct Client final : Fixture0 {
    Utils utils;
    Apps apps;
    void *GetISteamUtils(int32_t pipe,const char *v) override {
        assert(pipe==33 && !strcmp(v,"SteamUtils009"));
        event(1);
        return state==102 ? nullptr : &utils;
    }
    void *GetISteamApps(int32_t user,int32_t pipe,const char *v) override {
        assert(user==88 && pipe==33 && !strcmp(v,"STEAMAPPS_INTERFACE_VERSION008"));
        event(3);
        return state==104 ? nullptr : &apps;
    }
};
extern "C" void reset_017() { actions=reads=0; }
extern "C" unsigned calls_017() { return actions; }
extern "C" void *test_client017(unsigned mode) {
    static Client original,replacement;
    state=mode;
    ++reads;
    if ((state==101 && reads==2) || (state==109 && reads==3) ||
        (state>=120 && state<=124 && reads==state-116)) return &replacement;
    return &original;
}
