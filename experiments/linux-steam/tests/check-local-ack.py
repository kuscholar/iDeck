# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Extract and test the actual locked statements, including close before wakeup."""
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile

patch = runpy.run_path(str(Path(__file__).with_name('stage-local-ack.py')))
source = Path(sys.argv[1]).read_text()
updated = patch['stage'](source)
try:
    patch['stage'](updated)
except ValueError:
    pass
else:
    raise AssertionError("second application must be refused")


def between(a, b):
    pos = source.index(a)
    return source[pos:source.index(b, pos)]


accept_code = between('client_fd->socket.unix_peer = peer;',
                      'notify(&peer->socket.unix_got_peer);')
close_code = between('struct fd *peer = fd->socket.unix_peer;', 'unlock(&peer_lock);')
# Each operation here runs under peer_lock. Simulate unlock and reacquisition
# deterministically. A second wait after close would have no future notifier.
test = r'''
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
enum { SOCK_STREAM_ = 1, SOCK_SEQPACKET_ = 5 };
struct fd { struct { struct fd *unix_peer; bool unix_peer_tracked;
    unsigned unix_shutdown, type; int unix_got_peer; } socket; };
static struct fd endpoint, client;
static int peer_lock, waits, mode, reports_seen;
static void unlock(int *p) { assert(p == &peer_lock); }
#define printk(...) (++reports_seen)
static void handshake(void) {
    struct fd *client_fd = &client, *peer = &endpoint;
    ACCEPT_CODE
}
static void close_peer(void) {
    struct fd *fd = &client;
    CLOSE_CODE
}
#define wait_for_ignore_signals(event, lock, unused) do { \
    ++waits; \
    if (waits > 2 || (mode == 0 || mode == 2 || mode == 5)) return -1; \
    if (mode != 4 || waits == 2) handshake(); \
    if (mode == 3) close_peer(); \
} while (0)
static int check(int which, int type) {
    struct fd *sock = &endpoint;
    client = endpoint = (struct fd){0};
    endpoint.socket.type = client.socket.type = type;
    mode = which; waits = reports_seen = 0;
    if (mode == 0) { handshake(); close_peer(); }
    if (mode == 1) handshake();
    if (mode == 2) endpoint.socket.unix_shutdown = 3;
    if (mode == 5) endpoint.socket.unix_peer_tracked = true;
    WAIT_CODE
    return 0;
}
int main(void) {
    for (int type = 1; type <= 5; type += 4) {
        assert(check(0, type) == EXPECT && reports_seen == ACK && waits == !ACK);
        assert(!endpoint.socket.unix_peer && endpoint.socket.unix_shutdown == 3);
        assert(check(1, type) == 0 && !waits && !reports_seen);
        assert(check(2, type) == -1 && waits == 1 && !reports_seen);
        assert(check(3, type) == EXPECT && reports_seen == ACK && waits == (ACK ? 1 : 3));
        assert(check(4, type) == 0 && waits == 2 && !reports_seen);
        assert(check(5, type) == -1 && waits == 1 && !reports_seen);
    }
    assert(check(0, 2) == -1 && waits == 1 && !reports_seen);
}
'''.replace('ACCEPT_CODE', accept_code).replace('CLOSE_CODE', close_code)

with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
    for patched in (0, 1):
        body = test.replace('WAIT_CODE', patch['FIX' if patched else 'WAIT'])
        exe = Path(tmp) / ('fixed' if patched else 'original')
        subprocess.run(['clang', '-x', 'c', '-Wall', '-Wextra', '-Werror',
                        '-fsanitize=address,undefined', '-DACK=' + str(patched),
                        '-DEXPECT=' + str(patched - 1), '-', '-o', exe],
                       input=body, text=True, check=True, timeout=60)
        subprocess.run([exe], check=True, timeout=5)
print('13 original and 13 modified schedules passed')
