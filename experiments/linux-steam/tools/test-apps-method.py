#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Offline Apps009 checks. Output must be a new private directory.
--frames accepts a pair of 24-byte diagnostic files from the same Play.
--cross accepts a local llvm-mingw bin directory, lsteamclient source
(e78e12322b45bb31e95420a98d41e9aa13c2c07f), Wine build and source include
directories. No SDK installation, device, prefix or client is accessed.
"""
import argparse
import hashlib
from pathlib import Path
import struct
import subprocess


def run(*args):
    return subprocess.run(args, check=True, timeout=60, stdout=subprocess.PIPE).stdout


def cross(out, lab, tools, client, build, source):
    header = client / 'unixlib_generated.h'
    if hashlib.sha256(header.read_bytes()).hexdigest() != (
            'eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15'):
        raise ValueError('Review the new compatibility method table first')
    cc = [tools / 'x86_64-w64-mingw32-clang', '-Os', '-std=gnu11', '-I', lab / 'guest']
    obj = out / 'abi.o'
    run(*cc, '-D__WINESRC__', '-Wno-pragma-pack', '-fms-extensions',
        '-I', client, '-I', build, '-I', source, '-c', lab / 'tests/apps-method-abi.c',
        '-o', obj)
    data = obj.read_bytes()
    machine, count, _, _, _, optional, _ = struct.unpack_from('<HHIIIHH', data)
    if machine != 0x8664 or optional:
        raise ValueError('Expected x64 COFF')
    sections = [20 + 40*i for i in range(count)]
    offset, = [i for i in sections if data[i:i+8] == b'.ideck\0\0']
    size, start = struct.unpack_from('<II', data, offset + 16)
    entries = list(struct.iter_unpack('<II', data[start:start+size]))
    expected = [(0, 26), (4, 24), (3457, 12), (3459, 16), (3472, 32),
                (3462, 32), (3466, 28), (174, 12), (151, 9), (6277, 9),
                (6524, 12), (6, 29), (5, 37), (8, 5), (3461, 16), (3458, 13)]
    if entries != expected:
        raise ValueError(f'Review changed x64 method ABI {entries}')
    print('x64 method codes and argument sizes', entries)

    flags = ['-DIDECK_LAB_' + name for name in (
        'LOADED_FACTORY', 'PLAY_ROUNDS', 'CLIENT_VIEWS', 'WINE_ROUND_TABLE', 'GLOBAL_PIPE')]
    binary = out / 'method.exe'
    # Retain the opt-in method for the linker check only. No DLL export.
    run(*cc, *flags, '-DIDECK_LAB_APPS_METHOD', '-Wall', '-Wextra', '-Werror',
        '-ffreestanding', '-fno-stack-protector', '-nostdlib',
        '-Wl,--no-insert-timestamp,-e,mainCRTStartup,--undefined=ideck_windows_apps_method',
        lab / 'guest/windows-play-rounds.c', '-lkernel32', '-o', binary)
    dis = run(tools / 'llvm-objdump', '-d', binary)
    body = dis.split(b'<ideck_windows_apps_method>:', 1)[1].split(b'\n\n', 1)[0]
    if not all(name in body for name in (b'<__imp_GetCurrentThreadId>', b'<exchange>')):
        raise ValueError('Review method thread and exchange calls')
    print('PE link only', hashlib.sha256(binary.read_bytes()).hexdigest())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--frames', type=Path, nargs=2)
    parser.add_argument('--cross', type=Path, nargs=4)
    args = parser.parse_args()
    out = args.output.absolute()
    out.mkdir(mode=0o700)
    lab = Path(__file__).resolve().parents[1]
    host = out / 'control'
    run('xcrun', 'clang', '-std=c11', '-Wall', '-Wextra', '-Werror',
        '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-I', lab / 'guest',
        lab / 'tests/apps-method-control.c', '-o', host)
    print(run(host).decode().strip())
    if args.frames:
        print(run(host, *args.frames).decode().strip())
    if args.cross:
        cross(out, lab, *args.cross)


if __name__ == '__main__':
    main()
