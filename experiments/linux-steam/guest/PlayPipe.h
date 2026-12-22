/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_PIPE_H
#define IDECK_PLAY_PIPE_H
#include "PlayQuery.h"
#if defined(IDECK_LAB_REPEAT_FACTORY) && !defined(IDECK_LAB_CLIENT_UNIX)
#error Repeated factory lookup requires the private Unix client transport
#endif
#if defined(IDECK_LAB_KNOWN_INTERFACE) && !defined(IDECK_LAB_REPEAT_FACTORY)
#error Version lookup requires the retained client factory
#endif
/* Private calls. An AppID scopes a request, never grants access.
 * The Windows process cannot pass a pipe, user, SDK pointer or version. */
#ifdef IDECK_LAB_FACTORY_CALLS
/* Distinct wire kinds even for close. No cross-version replies. */
enum { IDECK_OPEN=1, IDECK_FACTORY, IDECK_CREATE, IDECK_CONNECT,
       IDECK_APP_BUILD,
#ifdef IDECK_LAB_CLIENT_UNIX
       IDECK_APP_SUBSCRIBED,
#ifdef IDECK_LAB_REPEAT_FACTORY
       IDECK_RECHECK, IDECK_RESELECT,
#ifdef IDECK_LAB_KNOWN_INTERFACE
       IDECK_VERSION_OPEN, IDECK_KNOWN_APPS,
#endif
#endif
#endif
       IDECK_CLOSE, IDECK_ROUNDS=IDECK_CLOSE };
#else
enum { IDECK_OPEN=1, IDECK_CONNECT, IDECK_APP_BUILD, IDECK_CLOSE, IDECK_ROUNDS=4 };
#endif
static inline uint32_t round_kind(unsigned i) {
#ifdef IDECK_LAB_CLIENT_UNIX
#ifndef IDECK_LAB_FACTORY_CALLS
#error The private Wine client requires the factory transport
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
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
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (i==IDECK_KNOWN_APPS)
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
#endif
