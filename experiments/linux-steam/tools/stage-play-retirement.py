# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Generate the private 226 -> ordered-release wrapper transition on pinned inputs."""
import hashlib

OLD = "0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5"
NEW = "60a29fea2b741efe223b5ed349e3f2f0a5f8322cfd42ebdee63e3fd1148e6def"


def checked(data, digest):
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError("Unexpected retirement input")


def replace(text, anchor, replacement):
    if text.count(anchor) != 1:
        raise ValueError("Ambiguous retirement transition")
    return text.replace(anchor, replacement)


def stage(installer, verifier, previous, candidate):
    checked(installer, "a56e36cb4893dc6b5fa3d1dee0d05dbca2d9fda0419b269d99f3aad2e5976a40")
    checked(verifier, "b0253fad812c9d374280c438136ff5a601966ad79883e709722e24d70f8cafbb")
    checked(previous, OLD)
    checked(candidate, NEW)
    pin = ("static const struct tool_pin air_release_probe = {11760, {\n    " +
           ", ".join(f"0x{x:02x}" for x in bytes.fromhex(NEW)) + "\n}};\n")
    marker = "static const struct tool_pin play_sdk ="
    text = replace(installer.decode(), marker, pin + marker)
    text = replace(text, "&air_sdk_first_probe\n", "&air_sdk_first_probe, &air_release_probe\n")
    marker = "            (old == &air_wine_pipe_probe &&"
    text = replace(text, marker, """            (old == &air_sdk_first_probe &&
             pinned(&air_release_probe, payload->executable, payload->executable_size)) ||
""" + marker)
    for arg, indent, tail in [("p", 26, " ||"), ("payload", 9, " &&")]:
        old = ("" if arg == "p" else "!") + (
            f"pinned(&air_sdk_first_probe, {arg}->executable, {arg}->executable_size)" + tail)
        text = replace(text, old, old.replace("sdk_first", "release") + "\n" + " " * indent + old)
    if text.count("air_release_probe") != 5:
        raise ValueError("Missing release transition")
    # The package being built must contain the new wrapper. Older hashes
    # remain recognized only for the on-device installer transition.
    verify = replace(verifier.decode(), "assert expected['ideck-madeira'] in (",
                     f"assert expected['ideck-madeira']=='{NEW}'\n assert expected['ideck-madeira'] in (\n     '{NEW}',")
    return text.encode(), verify.encode()
