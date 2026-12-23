/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "../app/LaunchProtocol.h"
static long call(long n, long a, long b, long c, long d) {
    register long x0 __asm__("x0") = a, x1 __asm__("x1") = b;
    register long x2 __asm__("x2") = c, x3 __asm__("x3") = d;
    register long x8 __asm__("x8") = n;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory", "cc");
    return x0;
}
#if defined(IDECK_COMPAT_TEST_WAIT) || defined(IDECK_COMPAT_AIR_PLAY_QUERY)
// Only the host lifecycle control uses a short deadline. The installed tool
// still fails closed when the bridge has no terminal response ready.
struct guest_timespec { int64_t seconds, nanoseconds; };
#ifdef IDECK_COMPAT_TEST_POLL
struct guest_pollfd { int32_t fd; int16_t events, revents; };
_Static_assert(sizeof(struct guest_pollfd) == 8, "Linux poll ABI");
#endif
static int64_t monotonic_ns(void) {
    struct guest_timespec now;
    if (call(113, 1, (long)&now, 0, 0) != 0) return -1;
    return now.seconds * 1000000000 + now.nanoseconds;
}
#endif
static int read_response(long fd, struct ideck_launch_response *response) {
    unsigned char *output = (unsigned char *)response;
    size_t received = 0;
#ifdef IDECK_COMPAT_TEST_WAIT
    const int64_t start = monotonic_ns();
    if (start < 0) return -1;
    const int64_t deadline = start + 400000000;
#ifndef IDECK_COMPAT_TEST_POLL
    const struct guest_timespec delay = {0, 10000000};
#endif
#endif
    while (received < sizeof *response) {
        size_t remaining = sizeof *response - received;
#ifdef IDECK_COMPAT_TEST_WAIT
        int64_t now = monotonic_ns();
        if (now < 0 || now >= deadline) return -1;
#endif
        long count = call(63, fd, (long)(output + received), remaining, 0);
#ifdef IDECK_COMPAT_TEST_WAIT
        if (count == -11 || count == -4) { // Linux EAGAIN or EINTR
#ifdef IDECK_COMPAT_TEST_POLL
            now = monotonic_ns();
            if (now < 0 || now >= deadline) return -1;
            const struct guest_timespec timeout = {0, deadline - now};
            struct guest_pollfd watched = {(int32_t)fd, 1, 0};
            long ready = call(73, (long)&watched, 1, (long)&timeout, 0);
            if (ready != -4 && (ready != 1 || !(watched.revents & (1 | 8 | 16)))) return -1;
#else
            long sleep_result = call(101, (long)&delay, 0, 0, 0);
            if (sleep_result != 0 && sleep_result != -4) return -1;
#endif
            continue;
        }
#endif
        if (count <= 0 || (unsigned long)count > remaining) return -1;
        received += (size_t)count;
    }
    return 0;
}
static int copy(char *out, size_t cap, const char *in) {
    if (!in) return -1;
    for (size_t i = 0; i < cap; i++) { out[i] = in[i]; if (!in[i]) return (int)i; }
    return -1;
}
static int equal(const char *a, const char *b) { while (*a && *a == *b) {a++; b++;} return *a == *b; }
static int env(char **vars, const char *key, const char **value) {
    unsigned i = 0;
    *value = NULL;
    for (; i < 512 && vars[i]; i++) {
        unsigned n = 0;
        while (key[n] && key[n] == vars[i][n]) n++;
        if (!key[n] && vars[i][n] == '=') {
            if (*value) return -1;
            *value = vars[i] + n + 1;
        }
    }
    return vars[i] ? -1 : 0;
}

