#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

"""Convert one owned ISteamHTTP localhost callback for the Windows ABI diagnostic.

The little-endian input is the submitted call, request, and context, followed
by the Linux SteamAPICallCompleted and HTTPRequestCompleted structures. The
output uses the owned fixture envelope and the Windows SDK layout. The live
probe takes a separate submission record that can be published before a result
exists, and binds both v2 records to its full launch UUID.
"""

import argparse
import os
from pathlib import Path
import struct
from uuid import UUID


SUBMISSION = struct.Struct("<QIQ")
COMPLETION = struct.Struct("<QII")
LINUX_HTTP_RESULT = struct.Struct("<IQB3xII")
WINDOWS_HTTP_RESULT = struct.Struct("<I4xQB3xII4x")
CAPTURE_BYTES = SUBMISSION.size + COMPLETION.size + LINUX_HTTP_RESULT.size
HTTP_COMPLETED = 2101
OWNED_CONTEXT = 0x696465636B6C6162
OWNED_BODY_BYTES = len(b"iDeck-owned HTTP result\n")
FRAME_MAGIC = b"IDECK-WIN-ABI1  "
LIVE_SUBMISSION_MAGIC = b"IDECK-LIVE-SUB2 "
LIVE_RESULT_MAGIC = b"IDECK-LIVE-RES2 "


def submission_frame(submission: bytes, report_id: UUID) -> bytes:
    if len(submission) != SUBMISSION.size:
        raise ValueError("unexpected owned submission length")
    call, request, context = SUBMISSION.unpack(submission)
    if not call or not request or context != OWNED_CONTEXT:
        raise ValueError("invalid owned submission")
    return LIVE_SUBMISSION_MAGIC + report_id.hex.encode("ascii") + submission


def windows_frame(capture: bytes, report_id: UUID, *, live=False) -> bytes:
    if len(capture) != CAPTURE_BYTES:
        raise ValueError("unexpected owned callback capture length")
    expected_call, expected_request, expected_context = SUBMISSION.unpack_from(capture)
    call, kind, linux_size = COMPLETION.unpack_from(capture, SUBMISSION.size)
    if not expected_call or call != expected_call or kind != HTTP_COMPLETED:
        raise ValueError("callback does not match the submitted HTTP call")
    if linux_size != LINUX_HTTP_RESULT.size:
        raise ValueError("unexpected Linux HTTP callback layout")
    request, context, success, status, body_size = LINUX_HTTP_RESULT.unpack_from(
        capture, SUBMISSION.size + COMPLETION.size)
    if not expected_request or request != expected_request or context != expected_context:
        raise ValueError("HTTP result does not match the owned request")
    if (context, success, status, body_size) != (OWNED_CONTEXT, 1, 200, OWNED_BODY_BYTES):
        raise ValueError("unexpected owned loopback result")
    if live:
        prefix = LIVE_RESULT_MAGIC + report_id.hex.encode("ascii")
    else:
        correlation = bytes(ord("a") + int(digit, 16) for digit in report_id.hex[:16])
        prefix = FRAME_MAGIC + correlation
    return (prefix + COMPLETION.pack(call, kind, WINDOWS_HTTP_RESULT.size)
            + WINDOWS_HTTP_RESULT.pack(request, context, success, status, body_size))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report-id", type=UUID, required=True)
    parser.add_argument("--kind", choices=("legacy-result", "submission", "result"),
                        default="legacy-result", help="output frame for the matching consumer")
    parser.add_argument("capture", type=Path)
    parser.add_argument("frame", type=Path)
    args = parser.parse_args()
    try:
        with args.capture.open("rb") as source:
            bound = SUBMISSION.size if args.kind == "submission" else CAPTURE_BYTES
            capture = source.read(bound + 1)
        if args.kind == "submission":
            frame = submission_frame(capture, args.report_id)
        else:
            frame = windows_frame(capture, args.report_id, live=args.kind == "result")
        fd = os.open(args.frame, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
        with os.fdopen(fd, "wb") as output:
            output.write(frame)
    except (OSError, ValueError) as error:
        parser.exit(2, f"Owned callback conversion failed: {error}\n")


if __name__ == "__main__":
    main()
