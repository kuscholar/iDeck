#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Check ordering in the real wrapper with controlled SDK and syscall fixtures."""

import argparse
import hashlib
import json
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
parser.add_argument('--ordered-close', action='store_true',
                    help='Require SDK shutdown and unload before descriptor release')
args = parser.parse_args()
out = args.output.resolve()
assert str(out).startswith("/Volumes/easystore/") and not out.exists()
out.mkdir(mode=0o700)
guest = Path(__file__).resolve().parents[1] / "guest"
wrapper = guest / "compatibility.c"
observer = guest / "steam-launch-sdk-observer.c"

# Replace only the architecture-specific syscall instruction in the host copy.
# The production wrapper source and syscall implementation are untouched.
source = wrapper.read_text()
start = source.index("static long call(")
end = source.index("\n}\n", start) + 3
host_wrapper = out / "host-wrapper.c"
host_wrapper.write_text(source[:start] +
    "extern long call(long,long,long,long,long);\n" + source[end:])

fixture = out / "fixture.c"
fixture.write_text(r'''
#include "SteamPlaySDK.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum scenario {VALID, BAD_TERMINAL, CLOSE_FAILURE, READ_FAILURE, REJECTED_RECEIPT,
    NO_APP, APP_MISMATCH, UNSUBSCRIBED, INIT_FAILURE, REJECTED_FRAME};
static enum scenario current;
static const uint32_t appid = 1879048193u;
static unsigned loads, shutdowns, unloads, reads, closes;
static bool active;
static int view;

int ideck_play_control_main(int, char **, char **);

static int init(char (*error)[1024]) {
    assert(!error && !active);
    if (current == INIT_FAILURE) return 2;
    active = true;
    return 0;
}

static void shutdown(void) {
    assert(active && shutdowns == 0);
#ifdef IDECK_COMPAT_ORDERED_SDK_CLOSE
    assert(!closes);
    if (current <= READ_FAILURE) assert(reads);
#else
    if (current <= READ_FAILURE) assert(closes == 1 && reads);
#endif
    else assert(!closes && !reads);
    active = false;
    shutdowns++;
}

static bool running(void) { return true; }
static void *access_view(void) { assert(active); return &view; }
static uint32_t get_app(void *value) {
    assert(active && value == &view);
    return current == APP_MISMATCH ? appid + 1 : appid;
}
static bool subscribed(void *value) {
    assert(active && value == &view);
    return current != UNSUBSCRIBED;
}

void *control_dlopen(const char *name, int mode) {
    assert(!loads && mode == 2 && !strcmp(name, "/ideck-diagnostics/play-sdk/libsteam_api.so"));
    loads++;
    return &view;
}
int control_dlclose(void *value) {
    assert(value == &view && !active && !unloads);
    unloads++;
    return 0;
}
void *control_dlsym(void *value, const char *name) {
    assert(value == &view && !unloads);
    if (!strcmp(name, "SteamAPI_InitFlat")) return (void *)init;
    if (!strcmp(name, "SteamAPI_Shutdown")) return (void *)shutdown;
    if (!strcmp(name, "SteamAPI_IsSteamRunning")) return (void *)running;
    if (!strcmp(name, "SteamAPI_SteamUtils_v011")) return (void *)access_view;
    if (!strcmp(name, "SteamAPI_ISteamUtils_GetAppID")) return (void *)get_app;
    if (!strcmp(name, "SteamAPI_SteamApps_v009")) return (void *)access_view;
    assert(!strcmp(name, "SteamAPI_ISteamApps_BIsSubscribed"));
    return (void *)subscribed;
}

long call(long n, long a, long b, long c, long unused) {
    (void)unused;
    if (n == 17) {
        const char path[] = IDECK_LAUNCH_ROOT "Control";
        assert(b >= (long)sizeof path);
        memcpy((void *)a, path, sizeof path);
        return sizeof path;
    }
    if (n == 56) {
        assert(a == -100 && !strcmp((const char *)b, "/dev/ideck-madeira") && c == 2);
        return 9;
    }
    assert(a == 9);
    if (n == 64 && c == sizeof(struct ideck_launch_request)) {
        assert(((const struct ideck_launch_request *)b)->appid == appid && !loads);
        return current == REJECTED_FRAME ? -22 : c;
    }
    if (n == 64) {
        assert(c == sizeof(struct ideck_play_sdk_receipt));
        const struct ideck_play_sdk_receipt *receipt = (const void *)b;
        assert(receipt->magic == IDECK_PLAY_SDK_MAGIC && receipt->appid == appid);
        const unsigned states[] = {
            IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED, IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,
            IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED, IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,
            IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,
            IDECK_PLAY_SDK_NO_MATCHING_APPID, IDECK_PLAY_SDK_APPID_DIFFERS,
            IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED, IDECK_PLAY_SDK_INIT_FAILED
        };
        assert(receipt->stage == states[current]);
        assert(active == (current <= REJECTED_RECEIPT));
        return current == REJECTED_RECEIPT ? -22 : c;
    }
    if (n == 63) {
        assert(active == (current <= READ_FAILURE) && !closes);
        if (current == READ_FAILURE) { reads++; return -5; }
        const struct ideck_launch_response response = {
            IDECK_LAUNCH_MAGIC, IDECK_LAUNCH_VERSION,
            current == BAD_TERMINAL ? appid + 1 : appid, 125
        };
        size_t offset = reads++ ? 4 : 0;
        size_t size = offset ? sizeof response - offset : 4;
        assert(c == (long)(sizeof response - offset));
        memcpy((void *)b, (const char *)&response + offset, size);
        return size;
    }
    assert(n == 57 && !closes);
    if (current != REJECTED_FRAME) assert(reads);
#ifdef IDECK_COMPAT_ORDERED_SDK_CLOSE
    assert(!active && unloads == loads);
#endif
    closes++;
    return current == CLOSE_FAILURE ? -5 : 0;
}

int main(void) {
    const char *names[] = {"subscribed", "bad-terminal", "close-failure", "read-failure",
        "receipt-refused", "no-inherited-appid", "different-client-appid",
        "unsubscribed", "init-failure", "launch-refused"};
    char *argv[] = {"ideck-madeira", "waitforexitandrun",
                    IDECK_LAUNCH_ROOT "Control/fixture.exe", NULL};
    char *vars[] = {"STEAM_COMPAT_APP_ID=1879048193", "SteamAppId=1879048193",
                    "STEAM_COMPAT_INSTALL_PATH=" IDECK_LAUNCH_ROOT "Control", NULL};
    for (current = VALID; current <= REJECTED_FRAME; current++) {
        loads = shutdowns = unloads = reads = closes = 0;
        assert(!active);
        vars[1] = current == NO_APP ? "CONTROL=1" : "SteamAppId=1879048193";
        int result = ideck_play_control_main(3, argv, vars);
        bool refuse = current == BAD_TERMINAL || current == READ_FAILURE || current == REJECTED_FRAME;
#ifdef IDECK_COMPAT_ORDERED_SDK_CLOSE
        refuse |= current == CLOSE_FAILURE;
#endif
        assert(result == (refuse ? 126 : 125));
        assert(!active && closes == 1 && unloads == loads);
        assert(shutdowns == (loads && current != INIT_FAILURE));
        puts(names[current]);
    }
}
''')

