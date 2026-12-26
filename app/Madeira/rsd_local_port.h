/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md */
#ifndef IDECK_RSD_LOCAL_PORT_H
#define IDECK_RSD_LOCAL_PORT_H
#include <stdint.h>
enum {IDECK_RSD_FOUND=0,IDECK_RSD_NONE=1,IDECK_RSD_AMBIGUOUS=2,
      IDECK_RSD_CAPACITY=3,IDECK_RSD_SCOPE_FILTERED=4,
      IDECK_RSD_ERROR=-1,IDECK_RSD_ARGUMENT=-2,
      IDECK_RSD_RESOLVE_TIMEOUT=-3,IDECK_RSD_INVALID_REPLY=-4};
/* Own-machine authoritative Bonjour records only, bounded2.5s/max8 candidates.
 * Returns just one unambiguous host-order port. No key/pairing/TXT payloads,
 * TCP connections, external DNS resolution or caller-supplied remote endpoint.
 * DNSService errors are returned unchanged. Failure leaves *port untouched.
 * A record is not proof of a reachable JIT API. */
int ideck_rsd_local_port(unsigned timeout_ms,uint16_t *port);
#endif
