/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md
 * Local, fixed-command helper. No credentials, arbitrary shell commands or kills. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <xinput.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "steam64-menu-keys.h"
static const char *request_path="C:\\ideck-command.txt",*ack_path="C:\\ideck-command-result.txt";
static void ack(const char *id,const char *result) {
    FILE *f=fopen("C:\\ideck-command-result.tmp","w");if(!f)return;
    fprintf(f,"%s %s\n",id,result);fclose(f);
    MoveFileExA("C:\\ideck-command-result.tmp",ack_path,MOVEFILE_REPLACE_EXISTING);
}
static int read_request(char *id,char *command) {
    FILE *f=fopen(request_path,"r");int ok;if(!f)return 0;
    ok=fscanf(f,"%36s %31s",id,command)==2;fclose(f);
    if(!ok||strlen(id)!=36)return 0;
    for(unsigned i=0;i<36;i++)if(!isxdigit((unsigned char)id[i])&&id[i]!='-')return 0;
    return 1;
}
static int image(DWORD pid,WCHAR *path) {
    HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);DWORD n=1024;
    if(!p)return 0;BOOL ok=QueryFullProcessImageNameW(p,0,path,&n);CloseHandle(p);
    if(!ok)return 0;for(DWORD i=0;i<n;i++)path[i]=towlower(path[i]);return 1;
}
static int game_window(HWND window) {
    DWORD pid=0;WCHAR path[1024];GetWindowThreadProcessId(window,&pid);
    return IsWindowVisible(window)&&image(pid,path)&&wcsstr(path,L"\\steamapps\\common\\")!=NULL;
}
static HWND game;static DWORD game_pid;static int ambiguous;
static BOOL CALLBACK find_game(HWND window,LPARAM unused) {
    (void)unused;if(!game_window(window))return TRUE;
    DWORD pid=0;GetWindowThreadProcessId(window,&pid);
    if(game&&pid!=game_pid){ambiguous=1;return TRUE;}
    if(!game||GetForegroundWindow()==window){game=window;game_pid=pid;}return TRUE;
}
static HWND steam_window;static LONG64 steam_area;
static BOOL CALLBACK find_steam(HWND window,LPARAM unused) {
    (void)unused;DWORD pid;WCHAR path[1024];RECT r;
    if(!IsWindowVisible(window))return TRUE;GetWindowThreadProcessId(window,&pid);
    if(!image(pid,path))return TRUE;
    const WCHAR *name=wcsrchr(path,L'\\');name=name?name+1:path;
    if(wcscmp(name,L"steam.exe")&&wcscmp(name,L"steamwebhelper.exe"))return TRUE;
    if(!GetWindowRect(window,&r))return TRUE;LONG64 area=(LONG64)(r.right-r.left)*(r.bottom-r.top);
    if(area>steam_area){steam_area=area;steam_window=window;}return TRUE;
}
static int open_steam(const WCHAR *url) {
    /* Dispatch a fixed Steam URI to the running client's actual executable,
     * rather than depending on an old prefix's protocol registration. */
    HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    PROCESSENTRY32W entry={0};entry.dwSize=sizeof(entry);
    if(snapshot!=INVALID_HANDLE_VALUE) {
        BOOL more=Process32FirstW(snapshot,&entry);
        while(more) {
            WCHAR path[1024];
            if(!_wcsicmp(entry.szExeFile,L"steam.exe") && image(entry.th32ProcessID,path)) {
                WCHAR command[1200];STARTUPINFOW startup={0};PROCESS_INFORMATION child={0};
                startup.cb=sizeof(startup);
                int n=swprintf(command,1200,L"\"%ls\" %ls",path,url);
                CloseHandle(snapshot);
                if(n<0||n>=1200)return 0;
                if(!CreateProcessW(path,command,NULL,NULL,FALSE,0,NULL,NULL,&startup,&child))return 0;
                CloseHandle(child.hThread);CloseHandle(child.hProcess);return 1;
            }
            more=Process32NextW(snapshot,&entry);
        }
        CloseHandle(snapshot);
    }
    return (INT_PTR)ShellExecuteW(NULL,L"open",url,NULL,NULL,SW_SHOWNORMAL)>32;
}
static int focus_steam(void) {
    steam_window=NULL;steam_area=0;EnumWindows(find_steam,0);
    if(!steam_window)return 0;
    if(IsIconic(steam_window))ShowWindow(steam_window,SW_RESTORE);
    return GetForegroundWindow()==steam_window || SetForegroundWindow(steam_window)!=0;
}
static BOOL CALLBACK find_big_picture(HWND window,LPARAM unused) {
    WCHAR title[80];
    if(!GetWindowTextW(window,title,80)||wcscmp(title,L"Steam Big Picture Mode"))return TRUE;
    return find_steam(window,unused); /* Also validates visibility and the process image. */
}
static void return_focus_status(int responsive,DWORD probe_error,DWORD focus_error,
                                DWORD foreground_pid,int attached,int detached,int focused,
                                int explorer,int attempted,DWORD attach_error) {
    FILE *f=fopen("C:\\ideck-return-status.txt","w");
    if(f){fprintf(f,"responsive=%d probe_error=%lu focus_error=%lu foreground_pid=%lu attached=%d detached=%d focused=%d foreground_shell=%d foreground_desktop=%d foreground_class_atom=%lu system_explorer=%d attach_attempted=%d attach_error=%lu\n",
        responsive,(unsigned long)probe_error,(unsigned long)focus_error,
        (unsigned long)foreground_pid,attached,detached,focused,
        GetForegroundWindow()==GetShellWindow(),GetForegroundWindow()==GetDesktopWindow(),
        (unsigned long)GetClassLongPtrW(GetForegroundWindow(),GCW_ATOM),explorer,attempted,(unsigned long)attach_error);fclose(f);}
}
/* -2: message queue unavailable; -1: no matching window; 0: focus refused;
 * 1: actual foreground match. No client launch on an existing/hung window. */
