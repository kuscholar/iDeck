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
static int claim_prefix(const char *root_path,const char *canonical_path,int reuse) {
    if (!ideck_title_storage_active() || !ideck_air_live()) return -ECANCELED;
    struct ideck_launch_request request={0};
    uint64_t sequence=0;
    int status=ideck_game_file_policy_pending(&request,&sequence);
    if (status) return status;
    if (sequence!=1 || request.appid!=2949320 || request.verb!=1 ||
        request.argc!=1 || request.argument_bytes!=sizeof(SDK_INSTALL "/game.exe") ||
        memcmp(request.arguments,SDK_INSTALL "/game.exe",sizeof(SDK_INSTALL "/game.exe")) ||
        strcmp(request.install,SDK_INSTALL) || strcmp(request.working,SDK_INSTALL) ||
        strcmp(request.executable,SDK_INSTALL "/game.exe") ||
        strcmp(request.compatdata,"/mnt/ideck/SteamLibrary/steamapps/compatdata/2949320"))
        return -EINVAL;
    if (atomic_load(&sdk_prefix_fd)!=-1) return -EALREADY;
    int root=open(root_path,O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if (root<0) return -errno;
    int fd=openat(root,reuse ? "." : "staged",O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if (fd<0) {int err=-errno; close(root);return err;}
    int published=-1;
    if (flock(fd,LOCK_EX|LOCK_NB)) status=-errno;
    struct stat original, path, actual;
    if (!status && fstat(fd,&original)) status=-errno;
    if (!status && !reuse && (!lstat(canonical_path,&path) || errno!=ENOENT)) status=-EEXIST;
    if (!status && !ideck_air_live()) status=-ECANCELED;
    if (!status) status=ideck_game_file_policy_prepare_prefix(sequence,request.appid,reuse ? -1 : root,
                                                                  reuse ? NULL : "staged",&published);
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

int ideck_title_client_bind(const char *root_path,const char *canonical_path) {
    return claim_prefix(root_path,canonical_path,0);
}

/* Reopen only the captured prefix. Never create, merge, reset or replace it.
 * The policy checks the registry and title mapping before any write. */
static int stage_client(int fd,const char *canonical_path,const char *source,const char *attempt) {
    int status=0;
    int flags=O_RDONLY|O_NOFOLLOW|O_DIRECTORY|O_CLOEXEC;
    int drive=openat(fd,"drive_c",flags);
    if (drive<0) return -errno;
    int lab=openat(drive,"iDeckLab",flags);
    if (lab<0) status=-errno;
    close(drive);
    if (status) return status;
    struct stat st;
    if (fstat(lab,&st)) status=-errno;
    else if (st.st_uid!=geteuid() || (st.st_mode&077)) status=-EPERM;
    if (!status && !ideck_title_client_ready(canonical_path)) status=-ESTALE;
    /* Each attempt owns a new directory, even if a prior launch failed.
     * Never consume a message or executable left by an earlier Play. */
    if (!status && mkdirat(lab,attempt,0700)) status=-errno;
    if (!status) {
        int dir=openat(lab,attempt,flags);
        if (dir<0) status=-errno;
        else {
            if (fstat(dir,&st)) status=-errno;
            else if (st.st_uid!=geteuid() || (st.st_mode&077)) status=-EPERM;
            if (!status) status=put_owned_executable(dir,source,"client.exe");
            close(dir);
        }
    }
    close(lab);
    return status;
}

int ideck_title_client_reopen(const char *canonical_path,const char *source,const char *attempt) {
    if (!attempt || strlen(attempt)!=36) return -EINVAL;
    for (int i=0;i<36;i++) {
        if (i==8 || i==13 || i==18 || i==23) {
            if (attempt[i]!='-') return -EINVAL;
        } else if (!strchr("0123456789abcdef",attempt[i])) return -EINVAL;
    }
    int status=claim_prefix(canonical_path,canonical_path,1);
    if (status) return status;
    status=stage_client(atomic_load(&sdk_prefix_fd),canonical_path,source,attempt);
    if (status) close(atomic_exchange(&sdk_prefix_fd,-1));
    return status;
}
