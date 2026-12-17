#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.1-or-later
"""Stage two Wine PE inputs in a fresh private directory for the Air Lab.

Usage: stage-wine-provider-detach.py WINE_CHECKOUT NEW_DIRECTORY
Wine 9129e9684daaeae70da9435e7c6060e59392634e. Use the original
ntdll include paths when compiling the staged sources. Preserve the Wine
source headers. Do not write to the checkout or replace a running PE.
"""
import argparse
import hashlib
from pathlib import Path

PINS = {
    "loader.c": (
        "2c37e04bab1974bbd712158170ce0279e2cbe1d03b1e8387bc1d27b7cfc857ea",
        "68c46a80f1afc672e904ed1d0c233ee3cc0f39381f69fcb8a8e415491b1e4279",
    ),
    "signal_arm64ec.c": (
        "7278b590b38a67b429cbbcfd4bef26df1de389ec2c3f9bb155575700ffb4e218",
        "a3d3ea1da958895dbf1180a12c87527440b8acecc37af380e9c94e642f6ba34a",
    ),
}


def once(text, old, new):
    if text.count(old) != 1:
        raise ValueError("Wine source anchor mismatch")
    return text.replace(old, new)


def loader(s):
    anchor='static void process_detach(void)\n{'
    s=once(s,anchor,'''#ifdef __arm64ec__
/* The translation provider owns native resources. During its own final
 * detach, freeing them must not reenter its partially destructed tracker.
 * Ordinary module unload and other threads keep their notifications. */
static HMODULE lab_translation_provider;
TEB *lab_provider_detach_owner;
unsigned int lab_provider_detach_frees;
#endif

'''+anchor)
    a=s.index('            MODULE_InitDLL(',s.index(anchor))
    b=s.index('            call_ldr_notifications(',a)
    call=s[a:b]
    return once(s[:a]+'''#ifdef __arm64ec__
            if (process_detaching && mod->DllBase == lab_translation_provider)
            {
                lab_provider_detach_frees = 0;
                __atomic_store_n( &lab_provider_detach_owner, NtCurrentTeb(), __ATOMIC_RELEASE );
                MODULE_InitDLL( CONTAINING_RECORD(mod, WINE_MODREF, ldr),
                                DLL_PROCESS_DETACH, ULongToPtr(process_detaching) );
                __atomic_store_n( &lab_provider_detach_owner, NULL, __ATOMIC_RELEASE );
                ERR( "[lab-provider-detach] complete frees=%u\\n", lab_provider_detach_frees );
            }
            else
#endif
'''    + ''.join('    '+line.rstrip()+'\n' for line in call.splitlines(True))+s[b:],
    '    /* Phase 1.5: attach xtajit64', '    lab_translation_provider = wm->ldr.DllBase;\n\n    /* Phase 1.5: attach xtajit64')


def signal(s):
    a=s.index('    if (!enter_syscall_callback())',s.index('NTSTATUS SYSCALL_API NtFreeVirtualMemory( HANDLE process, PVOID *addr_ptr, SIZE_T *size_ptr, ULONG type )\n{'))
    return s[:a]+'''    extern TEB *lab_provider_detach_owner;
    extern unsigned int lab_provider_detach_frees;
    TEB *owner = __atomic_load_n( &lab_provider_detach_owner, __ATOMIC_ACQUIRE );

    /* Only the provider itself, under final process detach on this thread.
     * Preserve the raw Wine memory operation and its result unchanged. */
    if (owner && is_current && owner == NtCurrentTeb())
    {
        ++lab_provider_detach_frees;
        return syscall_NtFreeVirtualMemory( process, addr_ptr, size_ptr, type );
    }

'''+s[a:]

def stage(source, destination):
    checkout = source.resolve(strict=True)
    target = destination.resolve()
    if target == checkout or checkout in target.parents:
        raise ValueError("Use a private directory outside Wine")
    prepared = {}
    for name, change in (("loader.c", loader), ("signal_arm64ec.c", signal)):
        raw = (checkout / "dlls/ntdll" / name).read_bytes()
        before, after = PINS[name]
        if hashlib.sha256(raw).hexdigest() != before:
            raise ValueError(f"{name} is not the pinned source")
        data = change(raw.decode()).encode()
        if hashlib.sha256(data).hexdigest() != after:
            raise ValueError(f"{name} output differs from the verified Lab input")
        prepared[name] = data
    target.mkdir(mode=0o700)
    for name, data in prepared.items():
        with (target / name).open("xb") as f:
            f.write(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    stage(args.source, args.destination)
