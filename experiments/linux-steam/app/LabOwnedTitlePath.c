/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "LabOwnedTitlePath.h"
#include "PrefixExtractor.h"
#include "TitlePrefixBinding.h"
#include "WindowsLaunchMap.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int put_file(int root, const char *name, const void *bytes, size_t length) {
    int file = openat(root, name, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (file < 0) return -errno;
    ssize_t written = write(file, bytes, length);
    int result = written < 0 ? -errno : (size_t)written != length ? -EIO : 0;
    if (close(file) && !result) result = -errno;
    return result;
}

static int put_owned_executable(int root, const char *source) {
    unsigned char image[8192];
    int file = open(source, O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);
    if (file < 0) return -errno;
    struct stat st;
    int result = fstat(file, &st) ? -errno : 0;
    if (!result && (!S_ISREG(st.st_mode) || st.st_size <= 0 ||
                    st.st_size > (off_t)sizeof image)) result = -EINVAL;
    if (!result) {
        ssize_t n = pread(file, image, (size_t)st.st_size, 0);
        result = n < 0 ? -errno : n != st.st_size ? -EIO :
                 put_file(root, "library/steamapps/common/Owned fixture/bin/owned.exe",
                          image, (size_t)n);
        if (!result) result = put_file(root, "library/steamapps/common/Other title/other.exe",
                                       image, (size_t)n);
    }
    close(file);
    return result;
}

int ideck_lab_owned_title_prepare(const char *control_root,
                                 const char *template_archive, const char *owned_pe,
                                 struct ideck_owned_title_preparation *result) {
    if (!control_root || !template_archive || !owned_pe || !result) return -EINVAL;
    *result = (struct ideck_owned_title_preparation){.stage = IDECK_OWNED_TITLE_CANONICALIZE};
    char canonical[PATH_MAX], stage_path[PATH_MAX];
    if (!realpath(control_root, canonical)) return -errno;
    if (strcmp(canonical, control_root)) {
        /* Foundation returns /var paths even after resolving symlinks on
         * Darwin. Accept only that system alias and open the canonical path. */
        static const char var_path[] = "/var/";
        static const char private_path[] = "/private/var/";
        if (strncmp(control_root, var_path, sizeof var_path - 1) ||
            strncmp(canonical, private_path, sizeof private_path - 1) ||
            strcmp(canonical + sizeof "/private" - 1, control_root)) return -EPERM;
        result->system_var_alias = 1;
    }
    result->stage = IDECK_OWNED_TITLE_VALIDATE_ROOT;
    int n = snprintf(stage_path, sizeof stage_path, "%s/staged", canonical);
    if (n < 0 || (size_t)n >= sizeof stage_path) return -ENAMETOOLONG;
    int root = open(canonical, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (root < 0) return -errno;

    struct stat st, supplied;
    int error = fstat(root, &st) ? -errno : 0;
    if (!error && lstat(control_root, &supplied)) error = -errno;
    if (!error && (!S_ISDIR(supplied.st_mode) || supplied.st_dev != st.st_dev ||
                   supplied.st_ino != st.st_ino)) error = -ESTALE;
    if (!error && (st.st_uid != geteuid() || (st.st_mode & 077))) error = -EPERM;
    if (!error) result->stage = IDECK_OWNED_TITLE_CREATE_LAYOUT;
    const char *dirs[] = {
        "library", "library/steamapps", "library/steamapps/common",
        "library/steamapps/common/Owned fixture", "library/steamapps/common/Owned fixture/bin",
        "library/steamapps/common/Owned fixture/data", "library/steamapps/common/Other title",
        "library/steamapps/compatdata", "library/steamapps/compatdata/480", "staged"
    };
    for (size_t i = 0; !error && i < sizeof dirs / sizeof dirs[0]; ++i)
        if (mkdirat(root, dirs[i], 0700)) error = -errno;
    if (!error) error = put_owned_executable(root, owned_pe);
    const char marker[] = "ideck-owned-bind";
    if (!error) error = put_file(root, "library/steamapps/common/Owned fixture/data/readback-marker.txt",
                                marker, sizeof marker - 1);
    if (!error) {
        result->stage = IDECK_OWNED_TITLE_EXTRACT_TEMPLATE;
        if (madeira_extract_prefix_tgz(template_archive, stage_path)) error = -EIO;
    }
    if (!error) result->stage = IDECK_OWNED_TITLE_BIND_PREFIX;

    int library = -1, prefix = -1;
    struct ideck_game_files *files = NULL;
    struct ideck_launch_request request = {
        .magic = IDECK_LAUNCH_MAGIC, .version = IDECK_LAUNCH_VERSION, .appid = 480,
        .verb = 1, .argc = 1, .install = IDECK_LAUNCH_ROOT "Owned fixture",
        .working = IDECK_LAUNCH_ROOT "Owned fixture/data",
        .executable = IDECK_LAUNCH_ROOT "Owned fixture/bin/owned.exe",
        .compatdata = "/mnt/ideck/SteamLibrary/steamapps/compatdata/480",
        .arguments = IDECK_LAUNCH_ROOT "Owned fixture/bin/owned.exe",
        .argument_bytes = sizeof IDECK_LAUNCH_ROOT "Owned fixture/bin/owned.exe"
    };
    if (!error) {
        library = openat(root, "library", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (library < 0) error = -errno;
    }
    if (!error) error = ideck_game_files_from_roots(-1, library, &request, sizeof request, &files);
    struct ideck_windows_launch_map mapped;
    if (!error) error = ideck_windows_launch_map(&request, &mapped);
    if (!error && (ideck_game_files_machine(files) != 0x8664 ||
                   strcmp(mapped.executable, IDECK_OWNED_TITLE_EXE) ||
                   strcmp(mapped.working, IDECK_OWNED_TITLE_CWD))) error = -EINVAL;
    if (!error) error = ideck_title_prefix_publish(root, "staged", library, &request, files, &prefix);
    if (prefix >= 0) close(prefix);
    ideck_game_files_close(files);
    if (library >= 0) close(library);
    close(root);
    if (!error) result->stage = IDECK_OWNED_TITLE_PREPARED;
    return error;
}
