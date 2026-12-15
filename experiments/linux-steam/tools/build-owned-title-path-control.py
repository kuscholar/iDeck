#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Prepare and build the opt-in owned Win32 path test from the pinned Lab snapshot."""

import argparse
from pathlib import Path
import hashlib
from types import ModuleType
import json
import os
import plistlib
import re
import shutil
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("base", type=Path, help="Private prepared Build 149 directory")
parser.add_argument("output_parent", type=Path, help="Verified writable private artifact directory")
parser.add_argument("owned_pe", type=Path, help="Owned Win32 path executable built from the experiment source")
parser.add_argument("llvm_mingw", type=Path, help="Existing pinned Madeira MinGW toolchain")
parser.add_argument("--prepare-only", action="store_true", help="Stage and record the scoped sources without building")
args = parser.parse_args()
tools = Path(__file__).resolve().parent
lab = tools.parent
repo = lab.parents[1]
pinned_source = '5d346dd67e4604501d9674a444c265577c585a3f'
base = args.base.resolve(strict=True)
compiler = args.llvm_mingw.resolve(strict=True)
private = args.output_parent.resolve(strict=True)
owned_pe = args.owned_pe.resolve(strict=True)
if not base.is_dir() or not compiler.is_dir() or not private.is_dir():
    parser.error("The base, compiler and private output parent must already be directories")

def sha(path):
    with path.open('rb') as stream:
        digest = hashlib.sha256()
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
        return digest.hexdigest()

def run(*args):
    return subprocess.check_output(list(map(str, args)), stderr=subprocess.STDOUT, timeout=90)

def original(relative):
    return run('git', '-C', repo, 'show', pinned_source + ':' + str((lab/relative).relative_to(repo)))

def module(name):
    relative = 'tools/' + name + '.py'
    result = ModuleType(name)
    exec(compile(original(relative), str(lab/relative), 'exec'), result.__dict__)
    return result

def replace(source, old, new):
    assert source.count(old) == 1, old
    return source.replace(old, new)

disk = plistlib.loads(run('/usr/sbin/diskutil', 'info', '-plist', '/Volumes/easystore'))
assert disk['VolumeUUID'] == '580CADCD-33F5-4D78-9530-2287615873CA'
migration = json.loads(Path('/Volumes/easystore/Codex/migration-20261031/status.json').read_text())
assert migration['stage'] == 'migration_complete_external_rollback_retained'
assert private.is_relative_to(Path('/Volumes/easystore'))
assert run('git', '-C', repo, 'branch', '--show-current').decode().strip() == 'experiment/linux-steam-madeira-ipad'
assert run('git', '-C', repo, 'remote', 'get-url', 'origin').decode().strip() == 'https://github.com/kuscholar/iDeck.git'
previous = json.loads((base / 'prepare-evidence.json').read_bytes())
assert sha(base / 'libideck_linux_frontend.a') == previous['new_frontend_archive_sha256']
assert previous['new_frontend_archive_sha256'] == '46754028d60983451105130d76421d174c753e70c7ef5d4b9056a98834fab782'
out = Path(tempfile.mkdtemp(prefix='build151-', dir=private))
source = out / 'source'
native = source / 'app/Madeira'
print(out.name, flush=True)
run('/bin/cp', '-cRp', base / 'source', source)

project = source / 'app/Madeira.xcodeproj'
project_file = project / 'project.pbxproj'
text = project_file.read_text()
copy_inputs = ('LabOwnedTitlePath.h', 'LabOwnedTitlePath.c', 'LabOwnedTitlePath.swift', 'TitlePrefixBinding.h',
               'TitlePrefixBinding.c', 'WineInitialJoin.h', 'WineInitialJoin.c', 'owned-title-path.exe',
               'RetainedFrontend.h', 'ToolInstall.h', 'LinuxLabRuntime.h', 'LinuxSteamViewController.h',
               'LaunchProtocol.h', 'GameFiles.h', 'WindowsLaunchMap.h')
generated = {}
for name in copy_inputs:
    target = native / name
    assert not target.exists(), name
    if name == 'owned-title-path.exe':
        shutil.copy2(owned_pe, target)
    elif name in ('LabOwnedTitlePath.h', 'LabOwnedTitlePath.c', 'LabOwnedTitlePath.swift'):
        shutil.copy2(lab / 'app' / name, target)
    else:
        target.write_bytes(original('app/' + name))
    generated[name] = sha(target)
