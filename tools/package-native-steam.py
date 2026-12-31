#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Assemble a native iDeck test bundle. See app/NativeSteam/PROVENANCE.md."""
import argparse
import hashlib
import json
from io import BytesIO
import os
from pathlib import Path
import plistlib
import re
import shutil
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parents[1]
NATIVE = ROOT / "app/NativeSteam"
IPA = "a6b764f321ca0d1e39014d68f5d76b2f9b07f8613f62c77003fc7845451e79eb"
WINDOWS = "a4fcf05f1aa28f585224c4cca0ba4749f79b9ea4281cc597ac147d3f9fa0aa4c"
ORIGINAL = "6a2cbeba77b752bae2e47dcc60096674d2b8cf9c8baff68ae6590c90aa4adc62"
# Sorted SHA256SUMS digest for everything outside the native Wine pair.
PRESERVED = "d30b2e74410868c3eefc0e2e77bb85ed75f0326bf50ac101ac963876503ef2ae"
PREFIX = "Payload/DroidDeck.app/"
HELPER = "PlugIns/Unlock.appex/"
ICON = ROOT / "app/Madeira/Assets.xcassets/AppIcon.appiconset/AppIcon-1024.png"
TEMPLATES = {
    "app/Info.plist": "8ee638096c555418cfad467ea92f829d872771e0dd419df3b81dc0a3cfd823c4",
    "unlock/Info.plist": "4bc3376f7978bc0375592dc5825c3715de1ff36a4b346a9000f0090476dd32e9",
    "app/angle.metal": "4ea8bafa57e10488fcb7f44a4c74746d6c055c970278b8f1a756ab67d2bb0863",
}
# Imports resolved by the upstream 131 host for this pair of libraries.
HOST_API = {"_own_folder", "_shell_leave_debugger", "_shell_refused", "_shell_unlocked",
            "_shell_view", "_valve_for_windows", "_valve_works"}


def checked(path, digest):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != digest:
        raise SystemExit(f"Unrecognized input: {path.name}")
    return data


def host_symbols(binary, undefined):
    lines = subprocess.check_output(["xcrun", "nm", "-gu" if undefined else "-gU", binary], text=True)
    return {line.split()[-1] for line in lines.splitlines() if line.strip()}


def offline_pack(path):
    """Accept the verified upstream archive or the exact test repack.

    Recreate the original test build's ZIP metadata so that its separate
    installation marker remains stable. The digest checks cover both archives.
    """
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if digest == WINDOWS:
        return data
    if digest != ORIGINAL:
        raise SystemExit("Unrecognized Windows runtime")
    out = BytesIO()
    with zipfile.ZipFile(BytesIO(data)) as src, zipfile.ZipFile(out, "w") as dest:
        for index, name in enumerate(sorted(src.namelist())):
            second = 12 + 2 * sum(index >= begin for begin in (24, 70, 127, 152))
            entry = zipfile.ZipInfo(name, (2026, 12, 30, 0, 4, second))
            dest.writestr(entry, src.read(name), zipfile.ZIP_DEFLATED, 6)
    if hashlib.sha256(out.getvalue()).hexdigest() != WINDOWS:
        raise SystemExit("Repacked Windows archive differs from the verified build")
    return out.getvalue()


