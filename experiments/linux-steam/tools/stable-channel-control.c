/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
 * Host LinuxRunner VFS control. No Steam execution, credentials or device. */
#include "ToolInstall.c"
#include "LabDeviceFS.h"
#include "kernel/init.h"
#include "fs/real.h"
#include <assert.h>
#include <stdlib.h>
#include <sys/stat.h>

void restore_termios(void) {}
void ideck_native_log_line(const char *line) { (void)line; }

static void put(const char *name, const void *bytes, size_t length) {
    int created = 0;
    assert(write_new(name, bytes, length, 0, &created) == 0 && created);
}

int main(int argc, char **argv) {
    assert(argc == 4);
    char root[4096];
    struct stat host;
    assert(snprintf(root, sizeof root, "%s.devices", argv[1]) < (int)sizeof root);
    assert(lstat(root, &host) != 0);
    assert(!lab_device_fs_prepare(argv[1], root, sizeof root));
    assert(!mount_root(&fakefs, root) && !become_first_process());
    const char *mode = argv[3];
    const char *target = "/Steam/package/beta";
    const char *stage = "/Steam/package/.ideck-lab-channel-stage";
    const char *installed = "/Steam/package/steam_client_steamdeck_stable_linuxarm64.installed";
    const char *manifest = "/Steam/package/steam_client_steamdeck_stable_linuxarm64.manifest";
    unsigned char raw[12582];
    FILE *source = fopen(argv[2], "rb");
    assert(source && fread(raw, 1, sizeof raw, source) == sizeof raw);
    assert(fgetc(source) == EOF && !ferror(source) && !fclose(source));
    assert(!generic_mkdirat(AT_PWD, "/Steam", 0700));
    assert(!generic_mkdirat(AT_PWD, "/other", 0700));
    put("/other/keep", "keep", 4);
    if (!strcmp(mode, "package-link"))
        assert(!generic_symlinkat("/other", AT_PWD, "/Steam/package"));
    else
        assert(!generic_mkdirat(AT_PWD, "/Steam/package", 0700));
    if (!strcmp(mode, "empty-installed")) put(installed, "", 0);
    else if (strcmp(mode, "missing-installed")) put(installed, "fixture", 7);
    if (!strcmp(mode, "changed")) raw[999] ^= 1;
    if (!strcmp(mode, "manifest-link"))
        assert(!generic_symlinkat("/other/keep", AT_PWD, manifest));
    else if (strcmp(mode, "missing-manifest"))
        put(manifest, raw, sizeof raw);

    if (!strcmp(mode, "conflict")) put(target, "other", 5);
    if (!strcmp(mode, "existing")) put(target, "steamdeck_stable", 16);
    if (!strcmp(mode, "stale")) put(stage, "prior", 5);
    if (!strcmp(mode, "link")) assert(!generic_symlinkat("/other/keep", AT_PWD, target));
    if (!strcmp(mode, "dangling")) assert(!generic_symlinkat("/other/missing", AT_PWD, target));
    if (!strcmp(mode, "noninit")) assert(!become_new_init_child());

    struct statbuf st;
    int made = -1;
    int result = seed_stable_channel(&made);
    if (!strcmp(mode, "absent")) {
        assert(!result && made == 1);
        assert(!matches(target, "steamdeck_stable\n", 17, 0));
        assert(!seed_stable_channel(&made) && !made);
    } else if (!strcmp(mode, "existing")) {
        assert(!result && !made && !matches(target, "steamdeck_stable", 16, 0));
    } else {
        assert(result < 0 && !made);
        if (!strcmp(mode, "conflict")) assert(!matches(target, "other", 5, 0));
        else if (!strcmp(mode, "link") || !strcmp(mode, "dangling"))
            assert(!generic_statat(AT_PWD, target, &st, false) && S_ISLNK(st.mode));
        else assert(generic_statat(AT_PWD, target, &st, false) == _ENOENT);
    }
    if (!strcmp(mode, "stale")) assert(!matches(stage, "prior", 5, 0));
    else assert(generic_statat(AT_PWD, stage, &st, false) == _ENOENT);
    assert(!matches("/other/keep", "keep", 4, 0));
    assert(generic_statat(AT_PWD, "/other/missing", &st, false) == _ENOENT);
    if (strcmp(mode, "manifest-link") && strcmp(mode, "missing-manifest"))
        assert(!matches(manifest, raw, sizeof raw, 0));
    if (strcmp(mode, "missing-installed") && strcmp(mode, "empty-installed"))
        assert(!matches(installed, "fixture", 7, 0));
    puts("PASS");
    return 0;
}
