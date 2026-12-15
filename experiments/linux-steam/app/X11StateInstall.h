/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_X11_STATE_INSTALL_H
#define IDECK_X11_STATE_INSTALL_H
#include <stddef.h>
#include <stdint.h>
#define IDECK_X11_STATE_BASE "/ideck-diagnostics"
#define IDECK_X11_STATE_FILE IDECK_X11_STATE_BASE "/x11-window-state-v4"
#define IDECK_X11_STATE_STAGE IDECK_X11_STATE_BASE "/.x11-window-state-v4.installing"
/* Copy immutable signed-bundle bytes once BEFORE guest entry, never guest IPC.
 * Install requires native init/PID1 and preserves conflicting/stale paths. */
int ideck_x11_state_configure(const void *bytes,size_t size);
int ideck_x11_state_install_prepared(void);
#if IDECK_LAB_X11_STATE_REQUEST
#define IDECK_X11_REQUEST_PREFIX "ideck-x11-request-v1."
#define IDECK_X11_REQUEST_DIRECTORY_SIZE (sizeof(IDECK_X11_REQUEST_PREFIX) + 8)
struct ideck_x11_request {
    char directory[IDECK_X11_REQUEST_DIRECTORY_SIZE];
    uint64_t monotonic_ms;
};
/* A nonblocking write to a private FIFO in the current Lab root. No
 * credentials, pixels, shell arguments or display input are sent. */
int ideck_x11_state_request(const char *root, struct ideck_x11_request *receipt);
#endif
#endif
