#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Host-only comparison of Madeira's normal selector and an owned Lab table.

Uses trusted native test buffers. No PE memory, Wine service, game, account
or device. Never installs a DLL or registers a Steam client.
"""
import argparse
from pathlib import Path
import re
import runpy
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
args = parser.parse_args()
dest = args.output.resolve()
dest.mkdir(mode=0o700)
lab = Path(__file__).resolve().parents[1]
ntdll = lab.parents[1] / "build/ntdll-unix"
source = (ntdll / "virtual_ios.c").read_text()
signal = (ntdll / "signal_arm64_ios.c").read_text()
if not re.search(r"^#define IOS_UNIXLIB_MAX_CODE\s+0x1000$", signal, re.M):
    raise ValueError("Review the dispatch bound")
binder = runpy.run_path(str(lab / "tools/test-steam-unixlib.py"))["harness"](source)
entry = 'if (match && strstr(match, "winemetal"))'
if binder.count(entry) != 1:
    raise ValueError("Review the binder selection chain")
binder = binder.replace(entry, r"""
#if TEST_OWNED_TABLE
        if (!wow && modname && !strcmp(modname,"ideck-lab-rounds.dll") &&
            (!up || !strcmp(up,"ideck-lab-rounds.so"))) {
            libname="ideck-lab-rounds";
            funcs64=lab_table;
        } else
#endif
        """ + entry)
binder = binder.replace("int main(void)", "static int check_fallbacks(void)")
sdk = (lab / "tests/client-views-control.c").read_text().split("int main(void)")[0]
air = (lab / "tests/air-query-close.c").read_text().split("#if IDECK_LAB_PLAY_ROUNDS")[0]
glue = r"""
#undef CASE
#undef dlopen
#undef dlclose
#undef dlsym
"""
bridge = r"""
/* The host fixture, not a module name or a request, provides the owner.
 * A device implementation would also need an authenticated Wine caller
 * binding and a checked copy from and back to the guest address space. */
#define DENIED 0xc0000022U
#define PENDING 0x103U
static _Thread_local struct transaction *caller;
static uint32_t submit(void *frame) {
    uint32_t rc=DENIED;
    pthread_mutex_lock(&air.lock);
    if (frame && caller && caller==air.owner && air.phase==AIR_CLAIMED &&
        round_request(frame,air.step)) {
        memcpy(&air.message,frame,sizeof air.message);
        air.phase=AIR_SENT;
        rc=0;
    }
    pthread_mutex_unlock(&air.lock);
    return rc;
}
static uint32_t collect(void *frame) {
    uint32_t rc=DENIED;
    pthread_mutex_lock(&air.lock);
    if (frame && caller && caller==air.owner && round_request(frame,air.step)) {
        if (air.phase==AIR_SENT || air.phase==AIR_READ) rc=PENDING;
        if (air.phase==AIR_ACK && round_reply(&air.message,air.step)) {
            memcpy(frame,&air.message,sizeof air.message);
            if (air.step<IDECK_ROUNDS && round_success(&air.message,air.step)) {
                ++air.step;
                air.phase=AIR_CLAIMED;
            } else air.phase=AIR_DELIVERED;
            rc=0;
        }
    }
    pthread_mutex_unlock(&air.lock);
    return rc;
}
static uint32_t (*const lab_table[4096])(void *)={[0]=submit,[1]=collect};
"""
control = r"""
int main(void) {
    assert(!check_fallbacks());
    struct image lab={"ideck-lab-rounds.dll",NULL};
    const void *table=NULL;
    assert(!choose(&lab,0,&table));
#if !TEST_OWNED_TABLE
    assert(table==ios_stub_unix_call_table && ios_stub_unix_call_table[0](NULL)==STATUS_NOT_SUPPORTED);
    puts("Unchanged selector uses unsupported fallback");
#else
    assert(table==lab_table);
    unixlib_entry_t const *fn=table;
    struct image near={"xideck-lab-rounds.dll",NULL};
    struct image wrong={"ideck-lab-rounds.dll",{"some-other.so"}};
    assert(!choose(&near,0,&table) && table==ios_stub_unix_call_table);
    assert(!choose(&wrong,0,&table) && table==ios_stub_unix_call_table);
    assert(choose(&lab,1,&table)==STATUS_NOT_SUPPORTED);
    lab.builtin.unix_path="ideck-lab-rounds.so";
    assert(!choose(&lab,0,&table) && table==lab_table);
    for (size_t i=2;i<4096;i++) assert(!fn[i]);
    struct transaction owner={1,1}, other={1,1};
    struct ideck_play_query q={1,1,IDECK_QUERY_VIEWS,2949320}, request_frame, reply;
    struct play_rounds state={.next=IDECK_OPEN};
    struct ideck_play_sdk_scope session={.library=&scope_key,.observed_appid=2949320,.shutdown=no_shutdown};
    assert(fn[0](&q)==DENIED && fn[1](&q)==DENIED);
    assert(ideck_air_arm());
    air_bind(&owner,&match);
    assert(ideck_air_claim()==1);
    caller=&other;
    assert(fn[0](&q)==DENIED);
    caller=&owner;
    assert(fn[0](NULL)==DENIED);
    ++q.appid;
    assert(fn[0](&q)==DENIED);
    const uint32_t values[]={2949320,1107,37,2949320};
    for (unsigned step=1;step<=IDECK_ROUNDS;++step) {
        q=(struct ideck_play_query){1,step,round_kind(step),2949320};
        assert(!fn[0](&q) && fn[0](&q)==DENIED && fn[1](&q)==PENDING);
        assert(!air_io(&other,&request_frame,NULL));
        assert(air_io(&owner,&request_frame,NULL)==sizeof q);
        assert(!memcmp(&q,&request_frame,sizeof q));
        assert(play_round(&state,&session,&request_frame,&reply));
        assert(air_io(&owner,NULL,&reply)==sizeof reply);
        caller=&other;
        assert(fn[1](&q)==DENIED);
        caller=&owner;
        assert(!fn[1](&q) && round_success(&q,step) && q.appid==values[step-1]);
        assert(fn[1](&request_frame)==DENIED);
    }
    assert(!held && released==2 && ideck_air_finish()==AIR_DELIVERED);
    air_retire(&owner);
    assert(fn[0](&request_frame)==DENIED && fn[1](&request_frame)==DENIED);
    puts("Lab selector routed four test responses and denied wrong owners and replay");
#endif
    return 0;
}
"""
path = dest / "selection.c"
path.write_text(sdk + glue + air + bridge + binder + control)
for enabled in (0, 1):
    exe = dest / f"control{enabled}"
    subprocess.run(["cc", "-std=gnu11", "-fsanitize=address,undefined",
                    "-fno-sanitize-recover=all", "-DIDECK_LAB_LOADED_FACTORY=1",
                    "-DIDECK_LAB_PLAY_ROUNDS=1", "-DIDECK_LAB_CLIENT_VIEWS=1",
                    f"-DTEST_OWNED_TABLE={enabled}", "-I", lab / "app",
                    "-I", lab / "guest", "-I", lab / "tests", path, "-o", exe],
                   check=True, timeout=60)
    run = subprocess.run([exe], capture_output=True, timeout=10)
    if run.returncode:
        raise SystemExit(run.stderr.decode(errors="replace"))
    (dest / f"result{enabled}").write_bytes(run.stdout)
    print(run.stdout.decode().strip())