static int parse_appid(const char *text, uint32_t *result) {
    if (!*text) return -1;
    uint64_t value = 0;
    for (unsigned i = 0; text[i]; i++) {
        if (i >= 10 || text[i] < '0' || text[i] > '9') return -1;
        value = value * 10 + (unsigned)(text[i] - '0');
        if (value > UINT32_MAX) return -1;
    }
    if (!value) return -1;
    *result = (uint32_t)value;
    return 0;
}
#ifdef IDECK_COMPAT_STEAM_SDK_PROBE
#include "SteamPlaySDK.h"
#ifdef IDECK_COMPAT_AIR_PLAY_QUERY
#if IDECK_LAB_PLAY_ROUNDS
#include "PlayRounds.inc"
#ifdef IDECK_LAB_FACTORY_CALLS
#include "PlayFactoryCalls.inc"
#include "PlayFactoryWire.inc"
#ifdef IDECK_LAB_APPS_SESSION
#define AIR_DISPATCH(s,q,r) apps_session_round(&calls,s,q,r)
#else
#define AIR_DISPATCH(s,q,r) factory_round(&calls,s,q,r)
#endif
#else
#define AIR_DISPATCH(s,q,r) play_round(&rounds,s,q,r)
#endif
#elif IDECK_LAB_CLIENT_VIEWS
#include "PlayClientViews.inc"
#define AIR_DISPATCH(s,q,r) query_views(s,q,r)
#elif defined(IDECK_LAB_AIR_DISPATCH)
#include "PlayDispatch.inc"
#define AIR_DISPATCH(s,q,r) dispatch_once(s,q,r)
#else
#define AIR_DISPATCH(s,q,r) ideck_play_sdk_query(s,1,1,q,sizeof *(q),r)
#endif
/* Keep the genuine SDK scope on its original thread for this one fixture. */
static int wait_air_query(long fd, struct ideck_play_sdk_scope *sdk) {
#ifdef IDECK_LAB_APPS_SESSION
    if (!sdk || !sdk->observed_appid) return -1;
#else
    if (!sdk->observed_appid) return 0;
#endif
    int64_t start = monotonic_ns();
    if (start<0) return -1;
#if IDECK_LAB_PLAY_ROUNDS
    /* Includes EOF, write failure, timeout and malformed transport exits. */
#ifdef IDECK_LAB_FACTORY_CALLS
    struct play_factory_calls calls __attribute__((cleanup(end_factory_calls)))={
        .rounds={.next=IDECK_OPEN}
    };
#else
    struct play_rounds rounds __attribute__((cleanup(end_play_rounds)))={.next=IDECK_OPEN};
#endif
#endif
    int sent=0;
    for (unsigned i=0;i<3000;i++) {
        struct ideck_play_query request, reply;
        int64_t now=monotonic_ns();
        if (now<start || now-start >= 120000000000LL) return -1;
        long count=call(63,fd,(long)&request,sizeof request,0);
#if defined(IDECK_LAB_APPS_SESSION) || defined(IDECK_LAB_PLAY_RETIREMENT)
        /* The file also carries a terminal response. An early EOF on
         * the query channel cannot establish that CLOSE succeeded. */
        if (!count) return sent ? 0 : -1;
#else
        if (!count) return 0;
#endif
        if (count == -11 || count == -4) {
            const struct guest_timespec delay={0,50000000};
            long rc=call(101,(long)&delay,0,0,0);
            if (rc && rc!=-4) return -1;
            continue;
        }
        if (sent || count!=sizeof request || !AIR_DISPATCH(sdk,&request,&reply) ||
            call(64,fd,(long)&reply,sizeof reply,0)!=sizeof reply) return -1;
#if IDECK_LAB_PLAY_ROUNDS
#ifdef IDECK_LAB_FACTORY_CALLS
        sent=calls.rounds.next==0;
#ifdef IDECK_LAB_APPS_SESSION
        if (sent && !session_reply(&reply,request.sequence,IDECK_CLOSE,true)) return -1;
#endif
#else
        sent=rounds.next==0;
#endif
#else
        sent=1;
#endif
    }
    return -1;
}
#endif
#ifdef IDECK_COMPAT_HOST_PLAY_QUERY
#if !defined(IDECK_COMPAT_PLAY_QUERY) || !defined(IDECK_COMPAT_TEST_WAIT)
#error The diagnostic query needs a bounded SDK waiter
#endif
/* Scoped host control. A 24-byte read is distinct from the 16-byte
 * terminal read. The native side verifies the claim and descriptor. */
