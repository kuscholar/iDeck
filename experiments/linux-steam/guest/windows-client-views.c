/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "PlayClientViews.h"

/* A single request from the Lab's own x64 program. No client exports. */
static size_t exchange_once(const void *data,size_t length,void *out,size_t cap) {
    if (length!=24 || cap!=24) return 0;
    HANDLE h=CreateFileW(L"x64-query.tmp",GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE) return 0;
    DWORD n=0;
    BOOL ok=WriteFile(h,data,24,&n,NULL);
    if(!CloseHandle(h) || !ok || n!=24 || !MoveFileW(L"x64-query.tmp",L"x64-query.bin")) return 0;
    for(unsigned i=0;i<600;i++) {
        h=CreateFileW(L"linux-reply.bin",GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        if(h!=INVALID_HANDLE_VALUE) {
            ok=GetFileSize(h,NULL)==24 && ReadFile(h,out,24,&n,NULL);
            CloseHandle(h);
            return ok && n==24 ? 24 : 0;
        }
        Sleep(50);
    }
    return 0;
}

void mainCRTStartup(void) {
    struct ideck_play_query request={1,1,IDECK_QUERY_VIEWS,2949320}, reply={0};
    WCHAR app[16];
    if (GetEnvironmentVariableW(L"SteamAppId",app,16)!=7 ||
        lstrcmpW(app,L"2949320")) ExitProcess(10);
    if (exchange_once(&request,sizeof request,&reply,sizeof reply)!=sizeof reply ||
        !ideck_views_reply(&reply)) ExitProcess(11);
    ExitProcess(reply.kind==IDECK_REPLY_VIEWS ? 0 : 40+reply.appid);
}