flags = ["xcrun", "clang", "-Wall", "-Wextra", "-Werror", "-fsanitize=address,undefined",
         "-fno-sanitize-recover=all", "-DIDECK_COMPAT_STEAM_SDK_PROBE=1", "-I", str(guest)]
if args.ordered_close:
    flags.append("-DIDECK_COMPAT_ORDERED_SDK_CLOSE=1")
subprocess.run(flags + ["-Dmain=ideck_play_control_main", "-c", str(host_wrapper),
                        "-o", str(out / "wrapper.o")], check=True)
subprocess.run(flags + ["-Ddlopen=control_dlopen", "-Ddlsym=control_dlsym",
                        "-Ddlclose=control_dlclose", "-c", str(observer),
                        "-o", str(out / "observer.o")], check=True)
binary = out / "control"
subprocess.run(flags + [str(fixture), str(out / "wrapper.o"), str(out / "observer.o"),
                        "-o", str(binary)], check=True)
cases = subprocess.check_output([str(binary)], text=True, timeout=30).splitlines()
assert len(cases) == 10
evidence = {
    "scope": "Host wrapper ordering and cleanup with controlled SDK/syscalls; no client, game or device execution",
    "cases": cases,
    "ordered_close": args.ordered_close,
    "inputs_sha256": {path.name: hashlib.sha256(path.read_bytes()).hexdigest()
                      for path in (wrapper, observer, guest / "SteamPlaySDK.h", fixture)},
}
(out / "evidence.json").write_text(json.dumps(evidence, indent=2) + "\n")
print(", ".join(cases))
