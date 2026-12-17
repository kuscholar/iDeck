#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.1-or-later
"""Compile the staged Wine branch with host stand-ins for its surrounding calls."""
from pathlib import Path
import argparse
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('stage', type=Path)
parser.add_argument('scratch', type=Path)
args = parser.parse_args()
loader = (args.stage / 'loader.c').read_text()
signal = (args.stage / 'signal_arm64ec.c').read_text()
branch = loader[loader.index('            if (process_detaching && mod->DllBase == lab_translation_provider)'):]
branch = branch[:branch.index('            call_ldr_notifications')].replace('#endif','')
free = signal[signal.index('NTSTATUS SYSCALL_API NtFreeVirtualMemory( HANDLE process, PVOID *addr_ptr, SIZE_T *size_ptr, ULONG type )\n{'):]
free = free[:free.index('    /* ml386 probe')] + free[free.index('    leave_syscall_callback();'):free.index('NTSTATUS SYSCALL_API NtGetContextThread')]
source = r"""
#include <assert.h>
#include <stdio.h>
#include <pthread.h>
#include <stddef.h>
#define SYSCALL_API
#define TRUE 1
#define FALSE 0
#define RtlIsCurrentProcess(p) ((p)==1)
#define CONTAINING_RECORD(m,t,n) (m)
#define DLL_PROCESS_DETACH 0
#define ULongToPtr(v) (v)
#define ERR(...) ((void)0)
#define send_cross_process_notification(...) (++cross)
typedef int TEB, HANDLE, NTSTATUS, BOOL, ULONG;
typedef void *PVOID;
typedef size_t SIZE_T;
typedef struct { int DllBase; } module;
static _Thread_local TEB current;
static TEB *NtCurrentTeb(void) {return &current;}
TEB *lab_provider_detach_owner;
unsigned int lab_provider_detach_frees;
static int lab_translation_provider=8;
static _Thread_local int raw, notified, cross, depth;
static int enter_syscall_callback(void) {assert(depth==0); ++depth; return 1;}
static void leave_syscall_callback(void) {assert(depth==1); --depth;}
static void note(void *p,size_t n,int t,int after,int status){
    assert(p==&current && n==12 && t==4 && after==notified && status==(after ? -19 : 0));
    ++notified;
}
static void (*pNotifyMemoryFree)(void *,size_t,int,int,int)=note;
static int syscall_NtFreeVirtualMemory(int p,void **a,size_t *n,int type) {
    assert((p==1 || p==2) && *a==&current && *n==12 && type==4);
    raw++;
    return -19;
}
""" + free + r"""
static void exercise(int process,int expect_local,int expect_remote) {
    raw=notified=cross=0;
    void *a=&current;
    size_t n=12;
    assert(NtFreeVirtualMemory(process,&a,&n,4)==-19);
    assert(raw==1 && notified==expect_local && cross==expect_remote && depth==0);
}
static void *other(void *unused) {
    (void)unused;
    exercise(1,2,0);
    return NULL;
}
static void MODULE_InitDLL(module *m,int reason,int final) {
    assert(reason==0);
    int isolated=m->DllBase==8 && final;
    exercise(1,isolated ? 0 : 2,0);
    exercise(2,0,2);
    pthread_t t;
    assert(!pthread_create(&t,NULL,other,NULL));
    assert(!pthread_join(t,NULL));
}
static void detach(module *mod,int process_detaching) {
""" + branch + r"""
}
int main(void) {
    module provider={8},ordinary={17};
    exercise(1,2,0);
    detach(&provider,0);
    detach(&ordinary,1);
    assert(!lab_provider_detach_frees);
    detach(&provider,1);
    assert(lab_provider_detach_frees==1 && !lab_provider_detach_owner);
    exercise(1,2,0);
    puts("PASS final owner only, other thread, normal unload, other DLL, remote process, syscall error and restoration");
}
"""
d = Path(tempfile.mkdtemp(prefix='provider-', dir=args.scratch)).resolve()
print(d.name, flush=True)
(d/'test.c').write_text(source)
subprocess.run(['xcrun','clang','-Wall','-Wextra','-Werror','-fsanitize=address,undefined',
                '-fno-sanitize-recover=all',d/'test.c','-o',d/'test'],check=True)
data = subprocess.check_output([d/'test'],timeout=15)
(d/'result').write_bytes(data)
print(data.decode().strip())
