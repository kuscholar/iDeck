/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_TOOL_INSTALL_H
#define IDECK_TOOL_INSTALL_H
#include <stddef.h>
#if IDECK_LAB_OWNED_HTTP
/* Exact authenticated Debian archive in the fixed cache path, before exec. */
int ideck_cache_owned_libnm(const void *data, size_t size);
#define IDECK_OWNED_HTTP_PROBE_FILE "/ideck-diagnostics/owned-steam-http-v1"
/* Zero means the diagnostic was never activated, one means installed. */
int ideck_owned_http_probe_install(void);
int ideck_owned_http_probe_arguments(char *out, size_t capacity, const char *base, size_t size);
/* For the first drained updater restart only. 1 passes arguments for the
 * still-unused, revalidated probe. 0 omits it; negative refuses that probe. */
int ideck_owned_http_probe_restart_arguments(char *out, size_t capacity, const char *base, size_t size);
#endif
#if IDECK_LAB_STEAM_RUNTIME_LAUNCHER
#define IDECK_RUNTIME_LAUNCHER_DIR "/ideck-steam-runtime-20260824"
int ideck_runtime_launcher_configure(const void *service, size_t service_size,
                                     const void *client, size_t client_size);
int ideck_runtime_launcher_install(void);
#endif
#define IDECK_COMPAT_TOOL_DIR "/Steam/compatibilitytools.d/ideck-madeira-lab-v1"
#define IDECK_COMPAT_TOOL_EXE IDECK_COMPAT_TOOL_DIR "/ideck-madeira"
#define IDECK_COMPAT_TOOL_STAGE "/Steam/compatibilitytools.d/.ideck-madeira-lab-v1-installing"
struct ideck_tool_payload {
    const void *executable; size_t executable_size;
    const void *compatibility; size_t compatibility_size;
    const void *manifest; size_t manifest_size;
    const void *play_sdk; size_t play_sdk_size;
};
/* Before guest execution, in this Lab's mounted VFS and current native init
 * context. Assets originate in the signed app bundle, never guest requests.
 * Existing matching files are reused; conflicts/stale stages are preserved.
 * Returns Linux errno, sets created only after a newly complete publication. */
int ideck_tool_install(const struct ideck_tool_payload *payload,int *created);
#endif
