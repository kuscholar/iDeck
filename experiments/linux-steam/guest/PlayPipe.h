/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_PIPE_H
#define IDECK_PLAY_PIPE_H
#include "PlayQuery.h"
#if defined(IDECK_LAB_APPS_SESSION) && (!defined(IDECK_LAB_CLIENT_UNIX) || !defined(IDECK_LAB_GLOBAL_PIPE))
#error Apps sessions require the native client and Linux pipe
#endif
#if defined(IDECK_LAB_REPEAT_FACTORY) && !defined(IDECK_LAB_CLIENT_UNIX)
#error Repeated factory lookup requires the private Unix client transport
#endif
#if defined(IDECK_LAB_KNOWN_INTERFACE) && !defined(IDECK_LAB_REPEAT_FACTORY)
#error Version lookup requires the retained client factory
#endif
/* Private calls. An AppID scopes a request, never grants access.
 * The Windows process cannot pass a pipe, user, SDK pointer or version. */
#if defined(IDECK_LAB_VERSION_VIEWS) && !defined(IDECK_LAB_APPS_SESSION)
#error Current interface queries require the bounded Apps session
#endif
#if defined(IDECK_LAB_PIPE_VIEWS) && !defined(IDECK_LAB_VERSION_VIEWS)
#error Typed interface lookups require the bounded version session
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
#ifndef IDECK_LAB_PIPE_VIEWS
#error Callback polling requires verified pipe views
#endif
/* Only fieldless ISteamUtils events. Never copy SDK padding or pointers.
 * 1 denotes a successful poll of an empty queue, never a callback ID. */
enum { IDECK_NO_EVENT=1 };
struct event_message { int32_t user,kind; void *payload; int32_t size; };
static inline bool session_event(uint32_t id) {
    return id==704 || id==736 || id==738;
}
#endif
#ifdef IDECK_LAB_FACTORY_CALLS
/* Distinct wire kinds even for close. No cross-version replies. */
enum { IDECK_OPEN=1, IDECK_FACTORY, IDECK_CREATE, IDECK_CONNECT,
       IDECK_APP_BUILD,
#ifdef IDECK_LAB_CLIENT_UNIX
       IDECK_APP_SUBSCRIBED,
#ifdef IDECK_LAB_APPS_SESSION
       IDECK_RECHECK, IDECK_RESELECT, IDECK_KNOWN_APPS,
#endif
#ifdef IDECK_LAB_REPEAT_FACTORY
       IDECK_RECHECK, IDECK_RESELECT,
#ifdef IDECK_LAB_KNOWN_INTERFACE
       IDECK_VERSION_OPEN, IDECK_KNOWN_APPS,
#endif
#endif
#endif
       IDECK_CLOSE, IDECK_ROUNDS=IDECK_CLOSE,
#ifdef IDECK_LAB_VERSION_VIEWS
       /* Preserve CLOSE as method 10 for the terminal reader. */
       IDECK_KNOWN_UTILS, IDECK_KNOWN_USER,
#ifdef IDECK_LAB_PIPE_VIEWS
       IDECK_GET_UTILS, IDECK_GET_USER,
#ifdef IDECK_LAB_PIPE_EVENTS
       IDECK_POLL,
#endif
#endif
#endif
};
#ifdef IDECK_LAB_APPS_SESSION
#ifdef IDECK_LAB_VERSION_VIEWS
static inline bool session_version(unsigned op) {
    if (op==IDECK_KNOWN_UTILS || op==IDECK_KNOWN_USER) return true;
    return op==IDECK_KNOWN_APPS;
}
#else
#define session_version(op) ((op)==IDECK_KNOWN_APPS)
#endif
#ifdef IDECK_LAB_PIPE_VIEWS
static inline bool session_view(unsigned op) {
    return op==IDECK_GET_UTILS || op==IDECK_GET_USER;
}
static inline bool session_query(unsigned op) {
    return session_view(op) || session_version(op);
}
#else
#define session_query(op) session_version(op)
#endif
#endif
#else
enum { IDECK_OPEN=1, IDECK_CONNECT, IDECK_APP_BUILD, IDECK_CLOSE, IDECK_ROUNDS=4 };
#endif
static inline uint32_t round_kind(unsigned i) {
#ifdef IDECK_LAB_CLIENT_UNIX
#ifndef IDECK_LAB_FACTORY_CALLS
#error The private Wine client requires the factory transport
#endif
#ifdef IDECK_LAB_APPS_SESSION
#if defined(IDECK_LAB_REPEAT_FACTORY) || !defined(IDECK_LAB_CURRENT_VIEWS)
#error Apps sessions require the current owner checks and a separate wire protocol
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
    return i && i<=IDECK_POLL ? 0xd0515149u+(i<<24) : 0;
#elif defined(IDECK_LAB_PIPE_VIEWS)
    return i && i<=IDECK_GET_USER ? 0xc0515149u+(i<<24) : 0;
#elif defined(IDECK_LAB_VERSION_VIEWS)
    /* Refuse a mismatched peer before creating the dedicated pipe. */
    return i && i<=IDECK_KNOWN_USER ? 0xb0515149u+(i<<24) : 0;
#else
    return i && i<=IDECK_ROUNDS ? 0xa0515149u+(i<<24) : 0;
#endif
#elif defined(IDECK_LAB_KNOWN_INTERFACE)
    return i && i<=IDECK_ROUNDS ? 0x70515149u+(i<<24) : 0;
#elif defined(IDECK_LAB_REPEAT_FACTORY)
    /* A seven-step CLOSE cannot stand in for the revalidation. */
    return i && i<=IDECK_ROUNDS ? 0x60515149u+(i<<24) : 0;
#else
    /* A six-step client must fail on OPEN, before it can treat a
     * subscription request as CLOSE or a title ID as a method result. */
    return i && i<=IDECK_ROUNDS ? 0x50515149u+(i<<24) : 0;
#endif
#elif defined(IDECK_LAB_FACTORY_CALLS)
    return i && i<=IDECK_ROUNDS ? 0x47515149u+(i<<24) : 0;
#else
    /* OPEN requires a retained Linux factory until pipe teardown.
     * Reject earlier receipts that only sampled the module. */
    if (i==IDECK_OPEN) return 0x47515149u;
    /* New opcode. A 190 AppID acknowledgement must never be interpreted
     * as the result of ISteamApps::GetAppBuildId. */
    /* CONNECT now borrows and checks the actual Apps009 view. A
     * plain pipe connection from an older caller cannot satisfy it. */
    if (i==IDECK_CONNECT) return 0x46515149u;
    if (i==IDECK_APP_BUILD) return 0x45515149u;
    return i && i<=IDECK_ROUNDS ? 0x40515149u+(i<<24) : 0;
#endif
}
static inline bool round_request(const struct ideck_play_query *q,unsigned i) {
    return round_kind(i) && ideck_play_query_matches(q,1,i,round_kind(i),2949320);
}
static inline bool round_success(const struct ideck_play_query *r,unsigned i) {
#ifdef IDECK_LAB_CLIENT_UNIX
    /* Revocation is terminal. Only a live positive SDK result can
     * continue. Never accept a generic AppID acknowledgement. */
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
#ifdef IDECK_LAB_APPS_SESSION
#ifdef IDECK_LAB_PIPE_EVENTS
    if (i==IDECK_POLL)
        return r && (r->appid==IDECK_NO_EVENT || session_event(r->appid)) &&
            ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,r->appid);
