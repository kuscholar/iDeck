#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Exercise the real atomic swapchain registry with a stub layer queue."""
from pathlib import Path
import subprocess, tempfile

root = Path(__file__).resolve().parents[2]
src = (root/'app/Madeira/Winios/Winios.m').read_text()
server = (root/'build/wineserver/window_ios.c').read_text()
assert 'else free_window_handle( win );' in server
site = server.index('winios_retire_server_swapchain( win->handle );')
assert server.index('free_user_handle( win->handle );', site) < server.index('win->handle = 0;', site)
assert 'dispatch_async(dispatch_get_main_queue()' in src.split('static void winios_remove_layer(HWND hwnd) {')[1][:120]
def extract(sig):
    start = src.index(sig)
    return src[start:src.index('\n}', start)+2]
registry = src[src.index('#define WINIOS_SWAP_HWNDS'):src.index('/* The window\'s slot + 1')]
program = r"""
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdatomic.h>
#include <assert.h>
#include <string.h>
#include <pthread.h>
typedef void *HWND;
static _Atomic int retired;
static void winios_remove_layer(HWND w) {assert((uintptr_t)w==0x20160);retired++;}
""" + registry + '\n'.join(extract(x) for x in (
    'int winios_swapchain_hwnd(', 'int winios_swapchain_take(',
    'void winios_note_swapchain_hwnd(', 'static int winios_forget_swapchain_hwnd(',
    'void winios_retire_server_swapchain(')) + r"""
static void *worker(void *p) { winios_retire_server_swapchain((uintptr_t)p);return NULL; }
int main(void) {
    HWND target=(HWND)0x20160, other=(HWND)0x30160;
    winios_note_swapchain_hwnd(target);
    winios_note_swapchain_hwnd(other);
    setenv("MADEIRA_STEAM_UI_SESSION","0",1);
    winios_retire_server_swapchain(0x20160);
    assert(!retired && winios_swapchain_hwnd(target));
    setenv("MADEIRA_STEAM_UI_SESSION","1",1);
    winios_retire_server_swapchain(0);
    winios_retire_server_swapchain(0x160);
    assert(!retired);
    pthread_t t[16];
    for(int i=0;i<16;i++)assert(!pthread_create(&t[i],NULL,worker,target));
    for(int i=0;i<16;i++)pthread_join(t[i],NULL);
    assert(retired==1 && !winios_swapchain_hwnd(target) && winios_swapchain_hwnd(other));
    assert(winios_forget_swapchain_hwnd(other));
    winios_retire_server_swapchain(0x30160);
    assert(retired==1);
    puts("PASS desktop gate, exact HWND, one retirement, other generation and normal callback");
}
"""
with tempfile.TemporaryDirectory() as tmp:
    p=Path(tmp)
    (p/'test.c').write_text(program)
    subprocess.run(['clang','-Wall','-Wextra','-Werror','-pthread','-fsanitize=address,undefined',
                    str(p/'test.c'),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')],check=True)
