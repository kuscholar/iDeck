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

#ifdef IDECK_LAB_CURRENT_VIEWS
/* Invoke these versioned methods in the Linux owner, never through
 * the narrower Wine dispatch table. No handle or owner data leaves
 * the Linux process. Compare the pointers against its flat SDK first. */
using CurrentUtils = ISteamClient_SteamClient023_GetISteamUtils_params;
using CurrentUser = ISteamClient_SteamClient023_GetISteamUser_params;
using CurrentID = ISteamUtils_SteamUtils011_GetAppID_params;
using Online = ISteamUser_SteamUser023_BLoggedOn_params;
using CurrentSub = ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed_params;
static_assert(sizeof(CurrentUtils)==28 && offsetof(CurrentUtils,pchVersion)==20);
static_assert(sizeof(CurrentUser)==32 && offsetof(CurrentUser,hSteamUser)==16 &&
              offsetof(CurrentUser,hSteamPipe)==20 && offsetof(CurrentUser,pchVersion)==24);
static_assert(sizeof(CurrentID)==12 && offsetof(CurrentID,_ret)==8);
static_assert(sizeof(Online)==9 && offsetof(Online,_ret)==8);
static_assert(sizeof(CurrentSub)==9 && offsetof(CurrentSub,_ret)==8);
extern "C" unsigned ideck_play_current(play_rounds *scope,void *client,void *utils,void *user,
                                       void *apps,int32_t u,int32_t pipe,uint32_t appid,uint32_t *out) {
    if (!scope || !client || !utils || !user || !apps || !out ||
        u<=0 || pipe<=0 || appid!=2949320) return 25;
    alignas(8) CurrentUtils get_utils{};
    get_utils.u_iface=client;
    get_utils.hSteamPipe=pipe;
    get_utils.pchVersion="SteamUtils011";
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamClient_SteamClient023_GetISteamUtils(&get_utils) ||
        static_cast<void *>(get_utils._ret)!=utils) return 26;
    alignas(8) CurrentID id{};
    id.u_iface=get_utils._ret;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamUtils_SteamUtils011_GetAppID(&id) || id._ret!=appid) return 26;
    alignas(8) CurrentUser get_user{};
    get_user.u_iface=client;
    get_user.hSteamUser=u;
    get_user.hSteamPipe=pipe;
    get_user.pchVersion="SteamUser023";
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamClient_SteamClient023_GetISteamUser(&get_user) ||
        static_cast<void *>(get_user._ret)!=user) return 31;
    alignas(8) Online online{};
    online.u_iface=get_user._ret;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamUser_SteamUser023_BLoggedOn(&online) || online._ret!=1) return 31;
    alignas(8) CurrentSub sub{};
    sub.u_iface=apps;
    if (!ideck_play_still_bound(scope)) return 29;
    if (paired::ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed(&sub) || sub._ret!=1) return 27;
    if (!ideck_play_still_bound(scope)) return 29;
    *out=static_cast<uint32_t>(sub._ret);
    return 0;
}
#endif
