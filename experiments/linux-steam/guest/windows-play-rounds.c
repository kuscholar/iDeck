/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "PlayClientViews.h"

#include "PlayRounds.h"

#ifdef IDECK_LAB_WINE_ROUND_TABLE
#include "WindowsWineDispatch.inc"
#endif

/* Exercise the real Linux SDK from one owned x64 process. Nothing here
 * registers as a Steam client or implements a replacement game API. */
#ifdef IDECK_LAB_PE_ENTRY
#define ENTRY_FILE CreateFileA
#define ENTRY_MOVE MoveFileA
#else
#define ENTRY_FILE CreateFileW
#define ENTRY_MOVE MoveFileW
#endif
static unsigned exchange(unsigned step, uint32_t *out) {
#ifdef IDECK_LAB_PE_ENTRY
    /* Only fixed ASCII basenames in the owned transaction directory.
     * Preserve wide character checks on user, SDK and installation paths. */
    static const char temps[IDECK_ROUNDS][15]={"x64-init.tmp","x64-view.tmp",
        "x64-query.tmp","x64-stats.tmp","x64-result.tmp","x64-close.tmp"};
    static const char queries[IDECK_ROUNDS][15]={"x64-init.bin","x64-view.bin",
        "x64-query.bin","x64-stats.bin","x64-result.bin","x64-close.bin"};
    static const char replies[IDECK_ROUNDS][17]={"linux-init.bin","linux-view.bin",
        "linux-reply.bin","linux-stats.bin","linux-result.bin","linux-close.bin"};
#elif defined(IDECK_LAB_FACTORY_CALLS)
    static const WCHAR temps[IDECK_ROUNDS][15]={L"x64-init.tmp",L"x64-view.tmp",
        L"x64-query.tmp",L"x64-stats.tmp",L"x64-result.tmp",L"x64-close.tmp"};
    static const WCHAR queries[IDECK_ROUNDS][15]={L"x64-init.bin",L"x64-view.bin",
        L"x64-query.bin",L"x64-stats.bin",L"x64-result.bin",L"x64-close.bin"};
    static const WCHAR replies[IDECK_ROUNDS][17]={L"linux-init.bin",L"linux-view.bin",
        L"linux-reply.bin",L"linux-stats.bin",L"linux-result.bin",L"linux-close.bin"};
#else
    static const WCHAR *const temps[]={L"x64-query.tmp",L"x64-stats.tmp",L"x64-result.tmp",L"x64-close.tmp"};
    static const WCHAR *const queries[]={L"x64-query.bin",L"x64-stats.bin",L"x64-result.bin",L"x64-close.bin"};
    static const WCHAR *const replies[]={L"linux-reply.bin",L"linux-stats.bin",L"linux-result.bin",L"linux-close.bin"};
#endif
    struct ideck_play_query q={1,step,round_kind(step),2949320}, r={0};
    if (!round_request(&q,step)) return 11;
    unsigned i=step-1;
    HANDLE h=ENTRY_FILE(temps[i],GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (h==INVALID_HANDLE_VALUE) return 12;
    DWORD n=0;
    BOOL ok=WriteFile(h,&q,sizeof q,&n,NULL);
    if (!CloseHandle(h) || !ok || n!=sizeof q || !ENTRY_MOVE(temps[i],queries[i])) return 13;
    for (unsigned j=0;j<500;++j) {
#ifdef IDECK_LAB_WINE_ROUND_TABLE
        unsigned status=pump(step);
        if (status) return status;
#endif
        h=ENTRY_FILE(replies[i],GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        if (h!=INVALID_HANDLE_VALUE) {
            LARGE_INTEGER size;
            ok=GetFileSizeEx(h,&size) && size.QuadPart==sizeof r && ReadFile(h,&r,sizeof r,&n,NULL);
            if (!CloseHandle(h) || !ok || n!=sizeof r || !round_reply(&r,step)) return 14;
            if (!round_success(&r,step)) return 40*step+r.appid;
            *out=r.appid;
            return 0;
        }
        if (GetLastError()!=ERROR_FILE_NOT_FOUND) return 15;
        Sleep(50);
    }
    return 20+step;
}
#undef ENTRY_FILE
#undef ENTRY_MOVE

#ifdef IDECK_LAB_GLOBAL_PIPE
#if !defined(IDECK_LAB_WINE_ROUND_TABLE)
#error Apps009 requires both the original Play pipe and Wine thread gate
#endif
#include "PlayAppsMethod.h"
#ifdef IDECK_LAB_PE_ENTRY
#include "WindowsPlayEntry.inc"
#else
#ifdef IDECK_LAB_FACTORY_CALLS
#include "WindowsFactoryInput.inc"
#endif
/* PE-local entry only. No binding exists until the versioned client
 * factory has produced an Apps009 view on the connected Play pipe. */
bool ideck_windows_apps_method(struct ideck_apps_binding *binding, unsigned code,
                               void *params, size_t bytes) {
    return ideck_apps_method(binding,GetCurrentThreadId(),code,params,bytes,exchange);
}
#endif
#endif

#ifndef IDECK_LAB_GLOBAL_PIPE
/* Lab-only, one borrowed completion. Its payload may be read exactly
 * once. Close asks the Linux owner to release before rechecking Steam. */
struct player_event { uint32_t type, players; bool consumed; };
static unsigned receive_event(struct player_event *event) {
    return exchange(IDECK_STATS,&event->type);
}
static unsigned read_result(struct player_event *event) {
    if (event->type!=IDECK_EVENT_TYPE || event->consumed) return 17;
    unsigned err=exchange(IDECK_RESULT,&event->players);
    event->consumed=!err;
    return err;
}
static unsigned release_event(struct player_event *event, uint32_t *after) {
    if (event->type!=IDECK_EVENT_TYPE || !event->consumed) return 18;
    *event=(struct player_event){0};
    return exchange(IDECK_CLOSE,after);
}

#endif

void mainCRTStartup(void) {
    WCHAR app[16];
    if (GetEnvironmentVariableW(L"SteamAppId",app,16)!=7 ||
        lstrcmpW(app,L"2949320")) ExitProcess(10);
#ifdef IDECK_LAB_WINE_ROUND_TABLE
    unsigned attach=lab_attach();
    if (attach) ExitProcess(attach);
#endif
#if defined(IDECK_LAB_PE_ENTRY)
    ExitProcess(entry_run());
#elif defined(IDECK_LAB_GLOBAL_PIPE)
    /* This calls the versioned Linux views through Wine while the new
     * pipe is live. Never provide an artificial discovery path or PID. */
#ifdef IDECK_LAB_FACTORY_CALLS
    if (!lab_factory_inputs(app)) ExitProcess(73);
#else
    uint32_t value=0;
    unsigned status=exchange(IDECK_OPEN,&value);
    if (status || value!=2949320) ExitProcess(status ? status : 16);
#endif
    struct ideck_apps_binding apps={0};
    if (!ideck_apps_connect(&apps,GetCurrentThreadId(),"STEAMAPPS_INTERFACE_VERSION009",exchange))
        ExitProcess(70);
    /* Only this private caller uses the packed x64 method. The title SDK
     * is still observed independently, without installing a client. */
    unsigned char args[IDECK_APPS009_BUILD_BYTES]={0};
    __builtin_memcpy(args,&apps.local_view,sizeof apps.local_view);
    if (!ideck_windows_apps_method(&apps,IDECK_APPS009_BUILD_CODE,args,sizeof args))
        ExitProcess(72);
    uint32_t build=0;
    __builtin_memcpy(&build,args+sizeof apps.local_view,sizeof build);
    int saved=lab_sdk_observe(build);
    if (!ideck_apps_close(&apps,GetCurrentThreadId(),exchange)) ExitProcess(71);
    if (!saved) ExitProcess(72);
    ExitProcess(0);
#else
    struct player_event event={0};
    uint32_t before=0,after=0;
    unsigned err=exchange(IDECK_OPEN,&before);
    if (!err) err=receive_event(&event);
    if (!err) err=read_result(&event);
    if (!err) err=release_event(&event,&after);
    if (err) ExitProcess(err);
#ifdef IDECK_LAB_WINE_ROUND_TABLE
    if (!lab_sdk_observe()) ExitProcess(69);
#endif
    ExitProcess(before==2949320 && !event.type && after==before ? 0 : 16);
#endif
}