def linked_pack(base, folder):
    """Replace the library and its state together. Keep the other 152 entries intact."""
    names = ("libwindows.dylib", "windows.state")
    contents = {name: (folder / name).read_bytes() for name in names}
    sums = "".join(hashlib.sha256(contents[n]).hexdigest() + "  " + n + "\n" for n in names)
    if (folder / "SHA256SUMS").read_text() != sums:
        raise SystemExit("Runtime pair does not match the link output")
    lines = contents["windows.state"].splitlines()
    regions = sum(line.startswith(b"code ") for line in lines)
    if not 0 < regions <= 16 or regions == len(lines) or not all(
            re.fullmatch(rb"(?:code )?[a-f0-9]+ [1-9a-f][a-f0-9]*", line) for line in lines):
        raise SystemExit("Invalid state ranges")
    subprocess.run(["codesign", "--verify", "--strict", folder / names[0]], check=True)
    out = BytesIO()
    with zipfile.ZipFile(base) as src, zipfile.ZipFile(out, "w") as dest:
        entries = src.infolist()
        members = {entry.filename for entry in entries}
        if (len(entries) != 154 or len(members) != 154 or not set(names) <= members
                or sum(e.file_size for e in entries if e.filename not in names) > 200_000_000
                or any("\n" in name or "\r" in name for name in members)):
            raise SystemExit("Unexpected base inventory")
        preserved = hashlib.sha256()
        for name in sorted(members):
            data = contents[name] if name in contents else src.read(name)
            if name not in contents:
                preserved.update((hashlib.sha256(data).hexdigest() + "  " + name + "\n").encode())
            dest.writestr(zipfile.ZipInfo(name), data, zipfile.ZIP_DEFLATED, 6)
        if preserved.hexdigest() != PRESERVED:
            raise SystemExit("The preserved runtime inputs have changed")
    return out.getvalue()


