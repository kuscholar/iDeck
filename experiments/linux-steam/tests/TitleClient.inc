/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <sys/file.h>
#include <stdatomic.h>

extern int ideck_game_file_policy_pending(struct ideck_launch_request *,uint64_t *);
extern int ideck_game_file_policy_prepare_prefix(uint64_t,uint32_t,int,const char *,int *);
extern int ideck_game_file_policy_revalidate_pending_shared(uint64_t);
extern int ideck_air_live(void);
extern int ideck_title_storage_active(void);

#define SDK_INSTALL IDECK_LAUNCH_ROOT "Ratatan"
static atomic_int sdk_prefix_fd = -1;

/* Keep the lock on the exact directory from before publication until the
 * native Lab lifetime ends. There is no second Wine launch in this build. */
int ideck_title_client_bind(const char *root_path,const char *canonical_path) {
    if (!ideck_title_storage_active() || !ideck_air_live()) return -ECANCELED;
    struct ideck_launch_request request={0};
    uint64_t sequence=0;
    int status=ideck_game_file_policy_pending(&request,&sequence);
    if (status) return status;
    if (sequence!=1 || request.appid!=2949320 || request.verb!=1 ||
        strcmp(request.install,SDK_INSTALL) || strcmp(request.working,SDK_INSTALL) ||
        strcmp(request.executable,SDK_INSTALL "/game.exe") ||
        strcmp(request.compatdata,"/mnt/ideck/SteamLibrary/steamapps/compatdata/2949320"))
        return -EINVAL;
    if (atomic_load(&sdk_prefix_fd)!=-1) return -EALREADY;
    int root=open(root_path,O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if (root<0) return -errno;
    int fd=openat(root,"staged",O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if (fd<0) {int err=-errno; close(root);return err;}
    int published=-1;
    if (flock(fd,LOCK_EX|LOCK_NB)) status=-errno;
    struct stat original, path, actual;
    if (!status && fstat(fd,&original)) status=-errno;
    if (!status && (!lstat(canonical_path,&path) || errno!=ENOENT)) status=-EEXIST;
    if (!status && !ideck_air_live()) status=-ECANCELED;
    if (!status) status=ideck_game_file_policy_prepare_prefix(sequence,request.appid,root,"staged",&published);
    if (!status && (fstat(published,&actual) || lstat(canonical_path,&path))) status=-errno;
    if (!status && (original.st_dev!=actual.st_dev || original.st_ino!=actual.st_ino ||
                    original.st_dev!=path.st_dev || original.st_ino!=path.st_ino)) status=-ESTALE;
    if (!status) status=ideck_game_file_policy_revalidate_pending_shared(sequence);
    if (!status && !ideck_air_live()) status=-ECANCELED;
    if (published>=0) close(published);
    if (status) close(fd);
    else atomic_store(&sdk_prefix_fd,fd);
    close(root);
    return status;
}
int ideck_title_client_ready(const char *canonical_path) {
    int fd=atomic_load(&sdk_prefix_fd);
    struct stat held,now;
    return fd>=0 && ideck_title_storage_active() && ideck_air_live() &&
        !fstat(fd,&held) && !lstat(canonical_path,&now) &&
        held.st_dev==now.st_dev && held.st_ino==now.st_ino &&
        !ideck_game_file_policy_revalidate_pending_shared(1);
}
