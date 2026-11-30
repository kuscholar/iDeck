#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

"""Validate already collected private Build 122 diagnostics for a known Lab owner."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import stat


MAX_RECEIPT_BYTES = 65536
UUID_PATTERN = r"[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}"


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("duplicate JSON field")
        result[key] = value
    return result


def read_receipt(path):
    fd = os.open(path, os.O_RDONLY | os.O_NONBLOCK | os.O_NOFOLLOW | os.O_CLOEXEC)
    with os.fdopen(fd, "rb") as stream:
        if not stat.S_ISREG(os.fstat(stream.fileno()).st_mode):
            raise ValueError("expected a regular diagnostic file")
        data = stream.read(MAX_RECEIPT_BYTES + 1)
    if len(data) > MAX_RECEIPT_BYTES:
        raise ValueError("receipt exceeds the diagnostic size limit")
    try:
        body = json.loads(data, object_pairs_hook=unique_object)
    except (json.JSONDecodeError, UnicodeDecodeError, RecursionError) as error:
        raise ValueError("invalid diagnostic JSON") from error
    if not isinstance(body, dict):
        raise ValueError("expected a diagnostic object")
    return body, hashlib.sha256(data).hexdigest()


def number(body, key, minimum=0, maximum=0xFFFFFFFF):
    value = body.get(key)
    if type(value) is not int or not minimum <= value <= maximum:
        raise ValueError(f"invalid numeric field {key}")
    return value


def verify(fixture_path, native_path, expected_owner_pid):
    fixture, fixture_hash = read_receipt(fixture_path)
    native, native_hash = read_receipt(native_path)
    if number(fixture, "schema") != 1 or number(native, "schema") != 3:
        raise ValueError("unexpected diagnostic schema")
    if fixture.get("scope") != "owned_windows_handle_control_only" or fixture.get("gameplay_qualified") is not False:
        raise ValueError("unexpected diagnostic scope")
    if native.get("game_exit_qualified") is not False or native.get("all_Wine_workers_qualified") is not False:
        raise ValueError("unexpected native diagnostic scope")
    if fixture.get("build") != "122" or number(native, "build") != 122:
        raise ValueError("expected the exact Build 122 diagnostics")
    for body in (fixture, native):
        if (number(body, "pid", minimum=1) != expected_owner_pid or
                number(body, "generation") != 1 or number(body, "capture_sequence") != 1):
            raise ValueError("diagnostic does not belong to the expected Cold Lab launch")

    token = fixture.get("report_token")
    if (not isinstance(token, str) or not re.fullmatch(UUID_PATTERN, token) or
            token != native.get("report_token") or fixture_path.name != f"wine-handle-{token}.json"):
        raise ValueError("report identity mismatch")

    outcome = fixture.get("result")
    result = {"control_result": "control_inconclusive", "build": 122,
              "fixture_receipt_sha256": fixture_hash, "native_receipt_sha256": native_hash,
              "gameplay_qualified": False}
    if outcome in ("timed_out", "evidence_refused"):
        return result
    if outcome not in ("owned_child_exit_observed", "owned_child_unexpected_exit"):
        raise ValueError("unknown hint from the fixture receipt")
    expected = {"phase": 2, "initial_created": 1, "initial_joined": 1,
                "create_error": 0, "observer_error": 0, "body_result_source": 2}
    if any(number(native, key) != value for key, value in expected.items()):
        raise ValueError("expected the joined native initial thread and explicit exit")
    parent = number(fixture, "parent_exit_code")
    child = number(fixture, "child_exit_code")
    expected_parent = 44 if child == 7 else 107
    expected_label = "owned_child_exit_observed" if child == 7 else "owned_child_unexpected_exit"
    if (child == 259 or parent != expected_parent or parent != number(native, "body_exit_code") or
            outcome != expected_label):
        raise ValueError("terminal results disagree")
    if number(fixture, "parent_windows_pid", minimum=1) == number(fixture, "child_windows_pid", minimum=1):
        raise ValueError("Windows process identities must differ")
    result.update(control_result=outcome, child_exit_code=child, parent_exit_code=parent)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--owner-pid", type=int, required=True, help="Lab PID from independently verified CoreDevice ownership")
    parser.add_argument("fixture_receipt", type=Path)
    parser.add_argument("native_receipt", type=Path)
    args = parser.parse_args()
    try:
        result = verify(args.fixture_receipt, args.native_receipt, args.owner_pid)
    except (ValueError, OSError) as error:
        detail = str(error) if isinstance(error, ValueError) else "cannot read diagnostic receipt"
        parser.exit(2, f"Receipt verification failed: {detail}\n")
    print(json.dumps(result, sort_keys=True))


if __name__ == "__main__":
    main()
