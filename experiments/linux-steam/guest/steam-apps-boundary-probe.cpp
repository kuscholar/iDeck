/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdint.h>

extern "C" void *dlopen(const char *, int);
extern "C" void *dlsym(void *, const char *);
extern "C" int dlclose(void *);
extern "C" int dprintf(int, const char *, ...);

using SteamPipe = int;
using SteamUser = int;
enum EAccountType : int;
struct SteamIPAddress_t;
class ISteamGameServer;
class ISteamFriends;
class ISteamUtils;
class ISteamMatchmaking;
class ISteamMatchmakingServers;
class ISteamUserStats;
class ISteamGameServerStats;

class ISteamUser {
public:
    virtual SteamUser GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0;
};

class ISteamApps {
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char *GetCurrentGameLanguage() = 0;
    virtual const char *GetAvailableGameLanguages() = 0;
    virtual bool BIsSubscribedApp(uint32_t app) = 0;
};

// Prefix from Valve's SteamClient023 layout. Use only the public global-user
// pipe, user and app-query methods in the original guest process.
class ISteamClient {
public:
    virtual SteamPipe CreateSteamPipe() = 0;
    virtual bool BReleaseSteamPipe(SteamPipe) = 0;
    virtual SteamUser ConnectToGlobalUser(SteamPipe) = 0;
    virtual SteamUser CreateLocalUser(SteamPipe *, EAccountType) = 0;
    virtual void ReleaseUser(SteamPipe, SteamUser) = 0;
    virtual ISteamUser *GetISteamUser(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamGameServer *GetISteamGameServer(SteamUser, SteamPipe, const char *) = 0;
    virtual void SetLocalIPBinding(const SteamIPAddress_t &, uint16_t) = 0;
    virtual ISteamFriends *GetISteamFriends(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamUtils *GetISteamUtils(SteamPipe, const char *) = 0;
    virtual ISteamMatchmaking *GetISteamMatchmaking(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamMatchmakingServers *GetISteamMatchmakingServers(SteamUser, SteamPipe, const char *) = 0;
    virtual void *GetISteamGenericInterface(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamUserStats *GetISteamUserStats(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamGameServerStats *GetISteamGameServerStats(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamApps *GetISteamApps(SteamUser, SteamPipe, const char *) = 0;
};

int main(int argc, char **argv) {
    constexpr uint32_t ratatan = 2949320;
    constexpr int rtld_now = 2;
    if (argc != 2) return 2;
    void *library = dlopen(argv[1], rtld_now);
    if (!library) return 3;

    using Factory = void *(*)(const char *, int *);
    const auto factory = reinterpret_cast<Factory>(dlsym(library, "CreateInterface"));
    int status = -1;
    auto *client = factory ? static_cast<ISteamClient *>(factory("SteamClient023", &status)) : nullptr;
    if (!client || status != 0) {
        dlclose(library);
        return 4;
    }

    const SteamPipe pipe = client->CreateSteamPipe();
    const SteamUser handle = pipe ? client->ConnectToGlobalUser(pipe) : 0;
    auto *user = handle ? client->GetISteamUser(handle, pipe, "SteamUser023") : nullptr;
    const bool logged_on = user && user->BLoggedOn();
    // Deliberately stop the control at signed-out users.
    auto *apps = user && !logged_on ?
        client->GetISteamApps(handle, pipe, "STEAMAPPS_INTERFACE_VERSION008") : nullptr;
    const bool apps009 = apps &&
        client->GetISteamApps(handle, pipe, "STEAMAPPS_INTERFACE_VERSION009");
    const bool unknown_refused = apps &&
        !client->GetISteamApps(handle, pipe, "STEAMAPPS_INTERFACE_VERSION999");
    const bool subscribed = apps && apps->BIsSubscribedApp(ratatan);

    if (handle) client->ReleaseUser(pipe, handle);
    const bool released = pipe && client->BReleaseSteamPipe(pipe);
    if (dlclose(library) != 0 || (pipe && !released)) return 5;
    if (dprintf(3, "pipe=%d user_interface=%d logged_on=%d apps_interface=%d apps009_interface=%d "
                  "unknown_version_refused=%d subscription_queried=%d subscribed=%d pipe_released=%d\n",
                pipe != 0, user != nullptr, logged_on, apps != nullptr, apps009,
                unknown_refused, apps != nullptr, subscribed, released) < 0) return 6;
    return logged_on ? 7 : 0;
}
