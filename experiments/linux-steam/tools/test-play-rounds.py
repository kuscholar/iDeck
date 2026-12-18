#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Run the four-message control with local test inputs and POSIX file I/O.

No iOS, Linux, Steam or Wine service is started. The output directory
must be new. Keep it in the private artifacts area.
"""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def run(*args):
    subprocess.run(args, check=True, timeout=90)


parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
d = parser.parse_args().output.absolute()
lab = Path(__file__).resolve().parents[1]
d.mkdir(mode=0o700)
print(d.name,flush=True)
flags=['xcrun','clang','-I'+str(d),'-I'+str(lab/'guest'),'-I'+str(lab/'app'),'-I'+str(lab/'tests'),'-Wall','-Wextra','-Werror','-fsanitize=address,undefined','-fno-sanitize-recover=all','-DIDECK_LAB_LOADED_FACTORY=1','-DIDECK_LAB_PLAY_ROUNDS=1','-DIDECK_LAB_CLIENT_VIEWS=1']
(d/'windows.h').write_text(r'''/* Native file harness only. No guest, account, client binary or device. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <wchar.h>
typedef wchar_t WCHAR;
typedef unsigned DWORD;
typedef int HANDLE;
typedef int BOOL;
typedef struct {long long QuadPart;} LARGE_INTEGER;
#define GENERIC_WRITE 1
#define GENERIC_READ 2
#define FILE_SHARE_READ 1
#define CREATE_NEW 1
#define OPEN_EXISTING 2
#define FILE_ATTRIBUTE_NORMAL 1
#define INVALID_HANDLE_VALUE -1
#define ERROR_FILE_NOT_FOUND ENOENT
static int CreateFileW(const wchar_t *p,int access,int shared,void *sa,int create,int attr,void *tmp) {
    assert(shared==(access==GENERIC_READ) && !sa && attr==1 && !tmp);
    assert((create==CREATE_NEW)==(access==GENERIC_WRITE));
    char path[100];
    assert(wcstombs(path,p,sizeof path)<sizeof path && !strchr(path,'/'));
    return open(path,access==GENERIC_READ ? O_RDONLY : (O_WRONLY|O_CREAT|O_EXCL),0600);
}
#define WriteFile(h,d,n,b,o) ((*(b)=write(h,d,n))==(n))
#define ReadFile(h,d,n,b,o) ((*(b)=read(h,d,n))==(n))
#define CloseHandle(h) (close(h)==0)
#define GetFileSizeEx(h,s) (((s)->QuadPart=lseek(h,0,SEEK_END))>=0 && !lseek(h,0,SEEK_SET))
#define GetLastError() errno
#define lstrcmpW wcscmp
#define GetEnvironmentVariableW(k,a,n) ((int)wcslen(wcscpy(a,L"2949320")))
#define ExitProcess exit
static int MoveFileW(const wchar_t *a,const wchar_t *b) {
    char x[100],y[100];
    assert(wcstombs(x,a,sizeof x)<sizeof x && wcstombs(y,b,sizeof y)<sizeof y);
    return rename(x,y)==0;
}
static void Sleep(int ms);
''')
s=(lab/'tests/client-views-control.c').read_text()
s=s[:s.index('int main(void)')]
s+='\n#undef CASE\n#undef dlsym\n#undef dlopen\n#undef dlclose\n'
t=(lab/'tests/air-query-close.c').read_text()
s+=t[:t.index('#if IDECK_LAB_PLAY_ROUNDS')]
s+=r'''
#include "windows-play-rounds.c"
static struct transaction owner={1,1};
static struct play_rounds state={.next=1};
static struct ideck_play_sdk_scope session={.library=&scope_key,.observed_appid=2949320,.shutdown=no_shutdown};
static unsigned step,test_case;
static void Sleep(int ms) {
    assert(ms==50 && ++step<=4);
    struct ideck_play_query q={0},r={0};
    int status=ideck_air_exchange(".");
    assert(status==0 && air_io(&owner,&q,NULL)==24);
    if (test_case==1 && step==2) mode=3;
    if (test_case==2 && step==2) mode=2;
    if (test_case==3 && step==3) state.user++;
    if (test_case==4 && step==2) air_retire(&owner);
    if (test_case==5 && step==4) failure=7;
    assert(play_round(&state,&session,&q,&r));
    if (test_case==4 && step==2) {assert(air_io(&owner,NULL,&r)==_EINVAL);end_play_rounds(&state);assert(!held && released==2);exit(171);}
    assert(air_io(&owner,NULL,&r)==24);
    assert(ideck_air_exchange(".")==(!state.next));
    if (!state.next) assert(!state.library && !held && air.phase==AIR_DELIVERED);
}
int main(int argc,char **argv) {
    assert(argc==2);
    test_case=atoi(argv[1]);
    assert(ideck_air_arm());
    air_bind(&owner,&match);
    assert(ideck_air_claim()==1);
    mainCRTStartup();
}
'''
(d/'harness.c').write_text(s)
run(*flags,'-Wno-unused-function',d/'harness.c','-o',d/'check')
results=[]
for i,rc in enumerate([0,87,85,130,171,167,12,14]):
 sub=d/str(i);sub.mkdir()
 if i==6:(sub/'x64-stats.tmp').write_bytes(b'prior')
 if i==7:(sub/'linux-reply.bin').write_bytes(b'not a frame')
 proc=subprocess.run([d/'check',str(i)],cwd=sub,timeout=12,capture_output=True)
 if proc.returncode!=rc:print(i,proc.returncode,proc.stderr[:240])
 assert proc.returncode==rc and not proc.stderr
 if i==6:assert (sub/'x64-stats.tmp').read_bytes()==b'prior'
 if i==7:assert (sub/'linux-reply.bin').read_bytes()==b'not a frame'
 results.append(dict(scenario=i,status=rc,files={f.name:sha(f) for f in sub.iterdir()}))
(d/'results.json').write_text(json.dumps(results,indent=2))
print('PASS end-to-end file harness',len(results))

# Exercise the exact cleanup path of the wrapper, including descriptor
# loss between event delivery and the separate result/release requests.
source = (lab / "guest/compatibility.c").read_text()
begin = source.index("static int wait_air_query(")
end = source.index("\n}\n", begin) + 3
loop = source[begin:end]
test = (lab / "tests/client-views-control.c").read_text().split("int main(void)")[0]
test += r"""
static int stop_at, fault, sent;
static long transport(long n, long fd, long data, long len, long last) {
    if (n==101) return call(n,fd,data,len,last);
    assert(fd==17 && len==24 && !last);
    struct ideck_play_query *msg=(void *)data;
    if (n==63) {
        if (sent==stop_at) {
            if (fault==0) return 0;
            if (fault==1) return -11;
            if (fault==2) return 23;
            if (fault==3) return -5;
            if (fault==4) {
                *msg=(struct ideck_play_query){1,2,IDECK_QUERY_EVENT,2949320};
                return 24;
            }
        }
        *msg=(struct ideck_play_query){1,sent+1,round_kind(sent+1),2949320};
        return 24;
    }
    assert(n==64 && round_success(msg,sent+1));
    ++sent;
    if (sent==2 || sent==3) assert(held && released==1);
    if (sent==stop_at && fault==5) return -5;
    return 24;
}
#define AIR_DISPATCH(s,q,r) play_round(&rounds,s,q,r)
#define call transport
""" + loop + r"""
int main(void) {
    for (stop_at=2;stop_at<=3;++stop_at) {
        for (fault=0;fault<=5;++fault) {
            struct ideck_play_sdk_scope sdk={.library=&scope_key,.observed_appid=2949320,.shutdown=no_shutdown};
            sent=held=released=issued=0;
            clock_tick=0;
            assert(wait_air_query(17,&sdk)==(fault ? -1 : 0));
            assert(!held && released==2 && issued==1 && sent==stop_at);
        }
    }
    return 0;
}
"""
(d / "waiter.c").write_text(test)
run(*flags, "-Wno-unused-function", d / "waiter.c", "-o", d / "waiter")
run(d / "waiter")
print("PASS 12 wrapper exits with one matched release each")