static int focus_existing_big_picture(void) {
    steam_window=NULL;steam_area=0;EnumWindows(find_big_picture,0);
    if(!steam_window)return -1;
    HWND target=steam_window;
    DWORD_PTR reply=0;SetLastError(ERROR_SUCCESS);
    if(!SendMessageTimeoutW(target,WM_NULL,0,0,SMTO_ABORTIFHUNG|SMTO_BLOCK|SMTO_ERRORONEXIT,500,&reply)) {
        return_focus_status(0,GetLastError(),0,0,0,0,0,0,0,0);return -2;
    }
    if(IsIconic(target))ShowWindowAsync(target,SW_RESTORE);
    DWORD focus_error=0,pid=0,attach_error=0;int attached=0,detached=0,explorer=0,attempted=0;
    if(GetForegroundWindow()!=target) {
        SetLastError(ERROR_SUCCESS);
        BOOL accepted=SetForegroundWindow(target);
        if(!accepted)focus_error=GetLastError();
        Sleep(50); /* Cross-thread activation is queued; verify the resulting window. */
    }
    if(GetForegroundWindow()!=target && focus_error==ERROR_ACCESS_DENIED) {
        HWND foreground=GetForegroundWindow();WCHAR path[1024];
        DWORD thread=GetWindowThreadProcessId(foreground,&pid),self=GetCurrentThreadId();
        int eligible=thread&&thread!=self&&image(pid,path);
        if(eligible) {
            const WCHAR *name=wcsrchr(path,L'\\');name=name?name+1:path;
            eligible=!wcscmp(name,L"steam.exe")||!wcscmp(name,L"steamwebhelper.exe")||game_window(foreground);
            /* Explicit game exit can foreground another window owned by the
             * Wine shell (observed PID32/class49188), not its registered desktop.
             * Check the actual system image; class atoms/handles are not stable
             * ownership identifiers. This path is only the requested return. */
            explorer=!wcscmp(path,L"c:\\windows\\system32\\explorer.exe");
            eligible=eligible||explorer;
        }
        /* Only after the explicit game-exit request, and only with a responsive
         * verified Steam target and an owned Steam/game or registered shell queue. Never
         * keep input queues joined or change foreground-lock system settings. */
        if(eligible) {
            attempted=1;SetLastError(ERROR_SUCCESS);
            attached=AttachThreadInput(self,thread,TRUE)!=0;
            if(attached) {
                SetForegroundWindow(target);
                detached=AttachThreadInput(self,thread,FALSE)!=0;
                Sleep(50);
            } else attach_error=GetLastError();
        }
    }
    int focused=GetForegroundWindow()==target;
    return_focus_status(1,0,focus_error,pid,attached,detached,focused,explorer,attempted,attach_error);
    return focused;
}
/* Bounded events for an explicit return. No input coordinates, titles or
 * account identifiers. The next focus check replaces the status file. */
