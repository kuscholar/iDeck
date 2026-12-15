#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Host title-prefix binding and ARM64 guest readback. No device access."""
import argparse
import hashlib
import json
import os
import plistlib
import shutil
import subprocess
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("artifacts", type=Path, help="Prepared LinuxRunner artifacts with a host directory")
parser.add_argument("template", type=Path, help="Prefix template from the verified Lab bundle")
parser.add_argument("output", type=Path, help="New private directory on verified easystore")
parser.add_argument("--template-sha256", required=True)
parser.add_argument("--toolchain-bin", type=Path, required=True)
args = parser.parse_args()

repo = Path(__file__).resolve().parents[3]
lab = repo / "experiments/linux-steam"
app = lab / "app"
vendor = repo / "vendor/LinuxRunner"
host = args.artifacts.resolve() / "host"
template = args.template.resolve(strict=True)
toolchain = args.toolchain_bin.resolve(strict=True)
output = args.output.resolve()

def sha(file):
    digest = hashlib.sha256()
    with file.open("rb") as content:
        for block in iter(lambda: content.read(1048576), b""):
            digest.update(block)
    return digest.hexdigest()

def run(command, log, seconds=50, *, env=None):
    with (output / log).open("xb") as receipt:
        subprocess.run(command, stdout=receipt, stderr=subprocess.STDOUT,
                       check=True, timeout=seconds, env=env)

volume = subprocess.check_output(["/usr/sbin/diskutil", "info", "-plist", "/Volumes/easystore"],
                                timeout=10)
if (plistlib.loads(volume)["VolumeUUID"] != "580CADCD-33F5-4D78-9530-2287615873CA" or
        Path("/Volumes/easystore") not in output.parents):
    raise SystemExit("The private test requires the verified easystore volume.")
if sha(template) != args.template_sha256.lower():
    raise SystemExit("Prefix template hash does not match the verified bundle receipt.")
pin = subprocess.check_output(["git", "-C", vendor, "rev-parse", "HEAD"], text=True).strip()
status = subprocess.check_output(["git", "-C", vendor, "status", "--porcelain", "--untracked-files=no"])
if pin != "d1419782da2e299fe22f1ddb85c70ae3d1e276b1" or status:
    raise SystemExit("The verified LinuxRunner source pin is required.")

os.umask(0o077)
output.mkdir(mode=0o700)
archives = [host / name for name in ("libish.a", "libish_emu.a", "libfakefs.a")]
archive_hashes = {file.name: sha(file) for file in archives}
sources = [
    app / "GameFiles.c", app / "LaunchProtocol.c", app / "WindowsLaunchMap.c",
    repo / "app/Madeira/PrefixExtractor.c", app / "TitlePrefixBinding.c",
    lab / "tools/title-prefix-binding-control.c",
]
windows_source = lab / "guest/windows-title-prefix-readback.c"
linux_source = lab / "guest/title-prefix-readback.c"
shared_mount = [app / "SharedSteamLibrary.c", app / "LabDeviceFS.c",
                lab / "tools/shared-library-control.c"]

windows = output / "owned.exe"
run([toolchain / "x86_64-w64-mingw32-clang", "-O2", "-fno-builtin",
     "-fno-stack-protector", "-nostdlib", "-Wall", "-Wextra", "-Werror",
     "-Wl,-entry,mainCRTStartup", windows_source, "-lkernel32", "-o", windows], "compile-windows.log")
imports = subprocess.check_output(["xcrun", "llvm-objdump", "-p", windows], text=True, timeout=15)
dlls = [line.split("DLL Name:", 1)[1].strip() for line in imports.splitlines() if "DLL Name:" in line]
if dlls != ["KERNEL32.dll"]:
    raise SystemExit("The owned PE should require only KERNEL32.")

xcrun = ["xcrun", "clang", "-Wall", "-Wextra", "-Werror"]
sanitize = ["-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
native = output / "native-prefix-control"
run([*xcrun, *sanitize, "-I", app, "-I", repo / "app/Madeira",
     *sources, "-lz", "-o", native], "compile-native.log")
guest = output / "guest-prefix-readback.elf"
run([*xcrun, "--target=aarch64-linux-gnu", f"--ld-path={toolchain / 'ld.lld'}",
     "-nostdlib", "-static", "-ffreestanding", "-fno-builtin", "-fno-stack-protector",
     "-O2", linux_source, "-Wl,-e,_start", "-o", guest], "compile-guest.log")
guest_runner = output / "guest-prefix-control"
run([*xcrun, *sanitize, "-DGUEST_ARM64=1", "-DENGINE_ASBESTOS=1", "-DLOG_HANDLER_DPRINTF=1",
     "-DISH_INTERNAL=1", "-DIDECK_LAB_SHARED_LIBRARY=1", "-DIDECK_LAB_DOCK_STORAGE=1",
     "-Wno-unused-parameter", "-I", vendor, "-I", host, "-I", app, *shared_mount,
     *archives, "-lsqlite3", "-o", guest_runner], "compile-guest-runner.log")

fixture = output / "fixture"
fixture.mkdir(mode=0o700)
run([native, template, windows, fixture], "native-control.log", 20,
    env={**os.environ, "ASAN_OPTIONS": "detect_leaks=0"})
physical_library = fixture / "MadeiraPrefix/drive_c/SteamLibrary"
physical_library.parent.mkdir(parents=True)
shutil.move(fixture / "library", physical_library)
installed = physical_library / "steamapps/common/Owned fixture/bin/owned.exe"
if sha(installed) != sha(windows):
    raise SystemExit("The fixture PE changed during native binding.")
run([guest_runner, fixture, guest], "guest-control.log", 20,
    env={**os.environ, "ASAN_OPTIONS": "detect_leaks=0"})
report = fixture / "fake-root.devices/data/control-result"
if (report.read_bytes() != b"guest_prefix_and_pe_bytes_match=1 sibling_hidden=1\n" or
        sha(installed) != sha(windows) or {file.name: sha(file) for file in archives} != archive_hashes):
    raise SystemExit("Guest result or immutable input hashes changed.")

iphone_object = output / "TitlePrefixBinding.iphoneos.o"
run(["xcrun", "--sdk", "iphoneos", "clang", "-target", "arm64-apple-ios26.0",
     "-Wall", "-Wextra", "-Werror", "-I", app, "-c", app / "TitlePrefixBinding.c",
     "-o", iphone_object], "compile-iphoneos.log")
evidence = {
    "scope": "Native macOS and ARM64 LinuxRunner host controls, with iOS object compile and owned Windows PE build",
    "linuxrunner_source": pin,
    "template_sha256": sha(template),
    "source_sha256": {str(file.relative_to(repo)): sha(file) for file in
                      [*sources, *shared_mount, linux_source, windows_source]},
    "linuxrunner_archive_sha256": archive_hashes,
    "artifacts_sha256": {file.name: sha(file) for file in
                         [native, guest, guest_runner, windows, iphone_object, report,
                          output / "native-control.log", output / "guest-control.log"]},
    "guest_result": report.read_text().strip(),
    "windows_executed": False,
    "physical_device_touched": False,
}
(output / "evidence.json").write_text(json.dumps(evidence, indent=2) + "\n")
print(evidence["guest_result"])
