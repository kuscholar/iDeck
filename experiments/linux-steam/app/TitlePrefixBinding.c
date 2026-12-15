/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "TitlePrefixBinding.h"
#include "WindowsLaunchMap.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int open_owned_directory(int parent, const char *name) {
    int fd = openat(parent, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return -errno;
    struct stat st;
    int status = fstat(fd, &st) ? -errno : st.st_uid != geteuid() ? -EPERM : 0;
    if (status) { close(fd); return status; }
    return fd;
}

static int same_file(int a, int b) {
    struct stat left, right;
    if (fstat(a, &left) || fstat(b, &right)) return -errno;
    return left.st_dev == right.st_dev && left.st_ino == right.st_ino ? 0 : -ESTALE;
}

static int require_registry(int prefix, const char *name) {
    static const char expected[] = "WINE REGISTRY Version 2";
    char bytes[sizeof expected - 1];
    int fd = openat(prefix, name, O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return -errno;

    struct stat st;
    int status = 0;
    if (fstat(fd, &st)) status = -errno;
    else if (!S_ISREG(st.st_mode) || st.st_uid != geteuid() || st.st_nlink != 1) status = -EINVAL;
    else {
        ssize_t size = pread(fd, bytes, sizeof bytes, 0);
        if (size < 0) status = -errno;
        else if (size != sizeof bytes || memcmp(bytes, expected, sizeof bytes)) status = -EINVAL;
    }
    close(fd);
    return status;
}

static int check_seeded_prefix(int prefix) {
    int status = require_registry(prefix, "system.reg");
    return status ? status : require_registry(prefix, "user.reg");
}

static int validate_launch(int library, const struct ideck_launch_request *request,
                           const struct ideck_game_files *original) {
    struct ideck_windows_launch_map mapped;
    if (!request || request->verb != 1 || !original ||
        ideck_game_files_library(original) != IDECK_LIBRARY_SHARED ||
        ideck_game_files_appid(original) != request->appid)
        return -EINVAL;
    int status = ideck_windows_launch_map(request, &mapped);
    if (status) return status;
    status = ideck_game_files_unchanged(original);
    if (status) return status;

    struct ideck_game_files *current = NULL;
    status = ideck_game_files_from_roots(-1, library, request, sizeof *request, &current);
    if (!status)
        status = same_file(ideck_game_files_executable(current),
                           ideck_game_files_executable(original));
    if (!status)
        status = same_file(ideck_game_files_working(current), ideck_game_files_working(original));
    ideck_game_files_close(current);
    return status;
}

static int open_windows_common(int prefix, int create) {
    const char *parts[] = {"drive_c", "SteamLibrary", "steamapps", "common"};
    int dir = open_owned_directory(prefix, parts[0]);
    if (dir < 0) return dir;
    for (unsigned i = 1; i < sizeof parts / sizeof *parts; i++) {
        if (create && mkdirat(dir, parts[i], 0700)) {
            int error = -errno;
            close(dir);
            return error;
        }
        int child = open_owned_directory(dir, parts[i]);
        close(dir);
        if (child < 0) return child;
        dir = child;
    }
    return dir;
}

static int relative_target(char *target, size_t size, const char *folder) {
    /* pfx/drive_c/SteamLibrary/steamapps/common -> steamapps/common/<title>.
     * Keep the link relative within the app so a container move preserves it. */
    int n = snprintf(target, size, "../../../../../../../common/%s", folder);
    return n < 0 || (size_t)n >= size ? -ENAMETOOLONG : n;
}

static int directory_below(int base, const char *relative, int leaf_flags) {
    int dir = fcntl(base, F_DUPFD_CLOEXEC, 3);
    if (dir < 0) return -errno;
    while (*relative) {
        size_t size = strcspn(relative, "/");
        if (!size || size > NAME_MAX) { close(dir); return -EINVAL; }
        char name[NAME_MAX+1];
        memcpy(name, relative, size);
        name[size] = 0;
        relative += size;
        int child = *relative ? open_owned_directory(dir, name) :
            openat(dir, name, leaf_flags | O_NOFOLLOW | O_CLOEXEC);
        if (!*relative && child < 0) child = -errno;
        close(dir);
        if (child < 0) return child;
        dir = child;
        if (*relative) relative++;
    }
    return dir;
}

static int verify_link(int prefix, const struct ideck_launch_request *request,
                       const struct ideck_game_files *original) {
    const char *folder = request->install + sizeof IDECK_LAUNCH_ROOT - 1;
    int common = open_windows_common(prefix, 0);
    if (common < 0) return common;
    char expected[NAME_MAX+40], actual[sizeof expected];
    int size = relative_target(expected, sizeof expected, folder);
    ssize_t link_bytes = readlinkat(common, folder, actual, sizeof actual);
    if (size < 0 || link_bytes != size || memcmp(actual, expected, (size_t)size)) {
        close(common);
        return -ESTALE;
    }
    int title = openat(common, folder, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int status = title < 0 ? -errno : 0;
    close(common);
    if (status) return status;

    size_t offset = strlen(request->install);
    const char *working = request->working + offset;
    if (*working == '/') working++;
    int working_fd = directory_below(title, working, O_RDONLY | O_DIRECTORY);
    int exe_fd = directory_below(title, request->executable + offset + 1,
                                 O_RDONLY | O_NONBLOCK);
    close(title);
    if (working_fd < 0) status = working_fd;
    else if (exe_fd < 0) status = exe_fd;
    else if (!(status = same_file(working_fd, ideck_game_files_working(original))))
        status = same_file(exe_fd, ideck_game_files_executable(original));
    if (working_fd >= 0) close(working_fd);
    if (exe_fd >= 0) close(exe_fd);
    return status ? status : ideck_game_files_unchanged(original);
}

int ideck_title_prefix_check(int prefix, int library,
                            const struct ideck_launch_request *request,
                            const struct ideck_game_files *original) {
    int status = validate_launch(library, request, original);
    if (status) return status;
    int canonical = ideck_game_files_open_compat_prefix(-1, library, request);
    if (canonical < 0) return canonical;
    status = same_file(canonical, prefix);
    if (!status) status = check_seeded_prefix(canonical);
    if (!status) status = verify_link(canonical, request, original);
    close(canonical);
    return status;
}

static int prepare_link(int prefix, const struct ideck_launch_request *request) {
    const char *folder = request->install + sizeof IDECK_LAUNCH_ROOT - 1;
    char target[NAME_MAX+40];
    int n = relative_target(target, sizeof target, folder);
    if (n < 0) return n;
    int common = open_windows_common(prefix, 1);
    if (common < 0) return common;
    int status = symlinkat(target, common, folder) ? -errno : 0;
    close(common);
    return status;
}

static int open_compatdata(int library, uint32_t appid) {
    char path[16];
    snprintf(path, sizeof path, "%u", appid);
    int steamapps = open_owned_directory(library, "steamapps");
    if (steamapps < 0) return steamapps;
    int compatdata = open_owned_directory(steamapps, "compatdata");
    close(steamapps);
    if (compatdata < 0) return compatdata;
    int title = open_owned_directory(compatdata, path);
    close(compatdata);
    return title;
}

int ideck_title_prefix_publish(int staging_parent, const char *staging_name,
                              int library, const struct ideck_launch_request *request,
                              const struct ideck_game_files *original, int *published) {
    if (!published || *published != -1 || !staging_name || !staging_name[0] ||
        staging_name[0] == '.' || strchr(staging_name, '/')) return -EINVAL;
    int status = validate_launch(library, request, original);
    if (status) return status;
    int existing = ideck_game_files_open_compat_prefix(-1, library, request);
    if (existing >= 0) { close(existing); return -EEXIST; }
    if (existing != -ENOENT) return existing;
    int destination = open_compatdata(library, request->appid);
    if (destination < 0) return destination;
    int staged = open_owned_directory(staging_parent, staging_name);
    if (staged < 0) { close(destination); return staged; }

    status = check_seeded_prefix(staged);
    if (!status) status = prepare_link(staged, request);
    if (!status && renameatx_np(staging_parent, staging_name, destination, "pfx", RENAME_EXCL))
        status = -errno;
    close(destination);
    if (!status) status = ideck_title_prefix_check(staged, library, request, original);
    if (status) { close(staged); return status; }
    *published = staged;
    return 0;
}
