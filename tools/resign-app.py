#!/usr/bin/env python3
"""Re-sign an extracted iDeck app using your own matching development profiles.

Operate on a disposable extracted copy, never the original build or installed app.
This tool does not log into Apple or create profiles. No bundle ID rewriting.
"""
import argparse
import datetime
import plistlib
import re
import shutil
import subprocess
import tempfile
from pathlib import Path


def run(*args):
    subprocess.run(args, check=True)


def profile_entitlements(bundle, profile, *, native_device=None, group_suffix=None):
    data = subprocess.check_output(['security', 'cms', '-D', '-i', str(profile)],
                                   stderr=subprocess.DEVNULL)
    p = plistlib.loads(data)
    info = plistlib.loads((bundle / 'Info.plist').read_bytes())
    e = p['Entitlements']
    app_id = e['application-identifier']
    # AppIdentifierPrefix can differ from TeamIdentifier for older accounts.
    if app_id.split('.', 1)[1] != info['CFBundleIdentifier']:
        raise ValueError('Profile must exactly match bundle identifier (no wildcard)')
    if p['ExpirationDate'] <= datetime.datetime.now(datetime.timezone.utc).replace(tzinfo=None):
        raise ValueError('Development profile expired')
    if e.get('get-task-allow') is not True or not p.get('ProvisionedDevices'):
        raise ValueError('JIT requires a device development profile with get-task-allow')
    if native_device:
        if native_device not in p['ProvisionedDevices']:
            raise ValueError('Native profile does not cover the selected device')
        if not group_suffix or not re.fullmatch(r'[A-Za-z][A-Za-z0-9-]{0,63}', group_suffix):
            raise ValueError('Specify a dedicated keychain suffix for native builds')
        if bundle.suffix == '.app' and e.get('com.apple.developer.kernel.increased-memory-limit') is not True:
            raise ValueError('Native host requires an increased memory limit profile')
    e['keychain-access-groups'] = [app_id + '.' + group_suffix if native_device else app_id]
    return e


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('app', type=Path)
    p.add_argument('--identity', required=True)
    p.add_argument('--keychain', type=Path, help='Optional keychain containing the signing identity')
    p.add_argument('--app-profile', required=True, type=Path)
    p.add_argument('--helper-profile', required=True, type=Path)
    p.add_argument('--native-device', help='UDID for the separate native Steam target only')
    p.add_argument('--native-keychain-suffix', help='Isolated native group. Preserve it across updates.')
    args = p.parse_args()
    if bool(args.native_device) != bool(args.native_keychain_suffix):
        p.error('Provide both native options or neither')
    app = args.app.resolve()
    helper = app / ('PlugIns/Unlock.appex' if args.native_device else 'PlugIns/MadeiraJITHelper.appex')
    if args.native_device and (app.name != 'iDeck.app' or not (app / 'windows-files.json').is_file()):
        p.error('Expected a private native iDeck bundle')
    pairs = [(app, args.app_profile), (helper, args.helper_profile)]
    entitlements = [profile_entitlements(b, f, native_device=args.native_device,
                                         group_suffix=args.native_keychain_suffix) for b, f in pairs]
    if args.native_device and entitlements[1]['application-identifier'] != entitlements[0]['application-identifier'] + '.JITHelper':
        raise ValueError('Unexpected native helper identifier')
    if entitlements[0]['application-identifier'].split('.')[0] != entitlements[1]['application-identifier'].split('.')[0]:
        raise ValueError('Main app and helper profiles must share an App ID prefix')
    with tempfile.TemporaryDirectory(prefix='ideck-resign-') as temp:
        def sign(path, entitlement=None):
            cmd = ['codesign', '--force', '--sign', args.identity, '--timestamp=none']
            if args.keychain:
                cmd += ['--keychain', str(args.keychain)]
            if entitlement is not None:
                dest = Path(temp) / (path.name + '.plist')
                dest.write_bytes(plistlib.dumps(entitlement))
                cmd += ['--entitlements', str(dest)]
            run(*cmd, str(path))
        for bundle, profile in pairs:
            shutil.copyfile(profile, bundle / 'embedded.mobileprovision')
        for path in sorted(app.rglob('*.dylib')):
            sign(path)
        for path in sorted(app.rglob('*.framework'), key=lambda x: len(x.parts), reverse=True):
            sign(path)
        sign(helper, entitlements[1])
        sign(app, entitlements[0])
        run('codesign', '--verify', '--deep', '--strict', str(app))
    print('Local signing verified. Installation, JIT and Steam still need device testing.')


if __name__ == '__main__':
    main()