static int query_before_terminal(long fd, struct ideck_play_sdk_scope *sdk) {
    const int64_t start = monotonic_ns();
    if (start < 0 || !sdk->observed_appid) return -1;
    for (unsigned n=0; n<80; ++n) {
        struct ideck_play_query request, reply;
        int64_t now = monotonic_ns();
        if (now < start || now - start >= 400000000) return -1;
        long rc = call(63,fd,(long)&request,sizeof request,0);
        if (rc == -11 || rc == -4) {
            const struct guest_timespec delay = {0,5000000};
            if (call(101,(long)&delay,0,0,0)) return -1;
            continue;
        }
        if (rc!=sizeof request ||
            !ideck_play_sdk_query(sdk,request.generation,request.sequence,&request,sizeof request,&reply))
            return -1;
        return call(64,fd,(long)&reply,sizeof reply,0)==sizeof reply ? 0 : -1;
    }
    return -1;
}
#endif
int main(int libc_argc, char **argv, char **vars) {
    unsigned long argc = (unsigned long)libc_argc;
#else
int compatibility_main(unsigned long *stack) {
    unsigned long argc = *stack;
#endif
    if (argc < 3 || argc > IDECK_LAUNCH_MAX_ARGS + 2) return 126;
#ifndef IDECK_COMPAT_STEAM_SDK_PROBE
    char **argv = (char **)(stack + 1), **vars = argv + argc + 1;
#endif
    static struct ideck_launch_request r;
    r.magic = IDECK_LAUNCH_MAGIC; r.version = IDECK_LAUNCH_VERSION;
    r.verb = equal(argv[1], "waitforexitandrun") ? 1 : equal(argv[1], "run") ? 2 : 0;
    if (!r.verb) return 126;
    const char *compat_id, *app_id, *install, *compat;
    if (env(vars, "STEAM_COMPAT_APP_ID", &compat_id) || env(vars, "SteamAppId", &app_id) ||
        env(vars, "STEAM_COMPAT_INSTALL_PATH", &install) ||
        env(vars, "STEAM_COMPAT_DATA_PATH", &compat)) return 126;
    uint32_t compat_appid = 0, steam_appid = 0;
    // Both fields describe this launch. An alias can be absent, but a
    // conflicting value must not get past the wrapper into the native slot.
    if ((compat_id && parse_appid(compat_id, &compat_appid)) ||
        (app_id && parse_appid(app_id, &steam_appid)) ||
        (!compat_appid && !steam_appid) ||
        (compat_appid && steam_appid && compat_appid != steam_appid)) return 126;
    r.appid = compat_appid ? compat_appid : steam_appid;
    if (copy(r.install, sizeof r.install, install) < 0 ||
        copy(r.executable, sizeof r.executable, argv[2]) < 0 ||
        call(17, (long)r.working, sizeof r.working, 0, 0) < 0) return 126;
    if (compat && copy(r.compatdata, sizeof r.compatdata, compat) < 0) return 126;
    r.argc = (uint32_t)argc - 2;
    for (unsigned i = 2; i < argc; i++) {
        int n = copy(r.arguments + r.argument_bytes, sizeof r.arguments - r.argument_bytes, argv[i]);
        if (n < 0) return 126;
        r.argument_bytes += (unsigned)n + 1;
    }
    long fd = call(56, -100, (long)"/dev/ideck-madeira", 2, 0);
    if (fd < 0) return 126;
    if (call(64, fd, (long)&r, sizeof r, 0) != sizeof r) { call(57, fd, 0, 0, 0); return 126; }
#ifdef IDECK_COMPAT_STEAM_SDK_PROBE
    // This observation does not change the native reply or authorize Wine.
    struct ideck_play_sdk_receipt receipt = {IDECK_PLAY_SDK_MAGIC, r.appid, 0, -1};
    struct ideck_play_sdk_scope sdk = {0};
    ideck_play_sdk_begin(&sdk, &receipt, steam_appid);
    if (call(64, fd, (long)&receipt, sizeof receipt, 0) != sizeof receipt)
        ideck_play_sdk_end(&sdk);
#endif
    struct ideck_launch_response response;
#ifdef IDECK_COMPAT_HOST_PLAY_QUERY
    int read_result = query_before_terminal(fd, &sdk) || read_response(fd, &response);
#elif defined(IDECK_COMPAT_AIR_PLAY_QUERY)
    int read_result = wait_air_query(fd, &sdk) || read_response(fd, &response);
#else
    int read_result = read_response(fd, &response);
#endif
#ifdef IDECK_LAB_PLAY_RETIREMENT
#if !defined(IDECK_COMPAT_ORDERED_SDK_CLOSE) || !defined(IDECK_COMPAT_AIR_PLAY_QUERY) || !defined(IDECK_COMPAT_PLAY_QUERY)
#error Play retirement needs the ordered original Air SDK owner
#endif
    /* A failed wait (including no SDK queries) stays 126. Only the
     * validated diagnostic response can be reported as consumed. */
    int released = ideck_play_sdk_release(&sdk);
    int consumed = !read_result && response.magic == IDECK_LAUNCH_MAGIC &&
        response.version == IDECK_LAUNCH_VERSION && response.appid == r.appid &&
        response.result == 125;
    const struct ideck_play_release release = {
        IDECK_PLAY_RELEASE_MAGIC, IDECK_LAUNCH_VERSION, r.appid, 1, consumed ? 125u : 126u
    };
    int reported = released && (consumed || read_result) &&
        call(64, fd, (long)&release, sizeof release, 0) == sizeof release;
    if (call(57, fd, 0, 0, 0) || !reported || !consumed) return 126;
#elif defined(IDECK_COMPAT_ORDERED_SDK_CLOSE)
#ifndef IDECK_COMPAT_STEAM_SDK_PROBE
#error Ordered close needs the original Play SDK scope
#endif
    /* Close can retire the native owner immediately. Keep the descriptor
     * through shutdown on the original SDK thread, even after a failed wait.
     * Never retry a failed close or report it as a clean terminal. */
    ideck_play_sdk_end(&sdk);
    if (call(57, fd, 0, 0, 0)) return 126;
#else
    call(57, fd, 0, 0, 0);
#ifdef IDECK_COMPAT_STEAM_SDK_PROBE
    ideck_play_sdk_end(&sdk);
#endif
#endif
    if (read_result || response.magic != IDECK_LAUNCH_MAGIC ||
        response.version != IDECK_LAUNCH_VERSION || response.appid != r.appid) return 126;
    return (int)(response.result <= 255 ? response.result : 126);
}