static void return_event(const char *event) {
    FILE *f=fopen("C:\\ideck-return-status.txt","a");
    if(f){fprintf(f,"return=%s\n",event);fclose(f);}
}
static const char *return_to_steam(void) {
    int focused=focus_existing_big_picture();
    if(focused==-2)return "steam-window-unresponsive";
    if(focused>0) {
        /* Wine may restore the last frame shown before the game. Invalidate
         * the foreground Big Picture surface and its children. Let Chromium
         * repaint on its own queue. Do not inject any click or keystroke.
         * The reply reports foreground status only, even if repaint fails. */
        if(steam_window && GetForegroundWindow()==steam_window)
            RedrawWindow(steam_window,NULL,NULL,RDW_INVALIDATE|RDW_ALLCHILDREN);
        return "steam-window-focused";
    }
    if(focused==0)return "steam-focus-pending";
    if(!open_steam(L"steam://open/bigpicture"))return "steam-open-failed";
    Sleep(200);
    /* Request acceptance is not proof that the browser became responsive. */
    focused=focus_existing_big_picture();
    return focused==-2?"steam-window-unresponsive":focused>0?"steam-window-focused":"big-picture-requested";
}
/* Big Picture may keep the pre-game frame until the pointer re-enters
 * its client area. After a completed exit, refresh hover at the real
 * pointer position. Never click, send keys or refocus.
 * Discard the request if another window takes over. */
static HWND hover_window;
static DWORD hover_thread,hover_pid;
static ULONGLONG hover_due;
static HWND hover_child;
static POINT hover_pos,hover_screen;

/* Wine handles SetCursorPos as a system cursor update. Send a move
 * through the input queue instead. Invert Wine's 16-bit absolute scaling,
 * rounding up so the position round-trips even near the screen edge. */
static int steam_pointer_move(POINT pt) {
    int width=GetSystemMetrics(SM_CXSCREEN),height=GetSystemMetrics(SM_CYSCREEN);
    if(width<=0 || height<=0 || width>32767 || height>32767 ||
       pt.x<0 || pt.y<0 || pt.x>=width || pt.y>=height)return 0;
    INPUT input={0};
    input.type=INPUT_MOUSE;
    input.mi.dwFlags=MOUSEEVENTF_MOVE|MOUSEEVENTF_ABSOLUTE|MOUSEEVENTF_MOVE_NOCOALESCE;
    input.mi.dx=(pt.x*65536+width-1)/width;
    input.mi.dy=(pt.y*65536+height-1)/height;
    return SendInput(1,&input,sizeof(input))==1;
}

static void schedule_steam_hover(void) {
    HWND w=steam_window;
    if(!w || GetForegroundWindow()!=w)return;
    hover_thread=GetWindowThreadProcessId(w,&hover_pid);
    if(!hover_thread || !hover_pid)return;
    hover_child=NULL;
    hover_window=w;
    hover_due=GetTickCount64()+1500;
    return_event("scheduled");
}

