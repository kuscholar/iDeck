/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Original title Lab only. Called from the first pre-exec tool installation,
 * never at wave restart or from a running guest. Use fakefs for all changes. */
#include <stdatomic.h>
#include <stdlib.h>
#include "NativeKernelLog.h"

static atomic_int cold_shm_state;
void ideck_arm_cold_shm(void) {
    int idle = 0;
    atomic_compare_exchange_strong(&cold_shm_state, &idle, 1);
}

static int cold_shm_name(const char *s) {
    if (strncmp(s, "u0-Shm_", 7)) return 0;
    size_t n = strlen(s + 7);
    return n >= 6 && n <= 8 && strspn(s + 7, "0123456789abcdef") == n;
}

struct cold_shm_item {
    char path[32];
    uint64_t inode;
};

static int cold_shm_check(const struct cold_shm_item *item) {
    struct statbuf st;
    return !generic_statat(AT_PWD, item->path, &st, false) &&
        S_ISREG(st.mode) && st.nlink == 1 && st.uid == 0 &&
        st.size == 26214416 && st.inode == item->inode && st.inode != 0;
}

static void ideck_reclaim_cold_shm(void) {
    // Consume even a disarmed first call. No later call may become eligible.
    if (atomic_exchange(&cold_shm_state, 2) != 1) return;
    enum { limit = 1024 };
    struct cold_shm_item *items = NULL;
    struct statbuf st;
    unsigned scanned = 0, count = 0, removed = 0;
    int status = -1;
    char receipt[192];
    if (generic_statat(AT_PWD, "/dev", &st, false) || !S_ISDIR(st.mode) ||
        generic_statat(AT_PWD, "/dev/shm", &st, false) || !S_ISDIR(st.mode)) goto done;
    items = calloc(limit, sizeof *items);
    if (!items) goto done;
    struct fd *dir = generic_open("/dev/shm", O_RDONLY_, 0);
    if (IS_ERR(dir)) goto done;
    struct dir_entry entry;
    if (dir->ops->readdir) {
        while ((status = dir->ops->readdir(dir, &entry)) > 0) {
            if (++scanned > 4096) { status = -2; break; }
            if (!cold_shm_name(entry.name)) continue;
            if (count == limit) { status = -3; break; }
            struct cold_shm_item *item = &items[count];
            int n = snprintf(item->path, sizeof item->path, "/dev/shm/%s", entry.name);
            item->inode = entry.inode;
            if (n > 0 && (size_t)n < sizeof item->path && cold_shm_check(item)) count++;
        }
    }
    if (fd_close(dir) < 0) status = -4;
    if (status) goto done;
    for (unsigned i = 0; i < count; ++i) {
        if (!cold_shm_check(&items[i])) { status = -5; break; }
        status = generic_unlinkat(AT_PWD, items[i].path);
        if (status) break;
        ++removed;
    }
done:
    free(items);
    snprintf(receipt, sizeof receipt,
        "IDECK_COLD_SHM_V1 status=%d scanned=%u eligible=%u removed=%u logical_bytes=%llu",
        status, scanned, count, removed, 26214416ULL * removed);
    ideck_native_log_line(receipt);
}
