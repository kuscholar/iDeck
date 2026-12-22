/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Linux side of the owned Play call only. All objects are resolved inside
 * the guest. Never import a Wine pointer or expose an SDK handle to Wine. */
#define IDECK_DEFINE_GUEST_METHODS 1
#include "PairedMethods.h"
#include <stddef.h>

using UtilsCall = ISteamClient_SteamClient017_GetISteamUtils_params;
using IdCall = ISteamUtils_SteamUtils009_GetAppID_params;
using AppsCall = ISteamClient_SteamClient017_GetISteamApps_params;
using SubCall = ISteamApps_STEAMAPPS_INTERFACE_VERSION008_BIsSubscribed_params;
using Build8 = ISteamApps_STEAMAPPS_INTERFACE_VERSION008_GetAppBuildId_params;
using Build9 = ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params;
static_assert(sizeof(UtilsCall)==28 && offsetof(UtilsCall,pchVersion)==20 &&
              offsetof(UtilsCall,hSteamPipe)==16);
static_assert(offsetof(AppsCall,hSteamUser)==16 && offsetof(AppsCall,hSteamPipe)==20);
static_assert(sizeof(AppsCall)==32 && offsetof(AppsCall,pchVersion)==24);
static_assert(sizeof(IdCall)==12 && sizeof(SubCall)==9);
static_assert(sizeof(Build8)==12 && sizeof(Build9)==12 && offsetof(Build9,_ret)==8);
static_assert(offsetof(Build8,_ret)==8 && offsetof(SubCall,_ret)==8 && offsetof(IdCall,_ret)==8);
static_assert(offsetof(UtilsCall,_ret)==8 && offsetof(AppsCall,_ret)==8);

struct play_rounds;
extern "C" bool ideck_play_still_bound(play_rounds *);
extern "C" unsigned ideck_play_paired(play_rounds *scope, void *client, void *apps9,
                                      int32_t user, int32_t pipe, uint32_t appid,
                                      int32_t expected, uint32_t *out) {
    if (!scope || !client || !apps9 || user<=0 || pipe<=0 || appid!=2949320 ||
        expected<=0 || !out) return 25;

    alignas(8) UtilsCall utils{};
    utils.u_iface=client;
    utils.hSteamPipe=pipe;
    utils.pchVersion="SteamUtils009";
    if (!ideck_play_still_bound(scope)) return 24;
    if (paired::ISteamClient_SteamClient017_GetISteamUtils(&utils) ||
        !utils._ret.handle) return 26;
    alignas(8) IdCall title{};
    title.u_iface=utils._ret;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamUtils_SteamUtils009_GetAppID(&title) || title._ret!=appid) return 26;

    alignas(8) AppsCall apps{};
    apps.u_iface=client;
    apps.hSteamUser=user;
    apps.hSteamPipe=pipe;
    apps.pchVersion="STEAMAPPS_INTERFACE_VERSION008";
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamClient_SteamClient017_GetISteamApps(&apps) || !apps._ret.handle)
        return 27;
    alignas(8) SubCall sub{};
    sub.u_iface=apps._ret;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamApps_STEAMAPPS_INTERFACE_VERSION008_BIsSubscribed(&sub) ||
        sub._ret!=1) return 27;
    alignas(8) Build8 legacy{};
    legacy.u_iface=apps._ret;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamApps_STEAMAPPS_INTERFACE_VERSION008_GetAppBuildId(&legacy) ||
        legacy._ret!=expected) return 28;

    alignas(8) Build9 current{};
    current.u_iface=apps9;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(&current) ||
        current._ret!=expected) return 30;
    if (!ideck_play_still_bound(scope)) return 29;
    *out=(uint32_t)current._ret;
    return 0;
}
