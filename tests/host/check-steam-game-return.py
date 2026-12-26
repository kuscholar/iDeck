#!/usr/bin/env python3
"""Exercise the actual return policy; no process launch when BPM already exists."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / 'build/ideck-control/ideck-control.c').read_text()
policy = source[source.index('static const char *return_to_steam(void)'):source.index('static UINT key(')]
harness = r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
static int focus_results[2],focus_calls,open_calls,sleep_calls,open_result;
enum { RDW_INVALIDATE=1, RDW_ALLCHILDREN=128 };
typedef void *HWND;
typedef unsigned long DWORD;
typedef unsigned long long ULONGLONG;
typedef struct {int x,y;} POINT;
typedef struct {int x,y,right,bottom;} RECT;
enum {VK_LBUTTON=1,VK_RBUTTON=2,VK_MBUTTON=4};
static HWND steam_window=(HWND)17,foreground=(HWND)17,child=(HWND)20;
static int reads,race,fail_refresh,interrupt,other;
static POINT cursor={30,40};
static int redraws,redraw_result,visible=1,iconic,button,posted,offset,inside=1;
static DWORD pid=42,tid=7,child_pid=42;
static ULONGLONG now;
static ULONGLONG GetTickCount64(void){return now;}
static int IsIconic(HWND w){assert(w==steam_window);return iconic;}
static int IsWindowVisible(HWND w){assert(w==steam_window);return visible;}
static int GetCursorPos(POINT *p){*p=cursor;if(race&&++reads==2)p->x++;return 1;}
static int GetAsyncKeyState(int key){return button==key?0x8000:0;}
static HWND WindowFromPoint(POINT p){return p.y==30&&other ? NULL : child;}
static int IsChild(HWND w,HWND c){return w==steam_window&&c==(HWND)20;}
static int ScreenToClient(HWND w,POINT *p){assert(w==child);p->x-=1+offset;p->y-=2;return 1;}
static int GetClientRect(HWND w,RECT *r){assert(w==child);*r=(RECT){0,0,80,80};return 1;}
static int PtInRect(RECT *r,POINT p){assert(r->bottom==80&&p.x>=0&&p.x<80);return inside;}
static DWORD GetWindowThreadProcessId(HWND w,DWORD *p){*p=w==steam_window?pid:child_pid;return tid;}
typedef struct { int type; struct { int dx,dy,dwFlags; } mi; } INPUT;
enum {SM_CXSCREEN,SM_CYSCREEN,INPUT_MOUSE=0,MOUSEEVENTF_MOVE=1,
      MOUSEEVENTF_ABSOLUTE=32768,MOUSEEVENTF_MOVE_NOCOALESCE=8192,
      SWP_NOMOVE=2,SWP_NOSIZE=1,SWP_NOZORDER=4,SWP_NOACTIVATE=16,
      SWP_FRAMECHANGED=32,SWP_ASYNCWINDOWPOS=16384};
static int width=1424, height=656, frames;
static int GetSystemMetrics(int i){return i==SM_CXSCREEN?width:height;}
static void return_event(const char *event){assert(event && *event);}
static int SetWindowPos(HWND w,HWND after,int x,int y,int cx,int cy,int flags) {
    assert(w==steam_window && !after && !x && !y && !cx && !cy && foreground==steam_window);
    assert(flags==(SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED|SWP_ASYNCWINDOWPOS));
    frames++;return 1;
}
static int edge;
static int SendInput(int n,INPUT *in,int bytes) {
    assert(n==1 && bytes==sizeof(*in) && in->type==INPUT_MOUSE);
    assert(in->mi.dwFlags==(MOUSEEVENTF_MOVE|MOUSEEVENTF_ABSOLUTE|MOUSEEVENTF_MOVE_NOCOALESCE));
    int x=in->mi.dx*width>>16,y=in->mi.dy*height>>16;
    if(edge){assert(x==width-1 && y==height-1);return 1;}
    assert(x==30&&(y==40||y==30)&&foreground==steam_window);
    posted++;
    if(!fail_refresh)cursor=(POINT){x,y};
    return !fail_refresh;
}
static HWND GetForegroundWindow(void) {return foreground;}
static int RedrawWindow(HWND target, void *r, void *region, unsigned flags) {
    assert(target==steam_window && !r && !region && flags==(RDW_INVALIDATE|RDW_ALLCHILDREN));
    ++redraws;
    return redraw_result;
}
static int focus_existing_big_picture(void) {
    assert(focus_calls<2);return focus_results[focus_calls++];
}
static int open_steam(const wchar_t *uri) {
    assert(!wcscmp(uri,L"steam://open/bigpicture"));open_calls++;return open_result;
}
static void Sleep(unsigned ms) {if(ms==180){
        assert(cursor.x==30&&cursor.y==30);
        if(interrupt==1)cursor.x=41;
        if(interrupt==2)foreground=NULL;
        if(interrupt==3)button=VK_LBUTTON;
        if(interrupt==5)offset=2;
        return;
    }
    assert(ms==200);sleep_calls++;}
static void reset(int first,int second,int opened) {
    focus_results[0]=first;focus_results[1]=second;open_result=opened;
    focus_calls=open_calls=sleep_calls=0;
}
'''
tests = r'''
int main(void) {
    edge=1;
    assert(!steam_pointer_move((POINT){-1,0}));
    assert(!steam_pointer_move((POINT){width,height-1}));
    assert(steam_pointer_move((POINT){width-1,height-1}));
    width=0;assert(!steam_pointer_move((POINT){0,0}));width=1424;edge=0;
    reset(1,-1,0);
    assert(!strcmp(return_to_steam(),"steam-window-focused"));
    assert(focus_calls==1&&open_calls==0&&sleep_calls==0);
    assert(redraws==1);
    foreground=(HWND)19;
    reset(1,-1,0);
    assert(!strcmp(return_to_steam(),"steam-window-focused"));
    assert(redraws==1);
    foreground=steam_window;
    redraw_result=1;
    reset(1,-1,0);
    assert(!strcmp(return_to_steam(),"steam-window-focused"));
    assert(redraws==2);
    schedule_steam_hover();
    now=1499;refresh_steam_hover();assert(!posted);
    now=1500;refresh_steam_hover();assert(posted==1&&hover_window);
    now=11499;refresh_steam_hover();assert(posted==1);
    now=11500;refresh_steam_hover();assert(posted==3&&cursor.x==30&&!hover_window);
    now=19000;refresh_steam_hover();assert(posted==3&&cursor.x==30&&frames==2);
    for(int n=1;n<=5;n++) {
        interrupt=n;other=n==4;posted=0;
        schedule_steam_hover();now+=1500;refresh_steam_hover();
        now+=10000;refresh_steam_hover();
        assert(!hover_window && posted==(other?1:2));
        if(n==1)assert(cursor.x==41);
        offset=0;
        foreground=steam_window;button=0;cursor=(POINT){30,40};
    }
    interrupt=other=0;
    for (int n=0;n<2;n++) {
        posted=0;
        schedule_steam_hover();now+=1500;refresh_steam_hover();
        if(n)button=VK_LBUTTON;else cursor.y++;
        now+=500;refresh_steam_hover();
        button=0;cursor=(POINT){30,40};
        now+=10000;refresh_steam_hover();
        assert(!hover_window && posted==1);
    }
    posted=0;
    race=1;schedule_steam_hover();now+=1500;refresh_steam_hover();
    assert(reads==2&&!posted&&!hover_window);
    race=0;fail_refresh=1;schedule_steam_hover();now+=1500;refresh_steam_hover();
    assert(posted==1&&!hover_window);
    fail_refresh=posted=0;
    schedule_steam_hover();
    now+=1500;refresh_steam_hover();assert(posted==1&&hover_window);
    offset=1;now+=10000;refresh_steam_hover();assert(!hover_window&&posted==1);
    offset=0;
    for(int reason=0;reason<10;reason++) {
        schedule_steam_hover();
        if(reason==0)foreground=NULL;
        if(reason==1)pid++;
        if(reason==2)tid++;
        if(reason==3)iconic=1;
        if(reason==4)visible=0;
        if(reason==5)button=VK_LBUTTON;
        if(reason==6)child=(HWND)21;
        if(reason==7)child_pid++;
        if(reason==8)inside=0;
        if(reason==9)child=NULL;
        now+=1600;refresh_steam_hover();
        assert(!hover_window&&posted==1);
        foreground=steam_window;iconic=button=0;visible=inside=1;
        pid=child_pid=42;child=(HWND)20;
        refresh_steam_hover();assert(posted==1);
    }
    reset(0,-1,1);
    assert(!strcmp(return_to_steam(),"steam-focus-pending"));
    assert(focus_calls==1&&open_calls==0&&sleep_calls==0);
    reset(-2,-1,1);
    assert(!strcmp(return_to_steam(),"steam-window-unresponsive"));
    assert(focus_calls==1&&open_calls==0&&sleep_calls==0);
    reset(-1,-1,0);
    assert(!strcmp(return_to_steam(),"steam-open-failed"));
    assert(focus_calls==1&&open_calls==1&&sleep_calls==0);
    reset(-1,1,1);
    assert(!strcmp(return_to_steam(),"steam-window-focused"));
    assert(focus_calls==2&&open_calls==1&&sleep_calls==1);
    reset(-1,-2,1);
    assert(!strcmp(return_to_steam(),"steam-window-unresponsive"));
    assert(focus_calls==2&&open_calls==1&&sleep_calls==1);
    for(int next=-1;next<=0;next++) {
        reset(-1,next,1);
        assert(!strcmp(return_to_steam(),"big-picture-requested"));
        assert(focus_calls==2&&open_calls==1&&sleep_calls==1);
    }
    assert(redraws==2);
    puts("PASS production game-return policy: existing BPM/focus denial never spawns; absent window dispatches once; no responsiveness claim (ASan/UBSan)");
}
'''
with tempfile.TemporaryDirectory() as directory:
    directory = Path(directory)
    c = directory / 'return.c'
    c.write_text(harness + policy + tests)
    subprocess.run(['clang', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined',
                    str(c), '-o', str(directory / 'test')], check=True)
    subprocess.run([str(directory / 'test')], check=True)
