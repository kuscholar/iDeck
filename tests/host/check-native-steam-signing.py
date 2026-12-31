#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Exercise native and existing signing policy using synthetic profiles only."""
import datetime
import importlib.util
import plistlib
import tempfile
from pathlib import Path
from unittest.mock import patch

root = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("resign", root / "tools/resign-app.py")
sign = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sign)


def check(bundle, name, native=True, suffix="isolated", device="TEST", memory=True, expired=False):
    (bundle / "Info.plist").write_bytes(plistlib.dumps({"CFBundleIdentifier": name}))
    date = datetime.datetime.utcnow() + datetime.timedelta(days=-1 if expired else 1)
    profile = {
        "ProvisionedDevices": ["TEST"],
        "ExpirationDate": date,
        "Entitlements": {
            "get-task-allow": True, "application-identifier": "PREFIX." + name,
            "com.apple.developer.kernel.increased-memory-limit": memory,
            "keychain-access-groups": ["PREFIX.*"],
        }
    }
    with patch.object(sign.subprocess, "check_output", return_value=plistlib.dumps(profile)):
        args = dict(native_device=device, group_suffix=suffix) if native else {}
        return sign.profile_entitlements(bundle, "mock", **args)["keychain-access-groups"]


with tempfile.TemporaryDirectory() as work:
    app = Path(work) / "iDeck.app"
    helper = app / "PlugIns/Unlock.appex"
    helper.mkdir(parents=True)
    assert check(app, "org.test", native=False, memory=False) == ["PREFIX.org.test"]
    assert check(app, "org.test") == ["PREFIX.org.test.isolated"]
    assert check(helper, "org.test.JITHelper", memory=False) == ["PREFIX.org.test.JITHelper.isolated"]
    for bad in [dict(device="OTHER"), dict(memory=False), dict(suffix=None), dict(suffix="*"),
                dict(suffix="another.group"), dict(expired=True)]:
        try:
            check(app, "org.test", **bad)
        except ValueError:
            continue
        raise AssertionError(bad)
print("PASS legacy group, native isolation, device, memory entitlement and expiration")
