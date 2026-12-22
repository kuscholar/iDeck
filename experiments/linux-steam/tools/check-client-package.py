#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Reject mismatches between the Swift owner, linked Lab and bundled files."""
import hashlib
from pathlib import Path
import re
import sys


def verify(app, source, with_client):
    text = source.read_text()
    binary = (app / 'Madeira').read_bytes()
    expected = {'fixtureHash': 'owned-title-path.exe', 'templateHash': 'prefix-template.tar.gz'}
    if with_client:
        expected['clientHash'] = 'lsteamclient.dll'
    for label, name in expected.items():
        pins = re.findall(r'private let ' + label + r' = "([0-9a-f]{64})"', text)
        item = app / name
        if item.is_symlink() or not item.is_file() or len(pins) != 1:
            raise ValueError('Missing or ambiguous input for ' + name)
        actual = hashlib.sha256(item.read_bytes()).hexdigest()
        if actual != pins[0] or actual.encode() not in binary:
            raise ValueError('Swift or linked hash mismatch for ' + name)
    if with_client:
        if (app / 'owned-title-path.exe').stat().st_size > 8192:
            raise ValueError('Probe too large')
        if not (app / 'lsteamclient.LICENSE').is_file():
            raise ValueError('Missing upstream notice')


if __name__ == '__main__':
    app, source = map(Path, sys.argv[1:])
    verify(app, source, True)