static void refresh_steam_hover(void) {
    HWND w=hover_window;
    if(!w)return;
    DWORD owner=0;
    if(GetForegroundWindow()!=w || GetWindowThreadProcessId(w,&owner)!=hover_thread ||
       owner!=hover_pid || IsIconic(w) || !IsWindowVisible(w)) {
        hover_window=NULL;
        return_event("focus-changed");
        return;
    }
    if(GetTickCount64()<hover_due) {
        /* Cancel on intervening input even if the pointer comes back. */
        POINT pos;
        if(hover_child && (!GetCursorPos(&pos) ||
           pos.x!=hover_screen.x || pos.y!=hover_screen.y ||
           (GetAsyncKeyState(VK_LBUTTON)&0x8000) ||
           (GetAsyncKeyState(VK_RBUTTON)&0x8000) ||
           (GetAsyncKeyState(VK_MBUTTON)&0x8000)))hover_window=NULL;
        return;
    }
    hover_window=NULL;
    /* Revalidate the existing frame even when the foreground was already
     * correct. Do not activate, resize, move or reorder the window. */
    int frame=SetWindowPos(w,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|
                           SWP_NOACTIVATE|SWP_FRAMECHANGED|SWP_ASYNCWINDOWPOS);
    return_event(frame?"frame-requested":"frame-unavailable");
    POINT pt;
    RECT rect;
    if(!GetCursorPos(&pt) || (GetAsyncKeyState(VK_LBUTTON)&0x8000) ||
       (GetAsyncKeyState(VK_RBUTTON)&0x8000) || (GetAsyncKeyState(VK_MBUTTON)&0x8000))return;
    POINT screen=pt,latest;
    HWND child=WindowFromPoint(pt);
    if(!child || (child!=w && !IsChild(w,child)) ||
       !GetWindowThreadProcessId(child,&owner) || owner!=hover_pid ||
       !ScreenToClient(child,&pt) || !GetClientRect(child,&rect) ||
       !PtInRect(&rect,pt) || GetForegroundWindow()!=w ||
       !GetCursorPos(&latest) || latest.x!=screen.x || latest.y!=screen.y)return;
    if(!hover_child) {
        hover_child=child;
        hover_pos=pt;
        hover_screen=screen;
        hover_window=w;
        hover_due=GetTickCount64()+10000;
        if(!steam_pointer_move(screen))hover_window=NULL;
        return_event(hover_window?"initial-sent":"initial-failed");
        return;
    }
    /* Steam can still show Resume after the exit acknowledgement and
     * cloud sync. A small horizontal move may stay inside that button.
     * After the transition, briefly move vertically in the same client.
     * Never click, cross windows, or restore over a drag or new input. */
    if(child!=hover_child || pt.x!=hover_pos.x || pt.y!=hover_pos.y ||
       screen.x!=hover_screen.x || screen.y!=hover_screen.y)return;
    POINT nearby=screen,local=pt;
    int distance=rect.bottom/8;
    if(distance<1)return;
    if(distance>128)distance=128;
    int delta=pt.y>=distance ? -distance : distance;
    nearby.y+=delta;
    local.y+=delta;
    if(!PtInRect(&rect,local) || WindowFromPoint(nearby)!=child ||
       !GetCursorPos(&latest) || latest.x!=screen.x || latest.y!=screen.y)return;
    if(!steam_pointer_move(nearby)){return_event("move-failed");return;}
    Sleep(180);
    if(GetForegroundWindow()!=w || GetWindowThreadProcessId(w,&owner)!=hover_thread ||
       owner!=hover_pid || !IsWindowVisible(w) || IsIconic(w) ||
       !GetWindowThreadProcessId(child,&owner) || owner!=hover_pid ||
       WindowFromPoint(screen)!=child || WindowFromPoint(nearby)!=child ||
       (GetAsyncKeyState(VK_LBUTTON)&0x8000) || (GetAsyncKeyState(VK_RBUTTON)&0x8000) ||
       (GetAsyncKeyState(VK_MBUTTON)&0x8000) || !GetCursorPos(&latest) ||
       latest.x!=nearby.x || latest.y!=nearby.y)return;
    POINT client=screen;
    if(!ScreenToClient(child,&client) || client.x!=pt.x || client.y!=pt.y ||
       !GetCursorPos(&latest) || latest.x!=nearby.x || latest.y!=nearby.y)return;
    return_event(steam_pointer_move(screen)?"restored":"restore-failed");
}

