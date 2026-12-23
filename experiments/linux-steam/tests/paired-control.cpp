/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PairedMethods.h"
#include "Client017Fixtures.h"
#include <cassert>
#include <cstring>
extern "C" void change_owner();
static unsigned state,reads,actions;
static void event(unsigned expected) {
#ifdef IDECK_LAB_APPS_SESSION
    if ((actions==0 || actions==6 || actions==11) && (expected==1 || expected==7))
        actions=expected-1;
#endif
    assert(++actions==expected);
    if (expected<=6 && state==113+expected) change_owner();
    if (expected>=7 && state==162+expected) change_owner();
}
#ifdef IDECK_LAB_CURRENT_VIEWS
struct ModernUtils final : Fixture6 {
    uint32_t GetAppID() override {
        event(8);
        return state==162 ? 1 : 2949320;
    }
};
struct ModernUser final : Fixture5 {
    int8_t BLoggedOn() override {
        event(10);
        return state==165 ? 0 : state==166 ? -1 : 1;
    }
};
static ModernUtils utils011,other_utils;
static ModernUser user023,other_user;
struct ModernClient final : Fixture4 {
    void *GetISteamUtils(int32_t pipe,const char *v) override {
        assert(pipe==33 && !strcmp(v,"SteamUtils011"));
        event(7);
        return state==160 ? nullptr : state==161 ? &other_utils : &utils011;
    }
    void *GetISteamUser(int32_t user,int32_t pipe,const char *v) override {
        assert(user==88 && pipe==33 && !strcmp(v,"SteamUser023"));
        event(9);
        return state==163 ? nullptr : state==164 ? &other_user : &user023;
    }
};
extern "C" void *current_client() {
    static ModernClient client;
    return &client;
}
extern "C" void *current_utils() {
    return state==174 && actions==7 ? &other_utils : &utils011;
}
extern "C" void *current_user() {
    return state==175 && actions==9 ? &other_user : &user023;
}
#endif
struct Current final : Fixture3 {
#ifdef IDECK_LAB_CURRENT_VIEWS
    int8_t BIsSubscribed() override {
        event(11);
        return state==167 ? 0 : state==168 ? -1 : 1;
    }
#endif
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
