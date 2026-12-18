/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <pthread.h>
#include <strings.h>
#include <stdatomic.h>

/* This single-title experiment installs its filesystem before the guest
 * starts. No guest description of the reserved files predates the mount.
 * Protect both title and prefix during Play. A separate cold update
 * run keeps the prefix and its ancestors protected and cannot admit Wine. The rest of the library, including Steam's manifest, stays live. */
static struct fs_ops title_fs;
static pthread_once_t title_once = PTHREAD_ONCE_INIT;
static atomic_uint title_refusals;
static atomic_int title_mounted;
/* No transition back to Wine in this process. A writable game descriptor
 * must never survive across a transition to the protected launch path. */
static atomic_int title_mode;
enum { TITLE_UNSET, TITLE_WANT_UPDATE, TITLE_PLAY, TITLE_UPDATE };
int ideck_title_update_before_mount(void) {
    int expected=TITLE_UNSET;
    return atomic_compare_exchange_strong(&title_mode,&expected,TITLE_WANT_UPDATE);
}
static int protects_title(const char *path) {
    static const char *const roots[] = {
        "steamapps/compatdata/2949320/pfx", "steamapps/common/Ratatan"
    };
    if (!path) return 1;
    while (*path=='/') ++path;
    if (!*path || !strcmp(path,".")) return 1;
    unsigned count=atomic_load(&title_mode)==TITLE_UPDATE ? 1 : 2;
    for (unsigned i=0;i<count;i++) {
        size_t a=strlen(path), b=strlen(roots[i]);
        size_t n=a<b?a:b;
        if (!strncasecmp(path,roots[i],n) &&
            (a==b || path[n]=='/' || roots[i][n]=='/')) return 1;
    }
    return 0;
}
static int refuse_title(void) {
    atomic_fetch_add(&title_refusals,1);
    return _EROFS;
}
static struct fd *title_open(struct mount *m,const char *p,int flags,int mode) {
    if ((flags & (O_ACCMODE_|O_CREAT_|O_TRUNC_|O_APPEND_)) && protects_title(p))
        return ERR_PTR(refuse_title());
    return realfs.open(m,p,flags,mode);
}
static int title_mkdir(struct mount *m,const char *p,mode_t_ mode) {
    if (protects_title(p)) {
        struct statbuf st;
        if (!realfs.stat(m,p,&st)) return _EEXIST;
        return refuse_title();
    }
    return realfs.mkdir(m,p,mode);
}
static int title_mknod(struct mount *m,const char *p,mode_t_ mode,dev_t_ dev) {
    return protects_title(p)?refuse_title():realfs.mknod(m,p,mode,dev);
}
static int title_rmdir(struct mount *m,const char *p) {
    return protects_title(p)?refuse_title():realfs.rmdir(m,p);
}
static int title_unlink(struct mount *m,const char *p) {
    return protects_title(p)?refuse_title():realfs.unlink(m,p);
}
static int title_rename(struct mount *m,const char *p,const char *q) {
    return protects_title(p)||protects_title(q)?refuse_title():realfs.rename(m,p,q);
}
static int title_link(struct mount *m,const char *p,const char *q) {
    return protects_title(p)||protects_title(q)?refuse_title():realfs.link(m,p,q);
}
static int title_symlink(struct mount *m,const char *p,const char *q) {
    return protects_title(q)?refuse_title():realfs.symlink(m,p,q);
}
static int title_setattr(struct mount *m,const char *p,struct attr a) {
    return protects_title(p)?refuse_title():realfs.setattr(m,p,a);
}
static int title_fsetattr(struct fd *f,struct attr a) {
    char buf[MAX_PATH+1];
    if (realfs.getpath(f,buf)<0 || protects_title(buf)) return refuse_title();
    return realfs.fsetattr(f,a);
}
static int title_utime(struct mount *m,const char *p,struct timespec a,struct timespec b) {
    return protects_title(p)?refuse_title():realfs.utime(m,p,a,b);
}
static void title_setup(void) {
    int expected=TITLE_WANT_UPDATE;
    if (!atomic_compare_exchange_strong(&title_mode,&expected,TITLE_UPDATE))
        atomic_store(&title_mode,TITLE_PLAY);
    title_fs=realfs;
    title_fs.open=title_open;
    title_fs.mkdir=title_mkdir;
    title_fs.mknod=title_mknod;
    title_fs.rmdir=title_rmdir;
    title_fs.unlink=title_unlink;
    title_fs.rename=title_rename;
    title_fs.link=title_link;
    title_fs.symlink=title_symlink;
    title_fs.setattr=title_setattr;
    title_fs.fsetattr=title_fsetattr;
    title_fs.utime=title_utime;
}
int ideck_title_storage_active(void) {
    return atomic_load(&title_mounted) && atomic_load(&title_mode)==TITLE_PLAY;
}
unsigned ideck_title_storage_refusals(void) {return atomic_load(&title_refusals);}
