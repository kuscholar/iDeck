/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Linux guest only. The private build extracts the exact upstream declarations.
 * Borrow the caller's dedicated pipe, never the client's original SDK pipe.
 * Only compare the observed build number. Do not publish an interface or
 * populate a Windows registry from these results. */
#include "Client017ABI.h"

extern "C" unsigned ideck_play_check_017(void *object, int32_t user, int32_t pipe,
                                         uint32_t appid, int32_t expected) {
    if (!object || user<=0 || pipe<=0 || appid!=2949320 || expected<=0) return 25;
    auto *client=static_cast<u_ISteamClient_SteamClient017 *>(object);
    auto *utils=static_cast<u_ISteamUtils_SteamUtils009 *>(
        client->GetISteamUtils(pipe,"SteamUtils009"));
    if (!utils || utils->GetAppID()!=appid) return 26;
    auto *apps=static_cast<u_ISteamApps_STEAMAPPS_INTERFACE_VERSION008 *>(
        client->GetISteamApps(user,pipe,"STEAMAPPS_INTERFACE_VERSION008"));
    if (!apps || apps->BIsSubscribed()!=1) return 27;
    return apps->GetAppBuildId()==expected ? 0 : 28;
}
