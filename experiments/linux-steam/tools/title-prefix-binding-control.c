/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "GameFiles.h"
#include "PrefixExtractor.h"
#include "TitlePrefixBinding.h"
#include "WindowsLaunchMap.h"
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int make_dir(int parent, const char *name) {
    assert(mkdirat(parent, name, 0700) == 0);
    int fd = openat(parent, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    assert(fd >= 0);
    return fd;
}

static void copy_fixture(const char *fixture, int dest, const char *name) {
    int source = open(fixture, O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
    int output = openat(dest, name, O_CREAT | O_EXCL | O_WRONLY | O_CLOEXEC, 0600);
    assert(source >= 0 && output >= 0);
    char bytes[8192];
    ssize_t n;
    while ((n = read(source, bytes, sizeof bytes)) > 0) assert(write(output, bytes, n) == n);
    assert(n == 0);
    close(output);
    close(source);
}

static void seed(const char *archive, const char *root, int root_fd, const char *name) {
    char path[1024];
    int n = snprintf(path, sizeof path, "%s/%s", root, name);
    assert(n > 0 && (size_t)n < sizeof path);
    int dir = make_dir(root_fd, name);
    assert(madeira_extract_prefix_tgz(archive, path) == 0);
    struct stat st;
    assert(fstatat(dir, "system.reg", &st, AT_SYMLINK_NOFOLLOW) == 0 && S_ISREG(st.st_mode));
    assert(fstatat(dir, "user.reg", &st, AT_SYMLINK_NOFOLLOW) == 0 && S_ISREG(st.st_mode));
    assert(fstatat(dir, "drive_c", &st, AT_SYMLINK_NOFOLLOW) == 0 && S_ISDIR(st.st_mode));
    close(dir);
}

int main(int argc, char **argv) {
    assert(argc == 4);
    const char *archive = argv[1], *fixture = argv[2], *base = argv[3];
    int owner = open(base, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    assert(owner >= 0);
    int library = make_dir(owner, "library");
    int steamapps = make_dir(library, "steamapps");
    int common = make_dir(steamapps, "common");
    int compatdata = make_dir(steamapps, "compatdata");
    int title = make_dir(compatdata, "480");
    int unrelated = make_dir(common, "Other title");
    int game = make_dir(common, "Owned fixture");
    int bin = make_dir(game, "bin");
    int data = make_dir(game, "data");
    copy_fixture(fixture, bin, "owned.exe");
    copy_fixture(fixture, unrelated, "other.exe");
    int marker = openat(data, "readback-marker.txt", O_CREAT | O_EXCL | O_WRONLY, 0600);
    assert(marker >= 0);
    assert(write(marker, "ideck-owned-bind", 16) == 16);
    assert(close(marker) == 0);

    struct ideck_launch_request original = {
        .magic=IDECK_LAUNCH_MAGIC, .version=IDECK_LAUNCH_VERSION,
        .appid=480, .verb=1, .argc=1,
        .install=IDECK_LAUNCH_ROOT "Owned fixture",
        .working=IDECK_LAUNCH_ROOT "Owned fixture/data",
        .executable=IDECK_LAUNCH_ROOT "Owned fixture/bin/owned.exe",
        .compatdata="/mnt/ideck/SteamLibrary/steamapps/compatdata/480",
        .arguments=IDECK_LAUNCH_ROOT "Owned fixture/bin/owned.exe",
    };
    original.argument_bytes = (uint32_t)(strlen(original.arguments) + 1);
    struct ideck_game_files *files = NULL;
    assert(ideck_game_files_from_roots(-1, library, &original, sizeof original, &files) == 0);
    assert(ideck_game_files_machine(files) == 0x8664);
    int prefix = -1;
    int empty = make_dir(owner, "unseeded");
    close(make_dir(empty, "drive_c"));
    assert(ideck_title_prefix_publish(owner, "unseeded", library, &original, files, &prefix) == -ENOENT);
    assert(prefix == -1 && ideck_game_files_open_compat_prefix(-1, library, &original) == -ENOENT);
    close(empty);
    assert(symlinkat("unseeded", owner, "staged-link") == 0);
    assert(ideck_title_prefix_publish(owner, "staged-link", library, &original, files, &prefix) < 0);
    assert(prefix == -1);
    puts("unseeded_prefix_and_symlink_staging_refused=1");
    seed(archive, base, owner, "staged");
    int status = ideck_title_prefix_publish(owner, "staged", library, &original, files, &prefix);
    fprintf(stderr, "publication status=%d\n", status);
    assert(status == 0);
    assert(prefix >= 0 && ideck_title_prefix_check(prefix, library, &original, files) == 0);
    int consumer = openat(prefix, "drive_c/SteamLibrary/steamapps/common", O_RDONLY | O_DIRECTORY);
    assert(consumer >= 0);
    struct stat st;
    assert(fstatat(consumer, "Other title", &st, AT_SYMLINK_NOFOLLOW) == -1 && errno == ENOENT);
    assert(fstatat(consumer, "Owned fixture", &st, AT_SYMLINK_NOFOLLOW) == 0 && S_ISLNK(st.st_mode));
    puts("owned_pe_identity_matched=1 original_workdir_matched=1 sibling_title_absent=1");

    seed(archive, base, owner, "competing");
    int unused = -1;
    assert(ideck_title_prefix_publish(owner, "competing", library, &original, files, &unused) == -EEXIST);
    assert(unused == -1 && ideck_title_prefix_check(prefix, library, &original, files) == 0);
    struct ideck_launch_request wrong = original;
    strcpy(wrong.compatdata, "/mnt/ideck/SteamLibrary/steamapps/compatdata/481");
    assert(ideck_title_prefix_publish(owner, "competing", library, &wrong, files, &unused) == -EXDEV);
    wrong = original;
    wrong.verb = 2;
    assert(ideck_title_prefix_publish(owner, "competing", library, &wrong, files, &unused) == -EINVAL);
    puts("existing_prefix_preserved=1 mismatched_compatdata_refused=1 non_waiting_verb_refused=1");

    assert(renameat(consumer, "Owned fixture", consumer, "Temporary original") == 0);
    assert(symlinkat("../../../../../../../common/Other title", consumer, "Owned fixture") == 0);
    assert(ideck_title_prefix_check(prefix, library, &original, files) == -ESTALE);
    assert(unlinkat(consumer, "Owned fixture", 0) == 0);
    assert(renameat(consumer, "Temporary original", consumer, "Owned fixture") == 0);

    assert(renameat(title, "pfx", title, "held-prefix") == 0);
    int replacement = make_dir(title, "pfx");
    assert(ideck_title_prefix_check(prefix, library, &original, files) == -ESTALE);
    close(replacement);
    assert(unlinkat(title, "pfx", AT_REMOVEDIR) == 0);
    assert(renameat(title, "held-prefix", title, "pfx") == 0);

    assert(renameat(bin, "owned.exe", bin, "original.exe") == 0);
    copy_fixture(fixture, bin, "owned.exe");
    assert(ideck_title_prefix_check(prefix, library, &original, files) == -ESTALE);
    puts("repointed_title_refused=1 replaced_prefix_refused=1 replaced_executable_refused=1");
    assert(unlinkat(bin, "owned.exe", 0) == 0);
    assert(renameat(bin, "original.exe", bin, "owned.exe") == 0);

    ideck_game_files_close(files);
    int disposable_fds[] = {consumer, prefix, data, bin, game, unrelated, title,
                            compatdata, common, steamapps, library, owner};
    for (size_t i = 0; i < sizeof disposable_fds / sizeof *disposable_fds; i++)
        close(disposable_fds[i]);
    return 0;
}
