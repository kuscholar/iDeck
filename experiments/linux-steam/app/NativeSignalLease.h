/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_NATIVE_SIGNAL_LEASE_H
#define IDECK_NATIVE_SIGNAL_LEASE_H

#include <signal.h>

#ifndef ISH_HOST_WAKE_SIGNAL
#define ISH_HOST_WAKE_SIGNAL SIGUSR1
#endif

/* Optional in a private coexistence build. SIGPIPE then stays ignored for
 * this process lifetime. Only the Linux wake handler is restored per wave. */
#ifndef IDECK_LAB_SHARED_SIGPIPE
#define IDECK_LAB_SHARED_SIGPIPE 0
#endif

struct ideck_signal_lease;
/* Native-owner assertions, NOT guest-controlled IPC. Unknown counts must be
 * negative. The caller must actually measure all categories before release.
 * other_native_workers covers other native work using Linux's signal policy,
 * including embedded input/display tasks. Unknown must remain -1. Joined
 * backend providers alone cannot attest an embedded viewer: its actual native
 * completion boundary is additionally required. This never joins UIKit/GCD
 * executor pthreads or certifies GPU/framework reclamation. */
struct ideck_signal_quiescence {
    int runtime_call_returned;
    int future_guest_starts_disabled;
    int guest_tasks;
    int native_guest_entries;
    int other_native_workers;
};
/* All calls belong to one dedicated native serial owner thread. Other signal
 * owners must also be serialized: POSIX sigaction has no compare-and-swap API.
 * This is a signal-resource component, NEVER permission to start Wine/restart.
 * Not integrated into the Lab until authoritative full worker cleanup exists. */
struct ideck_signal_lease *ideck_signal_lease_capture(void (*expected_wake)(int));
int ideck_signal_lease_claim(struct ideck_signal_lease *lease);
int ideck_signal_lease_release(struct ideck_signal_lease *lease,
                              const struct ideck_signal_quiescence *proof);
/* Releases bookkeeping only. Captured/owned leases refuse destruction. A
 * poisoned lease may be destroyed but does NOT mean signals were restored. */
int ideck_signal_lease_destroy(struct ideck_signal_lease *lease);
#endif
