#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Offline checks against private, pinned lsteamclient headers. No device access."""
from pathlib import Path
import argparse
import subprocess
from client017_abi import NAMES, declarations, emit

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('upstream', type=Path)
parser.add_argument('output', type=Path)
args = parser.parse_args()
out = args.output.resolve()
out.mkdir(mode=0o700)
lab = Path(__file__).resolve().parents[1]
guest, tests = lab / 'guest', lab / 'tests'
emit(args.upstream, out / 'Client017ABI.h')
# Trap every unexpected virtual method, including methods with similar names.
with (out / 'Client017Fixtures.h').open('x') as stream:
    for i, block in enumerate(declarations(args.upstream)[1]):
        stream.write(f'struct Fixture{i} : {NAMES[i]} {{\n')
        for line in block.splitlines():
            if 'virtual ' in line:
                assert line.endswith(' = 0;')
                stream.write(line[:-5].replace('U_CDECL', '')+' override { __builtin_trap(); }\n')
        stream.write('};\n')
flags = ['-Wall','-Wextra','-Werror','-Wno-unused-function','-I',out,'-I',guest,
         '-fsanitize=address,undefined','-fno-sanitize-recover=all']
defs = ['-DIDECK_LAB_'+x+'=1' for x in ('LOADED_FACTORY','CLIENT_VIEWS','GLOBAL_PIPE',
                                       'PLAY_ROUNDS','FACTORY_CALLS','CLIENT017')]
def check(*cmd):
    subprocess.run(['xcrun',*cmd],check=True,timeout=60)
check('clang',*flags,*defs,'-c',tests/'client017-control.c','-o',out/'owner.o')
check('clang++','-std=c++17',*flags,tests/'client017-control.cpp',guest/'PlayClient017.cpp',
      out/'owner.o','-o',out/'check')
subprocess.run([out/'check'],check=True,timeout=12)
