#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Offline checks against private, pinned lsteamclient headers. No device access."""
from pathlib import Path
import argparse
import subprocess
from client017_abi import NAMES, declarations, emit
from paired_methods import CURRENT, emit_methods

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('upstream', type=Path)
parser.add_argument('--paired', action='store_true', help='Also require the pinned Unix method units')
parser.add_argument('--current', action='store_true', help='Emit current fixtures for test-client-unix.py --current')
parser.add_argument('output', type=Path)
args = parser.parse_args()
out = args.output.resolve()
out.mkdir(mode=0o700)
lab = Path(__file__).resolve().parents[1]
guest, tests = lab / 'guest', lab / 'tests'
emit(args.upstream, out / 'Client017ABI.h')
types = NAMES
parts = declarations(args.upstream)[1]
if args.current and not args.paired:
    parser.error('--current requires --paired')
if args.paired:
    result = emit_methods(args.upstream, out / 'PairedMethods.h', with_current=args.current)
    parts.extend(result if args.current else [result])
    types += ('u_ISteamApps_STEAMAPPS_INTERFACE_VERSION009',)
    if args.current:
        types += tuple('u_' + n for n in CURRENT)
# Trap every unexpected virtual method, including methods with similar names.
with (out / 'Client017Fixtures.h').open('x') as stream:
    for i, block in enumerate(parts):
        stream.write(f'struct Fixture{i} : {types[i]} {{\n')
        for line in block.splitlines():
            if 'virtual ' in line:
                assert line.endswith(' = 0;')
                stream.write(line[:-5].replace('U_CDECL', '')+' override { __builtin_trap(); }\n')
        stream.write('};\n')
flags = ['-Wall','-Wextra','-Werror','-Wno-unused-function','-I',out,'-I',guest,
         '-fsanitize=address,undefined','-fno-sanitize-recover=all']
defs = ['-DIDECK_LAB_'+x+'=1' for x in ('LOADED_FACTORY','CLIENT_VIEWS','GLOBAL_PIPE',
                                       'PLAY_ROUNDS','FACTORY_CALLS','CLIENT017')]
if args.paired:
    defs.append('-DIDECK_LAB_PAIRED_METHODS=1')
control = 'paired-control' if args.paired else 'client017-control'
adapter = 'PlayPaired.cpp' if args.paired else 'PlayClient017.cpp'

def check(*cmd):
    subprocess.run(['xcrun',*cmd],check=True,timeout=60)
check('clang',*flags,*defs,'-c',tests/(control+'.c'),'-o',out/'owner.o')
check('clang++','-std=c++17',*flags,tests/(control+'.cpp'),guest/adapter,
      out/'owner.o','-o',out/'check')
subprocess.run([out/'check'],check=True,timeout=12)
