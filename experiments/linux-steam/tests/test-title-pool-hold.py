#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Compare retained Lab loops before and after the Ratatan limit in a fixed-gap model."""
from pathlib import Path
import subprocess
import sys
import tempfile

from title_pool_hold import allocator

# Input is the private staged Lab allocator, before the title-specific limit.

stock = Path(sys.argv[1]).read_bytes()
staged = allocator(stock).decode()
for bad in (stock + b' ', staged.encode()):
    try:
        allocator(bad)
    except ValueError:
        continue
    raise AssertionError('accepted unexpected input')


def claim(source, name):
    start = source.index('static void madeira_early_va_claim(void)')
    end = source.index('    /* ml1135: NAME', start)
    return source[start:end].replace('madeira_early_va_claim', name) + '}\n'


model = r"""
#include <assert.h>
#include <string.h>
typedef unsigned long vm_address_t, vm_size_t;
#define KERN_SUCCESS 0
#define VM_PROT_NONE 0
#define VM_FLAGS_FIXED 0
#define mach_task_self() 1
#define M (1ul<<20)
static char *args[]={"lab",0,0,0}, **argv=args;
static int argc, held, protections;
static unsigned long gap, last, madeira_early_window_base, madeira_early_window_size;
static unsigned long madeira_early_pool_base, madeira_early_pool_size;
static int *_NSGetArgc(void) { return &argc; }
static char ***_NSGetArgv(void) { return &argv; }
static int vm_allocate(int task, unsigned long *a, unsigned long size, int flags) {
    assert(task==1 && flags==VM_FLAGS_FIXED);
    if (*a==0x140000000ul) { assert(size==128*M); return !held; }
    assert(*a==0x148000000ul && size==last-16*M && size>=128*M);
    last=size;
    return size>gap;
}
static void vm_protect(int task,unsigned long a,unsigned long size,int max,int prot) {
    assert(task==1 && !max && prot==VM_PROT_NONE);
    assert((a==0x140000000ul && held && size==128*M) ||
           (a==0x148000000ul && size<=gap));
    protections++;
}
"""
checks = r"""
int main(void) {
    for (held=0; held<=1; ++held)
    for (int flags=0; flags<8; ++flags)
    for (unsigned i=0;i<=1025;++i)
    for (int lab=0; lab<=1; ++lab) {
        argc=1;
        if (flags&1) args[argc++]="linux-steam-retained-frontend";
        if (flags&2) args[argc++]="linux-steam-original-ratatan";
        if ((flags&4) && argc==3) {
            char *tmp=args[1]; args[1]=args[2]; args[2]=tmp;
        } else if (flags&4) args[argc++]="linux-steam-original-ratatan-other";
        args[argc]=0;
        unsigned max=lab && held && (flags&3)==3 ? 512:1024;
        gap=i*M; last=(max+16)*M; protections=0;
        madeira_early_window_base=madeira_early_window_size=0;
        madeira_early_pool_base=madeira_early_pool_size=0;
        if (lab) staged(); else original();
        unsigned min=held && (flags&1) ? 128:256;
        unsigned want=i<min ? 0 : i/16*16;
        if (want>max) want=max;
        assert(madeira_early_pool_size==want*M);
        assert(madeira_early_pool_base==(want ? 0x148000000ul:0));
        assert(protections==held+!!want);
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    src = root/'control.c'
    src.write_text(model + claim(stock.decode(), 'original') + claim(staged, 'staged') + checks)
    subprocess.run(['clang','-Wall','-Wextra','-Werror','-fsanitize=address,undefined',
                    src,'-o',root/'control'], check=True, timeout=60)
    subprocess.run([root/'control'], check=True, timeout=10)
    print('32832 modeled startup cases passed and two altered inputs refused')