#endif
    if (session_query(i))
#else
    if (i==IDECK_KNOWN_APPS)
#endif
        return ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,1);
#endif
    if (i==IDECK_APP_SUBSCRIBED)
        return ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,1);
#endif
    /* In the build response alone the payload is a signed positive build ID.
     * The request still pins the title. The value grants no permission. */
    if (i==IDECK_APP_BUILD)
        return r && r->appid && r->appid<=INT32_MAX &&
               ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,r->appid);
    return round_kind(i) && ideck_play_query_matches(r,1,i,round_kind(i)+0x10000u,2949320);
}
static inline bool round_reply(const struct ideck_play_query *r,unsigned i) {
    return round_success(r,i) || (r && round_kind(i) && r->generation==1 &&
        r->sequence==i && r->kind==round_kind(i)-0xc0000u && r->appid && r->appid<=32);
}
#ifdef IDECK_LAB_APPS_SESSION
/* The descriptor supplies the attempt. A sequence is not a method ID.
 * Keep the same 14-message ceiling and reserve the final slot for close. */
enum { IDECK_SESSION_LIMIT=14 };
static inline bool session_allowed(unsigned seq,unsigned op) {
    if (!seq || seq>IDECK_SESSION_LIMIT) return false;
    if (seq<=IDECK_CONNECT) return seq==op;
    /* The PE opens each additional lookup with load_steamclient.
     * Reserve space for both the matching lookup and final close. */
#ifdef IDECK_LAB_PIPE_EVENTS
    /* Reserve a fresh view validation before local free, and CLOSE. */
    if (op==IDECK_POLL) return seq+2<=IDECK_SESSION_LIMIT;
#endif
    if (op==IDECK_RECHECK) return seq+2<=IDECK_SESSION_LIMIT;
    return op==IDECK_CLOSE || (seq<IDECK_SESSION_LIMIT &&
        (op==IDECK_APP_BUILD || op==IDECK_APP_SUBSCRIBED ||
         op==IDECK_RESELECT || session_query(op)));
}
static inline unsigned session_method(const struct ideck_play_query *q,unsigned seq) {
    if (!q || q->generation!=1 || q->sequence!=seq || q->appid!=2949320) return 0;
#ifdef IDECK_LAB_PIPE_EVENTS
    const unsigned last=IDECK_POLL;
#elif defined(IDECK_LAB_PIPE_VIEWS)
    const unsigned last=IDECK_GET_USER;
#elif defined(IDECK_LAB_VERSION_VIEWS)
    const unsigned last=IDECK_KNOWN_USER;
#else
    const unsigned last=IDECK_CLOSE;
#endif
    for (unsigned op=IDECK_OPEN;op<=last;op++)
        if (session_allowed(seq,op) && q->kind==round_kind(op)) return op;
    return 0;
}
static inline bool session_reply(const struct ideck_play_query *r,unsigned seq,
                                 unsigned op,bool require_success) {
    if (!r || !session_allowed(seq,op) || r->sequence!=seq) return false;
    struct ideck_play_query logical=*r;
    logical.sequence=op;
    return require_success ? round_success(&logical,op) : round_reply(&logical,op);
}
#endif
#endif