def package(args):
    os.umask(0o077)
    if not re.fullmatch(r"[a-zA-Z][a-zA-Z0-9-]*(?:\.[a-zA-Z0-9-]+)+", args.bundle):
        raise SystemExit("Use a dedicated development bundle identifier")
    if not re.fullmatch(r"[1-9][0-9]*", args.build):
        raise SystemExit("Expected a positive build number")
    if ROOT in args.output.resolve().parents or ROOT == args.output.resolve():
        raise SystemExit("Keep private artifacts outside the repository")
    if args.ipa:
        if args.shim:
            raise SystemExit("Use --upstream with --shim")
        with zipfile.ZipFile(BytesIO(checked(args.ipa, IPA))) as src:
            shim = src.read(PREFIX + "libMacShim.dylib")
            reference = src.read(PREFIX + "DroidDeck")
            files = {k: src.read(PREFIX + k.replace("app/", "").replace("unlock/", HELPER))
                     for k in TEMPLATES}
    else:
        if not args.shim:
            raise SystemExit("--upstream requires the rebuilt --shim")
        files = {k: checked(args.upstream / k, h) for k, h in TEMPLATES.items()}
        shim = args.shim.read_bytes()
        reference = None
    # A user can take the 152 unchanged inputs from the distributed bundle.
    # The upstream IPA and its previous native pair are not needed to relink.
    windows = linked_pack(args.windows, args.relinked) if args.relinked else offline_pack(args.windows)
    manifest = dict(size=len(windows), sha256=hashlib.sha256(windows).hexdigest(),
                    asset="DuoWindows.zip", source_pack=ORIGINAL)
    with zipfile.ZipFile(BytesIO(windows)) as archive:
        file_hashes = {entry.filename: hashlib.sha256(archive.read(entry)).hexdigest()
                       for entry in archive.infolist() if not entry.is_dir()}
    if len(file_hashes) != 154 or "version" in file_hashes:
        raise SystemExit("Unexpected Windows payload inventory")
    args.output.mkdir(parents=True, exist_ok=False)
    app = args.output / "Payload/iDeck.app"
    helper = app / HELPER
    helper.mkdir(parents=True)
    shutil.copyfile(args.host, app / "iDeck")
    (app / "iDeck").chmod(0o755)
    # Use an explicit resource list. No upstream Setup, provisioning, overrides or account data.
    # The native input and rendering layer must be linked with the matching
    # iDeck overlay API. Never silently package the old guest with this host.
    shutil.copyfile(args.presentation, app / "app.dylib")
    (app / "app.dylib").chmod(0o755)
    shutil.copyfile(args.host.with_name("Unlock"), helper / "Unlock")
    (helper / "Unlock").chmod(0o755)
    (app / "libMacShim.dylib").write_bytes(shim)
    (app / "libMacShim.dylib").chmod(0o755)
    (app / "angle.metal").write_bytes(files["app/angle.metal"])
    (app / manifest["asset"]).write_bytes(windows)
    (app / "windows-pack.json").write_text(json.dumps(manifest, sort_keys=True))
    (app / "windows-files.json").write_text(json.dumps(file_hashes, sort_keys=True))
    for is_helper, target in [(False, app), (True, helper)]:
        info = plistlib.loads(files["unlock/Info.plist" if is_helper else "app/Info.plist"])
        info.update(CFBundleVersion=args.build, CFBundleShortVersionString="0.2.0",
                    CFBundleIdentifier=args.bundle + (".JITHelper" if is_helper else ""),
                    CFBundleDisplayName="iDeck Helper" if is_helper else "iDeck",
                    MinimumOSVersion="27.0",
                    NSLocalNetworkUsageDescription="iDeck pairs with this iPhone and connects to its local developer service. Steam also uses the local network.")
        if not is_helper:
            scene = dict(UISceneConfigurationName="iDeck", UISceneClassName="UIWindowScene",
                         UISceneDelegateClassName="IDeckScene")
            info.update(CFBundleName="iDeck", CFBundleExecutable="iDeck",
                        LSApplicationQueriesSchemes=["localdevvpn"],
                        CFBundleURLTypes=[dict(CFBundleURLName="iDeck", CFBundleURLSchemes=[args.bundle])],
                        NSBonjourServices=["_remotepairing._tcp", "_remotepairing-pairable-host._tcp"],
                        UIApplicationSceneManifest=dict(UIApplicationSupportsMultipleScenes=False,
                            UISceneConfigurations=dict(UIWindowSceneSessionRoleApplication=[scene])))
        (target / "Info.plist").write_bytes(plistlib.dumps(info, fmt=plistlib.FMT_BINARY))
    for name, side in [("60x60@2x", 120), ("60x60@3x", 180), ("76x76@2x~ipad", 152), ("83.5x83.5@2x~ipad", 167)]:
        subprocess.run(["sips", "-Z", str(side), ICON, "--out", app / f"AppIcon{name}.png"],
                       check=True, stdout=subprocess.DEVNULL)
    shutil.copyfile(ICON, app / "logo.png")
    notices = app / "Notices"
    shutil.copytree(NATIVE / "Notices", notices, ignore=shutil.ignore_patterns(".*"))
    for file in ("NOTICE", "LICENSE", "LICENSE-EXCEPTION.md", "THIRD-PARTY-NOTICES.md", "CREDITS.md"):
        shutil.copyfile(ROOT / file, notices / file)
    shutil.copyfile(NATIVE / "PROVENANCE.md", notices / "PROVENANCE.md")
    imports = host_symbols(app / "app.dylib", True) | host_symbols(app / "libMacShim.dylib", True)
    if reference is not None:
        old = args.output / "reference-host"
        old.write_bytes(reference)
        if imports & host_symbols(old, False) != HOST_API:
            raise SystemExit("Unexpected upstream host API")
    if not HOST_API <= imports:
        raise SystemExit("The rebuilt libraries do not import the expected host API")
    required = HOST_API | {"_IDeckCreateLauncher", "_own_games_wanted", "_own_games_done"}
    hud = {"_IDeckAttachOverlay", "_IDeckOverlayChanged", "_IDeckBindControls"}
    if not hud <= host_symbols(app / "app.dylib", True):
        raise SystemExit("Presentation library does not reference iDeck controls")
    required |= hud
    missing = required - host_symbols(app / "iDeck", False)
    if missing:
        raise SystemExit(f"Unsatisfied host dependencies: {sorted(missing)}")
    print(f"Checked {len(required)} native host exports. Private test app: {app}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for field in ("host", "windows", "output", "presentation"):
        parser.add_argument("--" + field, type=Path, required=True)
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--ipa", type=Path, help="original 131 package for comparison builds")
    source.add_argument("--upstream", type=Path, help="pinned source tree for metadata and shader")
    parser.add_argument("--shim", type=Path, help="locally built libMacShim.dylib")
    parser.add_argument("--relinked", type=Path, help="output of relink-native-steam.py")
    parser.add_argument("--bundle", required=True)
    parser.add_argument("--build", required=True)
    package(parser.parse_args())