static UINT key(WORD vk,DWORD flags) {
    INPUT input={0};input.type=INPUT_KEYBOARD;input.ki.wVk=vk;
    /* CEF derives KeyboardEvent.code from the Windows scan code. Wine preserves
     * a zero wScan for injected virtual keys; Ctrl+1 then has no Digit1 code. */
    UINT scan=MapVirtualKeyW(vk,MAPVK_VK_TO_VSC_EX);
    input.ki.wScan=(WORD)(scan&0xff);
    input.ki.dwFlags=flags|((scan&0xff00)==0xe000?KEYEVENTF_EXTENDEDKEY:0);
    return SendInput(1,&input,sizeof(input));
}
static const char *steam_menu(void) {
    /* A denied foreground request does not mean Steam is absent. Starting a
     * second client here parked the only control thread in CreateProcessW's
     * startup wait, so subsequent game-exit requests could never be read.
     * Use the existing bounded queue/foreground handoff; never launch a client
     * merely to open the menu of the already-running Big Picture window. */
    int focused=focus_existing_big_picture();
    if(focused==-2)return "steam-window-unresponsive";
    if(focused==-1)return "steam-window-unavailable";
    if(!focused)return "steam-focus-pending";
    UINT sent=key(VK_CONTROL,0);sent+=key('1',0);Sleep(100);
    sent+=key('1',KEYEVENTF_KEYUP);sent+=key(VK_CONTROL,KEYEVENTF_KEYUP);
    return sent==4?"menu-requested":"input-unavailable";
}
static int input_diagnostic_allowed(void) {
    const char *session=getenv("MADEIRA_STEAM_UI_SESSION");
    const char *enabled=getenv("MADEIRA_STEAM64_INPUT_DIAGNOSTICS");
    const char *prefix=getenv("WINEPREFIX");
    static const char suffix[]="/wine-steam64";
    size_t n=prefix?strlen(prefix):0;
    return session&&!strcmp(session,"1")&&enabled&&!strcmp(enabled,"1")&&
           n>=sizeof(suffix)-1&&!strcmp(prefix+n-(sizeof(suffix)-1),suffix);
}
static int steam64_menu_keys(void) {
    const char *mode=getenv("MADEIRA_STEAM64_MENU_KEYS");
    return mode&&!strcmp(mode,"1")&&input_diagnostic_allowed();
}
static int menu_navigation(void) {
    static struct steam64_menu_state state;
    static unsigned events;
    static HMODULE module;
    typedef DWORD (WINAPI *GetState)(DWORD,XINPUT_STATE *);
    static GetState get;
    WCHAR title[80],path[1024];DWORD pid=0;HWND foreground=GetForegroundWindow();
    int focused=foreground&&IsWindowVisible(foreground)&&GetWindowTextW(foreground,title,80)&&
                !wcscmp(title,L"Steam Big Picture Mode");
    if(focused) {
        GetWindowThreadProcessId(foreground,&pid);
        focused=image(pid,path);
        if(focused){const WCHAR *name=wcsrchr(path,L'\\');name=name?name+1:path;
            focused=!wcscmp(name,L"steam.exe")||!wcscmp(name,L"steamwebhelper.exe");}
    }
    if(!get){module=LoadLibraryW(L"xinput1_4.dll");get=module?(GetState)(void *)GetProcAddress(module,"XInputGetState"):NULL;}
    XINPUT_STATE pad={0};int connected=get&&get(0,&pad)==ERROR_SUCCESS;
    unsigned actions=steam64_menu_step(&state,pad.Gamepad.wButtons,pad.Gamepad.sThumbLX,pad.Gamepad.sThumbLY,
                                     GetTickCount64(),focused,connected);
    static const WORD keys[]={VK_RETURN,VK_ESCAPE,VK_LEFT,VK_RIGHT,VK_UP,VK_DOWN};
    for(unsigned i=0;i<6;i++)if(actions&(1u<<i)) {
        /* Balanced pulses cannot leave a held key behind when a game takes focus. */
        key(keys[i],0);key(keys[i],KEYEVENTF_KEYUP);events++;
    }
    if(actions){FILE *f=fopen("C:\\ideck-steam64-menu-status.txt","w");
        if(f){fprintf(f,"steam64_menu_keys=1 focused=%d events=%u actions=%u\n",focused,events,actions);fclose(f);}}
    return focused;
}
static void focus_status(int focused) {
    FILE *f=fopen("C:\\ideck-focus-status.txt","w");
    if(f){fprintf(f,"startup_focus=%d foreground_matches=%d\n",focused,
        steam_window && GetForegroundWindow()==steam_window);fclose(f);}
}
/* Explicit lab-only discriminator: ask the genuine running Steam client to
 * launch one already-installed game. No arbitrary app ID, executable or URI. */
