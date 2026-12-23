#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Bounded host control. No client installation, prefix, game or credentials."""
import argparse
import json
import hashlib
import runpy
import struct
import subprocess
from pathlib import Path
from client017_abi import pinned
from client_unix import generate
from client_loader import stage

parser = argparse.ArgumentParser(description=__doc__)
for name in ('output', 'upstream', 'paired', 'pe', 'virtual'):
    parser.add_argument(name, type=Path)
parser.add_argument('--current', action='store_true', help='Use the paired current User and Utils fixtures')
parser.add_argument('--repeat-factory', action='store_true', help='Require the same client on a second PE lookup')
parser.add_argument('--known-interface', action='store_true', help='Ask the Linux client to recognize Apps009')
parser.add_argument('--apps-session', action='store_true', help='Serve on-demand Apps009 calls on one live pipe')
parser.add_argument('--version-views', action='store_true', help='Query current Linux utility and user interface versions')
parser.add_argument('--pipe-views', action='store_true', help='Resolve User and Utils on the dedicated pipe')
parser.add_argument('--pipe-events', action='store_true', help='Exercise fieldless events and PE release')
args = parser.parse_args()
if args.pipe_events and not args.pipe_views:
    parser.error('--pipe-events requires --pipe-views')
if args.pipe_views and not args.version_views:
    parser.error('--pipe-views requires --version-views')
if args.version_views and not args.apps_session:
    parser.error('--version-views requires --apps-session')
if args.apps_session and (not args.current or args.repeat_factory):
    parser.error('--apps-session requires --current without --repeat-factory')
if args.known_interface and not args.repeat_factory:
    parser.error('--known-interface requires --repeat-factory')
out = args.output.absolute()
out.mkdir(mode=0o700)
generate(args.upstream, out, known_interface=args.known_interface or args.apps_session,
         pipe_views=args.pipe_views, pipe_events=args.pipe_events)
if args.repeat_factory or args.apps_session:
    main = pinned(args.upstream / 'steamclient_main.c',
                  'b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9')
    start = main.index('\nstruct steamclient_interface\n{')
    end = main.index('\nvoid *get_unix_buffer(', start)
    (out / 'PinnedClientCache.inc').write_text(main[start:end])
lab = Path(__file__).resolve().parents[1]
tests, guest = lab / 'tests', lab / 'guest'
# Real descriptor, simulated Wine mapping. Verify the upstream code
# layout independently of the loader pin and use the same staged selector.
image = args.pe.read_bytes()
if args.pe.name != 'lsteamclient.dll' or hashlib.sha256(image).hexdigest() != (
        'e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c'):
    raise ValueError('Unexpected private x64 client')
pe = struct.unpack_from('<I', image, 60)[0]
count, = struct.unpack_from('<H', image, pe+6)
sections = pe+24+struct.unpack_from('<H', image, pe+20)[0]
executable = [struct.unpack_from('<8s4I', image, pos)
              for pos in range(sections, sections+40*count, 40)
              if struct.unpack_from('<I', image, pos+36)[0] & 0x20000000]
if executable != [(b'.text\0\0\0', 0xe2d16, 0x1000, 0xe2e00, 0x400)]:
    raise ValueError('Review PE executable section')
staged = stage(args.virtual.read_bytes(), lab / 'app')
harness = runpy.run_path(str(lab / 'tools/test-steam-unixlib.py'))['harness']
code = harness(staged).split('int main(void)')[0]
(out / 'selector.inc').write_text('#define STATUS_ACCESS_DENIED 0xc0000022U\n' + code)
sdk = (tests / 'pipe-control.c').read_text().split('int main(void)')[0]
air = (tests / 'air-query-close.c').read_text().split('#if IDECK_LAB_PLAY_ROUNDS')[0]
owner = (tests / 'factory-wire-control.c').read_text().split('static int lab_attach')[0]
owner = owner.replace('#include <windows.h>', 'typedef unsigned DWORD; typedef int BOOL;')
(out / 'host.c').write_text(sdk + """
#undef CASE
#undef dlopen
#undef dlclose
""" + air + owner + '\n#include "client-unix-control.inc"\nvoid change_owner(void) { switched=true; }\n')
flags = ['-Wall', '-Wextra', '-Werror', '-Wno-unused-function',
         '-fsanitize=address,undefined', '-fno-sanitize-recover=all']
defs = ['-DIDECK_LAB_' + k + '=1' for k in
        ('LOADED_FACTORY', 'WINE_ROUND_TABLE', 'GLOBAL_PIPE', 'PLAY_ROUNDS',
         'CLIENT_VIEWS', 'FACTORY_CALLS', 'CLIENT017', 'PAIRED_METHODS', 'CLIENT_UNIX')]
if args.repeat_factory:
    defs.append('-DIDECK_LAB_REPEAT_FACTORY=1')
if args.known_interface:
    defs.append('-DIDECK_LAB_KNOWN_INTERFACE=1')
if args.pipe_events:
    defs.append('-DIDECK_LAB_PIPE_EVENTS=1')
if args.pipe_views:
    defs.append('-DIDECK_LAB_PIPE_VIEWS=1')
