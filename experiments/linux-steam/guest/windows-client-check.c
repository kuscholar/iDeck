/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private x64 diagnostic for the original Linux Play only. No SDK substitution.
 * Do not persist client handles, SDK messages, user identifiers or credentials. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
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
void mainCRTStartup(void) {
    s.status=check();
    HANDLE file=CreateFileW(L"C:\\iDeckLab\\sdk176.bin",GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (file==INVALID_HANDLE_VALUE) ExitProcess(81);
    DWORD n=0;
    BOOL written=WriteFile(file,&s,sizeof s,&n,NULL);
    if (!CloseHandle(file) || !written || n!=sizeof s) ExitProcess(82);
    /* A separate write-once record distinguishes module unload from process exit. */
    uint32_t detail[3]={0x36445749,category,0};
    file=CreateFileW(L"C:\\iDeckLab\\reason176.bin",GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (file==INVALID_HANDLE_VALUE) ExitProcess(83);
    if (!WriteFile(file,detail,8,&n,NULL) || n!=8 || !FlushFileBuffers(file)) ExitProcess(84);
    detail[2]=!loaded ? 0 : FreeLibrary(loaded) ? 1 : 2;
    written=WriteFile(file,&detail[2],4,&n,NULL);
    if (!CloseHandle(file) || !written || n!=4) ExitProcess(85);
    ExitProcess(s.status);
}
