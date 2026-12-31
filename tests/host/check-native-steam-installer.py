#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build and exercise the native installer on macOS without network or a phone.

Supply --duo DIR to repeat Windows checks on a private Duo 132 package.
The work directory should be on APFS for clonefile and RENAME_SWAP.
"""
import argparse
import hashlib
import io
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[2]


def zip_bytes(entries):
    f = io.BytesIO()
    with zipfile.ZipFile(f, 'w', zipfile.ZIP_DEFLATED) as z:
        for name, data in entries.items():
            z.writestr(name, data)
    return f.getvalue()


def fixtures(tmp, duo):
    for d in ['Documents', 'Bundle', 'Server', 'mod']:
        (tmp / d).mkdir()
    bundle = tmp / 'Bundle'
    if duo:
        for name in ['DuoWindows.zip', 'windows-pack.json']:
            shutil.copy(duo / name, bundle / name)
    else:
        names = [
            'libwindows.dylib', 'windows.state', 'aarch64-windows/ntdll.dll',
            'arm64ec-windows/ntdll.dll', 'i386-windows/ntdll.dll', 'compat/love/lua51.dll']
        names += [f'arm64ec-windows/file{i}.dll' for i in range(154 - len(names))]
        d = zip_bytes({name: 'fixture' for name in names})
        (bundle / 'DuoWindows.zip').write_bytes(d)
        (bundle / 'windows-pack.json').write_text(json.dumps({
            'asset': 'DuoWindows.zip', 'sha256': hashlib.sha256(d).hexdigest(), 'size': len(d),
            'source_pack': '6a2cbeba77b752bae2e47dcc60096674d2b8cf9c8baff68ae6590c90aa4adc62'}))
    with zipfile.ZipFile(bundle / 'DuoWindows.zip') as z:
        inventory = {name: hashlib.sha256(z.read(name)).hexdigest() for name in z.namelist()}
    assert len(inventory) == 154
    (bundle / 'windows-files.json').write_text(json.dumps(inventory))
    (tmp / 'invalid-path.zip').write_bytes(zip_bytes({'../outside': 'reject'}))
    corrupt = bytearray(zip_bytes({'dummy': 'fixture'}))
    # A malformed local-header offset must fail before dereferencing the offset.
    i = corrupt.index(b'PK\x01\x02') + 42
    corrupt[i:i+4] = b'\xff' * 4
    (tmp / 'bad-offset.zip').write_bytes(corrupt)
    for platform, entries in [('osx', {
            'bins_osx': 'steamui.dylib', 'bins_client_osx': 'steamclient.dylib',
            'webhelpers_osx': 'helper', 'webkit_osx': 'engine',
            'steamui_websrc_all': 'steamui/fixture.html'}),
            ('linuxarm64', {'bins_misc_linuxarm64': 'legacycompat/fixture.dll'})]:
        manifest = [f'"{platform}"', '{', '"version" "100"']
        for name, member in entries.items():
            raw = zip_bytes({member: name})
            digest = hashlib.sha256(raw).hexdigest()
            (tmp / 'Server' / (name + '.zip')).write_bytes(raw)
            manifest.append(f'"{name}" {{ "file" "{name}.zip" "sha2" "{digest}" "size" "{len(raw)}" }}')
        (tmp / 'Server' / ('steam_client_' + platform)).write_text('\n'.join(manifest + ['}']))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--workdir', type=Path, required=True)
    parser.add_argument('--duo', type=Path)
    args = parser.parse_args()
    args.workdir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.workdir.resolve()) as work:
        tmp = Path(work)
        fixtures(tmp, args.duo)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(tmp / 'mod'))
        exe = tmp / 'Bundle' / 'test-installer'
        subprocess.run(['xcrun', '--sdk', 'macosx', 'clang', '-fobjc-arc', '-Wall', '-Werror',
                        '-I', str(ROOT / 'app' / 'NativeSteam'),
                        str(Path(__file__).with_name('native-steam-installer.m').resolve()),
                        '-framework', 'Foundation', '-lz', '-o', str(exe)], cwd=tmp, env=env, check=True)
        subprocess.run([str(exe)], cwd=tmp, env=env, check=True, timeout=120)
        subprocess.run([str(exe), 'restart'], cwd=tmp, env=env, check=True, timeout=120)


if __name__ == '__main__':
    main()
