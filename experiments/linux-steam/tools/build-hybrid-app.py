#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Prepare/build a PRIVATE isolated full Madeira + real Linux frontend app.

Tracked app/build sources come from this experiment, never a different worktree.
Only explicit prepared build payloads supplement that source; no account, game,
prefix/data migration, provisioning, install or FEX source edit. The normal app
project stays untouched. The private copy uses Linux Lab's actual entry point;
Wine/FEX/DXMT remain compiled/linked but are NOT automatically started here.
This is private research, not permission to redistribute a combined binary.
"""
import argparse
import hashlib
import importlib.util
import json
import os
import plistlib
import re
from pathlib import Path
import shutil
import subprocess

p=argparse.ArgumentParser(description=__doc__)
for name in ('prepared','linux_runtime','artifacts','output'):p.add_argument(name,type=Path)
p.add_argument('--llvm-mingw',type=Path,required=True)
p.add_argument('--dependency-root',type=Path,help='Pinned read-only Wine/FEX headers/libraries when payload checkout lacks submodules')
p.add_argument('--build',action='store_true')
p.add_argument('--owned-http-libc', type=Path, help='Pinned AArch64 glibc for the optional owned HTTP probe')
p.add_argument('--owned-http-parent', type=Path, help='Exact private owned Windows fixture parent')
p.add_argument('--owned-http-child', type=Path, help='Exact private owned Windows HTTP fixture child')
p.add_argument('--owned-http-libnm0', type=Path, help='Exact authenticated arm64 Debian archive for isolated offline preparation')
p.add_argument('--owned-http-wine-control', action='store_true',
               help='Run the fixed owned Windows fixture while the private retained Linux guest is live')
p.add_argument('--steam-runtime-launcher-dir',type=Path,help='Private verified Valve ARM64 launcher service and launch client')
p.add_argument('--play-probe-elf',type=Path,help='Exact private ARM64 Play probe ELF for the Air Lab')
p.add_argument('--play-probe-sdk',type=Path,help='Verified private ARM64 public SDK paired with that Play probe')
p.add_argument('--owned-http-d3d11-readback', action='store_true',
               help='Use the pinned owned Windows child that also verifies D3D11 readback')
p.add_argument('--build-number',type=int,default=35)
p.add_argument('--madeira-setup',action='store_true',help='Explicit cold native setup mode, mutually exclusive with Linux experiments')
p.add_argument('--observe-wine-initial-join',action='store_true',help='Private Lab only: observe actual initial Wine pthread join; not full shutdown or return permission')
p.add_argument('--lab-bundle-identifier',default='com.kuschqin.ideck.linuxlab',help='Separate development ID ending .linuxlab, or the existing Air-authorized com.kuschqin.ideck.freshtest Lab')
a=p.parse_args();prepared,linux,base,out=(getattr(a,n).resolve() for n in ('prepared','linux_runtime','artifacts','output'))
assert all(str(x).startswith('/Volumes/easystore/') for x in (prepared,linux,base,out)) and not out.exists()
assert 1 <= a.build_number <= 2147483647
assert not a.observe_wine_initial_join or a.madeira_setup or a.owned_http_wine_control, 'Wine join observer requires an explicit native launch mode'
assert not a.owned_http_wine_control or (a.observe_wine_initial_join and not a.madeira_setup and
                                        a.lab_bundle_identifier == 'com.kuschqin.ideck.freshtest')
assert not a.owned_http_d3d11_readback or a.owned_http_wine_control
assert re.fullmatch(r'[A-Za-z][A-Za-z0-9-]*(?:\.[A-Za-z0-9-]+)+',a.lab_bundle_identifier)
assert a.lab_bundle_identifier.lower().endswith('.linuxlab') or a.lab_bundle_identifier=='com.kuschqin.ideck.freshtest','Never target the working app identity'
play_probe_enabled=a.play_probe_elf is not None
assert play_probe_enabled == (a.play_probe_sdk is not None)
assert not play_probe_enabled or (a.lab_bundle_identifier=='com.kuschqin.ideck.freshtest' and not a.madeira_setup)
repo=Path(__file__).resolve().parents[3];lab=repo/'experiments/linux-steam';hashof=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
deps=(a.dependency_root or prepared).resolve();assert str(deps).startswith('/Volumes/easystore/')
assert (deps/'FEX/.git').exists() and (deps/'wine/.git').exists(),'Dependency checkout must be initialized; do not mistake parent Git HEAD for submodule'
assert subprocess.check_output(['git','-C',str(deps/'FEX'),'rev-parse','HEAD'],text=True).strip()=='f59cab95659e8add0c88f0c76ec1cf483c536dbf'
assert subprocess.check_output(['git','-C',str(deps/'wine'),'rev-parse','HEAD'],text=True).strip()=='9129e9684daaeae70da9435e7c6060e59392634e'
runtime=linux/'runtime';e=json.loads((linux/'evidence.json').read_text())
if play_probe_enabled:
    assert e.get('native_launch_capture_enabled') is True, 'Play observation requires native launch capture'
    adapter_hashes={row['source']:row['source_sha256'] for row in e['native_adapter_objects']}
    for name in ('ToolInstall.c','LinuxSteamViewController.m','LabBridge.c'):
        source=lab/'app'/name
        assert adapter_hashes[str(source.relative_to(repo))]==hashof(source), name
owned_http_enabled = e.get('owned_http_diagnostic_enabled', False)
assert not (play_probe_enabled and owned_http_enabled), 'Original Play and the signed-out Windows control use separate runtime paths'
assert not a.owned_http_libnm0 or (owned_http_enabled and a.lab_bundle_identifier=='com.kuschqin.ideck.freshtest')
assert not a.owned_http_wine_control or (owned_http_enabled and e.get('host_wake_signal') == 'SIGURG' and
                                       e.get('sigpipe_policy') == 'shared-ignore-for-process')
assert owned_http_enabled == (a.owned_http_libc is not None), 'Explicit owned HTTP linker input must match the runtime diagnostic flag'
assert all((path is not None)==owned_http_enabled for path in (a.owned_http_parent,a.owned_http_child)), 'The exact Windows fixtures are required only with the owned HTTP diagnostic'
assert not a.madeira_setup or e.get('physical_Dock_storage_enabled') is True,'Cold setup requires qualified physical Dock storage'
assert not e.get('native_dock_request_staging_enabled') or a.madeira_setup,'Staged frontend requires explicit native Swift Lab adapters'
assert not e.get('native_setup_transition_enabled') or a.madeira_setup,'Native setup transition requires explicit Swift setup controller'
for name,h in e['archives_sha256'].items():assert hashof(runtime/name)==h,name
compiler=a.llvm_mingw.resolve()/'bin/x86_64-w64-mingw32-clang';assert compiler.is_file()
root_pins={x.split('=',1)[1].strip('"') for command in e.get('commands',[]) for x in command if x.startswith('-DIDECK_LAB_ROOTFS_SHA256=')}
assert len(root_pins)==1 and re.fullmatch('[0-9a-f]{64}',next(iter(root_pins))),'Qualified Linux artifact must record its actual compiled rootfs pin'
root_pin=next(iter(root_pins));ld_lld=base/'tool-bin/ld.lld';assert ld_lld.is_file()
out.mkdir(mode=0o700);stage=out/'source';stage.mkdir();copied=[];payload=[]
files=subprocess.check_output(['git','ls-files','-z','--','app','build','COPYING','LICENSE','LICENSE-EXCEPTION.md','LICENSES'],cwd=repo).split(b'\0')
for raw in files:
    if not raw:continue
    name=raw.decode();source=repo/name
    if not source.is_file():continue
    target=stage/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,target)
    copied.append({'source':name,'sha256':hashof(source)})
def supplement(source,target):
    assert source.exists(),source
    if source.is_dir():
        target.mkdir(parents=True,exist_ok=True)
        for child in source.iterdir():supplement(child,target/child.name)
    elif not target.exists():
        # Materialize a prepared file's bytes, never leave an output symlink
        # that a later bundle-copy/sign phase could write through.
        assert source.is_file(),source
        target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,target)
        payload.append({'source':str(source.relative_to(prepared)),'sha256':hashof(source),'bytes':source.stat().st_size})
    else:
        # Preserve all tracked source/notice files. Only supplement missing
        # private build inputs, never overwrite this branch with other source.
        assert target.is_file(),target
native=stage/'app/Madeira';origin=prepared/'app/Madeira'
libraries=('libwineserver.a','libntdll_unix.a','libwin32u_unix.a','libmadeira_rppairing.a','libdxmt_combined.a','libgnutls.a','libnettle.a','libhogweed.a','libgmp.a','libavformat.a','libavcodec.a','libswresample.a','libavutil.a')
for name in libraries:supplement(origin/name,native/name)
for name in ('nls','aarch64-windows','arm64ec-windows','i386-windows','x86_64-vcruntime','d3d12','licenses','legal','Steam64Compatibility'):
    supplement(origin/name,native/name)
supplement(origin/'prefix-template.tar.gz',native/'prefix-template.tar.gz')
supplement(prepared/'app/Frameworks/StikJIT.xcframework',stage/'app/Frameworks/StikJIT.xcframework')
# Optional Mono is copied only from its explicit build package, never an app
# prefix/account. Its inherited bundler modifies only the new output bundle.
mono=prepared/'build/wine-mono/wine-mono-11.0.0'
if mono.is_dir():supplement(mono,stage/'build/wine-mono/wine-mono-11.0.0')
swift=native/'MadeiraApp.swift';text=swift.read_text();assert text.count('\n@main\n')==1
swift.write_text(text.replace('\n@main\n','\n// Alternate entry exists only in this private Linux Lab build.\n'))
entry=native/'HybridLinuxMain.m';entry.write_bytes((lab/'app/main.m').read_bytes())
info=native/'Info.plist';metadata=plistlib.loads(info.read_bytes());metadata['CFBundleDisplayName']='iDeck Linux Lab';metadata['LinuxLabRootFSSHA256']=root_pin
# The original app uses SwiftUI's scene adoption; our private UIKit C entry
# requires the same explicit scene contract as the working standalone Lab.
scene_manifest=plistlib.loads((lab/'app/Info.plist').read_bytes())['UIApplicationSceneManifest']
assert scene_manifest['UISceneConfigurations']['UIWindowSceneSessionRoleApplication'][0]['UISceneDelegateClassName']=='LinuxLabSceneDelegate'
metadata['UIApplicationSceneManifest']=scene_manifest
cold_callback='ideck-linux-lab' if a.madeira_setup else None
if cold_callback:
    # A manually signed Lab may have another bundle ID. Its JIT callback must
    # still return to this Lab, never the installed working iDeck/Madeira app.
    metadata['CFBundleURLTypes']=[{'CFBundleURLName':'iDeck Linux Lab callback','CFBundleURLSchemes':[cold_callback]}]
info.write_bytes(plistlib.dumps(metadata))
# Ordinary guest resources are project-owned. Only the explicit private
# Play probe includes the pinned public SDK redistributable.
compat=native/'LabCompatibility';compat.mkdir()
resource_cmd=['xcrun','clang','--target=aarch64-linux-gnu','--ld-path='+str(ld_lld),'-nostdlib','-static','-ffreestanding','-fno-builtin','-fno-stack-protector','-O2','-Wall','-Wextra','-Werror',str(lab/'guest/compatibility.c'),str(lab/'guest/compat-start.S'),'-Wl,-e,_start','-o',str(compat/'ideck-madeira')]
if play_probe_enabled:
    for resource, name, digests in (
        (a.play_probe_elf,'ideck-madeira',(
            '683e50f2c96a8a991a7a384e74835788efe4bb22c89d2dfe397e46a2027c03ba',
            '0bbf7e8f3af35dba2e12afef152f2113513c25fe078396cf7f77979e68795ab3',
            '7bf2a274bb7923afd8cdd47ed9daaf2c42e9665cc8f6ca9ab0e09cc17bd8ffc6',
        )),
        (a.play_probe_sdk,'libsteam_api.so',('6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508',)),
    ):
        assert resource.is_file() and not resource.is_symlink()
        assert str(resource.resolve()).startswith('/Volumes/easystore/') and hashof(resource) in digests
        shutil.copy2(resource,compat/name)
    assert (compat/'ideck-madeira').stat().st_mode & 0o111
else:
    subprocess.run(resource_cmd,check=True)
launcher_enabled = e.get('steam_runtime_launcher_enabled', False)
assert launcher_enabled == (a.steam_runtime_launcher_dir is not None), 'Runtime and supplied official launcher resources must agree'
if launcher_enabled:
    assert e.get('steam_session_bus_enabled') is True and a.lab_bundle_identifier == 'com.kuschqin.ideck.freshtest'
    assert not a.madeira_setup and not owned_http_enabled
    launcher_dir = a.steam_runtime_launcher_dir
    assert launcher_dir.is_dir() and not launcher_dir.is_symlink()
    assert str(launcher_dir.resolve()).startswith('/Volumes/easystore/')
    launcher_pins = {
        'steam-runtime-launcher-service': '5ac0d6b7ee54a44b91bb759ea13552caac97e084872969f3ab99b47dab307ba6',
        'steam-runtime-launch-client': '50be2d4cc4f7ac171de6fe2ec345764f0e380a218ab9be96cc6f06be541bfb75',
    }
    for name, digest in launcher_pins.items():
        resource = launcher_dir / name
        assert resource.is_file() and not resource.is_symlink() and hashof(resource) == digest
        shutil.copy2(resource, compat / name)
state_cmd=None
x11_request = e.get('x11_state_request_enabled', False)
assert not x11_request or (e.get('x11_window_state_enabled') and e.get('cli_input_controls_enabled'))
if e.get('x11_window_state_enabled'):
    mode = ['-DIDECK_X11_STATE_TRIGGER_CONTROL=1', '-DIDECK_X11_STATE_TRIGGER_WAIT_MS=14400000'] if x11_request else ['-DIDECK_X11_STATE_WATCH=1']
    state_cmd=resource_cmd[:resource_cmd.index(str(lab/'guest/compatibility.c'))]+[
        *mode,str(lab/'guest/x11-window-state.c'),'-Wl,-e,_start','-o',str(compat/'x11-window-state')]
    subprocess.run(state_cmd,check=True)
owned_http_resources = {}
if owned_http_enabled:
    glibc = a.owned_http_libc.resolve()
    glibc_hash = hashof(glibc)
    assert str(glibc).startswith('/Volumes/easystore/') and glibc_hash == '70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13'
    guest = lab/'guest/owned-steam-http-mailbox.cpp'
    header = lab/'app/LabOwnedHTTP.h'
    owned_http_cmd = ['xcrun','clang','--target=aarch64-linux-gnu','--ld-path='+str(ld_lld),
                      '-nostdlib','-fno-exceptions','-fno-rtti','-fno-builtin','-fno-stack-protector',
                      '-O2','-Wall','-Wextra','-Werror','-fPIE','-I'+str(header.parent),
                      str(guest),str(lab/'guest/xlib-glibc-start.S'),str(glibc),
                      '-Wl,-pie,-e,_start,-dynamic-linker,/lib/ld-linux-aarch64.so.1',
                      '-o',str(compat/'owned-steam-http-mailbox')]
    subprocess.run(owned_http_cmd, check=True)
    child_hash = ('0cb1758ec14e786b08339473d344daa9ac3e0030ec7c3b58eb3430284c19bf22' if a.owned_http_d3d11_readback
                  else 'c3f3ab916a8f4d11c810d3d375d0e1bf97af829f2772f06300891e52031450a4')
    for name, source, expected in (
        ('ideck-live-http-parent.exe', a.owned_http_parent, '15139fd7d2274816c3acd67be75a829e65dcb0e4759333570c70bbad4143bc8d'),
        ('ideck-live-http-child.exe', a.owned_http_child, child_hash),
    ):
        fixture = source.resolve()
        assert str(fixture).startswith('/Volumes/easystore/') and hashof(fixture)==expected, name
        shutil.copy2(fixture,compat/name)
    target = native/header.name
    assert not target.exists()
    target.write_bytes(header.read_bytes())
    bridging = native/'Madeira-Bridging-Header.h'
    bridging.write_text(bridging.read_text()+'\n#define IDECK_LAB_OWNED_HTTP 1\n#include "LabOwnedHTTP.h"\n')
    owned_http_resources = {'build_command':owned_http_cmd,'libc_sha256':glibc_hash,
                            'guest_source_sha256':hashof(guest),'header_sha256':hashof(header)}
if a.owned_http_libnm0:
    deb = a.owned_http_libnm0.resolve()
    assert str(deb).startswith('/Volumes/easystore/') and hashof(deb)=='084202c4c7b53f30352bc2ad5048479a246198e1a1ef205763a18cb5e907b861'
    shutil.copy2(deb, compat/'libnm0_1.52.1-1_arm64.deb')
for name in ('compatibilitytool.vdf','toolmanifest.vdf'):shutil.copy2(lab/name,compat/name)
resource_hashes={x.name:hashof(x) for x in compat.iterdir()}
project=stage/'app/Madeira.xcodeproj/project.pbxproj';text=project.read_text()
# These are read-only compiler/archive inputs. No source/build command runs in
# the prepared FEX checkout; never change its contribution-restricted code.
text=text.replace('$(SRCROOT)/../FEX',str(deps/'FEX'))
text=text.replace('../../FEX/',str(deps/'FEX')+'/')
flags=['-I'+str(lab/'app'),
 '-DIDECK_LAB_STEAM_FRONTEND=1','-DIDECK_LAB_RETAINED_FRONTEND=1','-DIDECK_LAB_RFB_LIFETIME=1','-DIDECK_LAB_CASP_ORDER=1',
 '-DIDECK_LAB_COMPAT_TOOL=1','-DIDECK_LAB_GUEST_LIFETIME=1','-DIDECK_LAB_NATIVE_WORKERS=1','-DIDECK_LAB_NATIVE_LOG=1',
 '-DIDECK_LAB_LAZY_PAGES=1','-DIDECK_LAB_MADVISE_STATS=1']
if a.madeira_setup:flags+=['-DIDECK_LAB_MADEIRA_SETUP=1']
if a.observe_wine_initial_join:flags+=['-DIDECK_LAB_WINE_INITIAL_JOIN=1']
if e.get('native_setup_transition_enabled'):flags+=['-DIDECK_LAB_NATIVE_SETUP_TRANSITION=1']
assert 'C0E100000000000000000001' not in text
text=text.replace('/* End PBXBuildFile section */','\t\tC0E100000000000000000001 /* HybridLinuxMain.m in Sources */ = {isa = PBXBuildFile; fileRef = C0E100000000000000000002; settings = {COMPILER_FLAGS = '+json.dumps(' '.join(flags))+'; }; };\n/* End PBXBuildFile section */')
text=text.replace('/* End PBXFileReference section */','\t\tC0E100000000000000000002 /* HybridLinuxMain.m */ = {isa = PBXFileReference; lastKnownFileType = sourcecode.c.objc; path = '+json.dumps(str(entry))+'; sourceTree = "<absolute>"; };\n/* End PBXFileReference section */')
anchor='A3000002 /* Sources */ = {\n\t\t\tisa = PBXSourcesBuildPhase;\n\t\t\tbuildActionMask = 2147483647;\n\t\t\tfiles = ('
assert text.count(anchor)==1;text=text.replace(anchor,anchor+'\n\t\t\t\tC0E100000000000000000001 /* HybridLinuxMain.m in Sources */,')
if owned_http_enabled:
    swift_sources = {}
    owned_swift = (
        ('LabWindowsExitFixture.swift', 'C0E200000000000000000001', 'C0E200000000000000000002'),
        ('LabOwnedHTTPReceiver.swift', 'C0E200000000000000000003', 'C0E200000000000000000004'),
        ('LabOwnedHTTPControl.swift', 'C0E200000000000000000007', 'C0E200000000000000000008'),
        ('LabOwnedHTTPOrigin.swift', 'C0E200000000000000000005', 'C0E200000000000000000006'),
    )
    if a.owned_http_wine_control:
        owned_swift += (
            ('LabOwnedHTTPWine.swift', 'C0E200000000000000000009', 'C0E20000000000000000000A'),
            ('LabWindowsExitFixtureObservation.swift', 'C0E20000000000000000000B', 'C0E20000000000000000000C'),
        )
    for name, build_id, ref_id in owned_swift:
        assert build_id not in text and ref_id not in text
        target = native/name
        assert not target.exists()
        target.write_bytes((lab/'app'/name).read_bytes())
        swift_sources[name] = hashof(target)
        text = text.replace('/* End PBXBuildFile section */', '\t\t'+build_id+' = {isa = PBXBuildFile; fileRef = '+ref_id+'; };\n/* End PBXBuildFile section */')
        text = text.replace('/* End PBXFileReference section */', '\t\t'+ref_id+' = {isa = PBXFileReference; lastKnownFileType = sourcecode.swift; path = '+json.dumps(str(target))+'; sourceTree = "<absolute>"; };\n/* End PBXFileReference section */')
        text = text.replace(anchor, anchor+'\n\t\t\t\t'+build_id+' /* owned HTTP fixture source */,')
    owned_http_resources['swift_source_hashes'] = swift_sources
cold_sources={}
if a.madeira_setup:
    for stem,kind,extension,build_id,ref_id in [
        ('LabStartupMode','sourcecode.c.c','.c','C0E100000000000000000007','C0E100000000000000000008'),
        ('LabMadeiraSetup','sourcecode.swift','.swift','C0E100000000000000000009','C0E10000000000000000000A'),
        ('LabMadeiraPrefix','sourcecode.swift','.swift','C0E10000000000000000000B','C0E10000000000000000000C'),
        ('LabDockSelection','sourcecode.swift','.swift','C0E10000000000000000000D','C0E10000000000000000000E'),
        ('LabDockRequest','sourcecode.swift','.swift','C0E10000000000000000000F','C0E100000000000000000010')]:
        target=native/(stem+extension);target.write_bytes((lab/'app'/(stem+extension)).read_bytes())
        cold_sources['experiments/linux-steam/app/'+target.name]=hashof(target)
        text=text.replace('/* End PBXBuildFile section */','\t\t'+build_id+' = {isa = PBXBuildFile; fileRef = '+ref_id+'; };\n/* End PBXBuildFile section */')
        text=text.replace('/* End PBXFileReference section */','\t\t'+ref_id+' = {isa = PBXFileReference; lastKnownFileType = '+kind+'; path = '+json.dumps(str(target))+'; sourceTree = "<absolute>"; };\n/* End PBXFileReference section */')
        text=text.replace(anchor,anchor+'\n\t\t\t\t'+build_id+' /* cold setup source */,')
    # Only the private Lab's Swift importer sees the fixed request/map ABI.
    # Implementations already live in the qualified frontend archive.
    recheck_pending=bool(e.get('native_dock_request_staging_enabled'))
    headers=('LaunchProtocol.h','WindowsLaunchMap.h')
    if recheck_pending:headers+=('GameFilePolicy.h',)
    for name in headers:
        target=native/name;assert not target.exists();target.write_bytes((lab/'app'/name).read_bytes())
        cold_sources['experiments/linux-steam/app/'+name]=hashof(target)
    bridging=native/'Madeira-Bridging-Header.h'
    imports='\n#include "WindowsLaunchMap.h"\n'
    if recheck_pending:imports+='#include "GameFilePolicy.h"\n'
    if recheck_pending and a.observe_wine_initial_join:imports+='#include "WineInitialJoin.h"\n'
    bridging.write_text(bridging.read_text()+imports)
    cold_sources['private-adapted/Madeira-Bridging-Header.h']=hashof(bridging)
    # The pending request chooses Valve's actual option in the SAME normal
    # Dock launch path, never a separate EXE launcher or auth/session shortcut.
    spec=importlib.util.spec_from_file_location('dock_option_hook',lab/'tools/dock-launch-selection.py')
    hook=importlib.util.module_from_spec(spec);spec.loader.exec_module(hook)
    content=native/'ContentView.swift'
    adapted_content=hook.patched(content.read_text(),recheck_pending=recheck_pending)
    if recheck_pending and a.observe_wine_initial_join:
        adapted_content=hook.paired_wine_start(adapted_content)
    content.write_text(adapted_content)
    cold_sources['private-adapted/ContentView.swift']=hashof(content)
    if recheck_pending:
        dock=native/'MadeiraDock.swift'
        dock.write_text(hook.patched_report_reader(dock.read_text()))
        cold_sources['private-adapted/MadeiraDock.swift']=hashof(dock)
    spec=importlib.util.spec_from_file_location('native_setup_rules',lab/'tools/native-setup-adaptation.py')
    setup_rules=importlib.util.module_from_spec(spec);spec.loader.exec_module(setup_rules)
    startup=native/'SteamUIExperiment.swift';startup.write_text(setup_rules.patched(startup.read_text()))
    # Plain C startup policy includes its own header, no Linux/Wine header flags.
    (native/'LabStartupMode.h').write_bytes((lab/'app/LabStartupMode.h').read_bytes())
    cold_sources['experiments/linux-steam/app/LabStartupMode.h']=hashof(native/'LabStartupMode.h')
    # Adapt only this Lab's known prefix binding at its two native entry roots.
    # Keep all production installer/PE/path checks intact, and ordinary source
    # untouched. Fail preparation if either exact source contract has changed.
    roots={
        'MadeiraDock.swift':'FileManager.default.urls(for: .documentDirectory, in: .userDomainMask).first!.appendingPathComponent("wine")',
        'SteamUIExperiment.swift':'runtimePrefix(documents: FileManager.default.urls(for: .documentDirectory, in: .userDomainMask)[0], arguments: ProcessInfo.processInfo.arguments, selectedRuntime: MadeiraConfig.get("steam-runtime"))',
    }
    for name,expression in roots.items():
        file=native/name;source=file.read_text();assert source.count(expression)==1,(name,'native prefix root changed')
        file.write_text(source.replace(expression,'LabMadeiraPrefix.canonical('+expression+')'))
        cold_sources['private-adapted/'+name]=hashof(file)
if a.observe_wine_initial_join:
    # Change only this disposable app bridge, never Wine/FEX source or the
    # working application. The observer owns exactly the original initial
    # pthread; no other Wine worker or signal policy is changed.
    for name in ('WineInitialJoin.c','WineInitialJoin.h'):
        target=native/name;assert not target.exists();target.write_bytes((lab/'app'/name).read_bytes())
        cold_sources['experiments/linux-steam/app/'+name]=hashof(target)
    spec=importlib.util.spec_from_file_location('wine_initial_join',lab/'tools/wine-initial-join.py')
    join_hook=importlib.util.module_from_spec(spec);spec.loader.exec_module(join_hook)
    bridge = native/'WineProcessBridge.m'
    bridge_text = join_hook.patched(bridge.read_text())
    if a.owned_http_wine_control:
        spec = importlib.util.spec_from_file_location('owned_http_wine_launch', lab/'tools/wine-owned-http-launch.py')
        owned_hook = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(owned_hook)
        bridge_text = owned_hook.patched(bridge_text)
        bridging = native/'Madeira-Bridging-Header.h'
        with bridging.open('a') as header:
            for name in ('RetainedFrontend.h', 'LinuxLabRuntime.h', 'LinuxSteamViewController.h'):
                header.write('#include '+json.dumps(str(lab/'app'/name))+'\n')
            header.write('#include "WineInitialJoin.h"\n'
                         'int ideck_lab_wine_start_owned_typed_fixture(const char *, uint64_t, const char *);\n'
                         'int ideck_lab_owned_wineserver_start(const char *, uint64_t, const char *);\n'
                         'int ideck_lab_owned_wineserver_stop(uint64_t, const char *);\n'
                         'int ideck_lab_owned_wine_exception_coverage(uint32_t *);\n')
    bridge.write_text(bridge_text)
    cold_sources['private-adapted/WineProcessBridge.m']=hashof(bridge)
    server=native/'WineServerBridge.m';server_text=join_hook.patched_server(server.read_text())
    if a.owned_http_wine_control:
        server_text=owned_hook.patched_server(server_text)
    server.write_text(server_text)
    cold_sources['private-adapted/WineServerBridge.m']=hashof(server)
    build_id='C0E100000000000000000013';ref_id='C0E100000000000000000014'
    assert build_id not in text and ref_id not in text
    text=text.replace('/* End PBXBuildFile section */','\t\t'+build_id+' = {isa = PBXBuildFile; fileRef = '+ref_id+'; };\n/* End PBXBuildFile section */')
    text=text.replace('/* End PBXFileReference section */','\t\t'+ref_id+' = {isa = PBXFileReference; lastKnownFileType = sourcecode.c.c; path = '+json.dumps(str(native/'WineInitialJoin.c'))+'; sourceTree = "<absolute>"; };\n/* End PBXFileReference section */')
    text=text.replace(anchor,anchor+'\n\t\t\t\t'+build_id+' /* initial Wine pthread observer */,')
frontend=runtime/'libideck_linux_frontend.a'
extra='$(inherited) -Wl,-force_load,'+str(frontend)+' '+ ' '.join(str(runtime/n) for n in ('libish.a','libish_emu.a','libfakefs.a'))
extra+=' '+str(base/'ios-libarchive-v2/liblabrootfs.a')+' '+str(base/'ios-libarchive-v2/libarchive/libarchive.a')+' -framework MetalKit -framework ImageIO -lz'
for identifier,name in [('A8000003','Debug'),('A8000004','Release')]:
    anchor=identifier+' /* '+name+' */ = {\n\t\t\tisa = XCBuildConfiguration;\n\t\t\tbuildSettings = {'
    assert text.count(anchor)==1
    text=text.replace(anchor,anchor+'\n\t\t\t\tOTHER_LDFLAGS = '+json.dumps(extra)+';')
    if a.owned_http_wine_control:
        swift_flags = '$(inherited) -D IDECK_LAB_OWNED_HTTP_WINE'
        if a.owned_http_d3d11_readback:
            swift_flags += ' -D IDECK_LAB_OWNED_D3D11_READBACK'
        text = text.replace(anchor, anchor+'\n\t\t\t\tOTHER_SWIFT_FLAGS = '+json.dumps(swift_flags)+';')
text=text.replace('/* End PBXBuildFile section */','\t\tC0E100000000000000000005 /* LabCompatibility in Resources */ = {isa = PBXBuildFile; fileRef = C0E100000000000000000006; };\n/* End PBXBuildFile section */')
text=text.replace('/* End PBXFileReference section */','\t\tC0E100000000000000000006 /* LabCompatibility */ = {isa = PBXFileReference; lastKnownFileType = folder; path = '+json.dumps(str(compat))+'; sourceTree = "<absolute>"; };\n/* End PBXFileReference section */')
resource_anchor='A3000003 /* Resources */ = {\n\t\t\tisa = PBXResourcesBuildPhase;\n\t\t\tbuildActionMask = 2147483647;\n\t\t\tfiles = ('
assert text.count(resource_anchor)==1
text=text.replace(resource_anchor,resource_anchor+'\n\t\t\t\tC0E100000000000000000005 /* LabCompatibility in Resources */,')
project.write_text(text)
cmd=['xcodebuild','-project',str(project.parent),'-scheme','Madeira','-configuration','Debug','-destination','generic/platform=iOS',
 '-derivedDataPath',str(out/'xcode'),'CODE_SIGNING_ALLOWED=NO','ENABLE_DEBUG_DYLIB=NO',
 'MADEIRA_BUNDLE_IDENTIFIER='+a.lab_bundle_identifier,'CURRENT_PROJECT_VERSION='+str(a.build_number),
 'INFOPLIST_KEY_CFBundleDisplayName=iDeck Linux Lab','build']
record={'scope':'Private isolated FULL source app + Linux frontend build inputs; NOT runtime admission/device/game proof',
 'source_head':subprocess.check_output(['git','rev-parse','HEAD'],cwd=repo,text=True).strip(),'lab_bundle_identifier':a.lab_bundle_identifier,
 'dirty_experiment_source_inputs':copied,'prepared_payloads':payload,'linux_input_evidence_sha256':hashof(linux/'evidence.json'),
 'Linux_entry_source_sha256':hashof(lab/'app/main.m'),'private_project_sha256':hashof(project),
 'read_only_dependency_root':str(deps),'Wine_FEX_sources_modified':False,'provisioning_installation_or_auth_action':False,
 'compiled_payload_source_provenance_not_rebuilt_this_run':True,'compiled_rootfs_pin':root_pin,'scene_manifest':scene_manifest,'scene_contract_source_sha256':hashof(lab/'app/Info.plist'),'cold_madeira_setup_enabled':a.madeira_setup,'cold_setup_callback_scheme':cold_callback,'cold_setup_source_hashes':cold_sources,'wine_initial_join_observer_enabled':a.observe_wine_initial_join,'own_guest_resource_command':resource_cmd,'own_guest_resource_hashes':resource_hashes,'x11_window_state_enabled':e.get('x11_window_state_enabled',False),'own_state_resource_command':state_cmd,'x11_state_request_enabled':x11_request,'binary_distribution_allowed':False,'build_command':cmd}
if owned_http_enabled:
    owned_http_resources['bridging_header_sha256']=hashof(native/'Madeira-Bridging-Header.h')
record.update(play_probe_enabled=play_probe_enabled,
              native_launch_capture_enabled=e.get('native_launch_capture_enabled',False),
              steam_session_bus_enabled=e.get('steam_session_bus_enabled', False),
              steam_runtime_launcher_enabled=launcher_enabled,
              own_guest_resource_command=None if play_probe_enabled else resource_cmd,
              owned_http_diagnostic_enabled=owned_http_enabled, owned_http_resources=owned_http_resources,
              owned_http_wine_control_enabled=a.owned_http_wine_control,
              owned_http_d3d11_readback_enabled=a.owned_http_d3d11_readback,
              owned_http_offline_dependency_enabled=a.owned_http_libnm0 is not None)
(out/'prepare-evidence.json').write_text(json.dumps(record,indent=2)+'\n')
if a.build:
    env=dict(os.environ,LLVM_MINGW=str(a.llvm_mingw.resolve()))
    with (out/'xcode.log').open('xb') as log:result=subprocess.run(cmd,env=env,stdout=log,stderr=subprocess.STDOUT)
    (out/'build-result.json').write_text(json.dumps({'exit_code':result.returncode,'signed':False,'installed':False})+'\n')
    if not result.returncode:
        product=out/'xcode/Build/Products/Debug-iphoneos/Madeira.app'
        verification=subprocess.check_output([os.sys.executable,str(lab/'tools/verify-hybrid-package.py'),str(product),str(out/'prepare-evidence.json')],text=True)
        (out/'package-validation.json').write_text(verification)
    raise SystemExit(result.returncode)
print('Prepared private combined project, no build/install/runtime action')
