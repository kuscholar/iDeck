/* SPDX-License-Identifier: LGPL-2.1-or-later */
#ifndef IDECK_UNITY_ALLOCATOR_H
#define IDECK_UNITY_ALLOCATOR_H
#include <stdint.h>
#include <string.h>

/* Steam owns launch and licensing. Apply the Unity launch defaults on the
 * tested Steam64 game path. Respect an explicit option and bounded WCHAR
 * command lines, including the trailing NUL in MaximumLength. */
static const char *ideck_unity_allocator(const char *session, const char *layout,
        const char *prefix, const uint16_t *image, size_t len,
        const uint16_t *cmd, size_t count)
{
    static const char suffix[] = "/steamapps/common/crab game/crab game.exe";
    /* On repeated starts the main thread and several Unity workers can
     * remain busy before Steam API initialization. Bound foreground job
     * concurrency for this game. Explicit worker counts take precedence. */
    static const char defaults[] = "-systemallocator -force-gfx-direct";
    static const char option[] = "-systemallocator -force-gfx-direct -job-worker-count 1";
    int explicit_workers = 0;
    static const char *const overrides[] = { "-systemallocator", "-force-gfx-", "-force-device-",
                                             "-job-worker-count", "-background-job-worker-count" };
    static const char root[] = "/wine-steam64";
    size_t plen = prefix ? strlen(prefix) : 0;
    if (!session || strcmp(session, "1") || !layout || strcmp(layout, "1") ||
        plen < sizeof(root) || strcmp(prefix + plen - (sizeof(root) - 1), root) ||
        !image || len < sizeof(suffix) - 1 || len > 32767 || !cmd || !count ||
        count > 32767 - sizeof(option) - 1) return NULL;
    for (size_t i = 0; i < sizeof(suffix) - 1; ++i) {
        uint16_t ch = image[len - (sizeof(suffix) - 1) + i];
        if (ch == 92) ch = '/';
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
        if (ch != (unsigned char)suffix[i]) return NULL;
    }
    for (size_t i = 0; i < count; ++i) {
        if (!cmd[i]) return NULL;
        if (cmd[i] != '-' || (i && cmd[i-1] != ' ' && cmd[i-1] != '\t' && cmd[i-1] != '"')) continue;
        for (size_t k=0; k<sizeof(overrides)/sizeof(overrides[0]); ++k) {
            size_t j=0;
            while (overrides[k][j] && i+j < count) {
                uint16_t ch = cmd[i+j];
                if (ch >= 'A' && ch <= 'Z') ch += 'a'-'A';
                if (ch != (unsigned char)overrides[k][j]) break;
                ++j;
            }
            if (!overrides[k][j]) {
                if (k < 3) return NULL;
                explicit_workers = 1;
            }
        }
    }
    return explicit_workers ? defaults : option;
}
#endif