if args.version_views:
    defs.append('-DIDECK_LAB_VERSION_VIEWS=1')
if args.apps_session:
    defs.append('-DIDECK_LAB_APPS_SESSION=1')
if args.current:
    defs.append('-DIDECK_LAB_CURRENT_VIEWS=1')
subprocess.run(['xcrun', 'clang', *flags, *defs, '-I', out, '-I', guest,
                '-I', tests, '-I', lab / 'app', '-c', out / 'host.c', '-o', out / 'host.o'],
               check=True, timeout=60)
subprocess.run(['xcrun', 'clang++', '-std=c++17', *flags, *defs, '-I', args.paired,
                tests / 'paired-control.cpp', guest / 'PlayPaired.cpp', out / 'host.o',
                '-o', out / 'control'], check=True, timeout=60)
if args.apps_session:
    source = (guest / 'compatibility.c').read_text()
    start = source.index('static int wait_air_query(')
    end = source.index('\n}\n', start) + 3
    loop = source[start:end]
    waiter = out / 'wait.c'
    waiter.write_text(sdk + '\n#undef CASE\n' + (tests / 'apps-session-wait.c').read_text() + loop)
    subprocess.run(['xcrun', 'clang', *flags, *defs, '-I', guest, '-I', tests, '-I', lab / 'app',
                    '-c', waiter, '-o', out / 'wait.o'], check=True, timeout=60)
    subprocess.run(['xcrun', 'clang++', '-std=c++17', *flags, *defs, '-I', args.paired,
                    tests / 'paired-control.cpp', guest / 'PlayPaired.cpp', out / 'wait.o',
                    '-o', out / 'wait'], check=True, timeout=60)
    subprocess.run([out / 'wait'], check=True, timeout=15)
cases = {0: 0, 53: 2, 54: 4, 55: 6, 56: 8, 57: 3, 58: 8, 59: 2, 61: 2, 62: 3,
         130: 1, 133: 1, 140: 2, 141: 4, 142: 5, 143: 5, 144: 2,
         145: 3, 147: 1, 148: 6, 149: 8, 146: 3, 150: 1, 151: 3, 152: 6, 153: 0,
         154: 7, 155: 7, 156: 7, 157: 7, 158: 7, 159: 8}
cases.update((n, 6) for n in range(101, 125))
if args.current:
    cases.update((n, 7) for n in range(160, 176))
if args.repeat_factory:
    cases.update({56: 10, 58: 10, 149: 10, 180: 8, 181: 8, 182: 9, 183: 9,
                  184: 9, 185: 8, 186: 8, 187: 10, 188: 8, 189: 8, 190: 9, 191: 9, 192: 91,
                  193: 8, 194: 8, 195: 9})
if args.known_interface:
    cases.update({56: 12, 58: 12, 149: 12, 200: 11, 201: 11, 202: 11, 203: 11,
                  204: 11, 205: 11, 206: 11, 207: 10, 208: 11, 209: 11, 210: 11})
if args.apps_session:
    cases = {0: 0, 53: 2, 54: 4, 55: 6, 56: 8, 57: 3, 58: 8, 59: 2,
             130: 1, 133: 1, 140: 2, 141: 4, 142: 5, 143: 5, 144: 2,
             147: 1, 148: 6, 149: 8, 150: 1, 151: 3, 152: 6, 157: 7,
             300: 0, 301: 0, 302: 9, 303: 9, 304: 9, 305: 9, 306: 15, 307: 0, 308: 0}
    cases.update({310: 0, 311: 0, 312: 0, 313: 6, 314: 6,
                  315: 6, 316: 6, 317: 6, 318: 6, 319: 6, 320: 6, 321: 6,
                  322: 5, 323: 6, 324: 6, 325: 0, 326: 14})
    cases.update((n, 6) for n in range(101, 125))
    cases.update((n, 7) for n in range(160, 176))
if args.version_views:
    cases.update({330: 0, 331: 0, 332: 0})
    cases.update((n, 6) for n in range(333, 344))
if args.pipe_views:
    cases.update({350: 0, 351: 0, 352: 0})
    cases.update((n, 5) for n in range(353, 364))
    cases.update({364: 6, 365: 6, 366: 6})
if args.pipe_events:
    cases.update({370: 0, 371: 0, 372: 0, 373: 0, 374: 0})
    cases.update((n, 6) for n in range(375, 387))
    cases.update({387: 7, 388: 7, 389: 7, 390: 8, 391: 9, 392: 8, 393: 7, 394: 7})
results = {}
for mode, step in cases.items():
    folder = out / str(mode) / '12345678-1234-1234-1234-123456789abc'
    folder.mkdir(mode=0o700, parents=True)
    p = subprocess.run([out / 'control', str(mode), str(step), args.pe.absolute()], cwd=folder, timeout=15,
                       capture_output=True, text=True)
    if p.returncode or p.stderr or list(folder.iterdir()):
        raise RuntimeError((mode, p.returncode, p.stderr[:250]))
    results[mode] = p.stdout.strip()
(out / 'results.json').write_text(json.dumps(results, indent=2))
print(len(results), 'two-thread Unix client cases passed')
