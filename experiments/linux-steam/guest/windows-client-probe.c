/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Opt-in diagnostic executable. Only use with the matching Wine mapper
 * and the exact verified upstream DLL in a new owned attempt directory. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdbool.h>
#if !defined(_M_X64) || !defined(IDECK_LAB_CLIENT_UNIX) || !defined(IDECK_LAB_GLOBAL_PIPE)
#error Requires the private x64 Wine client and retained global user
#endif
#include "WindowsWineDispatch.inc"
#include "WindowsClientView.inc"

static unsigned run_client(void) {
    WCHAR path[128], found[128], app[16];
    static const WCHAR root[]=L"C:\\iDeckLab\\";
    static const WCHAR dll[]=L"\\lsteamclient.dll";
    if (GetEnvironmentVariableW(L"SteamAppId",app,16)!=7 || !equals(app,L"2949320") ||
        GetEnvironmentVariableW(L"SteamGameId",app,16)!=7 || !equals(app,L"2949320")) return 10;
    DWORD len=GetCurrentDirectoryW(128,path);
    if (len!=sizeof root/sizeof root[0]-1+36) return 73;
    for (unsigned i=0;i<sizeof root/sizeof root[0]-1;++i)
        if (path[i]!=root[i]) return 73;
    for (unsigned i=0;i<36;++i) {
        WCHAR c=path[len-36+i];
        if (i==8 || i==13 || i==18 || i==23) {
            if (c!='-') return 74;
        } else if (!(c>='0' && c<='9') && !(c>='a' && c<='f')) return 74;
    }
    __builtin_memcpy(path+len,dll,sizeof dll);
    if (GetModuleHandleW(dll+1)) return 75;
    HMODULE module=LoadLibraryExW(path,NULL,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return 76;
    unsigned status=77;
    DWORD n=GetModuleFileNameW(module,found,128);
    if (n && n<128 && equals(found,path)) {
        client_factory_fn factory=(client_factory_fn)GetProcAddress(module,"CreateInterface");
        known_interface_fn known=NULL;
#ifdef IDECK_LAB_KNOWN_INTERFACE
        known=(known_interface_fn)GetProcAddress(module,"Steam_IsKnownInterface");
#endif
        status=probe_client(factory,lab_sdk_observe,known);
    }
    return FreeLibrary(module) ? status : 78;
}

void mainCRTStartup(void) {
    ExitProcess(run_client());
}