swift = native / 'LabOwnedTitlePath.swift'
assert sha(owned_pe) == '355b09fa86b6cd68af8e45e4eab280e3a6ad6adbefa88b204d426e49e73e2052'
assert sha(owned_pe) in swift.read_text()
assert sha(native / 'prefix-template.tar.gz') == '7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f'
wine_initial = module('wine-initial-join')
wine_owned = module('wine-owned-http-launch')
for name, patch in (
    ('WineProcessBridge.m', lambda s: wine_owned.patched(wine_initial.patched(s))),
    ('WineServerBridge.m', lambda s: wine_owned.patched_server(wine_initial.patched_server(s)))
):
    path = native / name
    patched = patch(path.read_text())
    if name == 'WineProcessBridge.m':
        patched = '#include "LabOwnedTitlePath.h"\n' + patched
        start = patched.index('    char expected[128];\n')
        end = patched.index('    return lab_wine_process_start(prefix_path, &report, &owned_fixture_marker);', start)
        patched = patched[:start] + '''    const char *cwd = getenv("MADEIRA_WORKDIR");
    if (!exe || strcmp(exe, IDECK_OWNED_TITLE_EXE) || !cwd ||
        strcmp(cwd, IDECK_OWNED_TITLE_CWD) || getenv("MADEIRA_ARGS") ||
        getenv("MADEIRA_DESKTOP")) return -1;
''' + patched[end:]
        first = patched.index('        char fixture_label[] = ')
        last = patched.index('else if (madeira_args && *madeira_args) {', first)
        patched = patched[:first] + '        if (arg != &owned_fixture_marker && madeira_args && *madeira_args) {' + patched[last + len('else if (madeira_args && *madeira_args) {'):]
        patched = patched.replace('ideck_lab_wine_start_owned_typed_fixture', 'ideck_lab_wine_start_owned_title_path')
    path.write_text(patched)
    generated[name] = sha(path)

main = native / 'HybridLinuxMain.m'
anchor = '        [self.window makeKeyAndVisible];return;\n    }\n    UIViewController *controller = [UIViewController new];'
main.write_text(replace(main.read_text(), anchor, '''        [self.window makeKeyAndVisible];
        if (!conflict) {
            extern void ideck_lab_offer_owned_title_path(const void *);
            ideck_lab_offer_owned_title_path((__bridge const void *)self.window.rootViewController);
        }
        return;
    }
    UIViewController *controller = [UIViewController new];'''))
generated[main.name] = sha(main)
previous_main = re.search(r'C0E100000000000000000002 /\* HybridLinuxMain\.m \*/ = \{.*?path = "([^"]+)";', text)
assert previous_main
text = replace(text, '"' + previous_main.group(1) + '"', '"' + str(main) + '"')
# Expose only the linked diagnostic functions to Swift.
header = native / 'Madeira-Bridging-Header.h'
with header.open('a') as fh:
    fh.write('''
#include "LabOwnedTitlePath.h"
#include "WineInitialJoin.h"
#include "RetainedFrontend.h"
#include "LinuxLabRuntime.h"
#include "LinuxSteamViewController.h"
int ideck_lab_owned_wineserver_start(const char *, uint64_t, const char *);
int ideck_lab_owned_wineserver_stop(uint64_t, const char *);
int ideck_lab_wine_start_owned_title_path(const char *, uint64_t, const char *);
''')
generated[header.name] = sha(header)
for i, (name, typ) in enumerate([
    ('LabOwnedTitlePath.swift','sourcecode.swift'), ('LabOwnedTitlePath.c','sourcecode.c.c'),
    ('WineInitialJoin.c','sourcecode.c.c'), ('TitlePrefixBinding.c','sourcecode.c.c'),
    ('owned-title-path.exe','file'),
], start=1000):
    ref = f'D3ED150000000000{i:08d}'
    build = f'D3ED150010000000{i:08d}'
    text = replace(text, '/* End PBXBuildFile section */',
                   f'\t\t{build} = {{isa = PBXBuildFile; fileRef = {ref}; }};\n/* End PBXBuildFile section */')
    text = replace(text, '/* End PBXFileReference section */',
                   f'\t\t{ref} = {{isa = PBXFileReference; lastKnownFileType = {typ}; path = {json.dumps(str(native/name))}; sourceTree = "<absolute>"; }};\n/* End PBXFileReference section */')
    anchor = ('\t\t\t\tA1000040 /* prefix-template.tar.gz in Resources */,' if typ == 'file' else
              '\t\t\t\tA1000030 /* WineProcessBridge.m in Sources */,')
    text = replace(text, anchor, anchor + f'\n\t\t\t\t{build},')
project_file.write_text(text)
(out / 'preparation.json').write_text(json.dumps({
    'build': 151, 'source': pinned_source, 'scope': 'owned Windows path fixture only',
    'inputs_sha256': generated, 'unchanged_build149_frontend_sha256': previous['new_frontend_archive_sha256'],
    'preparation_base_sha256': sha(base / 'prepare-evidence.json'), 'bundled_template_sha256': sha(native / 'prefix-template.tar.gz')
}, indent=2) + '\n')

if args.prepare_only:
    raise SystemExit(0)

with (out / 'xcode.private.log').open('wb') as log:
    status = subprocess.run(['xcodebuild', '-project', str(project), '-scheme', 'Madeira',
        '-configuration', 'Debug', '-destination', 'generic/platform=iOS', '-derivedDataPath', str(out/'xcode'),
        'CODE_SIGNING_ALLOWED=NO', 'ENABLE_DEBUG_DYLIB=NO', 'CURRENT_PROJECT_VERSION=151',
        'MADEIRA_BUNDLE_IDENTIFIER=com.kuschqin.ideck.freshtest',
        'INFOPLIST_KEY_CFBundleDisplayName=iDeck Linux Lab', 'build'],
        env={**os.environ, 'LLVM_MINGW': str(compiler)}, stdout=log, stderr=subprocess.STDOUT, timeout=500).returncode
(out / 'build-result.json').write_text(json.dumps({'exit_code': status, 'installed': False, 'signed': False}) + '\n')
if status:
    raise SystemExit(f'Xcode build returned {status}. See private log.')
