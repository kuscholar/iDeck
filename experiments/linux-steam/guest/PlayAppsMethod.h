/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_APPS_METHOD_H
#define IDECK_PLAY_APPS_METHOD_H
#include <stddef.h>
#include "PlayPipe.h"

/* PE side only. A binding belongs to the successful Apps009 lookup on
 * the original Play thread. The caller owns the storage until close.
 * No Linux pointer, Steam handle or client authorization travels here.
 * The binding is private and does not publish a client factory. */
struct ideck_apps_binding {
    uint64_t local_view;
    uint32_t thread;
    enum { IDECK_APPS_EMPTY, IDECK_APPS_BOUND, IDECK_APPS_IN_FLIGHT,
           IDECK_APPS_RESULT, IDECK_APPS_CLOSED } phase;
};

/* Linux ends the dedicated pipe on a failed round. Revoke the local
 * view on error without attempting an out-of-sequence CLOSE. */
static inline void ideck_apps_revoke(struct ideck_apps_binding *binding) {
    *binding=(struct ideck_apps_binding){.phase=IDECK_APPS_CLOSED};
}

/* Pinned x64 lsteamclient ABI. Check against the actual generated types
 * in tests/apps-method-abi.c before using a different revision. */
enum { IDECK_APPS009_BUILD_CODE = 174, IDECK_APPS009_BUILD_BYTES = 12 };
/* exchange() validates the exact PlayPipe reply before yielding a value. */
typedef unsigned (*ideck_apps_exchange)(unsigned step, uint32_t *value);

/* Private PE caller, one fresh binding per Play. The address is
 * only a local identity for the view. It never leaves the PE or
 * stands in for a Steam pipe or user. The Linux peer alone resolves
 * SteamClient023 and owns the actual Apps009 interface. */
static inline bool ideck_apps_connect(struct ideck_apps_binding *binding,
                                      uint32_t thread, const char *version,
                                      ideck_apps_exchange exchange) {
    static const char expected[]="STEAMAPPS_INTERFACE_VERSION009";
    if (!binding || binding->local_view || binding->thread ||
        binding->phase!=IDECK_APPS_EMPTY || !thread || !version || !exchange) return false;
    for (size_t i=0; i<sizeof expected; ++i)
        if (version[i]!=expected[i]) return false;
    ideck_apps_revoke(binding);
    uint32_t title=0;
    if (exchange(IDECK_CONNECT,&title) || title!=2949320) return false;
    binding->thread=thread;
    binding->local_view=(uintptr_t)binding;
    binding->phase=IDECK_APPS_BOUND;
    return true;
}
static inline bool ideck_apps_close(struct ideck_apps_binding *binding,
                                    uint32_t thread, ideck_apps_exchange exchange) {
    if (!binding || !thread || binding->thread!=thread || !exchange ||
        binding->phase!=IDECK_APPS_RESULT || binding->local_view!=(uintptr_t)binding) return false;
    ideck_apps_revoke(binding);
    uint32_t title=0;
    return !exchange(IDECK_CLOSE,&title) && title==2949320;
}

static inline bool ideck_apps_method(struct ideck_apps_binding *binding,
                                     uint32_t thread, unsigned code,
                                     void *params, size_t bytes,
                                     ideck_apps_exchange exchange) {
    /* The generated request is packed. Do not alias it to a host struct
     * or use a raw method number as an iOS Unixlib table index. */
    if (!binding || !thread || binding->thread != thread ||
        binding->phase != IDECK_APPS_BOUND ||
        binding->local_view != (uintptr_t)binding || code != IDECK_APPS009_BUILD_CODE || !params ||
        bytes != IDECK_APPS009_BUILD_BYTES || !exchange) return false;
    uint64_t view;
    int32_t result;
    unsigned char *field = (unsigned char *)params + sizeof view;
    __builtin_memcpy(&view, params, sizeof view);
    __builtin_memcpy(&result, field, sizeof result);
    if (view != binding->local_view || result != 0) return false;

    /* Consume before I/O. A failed or reentrant exchange must never
     * issue the request a second time or write an acknowledgement. */
    binding->phase = IDECK_APPS_IN_FLIGHT;
    uint32_t build = 0;
    if (exchange(IDECK_APP_BUILD, &build) || !build || build > INT32_MAX ||
        binding->local_view != view || binding->thread != thread ||
        binding->phase != IDECK_APPS_IN_FLIGHT) {
        ideck_apps_revoke(binding);
        return false;
    }
    binding->phase = IDECK_APPS_RESULT;
    result = (int32_t)build;
    __builtin_memcpy(field, &result, sizeof result);
    return true;
}
#endif
