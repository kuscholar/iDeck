/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private x64 caller only. The upstream entry sites have internal linkage.
 * Linux owns every Steam object. The local result refers to the lifetime
 * of this one probe, with no client vtable, exports or SDK registration. */
#ifndef IDECK_LAB_FACTORY_CALLS
#error The entry sites require the split factory protocol
#endif
#ifdef _WIN32
#include <winsock2.h>
#else
#pragma push_macro("GetEnvironmentVariableW")
#include "entry-host.h"
#endif
#define IDECK_ENTRY_TYPES
#include "PrivateEntry.inc"
#undef IDECK_ENTRY_TYPES

_Static_assert(sizeof(struct steamclient_init_params)==26,"x64 init");
_Static_assert(sizeof(struct steamclient_CreateInterface_params)==24,"x64 factory");
_Static_assert(sizeof(struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params)
                ==IDECK_APPS009_BUILD_BYTES,"x64 Apps009");
static const char entry_name[]="SteamClient023";
static int entry_rc=-1;
static char temp_path_buffer[4096];
static BOOL wsa_initialized;
static int entry_socket_error;
static struct {
    DWORD owner;
    unsigned next;
    struct ideck_apps_binding apps;
} entry;

static bool entry_round(unsigned step) {
    if (entry.next!=step || !entry.owner || entry.owner!=GetCurrentThreadId()) return false;
    entry.next=0;
    uint32_t title=0;
    if (exchange(step,&title) || title!=2949320 || entry.next ||
        entry.owner!=GetCurrentThreadId()) return false;
    entry.next=step+1;
    return true;
}
/* These functions can only be called with the private upstream stack
 * blocks included below. No externally supplied address is accepted. */
static int entry_steamclient_init(const struct steamclient_init_params *p) {
    if (p->g_tmppath!=temp_path_buffer || p->steam_app_id_unset ||
        !p->steam_app_id || p->ignore_child_processes || p->ignore_child_processes_unset!=1)
        return 1;
    for (unsigned i=0;i<sizeof "2949320";i++)
        if (p->steam_app_id[i]!="2949320"[i]) return 1;
    return !entry_round(IDECK_OPEN);
}
static int entry_steamclient_CreateInterface(struct steamclient_CreateInterface_params *p) {
    if (entry_socket_error || !wsa_initialized || p->_ret.handle || p->name!=entry_name ||
        p->return_code!=&entry_rc || entry_rc!=-1 || !entry_round(IDECK_FACTORY))
        return 1;
    /* Only the checked Linux factory round can issue this local reference. */
    p->_ret.handle=(uintptr_t)&entry;
    return 0;
}
static void *entry_view(const char *name,struct u_iface view) {
    return name==entry_name && view.handle==(uintptr_t)&entry &&
        entry.next==IDECK_CREATE && entry.owner==GetCurrentThreadId() ? &entry : NULL;
}
struct w_iface { void *vtable; struct u_iface u_iface; };
static int entry_ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(
        struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params *p) {
    return !ideck_apps_method(&entry.apps,GetCurrentThreadId(),IDECK_APPS009_BUILD_CODE,
                              p,sizeof *p,exchange);
}

#define STEAMCLIENT_CALL(method,block) entry_##method(block)
#define create_win_interface entry_view
#define TRACE(...) ((void)0)
#define WSAStartup(version,data) (entry_socket_error=(WSAStartup)(version,data))
#include "PrivateEntry.inc"
#undef WSAStartup
#undef TRACE
#undef create_win_interface
#undef STEAMCLIENT_CALL

static unsigned entry_probe(void) {
    /* A truncated environment value would otherwise look absent. */
    if (GetEnvironmentVariableW(u"IgnoreChildProcesses",NULL,0)) return 73;
    entry.next=IDECK_OPEN;
    if (CreateInterface(entry_name,&entry_rc)!=&entry || !entry_round(IDECK_CREATE))
        return 73;
    entry.next=0;
    if (!ideck_apps_connect(&entry.apps,entry.owner,"STEAMAPPS_INTERFACE_VERSION009",exchange))
        return 70;
    struct w_iface reader={.u_iface={.handle=entry.apps.local_view}};
    int32_t build=winISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId(&reader);
    if (build<=0) return 72;
    int saved=lab_sdk_observe((uint32_t)build);
    if (!ideck_apps_close(&entry.apps,GetCurrentThreadId(),exchange)) return 71;
    return saved ? 0 : 72;
}
static unsigned entry_run(void) {
    if (entry.owner || !(entry.owner=GetCurrentThreadId())) return 73;
    unsigned rc=entry_probe();
    entry.next=0;
    ideck_apps_revoke(&entry.apps);
    if (wsa_initialized && !entry_socket_error && WSACleanup() && !rc) rc=74;
    return rc;
}
#ifndef _WIN32
#undef WCHAR
#pragma pop_macro("GetEnvironmentVariableW")
#endif