static const char *diagnostic_hot_roads(void) {
    const char *enabled=getenv("MADEIRA_STEAM64_GAME_LAUNCH_DIAGNOSTICS");
    if(!input_diagnostic_allowed()||!enabled||strcmp(enabled,"1"))return "diagnostic-disabled";
    DWORD attributes=GetFileAttributesW(L"C:\\Program Files\\Steam\\steamapps\\common\\Hot Roads\\hr.exe");
    if(attributes==INVALID_FILE_ATTRIBUTES||(attributes&FILE_ATTRIBUTE_DIRECTORY))return "game-not-installed";
    return open_steam(L"steam://run/1819280")?"diagnostic-game-launch-requested":"steam-open-failed";
}
static void input_status(void) {
    typedef DWORD (WINAPI *GetState)(DWORD,XINPUT_STATE *);
    static GetState get;static int initialized;static unsigned long observed_changes;static XINPUT_GAMEPAD previous_pad;static DWORD last_connected=99,last_buttons=0xffffffffU,last_hid=99;
    if(!initialized){HMODULE dll=LoadLibraryW(L"xinput1_4.dll");get=dll?(GetState)(void *)GetProcAddress(dll,"XInputGetState"):NULL;initialized=1;}
    XINPUT_STATE state={0};DWORD connected=get&&get(0,&state)==ERROR_SUCCESS;
    RAWINPUTDEVICELIST devices[32];UINT count=32;DWORD hid=0;
    UINT read=GetRawInputDeviceList(devices,&count,sizeof(devices[0]));
    if(read!=(UINT)-1)for(UINT i=0;i<read;i++) {
        RID_DEVICE_INFO info={0};UINT size=sizeof(info);info.cbSize=sizeof(info);
        if(devices[i].dwType==RIM_TYPEHID&&GetRawInputDeviceInfoW(devices[i].hDevice,RIDI_DEVICEINFO,&info,&size)!=(UINT)-1&&
           info.hid.usUsagePage==1&&(info.hid.usUsage==4||info.hid.usUsage==5))hid++;
    }
    DWORD buttons=connected?state.Gamepad.wButtons:0;
    int pad_changed=memcmp(&previous_pad,&state.Gamepad,sizeof(previous_pad))!=0;
    if(pad_changed){observed_changes++;previous_pad=state.Gamepad;}
    if(connected!=last_connected||buttons!=last_buttons||hid!=last_hid||pad_changed) {
        FILE *f=fopen("C:\\ideck-input-status.txt","w");
        if(f){fprintf(f,"xinput=%lu buttons=%04lx hid_gamepads=%lu observed_changes=%lu\n",(unsigned long)connected,(unsigned long)buttons,(unsigned long)hid,observed_changes);fclose(f);}
        last_connected=connected;last_buttons=buttons;last_hid=hid;
    }
}
/* Ratatan reapplies its saved Unity display preferences after startup flags.
 * Change display-only values through the registry API, preserving their exact
 * original DWORDs in a separate key before any mutation. No game/save payloads. */
