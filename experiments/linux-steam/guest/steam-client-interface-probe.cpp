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
class ISteamUser {
public:
    virtual SteamUser GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0;
};
class ISteamGameServer;
class ISteamFriends;
class ISteamUtils;
class ISteamMatchmaking;
class ISteamMatchmakingServers;
class ISteamUserStats;
class ISteamGameServerStats;
class ISteamApps;
class ISteamNetworking;
class ISteamRemoteStorage;
class ISteamScreenshots;
class ISteamHTTP;
class ISteamController;
class ISteamUGC;
class ISteamMusic;
class ISteamHTMLSurface;
class ISteamInventory;
class ISteamVideo;
class ISteamParentalSettings;
class ISteamInput;
class ISteamParties;
class ISteamRemotePlay;
using SteamAPIWarningMessageHook = void (*)(int, const char *);
using SteamAPICheckCallbackRegistered = uint32_t (*)(int);

// SteamClient023 slot order from Valve's pinned SDK 1.65 declaration.
// Unused slots are declared to keep the typed lookup calls in their ABI positions.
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
    virtual ISteamNetworking *GetISteamNetworking(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamRemoteStorage *GetISteamRemoteStorage(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamScreenshots *GetISteamScreenshots(SteamUser, SteamPipe, const char *) = 0;
    virtual void RunFrame() = 0;
    virtual uint32_t GetIPCCallCount() = 0;
    virtual void SetWarningMessageHook(SteamAPIWarningMessageHook) = 0;
    virtual bool BShutdownIfAllPipesClosed() = 0;
    virtual ISteamHTTP *GetISteamHTTP(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamController *GetISteamController(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamUGC *GetISteamUGC(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamMusic *GetISteamMusic(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamHTMLSurface *GetISteamHTMLSurface(SteamUser, SteamPipe, const char *) = 0;
    virtual void DEPRECATED_Set_SteamAPI_CPostAPIResultInProcess(void (*)()) = 0;
    virtual void DEPRECATED_Remove_SteamAPI_CPostAPIResultInProcess(void (*)()) = 0;
    virtual void Set_SteamAPI_CCheckCallbackRegisteredInProcess(SteamAPICheckCallbackRegistered) = 0;
    virtual ISteamInventory *GetISteamInventory(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamVideo *GetISteamVideo(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamParentalSettings *GetISteamParentalSettings(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamInput *GetISteamInput(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamParties *GetISteamParties(SteamUser, SteamPipe, const char *) = 0;
    virtual ISteamRemotePlay *GetISteamRemotePlay(SteamUser, SteamPipe, const char *) = 0;
};

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    void *library = dlopen(argv[1], 2);
    if (!library) return 3;
    using Factory = void *(*)(const char *, int *);
    auto factory = reinterpret_cast<Factory>(dlsym(library, "CreateInterface"));
    int status = -1;
    auto *client = factory ? static_cast<ISteamClient *>(factory("SteamClient023", &status)) : nullptr;
    if (!client || status != 0) {
        dlclose(library);
        return 4;
    }
    const SteamPipe pipe = client->CreateSteamPipe();
    if (!pipe) {
        const bool wrote = dprintf(3, "pipe_present=0\n") >= 0;
        const bool closed = dlclose(library) == 0;
        return wrote && closed ? 0 : 5;
    }
    const SteamUser user = client->ConnectToGlobalUser(pipe);
    auto *active = user ? client->GetISteamUser(user, pipe, "SteamUser023") : nullptr;
    const bool signed_in = active && active->BLoggedOn();
    bool wrote = dprintf(3, "pipe_present=1 user_interface=%d logged_on=%d\n",
                         active != nullptr, signed_in) >= 0;
    bool refused_unknown = false;
    if (active && !signed_in) {
        struct Lookup { const char *name; const void *typed; bool has_typed_getter = true; };
        const Lookup queries[] = {
            {"SteamUser023", active},
            {"SteamUtils011", client->GetISteamUtils(pipe, "SteamUtils011")},
            {"SteamFriends018", client->GetISteamFriends(user, pipe, "SteamFriends018")},
            {"SteamInput007", client->GetISteamInput(user, pipe, "SteamInput007")},
            {"SteamMatchMaking009", client->GetISteamMatchmaking(user, pipe, "SteamMatchMaking009")},
            {"SteamMatchMakingServers003", client->GetISteamMatchmakingServers(user, pipe, "SteamMatchMakingServers003")},
            {"SteamNetworkingMessages002", nullptr, false},
            {"SteamNetworkingSockets013", nullptr, false},
            {"SteamNetworkingUtils004", nullptr, false},
            {"SteamNetworking006", client->GetISteamNetworking(user, pipe, "SteamNetworking006")},
            {"SteamParties002", client->GetISteamParties(user, pipe, "SteamParties002")},
            {"STEAMAPPS_INTERFACE_VERSION009", client->GetISteamApps(user, pipe, "STEAMAPPS_INTERFACE_VERSION009")},
            {"STEAMHTTP_INTERFACE_VERSION003", client->GetISteamHTTP(user, pipe, "STEAMHTTP_INTERFACE_VERSION003")},
            {"STEAMMUSIC_INTERFACE_VERSION001", client->GetISteamMusic(user, pipe, "STEAMMUSIC_INTERFACE_VERSION001")},
            {"STEAMPARENTALSETTINGS_INTERFACE_VERSION001", client->GetISteamParentalSettings(user, pipe, "STEAMPARENTALSETTINGS_INTERFACE_VERSION001")},
            {"STEAMREMOTEPLAY_INTERFACE_VERSION004", client->GetISteamRemotePlay(user, pipe, "STEAMREMOTEPLAY_INTERFACE_VERSION004")},
            {"STEAMREMOTESTORAGE_INTERFACE_VERSION016", client->GetISteamRemoteStorage(user, pipe, "STEAMREMOTESTORAGE_INTERFACE_VERSION016")},
            {"STEAMSCREENSHOTS_INTERFACE_VERSION003", client->GetISteamScreenshots(user, pipe, "STEAMSCREENSHOTS_INTERFACE_VERSION003")},
            {"STEAMUGC_INTERFACE_VERSION021", client->GetISteamUGC(user, pipe, "STEAMUGC_INTERFACE_VERSION021")},
            {"STEAMUSERSTATS_INTERFACE_VERSION013", client->GetISteamUserStats(user, pipe, "STEAMUSERSTATS_INTERFACE_VERSION013")},
        };
        for (const auto &entry : queries) {
            const void *generic = client->GetISteamGenericInterface(user, pipe, entry.name);
            const bool matches = entry.typed && generic && entry.typed == generic;
            const char *typed = !entry.has_typed_getter ? "na" : entry.typed ? "1" : "0";
            const int written = dprintf(3, "interface=%s typed=%s generic=%d same_object=%d\n",
                                        entry.name, typed, generic != nullptr, matches);
            wrote = wrote && written >= 0;
        }
        constexpr char unknown[] = "STEAMAPPS_INTERFACE_VERSION999";
        refused_unknown = !client->GetISteamApps(user, pipe, unknown) &&
                          !client->GetISteamGenericInterface(user, pipe, unknown);
    }
    if (user) client->ReleaseUser(pipe, user);
    const bool released = client->BReleaseSteamPipe(pipe);
    const bool closed = dlclose(library) == 0;
    const int terminal = dprintf(3, "unknown_refused=%d pipe_released=%d library_closed=%d\n",
                                 refused_unknown, released, closed);
    return active && !signed_in && wrote && refused_unknown && released && closed && terminal >= 0 ? 0 : 6;
}
