/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdbool.h>
#include <stddef.h>

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);
extern char *getenv(const char *);
extern char *strcasestr(const char *, const char *);
extern int access(const char *, int);
extern int dprintf(int, const char *, ...);

typedef char SteamErrorMessage[1024];

int main(int argc, char **argv) {
    // This diagnostic deliberately has no game-launch context.
    if (argc != 2 || getenv("SteamAppId") || getenv("SteamGameId") ||
        getenv("SteamOverlayGameId") || getenv("SteamVirtualGameId") ||
        getenv("STEAM_COMPAT_APP_ID") || access("steam_appid.txt", 0) == 0 ||
        access("/ideck-diagnostics/steam_appid.txt", 0) == 0) return 2;

    void *library = dlopen(argv[1], 2);
    if (!library) return 3;
    bool (*is_running)(void) = (bool (*)(void))dlsym(library, "SteamAPI_IsSteamRunning");
    int (*initialize)(SteamErrorMessage *) =
        (int (*)(SteamErrorMessage *))dlsym(library, "SteamAPI_InitFlat");
    void (*shutdown)(void) = (void (*)(void))dlsym(library, "SteamAPI_Shutdown");
    const bool has_accessor = dlsym(library, "SteamAPI_SteamNetworkingMessages_SteamAPI_v002") != NULL;
    if (!is_running || !initialize || !shutdown || !has_accessor) {
        dlclose(library);
        return 4;
    }

    const bool running = is_running();
    SteamErrorMessage message = {0};
    const int result = initialize(&message);
    message[sizeof message - 1] = '\0';
    const bool needs_app_id = strcasestr(message, "app id") != NULL ||
                              strcasestr(message, "appid") != NULL;
    const bool no_client = strcasestr(message, "steam client is not running") != NULL ||
                           strcasestr(message, "no steam client") != NULL;
    const bool loader_error = strcasestr(message, "steamclient.so") != NULL;
    // Accessor calls belong to an authorized game's initialized context.
    // Even an unexpected initialization success in this control is shut down.
    if (result == 0) shutdown();
    const bool closed = dlclose(library) == 0;
    const int wrote = dprintf(3, "running=%d init=%d mentions_app_id=%d reports_no_client=%d "
                               "mentions_client_library=%d networking_accessor_export=1 "
                               "networking_accessor_called=0 sdk_closed=%d\n",
                               running, result, needs_app_id, no_client, loader_error, closed);
    return closed && wrote >= 0 && result >= 1 && result <= 3 ? 0 : 5;
}
