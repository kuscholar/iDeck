/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "Client017ABI.h"
#include "Client017Fixtures.h"
#include <cassert>
#include <cstring>
extern "C" void change_owner();
static unsigned state,reads,actions;
struct Utils final : Fixture1 {
    uint32_t GetAppID() override {
        assert(++actions==2);
        return state==103 ? 1 : 2949320;
    }
};
struct Apps final : Fixture2 {
    int8_t BIsSubscribed() override {
        assert(++actions==4);
        return state==105 ? 0 : state==106 ? -1 : 1;
    }
    int32_t GetAppBuildId() override {
        assert(++actions==5);
        if (state==110) change_owner();
        return state==107 ? -1 : state==108 ? 123 : 8675309;
    }
};
struct Client final : Fixture0 {
    Utils utils;
    Apps apps;
    void *GetISteamUtils(int32_t pipe,const char *v) override {
        assert(pipe==33 && !strcmp(v,"SteamUtils009") && ++actions==1);
        return state==102 ? nullptr : &utils;
    }
    void *GetISteamApps(int32_t user,int32_t pipe,const char *v) override {
        assert(user==88 && pipe==33 && !strcmp(v,"STEAMAPPS_INTERFACE_VERSION008") &&
               ++actions==3);
        return state==104 ? nullptr : &apps;
    }
};
extern "C" void reset_017() { actions=reads=0; }
extern "C" unsigned calls_017() { return actions; }
extern "C" void *test_client017(unsigned mode) {
    static Client original,replacement;
    state=mode;
    ++reads;
    if ((state==101 && reads==2) || (state==109 && reads==3)) return &replacement;
    return &original;
}
