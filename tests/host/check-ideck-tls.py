#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Exercise Wine's actual TLS clear routine against a shared list of guest TEBs."""
import os
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[2]
source = (root / "build/ntdll-unix/virtual_ios.c").read_text()
begin = source.index("NTSTATUS virtual_clear_tls_index( ULONG index )")
end = source.index("\n}", begin) + 2

harness = r"""
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <signal.h>

typedef uint32_t ULONG;
typedef uintptr_t ULONG_PTR;
typedef int NTSTATUS;
typedef struct { ULONG TlsExpansionBitmapBits[32]; } PEB;
#define TLS_MINIMUM_AVAILABLE 64
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER -1
#define IOS_WOW_WINDOW_SIZE (1ULL << 32)
struct ios_wow_window { uintptr_t base; };
static struct ios_wow_window window;
static struct ios_wow_window *ios_wow_slot_at_base(uintptr_t b) {
    (void)b;
    return &window;
}
typedef struct { ULONG TlsSlots[64]; ULONG_PTR TlsExpansionSlots; } WOW_TEB;
struct ntdll_thread_data { struct ntdll_thread_data *next; };
typedef struct {
    PEB *Peb;
    struct ntdll_thread_data GdiTebBatch;
    ULONG_PTR TlsSlots[64], *TlsExpansionSlots;
    WOW_TEB *wow;
} TEB;
static PEB parent, child, *peb = &child, *owner;
static TEB threads[5];
static struct ntdll_thread_data *teb_list;
#define LIST_FOR_EACH_ENTRY(it,head,type,field) for ((it)=*(head); (it); (it)=(it)->next)
#define CONTAINING_RECORD(p,T,f) ((T*)((char*)(p)-offsetof(T,f)))
static PEB *ios_jit_current_peb(void) { return owner; }
static WOW_TEB *get_wow_teb(TEB *t) { return t->wow; }
static int locked;
#define server_enter_uninterrupted_section(m,s) do { (void)(s); assert(!locked); locked=1; } while (0)
#define server_leave_uninterrupted_section(m,s) do { (void)(s); assert(locked); locked=0; } while (0)
"""

cases = r"""
int main(void) {
    ULONG_PTR expansion[3][1024] = {{0}};
    WOW_TEB wow[2] = {0};
    ULONG wow_expansion[2][1024] = {{0}};
    for (int i=0;i<5;i++) {
        TEB *t = &threads[i];
        t->Peb = (i==0 || i==3) ? &parent : &child;
        t->GdiTebBatch.next = teb_list;
        teb_list = &t->GdiTebBatch;
        t->TlsSlots[63] = 12;
        if (i<3) {
            t->TlsExpansionSlots = expansion[i];
            expansion[i][1023] = 17;
        } else {
            t->wow = &wow[i-3];
            t->wow->TlsSlots[63] = 42;
            t->wow->TlsExpansionSlots = (ULONG_PTR)wow_expansion[i-3];
            wow_expansion[i-3][1023] = 47;
        }
    }
    assert(virtual_clear_tls_index(63)==STATUS_INVALID_PARAMETER);
    assert(threads[0].TlsSlots[63]==12 && threads[1].TlsSlots[63]==12);
    owner = &child;
    assert(virtual_clear_tls_index(1088)==STATUS_INVALID_PARAMETER);
    assert(virtual_clear_tls_index(63)==0);
    assert(virtual_clear_tls_index(1087)==0);
    assert(threads[0].TlsSlots[63]==12 && expansion[0][1023]==17);
    assert(wow[0].TlsSlots[63]==42 && wow_expansion[0][1023]==47);
    for (int i=1;i<=2;i++)
        assert(!threads[i].TlsSlots[63] && !expansion[i][1023]);
    assert(!wow[1].TlsSlots[63] && !wow_expansion[1][1023]);
    assert(threads[4].TlsSlots[63]==12);
    owner = &parent; /* Global peb still points to the last child. */
    threads[1].TlsSlots[63]=24;
    expansion[1][1023]=27;
    assert(virtual_clear_tls_index(63)==0 && virtual_clear_tls_index(1087)==0);
    assert(!threads[0].TlsSlots[63] && !expansion[0][1023]);
    assert(threads[1].TlsSlots[63]==24 && expansion[1][1023]==27);
    assert(!wow[0].TlsSlots[63] && !wow_expansion[0][1023]);
    assert(!locked);
}
"""
with tempfile.TemporaryDirectory() as directory:
    exe = Path(directory) / "tls"
    subprocess.run([os.environ.get("CC", "cc"), "-DWINE_IOS", "-D_WIN64",
                    "-x", "c", "-", "-o", exe], check=True, text=True,
                   input=harness + source[begin:end] + cases)
    subprocess.run([exe], check=True)
print("PASS separate guest TLS for native and WoW64 threads, inline and expanded slots")
