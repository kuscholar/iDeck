#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Stage the optional 2 GiB hold in a fresh copy of the private Lab entry point."""
import argparse
import hashlib
from pathlib import Path

SOURCE = "47b6e56734bdd08df85ff898dbdad81841486ac92f69b8750f059a309a508beb"
MAPPING = "cd639088112b1d63f2048ac49e59f29a7124a4a5802c74f8942dc0d54c313c15"
RESULT = "ed6e66d047e33a498c0717d5f9ba3a1bdcb76e8b741040c4ee740ec4338b53ff"
ANCHOR = "            recordBeforeLinuxMappings();"
BLOCK = r'''
            if ([arguments containsObject:@"linux-steam-shared-hold-control"]) {
                extern int ios_lab_hold_early_fex_arena(void);
                BOOL eligible = privateBackingControlEnabled() && ideck_private_file_enabled() &&
                    [arguments containsObject:@"linux-steam-fakefs-transaction-audit"] &&
                    [arguments containsObject:@"linux-steam-owned-title-path-control"] &&
                    !strcmp(ideck_linux_lab_stage(), "idle");
                int hold = eligible ? ios_lab_hold_early_fex_arena() : KERN_INVALID_ARGUMENT;
                char receipt[144];
                snprintf(receipt, sizeof receipt,
                         "IDECK_LAB_SHARED_HOLD_V1 backing=%d status=%d bytes=%llu",
                         ideck_private_file_enabled(), hold, hold == KERN_SUCCESS ? 2147483648ull : 0ull);
                ideck_native_log_line(receipt);
                if (hold != KERN_SUCCESS) {
                    UIViewController *screen = [UIViewController new];
                    UILabel *reason = [UILabel new];
                    reason.text = @"Wine address reservation unavailable. No Linux session started.";
                    reason.numberOfLines = 0;
                    screen.view = reason;
                    self.window.rootViewController = screen;
                    [self.window makeKeyAndVisible];
                    return;
                }
            }'''


def stage(source, destination):
    raw = source.read_bytes()
    mapping = source.with_name("LabMappingOwnership.inc").read_bytes()
    if hashlib.sha256(raw).hexdigest() != SOURCE or hashlib.sha256(mapping).hexdigest() != MAPPING:
        raise ValueError("Unrecognized Lab entry point or backing control")
    text = raw.decode("utf-8")
    if text.count(ANCHOR) != 1:
        raise ValueError("Expected exactly one pre-guest mapping call")
    result = text.replace(ANCHOR, ANCHOR + BLOCK).encode("utf-8")
    if hashlib.sha256(result).hexdigest() != RESULT:
        raise ValueError("Unexpected output")
    with destination.open("xb") as stream:
        stream.write(result)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    stage(args.source, args.destination)
