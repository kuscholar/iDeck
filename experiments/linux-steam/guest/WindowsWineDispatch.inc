/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Owned x64 PE only. Follow Wine libs/winecrt0/unix_lib.c for module
 * lookup. Only the native gate decides which initial thread may call. */
#ifndef IDECK_LAB_CLIENT_UNIX
typedef LONG (WINAPI *lab_query_fn)(HANDLE,void *,int,void *,SIZE_T,SIZE_T *);
typedef LONG (WINAPI *lab_unix_fn)(uint64_t,unsigned,void *);
static uint64_t lab_table;
static lab_unix_fn lab_call;
__declspec(dllexport) unsigned ideck_lab_abi(void) { return 1; }
static unsigned lab_attach(void) {
    HMODULE dll=GetModuleHandleW(L"ntdll.dll"), self=GetModuleHandleW(NULL);
    if (!dll || !self) return 61;
    lab_query_fn query=(lab_query_fn)GetProcAddress(dll,"NtQueryVirtualMemory");
    lab_unix_fn *entry=(lab_unix_fn *)GetProcAddress(dll,"__wine_unix_call_dispatcher");
    if (!query || !entry || !*entry) return 62;
    lab_call=*entry;
    enum { memory_wine_load_unix_lib=1000 };
    LONG rc=query(GetCurrentProcess(),self,memory_wine_load_unix_lib,
                  &lab_table,sizeof lab_table,NULL);
    if (rc || !lab_table) return rc==(LONG)0xc0000022 ? 63:64;
    return 0;
}
static unsigned pump(unsigned step) {
    if (!lab_table || !lab_call || !step || step>IDECK_ROUNDS) return 65;
    LONG rc=lab_call(lab_table,step-1,NULL);
    if (rc==0 || rc==0x103) return 0;
    if (rc==(LONG)0xc00000bb) return 66;
    if (rc==(LONG)0xc0000022) return 67;
    return 68;
}
#else
__declspec(dllexport) unsigned ideck_lab_abi(void) { return 1; }
#endif
#define DIR L"C:\\SteamLibrary\\steamapps\\common\\Ratatan"
#define DLL DIR L"\\game_Data\\Plugins\\x86_64\\steam_api64.dll"
struct sample { uint32_t magic, version, stage, status, loader_error, appid; };
static struct sample s={0x31445749,1,0,1,0,0};
static int equals(const WCHAR *a,const WCHAR *b) {
    while (*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static HMODULE loaded;
static uint32_t category;
/* Classify SteamErrMsg locally. No paths, account text or identifiers leave the call. */
static int contains(const char *message,const char *pattern) {
    for (size_t i=0;i<1024 && message[i];++i) {
        size_t j=0;
        while (pattern[j] && i+j<1024 && message[i+j]==pattern[j]) ++j;
        if (!pattern[j]) return 1;
    }
    return 0;
}
static uint32_t classify(const char *message) {
    if (contains(message,"determine Steam client install directory")) return 1;
    if (contains(message,"Failed to load module")) return 2;
    if (contains(message,"create IPC pipe")) return 3;
    if (contains(message,"ConnectToGlobalUser failed")) return 4;
    if (contains(message,"CreateLocalUser failed")) return 5;
    return *message ? 6 : 7;
}
static int check(void) {
    WCHAR buf[512];
    s.stage=1;
    if (GetEnvironmentVariableW(L"SteamAppId",buf,512)!=7 || !equals(buf,L"2949320")) return 10;
    if (GetEnvironmentVariableW(L"SteamGameId",buf,512)!=7 || !equals(buf,L"2949320")) return 11;
    if (GetFileAttributesW(DIR L"\\game.exe")==INVALID_FILE_ATTRIBUTES) {s.loader_error=GetLastError();return 12;}
    if (GetFileAttributesW(DLL)==INVALID_FILE_ATTRIBUTES) {s.loader_error=GetLastError();return 13;}
    s.stage=2;
    HMODULE lib=LoadLibraryExW(DLL,NULL,LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!lib) {s.loader_error=GetLastError();return 20;}
    s.stage=3;
    loaded=lib;
    if (!GetModuleFileNameW(lib,buf,512) || !equals(buf,DLL)) return 30;
    typedef int (*init_t)(char *);
    typedef void (*shutdown_t)(void);
    typedef void *(*view_t)(void);
    typedef int (*id_t)(void);
    typedef uint32_t (*get_t)(void *);
    typedef bool (*flag_t)(void *);
#define ENTRY(type,n) type n=(type)GetProcAddress(lib,"SteamAPI_" #n); if(!n)return 31
    ENTRY(init_t,InitFlat);
    ENTRY(shutdown_t,Shutdown);
    ENTRY(id_t,GetHSteamPipe);
    ENTRY(id_t,GetHSteamUser);
    ENTRY(view_t,SteamUser_v023);
    ENTRY(view_t,SteamUtils_v011);
    ENTRY(view_t,SteamApps_v009);
    ENTRY(get_t,ISteamUtils_GetAppID);
    ENTRY(flag_t,ISteamUser_BLoggedOn);
    ENTRY(flag_t,ISteamApps_BIsSubscribed);
#undef ENTRY
    s.stage=4;
    char message[1024];SecureZeroMemory(message,sizeof message);
    int rc=InitFlat(message);
    if (rc) category=classify(message);
    SecureZeroMemory(message,sizeof message);
    if (rc) return rc>0 && rc<4 ? 40+rc : 49;
    s.stage=5;
    int status=50;
    if (GetHSteamPipe()>0 && GetHSteamUser()>0) {
        void *utils=SteamUtils_v011(), *user=SteamUser_v023(), *apps=SteamApps_v009();
        if (!utils || !user || !apps) status=51;
        else if ((s.appid=ISteamUtils_GetAppID(utils))!=2949320) status=52;
        else if (!ISteamUser_BLoggedOn(user)) status=53;
        else if (!ISteamApps_BIsSubscribed(apps)) status=54;
        else {s.stage=6; status=0;}
    }
    Shutdown();
    return status;
}
#ifdef IDECK_LAB_GLOBAL_PIPE
/* Read only type/size availability after the real SDK has returned.
 * No registry data, session information or client paths are collected.
 * This does not imply that the DLL queried these exact keys. */
static void observe_install(uint32_t *result) {
    result[0]=GetModuleHandleW(L"steamclient64.dll")!=NULL;
    HMODULE adv=LoadLibraryExW(L"advapi32.dll",NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!adv) { result[1]=1; return; }
    typedef LSTATUS (WINAPI *read_t)(HKEY,LPCWSTR,LPCWSTR,DWORD,LPDWORD,PVOID,LPDWORD);
    read_t query=(read_t)GetProcAddress(adv,"RegGetValueW");
    if (!query) result[1]=2;
    else {
        for (unsigned i=0;i<3;i++) {
            DWORD bytes=0;
            LSTATUS rc=query(HKEY_CURRENT_USER,
                i==0 ? L"Software\\Valve\\Steam" : L"Software\\Valve\\Steam\\ActiveProcess",
                i==2 ? L"SteamClientDll64" : L"SteamPath",
                RRF_RT_REG_SZ|RRF_NOEXPAND,NULL,NULL,&bytes);
            result[2+i]=rc==ERROR_SUCCESS && bytes<=sizeof(WCHAR) ? ERROR_INVALID_DATA : (DWORD)rc;
        }
    }
    if (!FreeLibrary(adv)) result[1]=3;
}
#endif
/* Only a classified result from the unmodified title DLL, never raw
 * text, handles or account information. No game or client is launched. */
static int lab_sdk_observe(
#ifdef IDECK_LAB_GLOBAL_PIPE
    uint32_t linux_build_id
#else
    void
#endif
) {
    s.status=check();
#ifdef IDECK_LAB_GLOBAL_PIPE
    uint32_t sample[]={0x38445749,3,s.stage,s.status,s.loader_error,s.appid,category,0,0,4,0,0,0,linux_build_id};
    if (s.stage>=4) {
        sample[9]=0;
        observe_install(sample+8);
    }
    uint32_t unloaded=sample[7]=!loaded ? 0 : FreeLibrary(loaded) ? 1 : 2;
#else
    uint32_t unloaded=!loaded ? 0 : FreeLibrary(loaded) ? 1 : 2;
    uint32_t sample[]={0x38445749,1,s.stage,s.status,s.loader_error,s.appid,category,unloaded};
#endif
    HANDLE file=CreateFileW(L"sdk-check.bin",GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (file==INVALID_HANDLE_VALUE) return 0;
    DWORD n=0;
    BOOL ok=WriteFile(file,sample,sizeof sample,&n,NULL);
    return CloseHandle(file) && ok && n==sizeof sample && unloaded!=2;
}