static void prepare_ratatan_display(void) {
    const char *session=getenv("MADEIRA_STEAM_UI_SESSION"),*opt=getenv("MADEIRA_RATATAN_FULLSCREEN");
    const char *sw=getenv("MADEIRA_SCREEN_W"),*sh=getenv("MADEIRA_SCREEN_H");
    int width=sw?atoi(sw):0,height=sh?atoi(sh):0;
    if(!session||strcmp(session,"1")||(opt&&!strcmp(opt,"0"))||width<640||width>3840||height<360||height>2160)return;
    static const WCHAR *names[]={L"Screenmanager Fullscreen mode_h3630240806",
        L"Screenmanager Resolution Width_h182942802",L"Screenmanager Resolution Height_h2627697771",
        L"Screenmanager Resolution Window Width_h2524650974",L"Screenmanager Resolution Window Height_h1684712807"};
    DWORD desired[]={1,(DWORD)width,(DWORD)height,(DWORD)width,(DWORD)height};
    DWORD original[5],type,size,marker=0;HKEY game_key,backup;
    if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\RatataArts\\Ratatan",0,KEY_QUERY_VALUE|KEY_SET_VALUE,&game_key))return;
    for(unsigned i=0;i<5;i++) {
        size=sizeof(DWORD);
        if(RegQueryValueExW(game_key,names[i],NULL,&type,(BYTE*)&original[i],&size)||type!=REG_DWORD||size!=sizeof(DWORD)) {RegCloseKey(game_key);return;}
    }
    if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\iDeck\\Backups\\RatatanDisplayV1",0,NULL,0,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&backup,NULL)) {RegCloseKey(game_key);return;}
    size=sizeof(marker);
    LONG result=RegQueryValueExW(backup,L"Complete",NULL,&type,(BYTE*)&marker,&size);
    if(result==ERROR_FILE_NOT_FOUND) {
        int ok=1;
        for(unsigned i=0;i<5;i++)if(RegSetValueExW(backup,names[i],0,REG_DWORD,(BYTE*)&original[i],sizeof(DWORD)))ok=0;
        marker=1;
        if(!ok||RegSetValueExW(backup,L"Complete",0,REG_DWORD,(BYTE*)&marker,sizeof(marker))) {RegCloseKey(backup);RegCloseKey(game_key);return;}
    } else if(result||type!=REG_DWORD||size!=sizeof(marker)||marker!=1) {RegCloseKey(backup);RegCloseKey(game_key);return;}
    int ok=1;
    for(unsigned i=0;i<5;i++)if(RegSetValueExW(game_key,names[i],0,REG_DWORD,(BYTE*)&desired[i],sizeof(DWORD)))ok=0;
    RegCloseKey(backup);RegCloseKey(game_key);
    FILE *f=fopen("C:\\ideck-display-status.txt","w");
    if(f){fprintf(f,"ratatan_display_preferences=%s width=%d height=%d backup=RatatanDisplayV1\n",ok?"applied":"failed",width,height);fclose(f);}
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE previous,PWSTR line,int show) {
    (void)instance;(void)previous;(void)line;(void)show;
    HANDLE mutex=CreateMutexW(NULL,FALSE,L"Local\\iDeckControl");
    if(!mutex||GetLastError()==ERROR_ALREADY_EXISTS)return 0;
    prepare_ratatan_display();
    char last[37]="",id[37],command[32],pending[37]="";HANDLE exiting=NULL;ULONGLONG deadline=0;
    if(read_request(id,command))strcpy(last,id); /* Never replay a stale action on startup. */
    ack("ready","ready");
    FILE *build=fopen("C:\\ideck-control-build.txt","w");
    if(build){fputs("menu=existing-window-v2\n",build);fclose(build);}
    unsigned input_ticks=0;int initial_focus=0;
    int menu_keys=steam64_menu_keys();
    for(;;) {
        if(!(input_ticks++%5)) {
            /* Steam is started after this helper. Its first login/browser window
             * must own Windows input before controller/keyboard navigation. Stop
             * activating once successful; never keep stealing focus from games. */
            if(!initial_focus && focus_steam()) { initial_focus=1;focus_status(1); }
            input_status();
        }
        if(exiting) {
            DWORD state=WaitForSingleObject(exiting,0);
            if(state==WAIT_OBJECT_0) {
                CloseHandle(exiting);exiting=NULL;
                const char *result=return_to_steam();
                if(!strcmp(result,"steam-window-focused"))schedule_steam_hover();
                ack(pending,result);
            } else if(GetTickCount64()>deadline) {
                CloseHandle(exiting);exiting=NULL;ack(pending,"game-close-pending");
            }
        }
        if(read_request(id,command)&&strcmp(last,id)) {
            hover_window=NULL;
            strcpy(last,id);
            if(!strcmp(command,"menu")) {
                ack(id,steam_menu());
            } else if(!strcmp(command,"big-picture")) {
                ack(id,return_to_steam());
            } else if(!strcmp(command,"diagnostic-confirm")||!strcmp(command,"diagnostic-right")||!strcmp(command,"diagnostic-left")||
                      !strcmp(command,"diagnostic-up")||!strcmp(command,"diagnostic-down")||!strcmp(command,"diagnostic-back")) {
                if(!input_diagnostic_allowed()){ack(id,"diagnostic-disabled");continue;}
                if(!focus_steam()){ack(id,"steam-window-unavailable");continue;}
                WORD vk=!strcmp(command,"diagnostic-confirm")?VK_RETURN:
                        !strcmp(command,"diagnostic-right")?VK_RIGHT:
                        !strcmp(command,"diagnostic-left")?VK_LEFT:
                        !strcmp(command,"diagnostic-up")?VK_UP:
                        !strcmp(command,"diagnostic-down")?VK_DOWN:VK_ESCAPE;
                UINT sent=key(vk,0);Sleep(150);sent+=key(vk,KEYEVENTF_KEYUP);
                ack(id,sent==2?"diagnostic-key-sent":"input-unavailable");
            } else if(!strcmp(command,"diagnostic-hot-roads")) {
                ack(id,diagnostic_hot_roads());
            } else if(!strcmp(command,"diagnostic-return-focus")) {
                if(!input_diagnostic_allowed()){ack(id,"diagnostic-disabled");continue;}
                game=NULL;game_pid=0;ambiguous=0;EnumWindows(find_game,0);
                if(game||ambiguous){ack(id,"active-game");continue;}
                int result=focus_existing_big_picture(); /* Never starts a client. */
                ack(id,result==-2?"steam-window-unresponsive":result==-1?"steam-window-unavailable":
                       result?"steam-window-focused":"steam-focus-pending");
            } else if(!strcmp(command,"diagnostic-game-confirm")) {
                if(!input_diagnostic_allowed()){ack(id,"diagnostic-disabled");continue;}
                HWND window=GetForegroundWindow();game=NULL;game_pid=0;ambiguous=0;
                if(game_window(window))game=window;
                else EnumWindows(find_game,0);
                if(!game||ambiguous){ack(id,ambiguous?"multiple-games":"no-game");continue;}
                if(GetForegroundWindow()!=game&&!SetForegroundWindow(game)){ack(id,"game-focus-failed");continue;}
                UINT sent=key(VK_RETURN,0);Sleep(150);sent+=key(VK_RETURN,KEYEVENTF_KEYUP);
                ack(id,sent==2?"diagnostic-game-key-sent":"input-unavailable");
            } else if(!strcmp(command,"change-account")) {
                ack(id,open_steam(L"steam://changeuser")?"account-ui-requested":"steam-open-failed");
            } else if(!strcmp(command,"exit-game")) {
                if(exiting){ack(id,"busy");continue;}
                HWND foreground=GetForegroundWindow();game=NULL;game_pid=0;ambiguous=0;
                if(game_window(foreground)){game=foreground;GetWindowThreadProcessId(game,&game_pid);}
                else EnumWindows(find_game,0);
                if(!game||ambiguous){ack(id,ambiguous?"multiple-games":"no-game");continue;}
                exiting=OpenProcess(SYNCHRONIZE,FALSE,game_pid);
                if(!exiting){ack(id,"game-unavailable");continue;}
                if(!PostMessageW(game,WM_CLOSE,0,0)){CloseHandle(exiting);exiting=NULL;ack(id,"close-failed");continue;}
                strcpy(pending,id);deadline=GetTickCount64()+20000;ack(id,"close-requested");
            } else ack(id,"invalid-command");
        }
        int menu_focused=menu_keys?menu_navigation():0;
        refresh_steam_hover();
        Sleep(menu_focused?8:100);
    }
}
