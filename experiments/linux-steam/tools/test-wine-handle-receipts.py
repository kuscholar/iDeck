#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

"""Check the two owned Windows terminal receipt contracts with fixed data."""

from pathlib import Path
import json
import subprocess
import sys
import tempfile


DEFAULT_VERIFIER = Path(__file__).with_name("verify-wine-handle-receipts.py")
OWNER = 8123
TOKEN = "11111111-2222-4333-8444-555555555555"


def main(verifier):
    with tempfile.TemporaryDirectory(prefix="ideck-wine-handle-receipts-") as directory:
        root = Path(directory)
        abi = root / f"wine-abi-{TOKEN}.json"
        handle = root / f"wine-handle-{TOKEN}.json"
        native_file = root / "wine-initial.json"
        identity = {"pid": OWNER, "generation": 1, "capture_sequence": 1, "report_token": TOKEN}
        native = {**identity, "schema": 3, "build": 123, "phase": 2, "initial_created": 1,
                  "initial_joined": 1, "create_error": 0, "observer_error": 0,
                  "body_result_source": 2, "body_exit_code": 44, "game_exit_qualified": False,
                  "all_Wine_workers_qualified": False}
        fixture = {**identity, "schema": 1, "build": "123", "scope": "owned_windows_abi_control_only",
                   "gameplay_qualified": False, "result": "owned_abi_child_exit_observed",
                   "parent_exit_code": 44, "child_exit_code": 7, "parent_windows_pid": 1,
                   "child_windows_pid": 2}

        def check(label, fixture_data, native_data, expected, *, receipt=abi, build=123):
            receipt.write_text(json.dumps(fixture_data))
            native_file.write_text(json.dumps(native_data))
            command = [sys.executable, str(verifier), "--owner-pid", str(OWNER)]
            if build is not None:
                command.extend(["--build", str(build)])
            result = subprocess.run(command + [str(receipt), str(native_file)], check=False,
                                    capture_output=True, text=True, timeout=4)
            if expected is None:
                assert result.returncode == 2 and not result.stdout, label
            else:
                assert result.returncode == 0, f"{label}: {result.stderr}"
                obj = json.loads(result.stdout)
                assert obj["control_result"] == expected and obj["gameplay_qualified"] is False, label
                assert obj["build"] == (build or 122), label
                if expected != "control_inconclusive":
                    assert obj["child_exit_code"] == fixture_data["child_exit_code"], label
            print(f"{label}=PASS")

        check("abi_parent_44_child_7", fixture, native, "owned_abi_child_exit_observed")
        check("reject_false_double_44", {**fixture, "child_exit_code": 44}, native, None)
        check("retain_full_windows_failure", {**fixture, "result": "owned_abi_child_unexpected_exit",
              "parent_exit_code": 107, "child_exit_code": 0xc0000005},
              {**native, "body_exit_code": 107}, "owned_abi_child_unexpected_exit")
        check("reject_running_child", {**fixture, "result": "owned_abi_child_unexpected_exit",
              "parent_exit_code": 107, "child_exit_code": 259}, {**native, "body_exit_code": 107}, None)
        check("reject_stale_token", fixture, {**native, "report_token": TOKEN.replace("1111", "0000")}, None)
        check("reject_other_attempt", fixture, {**native, "capture_sequence": 2}, None)
        check("reject_other_owner", fixture, {**native, "pid": OWNER + 1}, None)
        check("reject_wrong_schema", fixture, {**native, "schema": 2}, None)
        check("reject_other_generation", fixture, {**native, "generation": 2}, None)
        check("reject_unjoined_native", fixture, {**native, "initial_joined": 0}, None)
        check("reject_wrong_native_status_source", fixture, {**native, "body_result_source": 1}, None)
        check("reject_same_windows_pid", {**fixture, "child_windows_pid": 1}, native, None)
        check("reject_wrong_filename", fixture, native, None, receipt=handle)
        check("reject_wrong_build_scope", {**fixture, "scope": "owned_windows_handle_control_only"}, native, None)
        check("reject_mismatched_build", fixture, {**native, "build": 122}, None)
        check("timed_out_is_inconclusive", {**fixture, "result": "timed_out"}, native, "control_inconclusive")
        check("evidence_refused_is_inconclusive", {**fixture, "result": "evidence_refused"}, native, "control_inconclusive")
        check("legacy_default_unchanged", {**fixture, "build": "122", "scope": "owned_windows_handle_control_only",
              "result": "owned_child_exit_observed"}, {**native, "build": 122}, "owned_child_exit_observed",
              receipt=handle, build=None)


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve() if len(sys.argv) == 2 else DEFAULT_VERIFIER)
