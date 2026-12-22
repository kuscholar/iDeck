/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Offline cross-compile control. Supply the private pinned compatibility
 * headers and Madeira Wine headers. Never link into a game or client. */
#include "steamclient_private.h"
#include "PlayAppsMethod.h"

#if !defined(_WIN64) || !defined(__x86_64__)
#error This contract covers Wine x64 only
#endif

/* The Unix side receives packed x64 blocks. Its local Wine adapter must
 * bound and copy pointees before handing typed values to the guest. */
typedef struct steamclient_init_params init_args;
typedef struct steamclient_CreateInterface_params factory_args;
_Static_assert(unix_steamclient_init == 0 && sizeof(init_args) == 26 &&
               offsetof(init_args, g_tmppath) == 0 &&
               offsetof(init_args, steam_app_id) == 8 &&
               offsetof(init_args, steam_app_id_unset) == 16 &&
               offsetof(init_args, ignore_child_processes) == 17 &&
               offsetof(init_args, ignore_child_processes_unset) == 25, "init ABI");
_Static_assert(unix_steamclient_CreateInterface == 4 && sizeof(factory_args) == 24 &&
               offsetof(factory_args, _ret.handle) == 0 &&
               offsetof(factory_args, name) == 8 &&
               offsetof(factory_args, return_code) == 16, "factory ABI");

typedef struct ISteamClient_SteamClient023_CreateSteamPipe_params pipe_args;
_Static_assert(unix_ISteamClient_SteamClient023_CreateSteamPipe == 3457 &&
               sizeof(pipe_args) == 12 && offsetof(pipe_args, u_iface.handle) == 0 &&
               offsetof(pipe_args, _ret) == 8, "pipe ABI");

typedef struct steamclient_Steam_BGetCallback_params poll_args;
typedef struct steamclient_callback_message_receive_params receive_args;
typedef struct steamclient_Steam_FreeLastCallback_params free_args;
_Static_assert(sizeof(u_CallbackMsg_t)==24 && offsetof(u_CallbackMsg_t,m_hSteamUser)==0 &&
               offsetof(u_CallbackMsg_t,m_iCallback)==4 && offsetof(u_CallbackMsg_t,m_pubParam)==8 &&
               offsetof(u_CallbackMsg_t,m_cubParam)==16, "callback header ABI");
_Static_assert(unix_steamclient_Steam_BGetCallback==6 && sizeof(poll_args)==29 &&
               offsetof(poll_args,pipe)==1 && offsetof(poll_args,cookie)==5 &&
               offsetof(poll_args,w_msg)==13 && offsetof(poll_args,ignored)==21, "poll ABI");
_Static_assert(unix_steamclient_callback_message_receive==7 && sizeof(receive_args)==16 &&
               offsetof(receive_args,w_msg)==8, "receive ABI");
_Static_assert(unix_steamclient_Steam_FreeLastCallback==8 && sizeof(free_args)==5 &&
               offsetof(free_args,pipe)==1, "release ABI");

/* Only layout checks. These method numbers belong to the pinned upstream
 * PE and must never index the Lab's private six-round service. */
#define CHECK_PAIR(name, id, bytes) \
    _Static_assert(unix_##name == (id) && sizeof(struct name##_params) == (bytes) && \
                   offsetof(struct name##_params, u_iface.handle) == 0 && \
                   offsetof(struct name##_params, _ret) == 8, #name)
CHECK_PAIR(ISteamClient_SteamClient017_GetISteamUtils, 3266, 28);
CHECK_PAIR(ISteamUtils_SteamUtils009_GetAppID, 6452, 12);
CHECK_PAIR(ISteamClient_SteamClient017_GetISteamApps, 3272, 32);
CHECK_PAIR(ISteamApps_STEAMAPPS_INTERFACE_VERSION008_BIsSubscribed, 118, 9);
CHECK_PAIR(ISteamApps_STEAMAPPS_INTERFACE_VERSION008_GetAppBuildId, 141, 12);
#undef CHECK_PAIR
_Static_assert(offsetof(struct ISteamClient_SteamClient017_GetISteamUtils_params, hSteamPipe)==16 &&
               offsetof(struct ISteamClient_SteamClient017_GetISteamUtils_params, pchVersion)==20 &&
               offsetof(struct ISteamClient_SteamClient017_GetISteamApps_params, hSteamUser)==16 &&
               offsetof(struct ISteamClient_SteamClient017_GetISteamApps_params, hSteamPipe)==20 &&
               offsetof(struct ISteamClient_SteamClient017_GetISteamApps_params, pchVersion)==24,
               "SteamClient017 packed arguments");
typedef struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params build_args;
_Static_assert(unix_ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId ==
               IDECK_APPS009_BUILD_CODE, "method changed");
_Static_assert(sizeof(build_args) == IDECK_APPS009_BUILD_BYTES &&
               offsetof(build_args, u_iface.handle) == 0 &&
               sizeof(((build_args *)0)->u_iface.handle) == 8 &&
               offsetof(build_args, _ret) == 8 &&
               _Generic(((build_args *)0)->_ret, int32_t: 1, default: 0), "layout changed");

#define ENTRY(name) unix_##name, sizeof(struct name##_params)
__attribute__((section(".ideck"), used))
const uint32_t ideck_abi[] = {
    ENTRY(steamclient_init),
    ENTRY(steamclient_CreateInterface),
    ENTRY(ISteamClient_SteamClient023_CreateSteamPipe),
    ENTRY(ISteamClient_SteamClient023_ConnectToGlobalUser),
    ENTRY(ISteamClient_SteamClient023_GetISteamApps),
    ENTRY(ISteamClient_SteamClient023_GetISteamUser),
    ENTRY(ISteamClient_SteamClient023_GetISteamUtils),
    ENTRY(ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId),
    ENTRY(ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed),
    ENTRY(ISteamUser_SteamUser023_BLoggedOn),
    ENTRY(ISteamUtils_SteamUtils011_GetAppID),
    ENTRY(steamclient_Steam_BGetCallback),
    ENTRY(steamclient_Steam_GetAPICallResult),
    ENTRY(steamclient_Steam_FreeLastCallback),
    ENTRY(ISteamClient_SteamClient023_ReleaseUser),
    ENTRY(ISteamClient_SteamClient023_BReleaseSteamPipe)
};
#undef ENTRY

bool check_apps_method(struct ideck_apps_binding *binding, build_args *args,
                       ideck_apps_exchange send) {
    return ideck_apps_method(binding, GetCurrentThreadId(),
                             unix_ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId,
                             args, sizeof *args, send);
}
