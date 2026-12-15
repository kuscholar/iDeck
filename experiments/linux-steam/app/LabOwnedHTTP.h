/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_LAB_OWNED_HTTP_H
#define IDECK_LAB_OWNED_HTTP_H

#include <stddef.h>
#include <stdint.h>

#define IDECK_LAB_HTTP_TOKEN_BYTES 16
#define IDECK_LAB_HTTP_SUBMISSION_BYTES 20
#define IDECK_LAB_HTTP_RESULT_BYTES 40
/* Linux EAGAIN, independent of the native host errno numbering. */
#define IDECK_LAB_HTTP_NO_RECORD (-11)

enum ideck_lab_http_phase {
    IDECK_LAB_HTTP_SUBMISSION = 1,
    IDECK_LAB_HTTP_RESULT,
};

#if IDECK_LAB_OWNED_HTTP
/* Explicit, one-shot diagnostic in this Lab process. The isolated guest
 * writer sends the token plus its submission in one write, then the result
 * on that descriptor. The token binds an attempt, not a Steam identity.
 * Native reads are non-blocking, ordered and at most once per phase.
 * Return values are zero or negative Linux errno. */
int ideck_lab_owned_http_arm(const uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES]);
int ideck_lab_owned_http_take(const uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES],
                             enum ideck_lab_http_phase phase, void *out, size_t size);
/* Observable one-shot state; never rearm a submitted or abandoned request.
 * The only native origin can cancel an unused slot on timeout or failure. */
int ideck_lab_owned_http_pending(void);
void ideck_lab_owned_http_origin_closed(int succeeded);
/* Owned app startup and immutable guest probe input. Only the activated
 * diagnostic may configure these before boot. No Steam account input. */
int ideck_lab_owned_http_start(const char *run_path);
int ideck_lab_owned_http_probe_configure(const void *bytes, size_t size, uint16_t port,
                                        const char *nonce, const uint8_t *token);
#endif
#endif
