#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Read-only FINAL hybrid app boot resource checks, not runtime/device success."""
import argparse,hashlib,json,plistlib,re
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__);p.add_argument('app',type=Path);p.add_argument('prepared_evidence',type=Path);a=p.parse_args()
e=json.loads(a.prepared_evidence.read_text());pin=e['compiled_rootfs_pin'];assert re.fullmatch('[0-9a-f]{64}',pin)
info=plistlib.loads((a.app/'Info.plist').read_bytes());assert info.get('LinuxLabRootFSSHA256')==pin,'Final app is missing the actual compiled RootFS pin'
if e.get('lab_bundle_identifier'):
 assert info.get('CFBundleIdentifier')==e['lab_bundle_identifier'],'Final Lab identity differs from explicit isolated build target'
 helpers=list((a.app/'PlugIns').glob('*.appex'));assert len(helpers)==1,'Expected exactly one development JIT helper'
 helper=plistlib.loads((helpers[0]/'Info.plist').read_bytes())
 assert helper.get('CFBundleIdentifier')==e['lab_bundle_identifier']+'.JITHelper','Final helper identity mismatch'
scene=plistlib.loads((Path(__file__).resolve().parents[1]/'app/Info.plist').read_bytes())['UIApplicationSceneManifest']
assert info.get('UIApplicationSceneManifest')==scene,'Final UIKit Lab is missing its explicit scene lifecycle contract'
if 'scene_manifest' in e:assert e['scene_manifest']==scene,'Prepared scene contract differs from standalone Lab'
callback=e.get('cold_setup_callback_scheme')
if callback:
 schemes=[s for t in info.get('CFBundleURLTypes',[]) for s in t.get('CFBundleURLSchemes',[])]
 assert schemes==[callback],'Final cold Lab callback must not route to the working app'
expected=e['own_guest_resource_hashes'];names={'ideck-madeira','compatibilitytool.vdf','toolmanifest.vdf'}
play_sdk=a.app/'LabCompatibility/libsteam_api.so'
if e.get('play_probe_enabled'):
 assert e['lab_bundle_identifier']=='com.kuschqin.ideck.freshtest'
 assert e.get('native_launch_capture_enabled') is True, 'Play observation requires native launch capture'
 assert not e.get('owned_http_diagnostic_enabled'), 'Original Play package cannot contain the signed-out Windows control'
 names.add('libsteam_api.so')
 assert expected['libsteam_api.so']=='6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508'
 assert expected['ideck-madeira'] in (
     '9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f',
     '14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1',
     '79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117',
     'ed2d9cdbc70726c5961de466982b9973765019797ea3f71801d8324edc096578',
     '9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826',
     '0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0',
     'b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d',
     'da23c90313c29916a7e6978ad0763a59d93d178d2a495284df761d04818c5824',
     '3328a5b911130784205bc4eee30bd151206c06f80b6c635185b68ecde9b4d630',
     '246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3',
     'f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503',
     'c0b1727896a5dd2335db52be7374cc9f2b9a9593e126a1b93cf6ce593b540008',
     'ab20d6f9978502b27f047434869ce56b43e65f0fb1bcbba769924b12540034d4',
     '242074e40e30528e42109dad1affb863ab9da99ad429de7159f440bb38f3bc0e',
     'f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf',
     '548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c',
     '4ce69343f03d68f79cff52ddc3859d0ae2112fa6873d939630befdd9af8570b0',
     '683e50f2c96a8a991a7a384e74835788efe4bb22c89d2dfe397e46a2027c03ba',
     '0bbf7e8f3af35dba2e12afef152f2113513c25fe078396cf7f77979e68795ab3',
     '7bf2a274bb7923afd8cdd47ed9daaf2c42e9665cc8f6ca9ab0e09cc17bd8ffc6',
 )
else:
 assert not play_sdk.exists() and not play_sdk.is_symlink(), 'Unexpected disabled Play SDK resource'
launcher_pins = {
    'steam-runtime-launcher-service': '5ac0d6b7ee54a44b91bb759ea13552caac97e084872969f3ab99b47dab307ba6',
    'steam-runtime-launch-client': '50be2d4cc4f7ac171de6fe2ec345764f0e380a218ab9be96cc6f06be541bfb75',
}
if e.get('steam_runtime_launcher_enabled'):
 assert e.get('steam_session_bus_enabled') is True and e['lab_bundle_identifier']=='com.kuschqin.ideck.freshtest'
 assert not e.get('cold_madeira_setup_enabled') and not e.get('owned_http_diagnostic_enabled')
 names.update(launcher_pins)
 assert all(expected.get(name)==digest for name,digest in launcher_pins.items()), 'Official launcher asset pin mismatch'
else:
 for name in launcher_pins:
  asset=a.app/'LabCompatibility'/name
  assert not asset.exists() and not asset.is_symlink(), 'Unexpected disabled official launcher resource: '+name
if e.get('x11_window_state_enabled'):names.add('x11-window-state')
owned_http_names={'owned-steam-http-mailbox','ideck-live-http-parent.exe','ideck-live-http-child.exe'}
owned_http=a.app/'LabCompatibility/owned-steam-http-mailbox'
if e.get('owned_http_diagnostic_enabled'):
 names.update(owned_http_names)
else:
 for name in owned_http_names:
  resource=a.app/'LabCompatibility'/name
  assert not resource.exists() and not resource.is_symlink(), 'Unexpected disabled owned HTTP resource: '+name
if e.get('owned_http_offline_dependency_enabled'):
 assert e.get('owned_http_diagnostic_enabled')
 names.add('libnm0_1.52.1-1_arm64.deb')
 assert expected['libnm0_1.52.1-1_arm64.deb']=='084202c4c7b53f30352bc2ad5048479a246198e1a1ef205763a18cb5e907b861'
else:
 deb=a.app/'LabCompatibility/libnm0_1.52.1-1_arm64.deb'
 assert not deb.exists() and not deb.is_symlink(), 'Unexpected disabled owned Debian archive'
assert set(expected)==names
for name,sha in expected.items():
 f=a.app/'LabCompatibility'/name;assert f.is_file() and not f.is_symlink(),name
 assert hashlib.sha256(f.read_bytes()).hexdigest()==sha,'Final resource mismatch: '+name
elf=(a.app/'LabCompatibility/ideck-madeira').read_bytes();assert len(elf)>=64 and elf[:6]==b'\x7fELF\x02\x01' and int.from_bytes(elf[18:20],'little')==183
if e.get('x11_window_state_enabled'):
 observer=(a.app/'LabCompatibility/x11-window-state').read_bytes()
 assert 64<=len(observer)<=262144 and observer[:6]==b'\x7fELF\x02\x01' and observer[16:20]==b'\x02\0\xb7\0','Final window observer is not the bounded ARM64 Linux executable'
if e.get('owned_http_diagnostic_enabled'):
 probe=owned_http.read_bytes()
 assert 64<=len(probe)<=262144 and probe[:7]==b'\x7fELF\x02\x01\x01' and probe[16:20]==b'\x03\0\xb7\0','Final owned HTTP probe is not the bounded AArch64 PIE'
print(json.dumps({'scope':'Actual FINAL app scene/pin/own resources/ARM64 ELF/callback metadata only, NOT runtime/device/Steam/game proof','scene_delegate':'LinuxLabSceneDelegate','rootfs_pin':pin,'resources_sha256':expected,'ARM64_ELF':True,'cold_callback_scheme':callback,'build':info.get('CFBundleVersion')}))
