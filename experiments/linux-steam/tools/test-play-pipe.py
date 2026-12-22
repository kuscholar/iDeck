#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Run the dedicated pipe tests on host fixtures. No client or device."""
from pathlib import Path
import argparse
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
d = parser.parse_args().output.absolute()
d.mkdir(mode=0o700)
lab = Path(__file__).resolve().parents[1]
control = lab / "tests/pipe-control.c"


def check(source, name):
    target = d / name
    args = ["xcrun", "clang", "-I" + str(lab / "guest"), "-I" + str(lab / "app"),
            "-Wall", "-Wextra", "-Werror", "-fsanitize=address,undefined",
            "-fno-sanitize-recover=all", "-DIDECK_LAB_LOADED_FACTORY=1",
            "-DIDECK_LAB_CLIENT_VIEWS=1", "-DIDECK_LAB_GLOBAL_PIPE=1",
            "-DIDECK_LAB_PLAY_ROUNDS=1", source, "-o", target]
    subprocess.run(args, check=True, timeout=60)
    subprocess.run([target], check=True, timeout=20)


check(control, "lifecycle")
check(lab / "tests/apps-pipe-control.c", "joined")
# Exercise the original wrapper's cleanup attribute on all early exits.
source = (lab / "guest/compatibility.c").read_text()
start = source.index("static int wait_air_query(")
end = source.index("\n}\n", start) + 3
loop = source[start:end]
if "cleanup(end_play_rounds)" not in loop:
    raise RuntimeError("Review the wrapper's scope lifetime")
prefix = control.read_text().split("int main(void)")[0]
waiter = d / "waiter.c"
waiter.write_text(prefix + r"""
static int stop_at, fault, sent;
static int64_t ticks;
struct guest_timespec { int64_t sec, nsec; };
static int64_t monotonic_ns(void) { return ticks; }
static long transport(long op,long fd,long data,long size,long extra) {
    if (op==101) { ticks+=50000000; return 0; }
    assert(fd==17 && size==24 && !extra);
    struct ideck_play_query *msg=(void *)data;
    if (op==64) {
        assert(round_success(msg,++sent));
        return sent==stop_at && fault==1 ? -1 : 24;
    }
    assert(op==63);
    if (sent==stop_at) {
        if (fault==0) return 0;
        if (fault==2) return 8;
        if (fault==3) return -11;
        if (fault==4) { *msg=(struct ideck_play_query){1,1,round_kind(1),2949320}; return 24; }
        if (fault==5) return -1;
    }
    *msg=(struct ideck_play_query){1,sent+1,round_kind(sent+1),2949320};
    return 24;
}
#define AIR_DISPATCH(s,q,r) play_round(&rounds,s,q,r)
#define call transport
""" + loop + r"""
int main(void) {
    for (stop_at=1;stop_at<=3;stop_at++) for (fault=0;fault<=5;fault++) {
        struct ideck_play_sdk_scope sdk={.library=&scope_key,.shutdown=done,.observed_appid=2949320,
            .subscription_owner=UINT64_C(0x100000001)};
        ticks=sent=opened_pipe=connected=closed_pipe=0;
        assert(wait_air_query(17,&sdk)==(fault ? -1 : 0));
        assert(opened_pipe==1 && closed_pipe==1 && sent==stop_at);
        assert(connected==(stop_at>=2) && opened==closed && !sdk.observed_appid);
    }
    puts("18 early wrapper exits released the new pipe exactly once");
    return 0;
}
""")
check(waiter, "waiter")
