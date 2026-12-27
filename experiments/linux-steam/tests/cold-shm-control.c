/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <stdbool.h>

#define AT_PWD 0
#define O_RDONLY_ 0
#define IS_ERR(p) (!(p))
struct statbuf { unsigned mode, nlink, uid; uint64_t inode, size; };
struct dir_entry { uint64_t inode; char name[256]; };
struct fd;
struct ops { int (*readdir)(struct fd *, struct dir_entry *); };
struct fd { struct ops *ops; };
static int index_, scenario, unlinks, checks, receipts;
static int next(struct fd *fd, struct dir_entry *item) {
    (void)fd;
    const char *entries[] = {".", "..", "u0-Shm_12345678", "u0-Shm_abcdef",
        "u0-Shm_abcdefgx", "u0-Shm_abcdefghi", "u0-Shm_12345", "other", "u0-Shm_../other"};
    if (index_ == 9) return scenario == 8 ? -1 : 0;
    item->inode = 100 + index_;
    strcpy(item->name, entries[index_++]);
    return 1;
}
static struct ops operations={next};
static struct fd dir={&operations};
static struct fd *generic_open(const char *path,int flags,int mode) {
    assert(!strcmp(path,"/dev/shm") && !flags && !mode);
    return &dir;
}
static int fd_close(struct fd *fd) { assert(fd==&dir);return scenario==9?-1:0; }
static int generic_statat(int at,const char *path,struct statbuf *s,bool follow) {
    assert(!at && !follow);
    if (!strcmp(path,"/dev") || !strcmp(path,"/dev/shm")) {
        s->mode=scenario==1 ? S_IFLNK:S_IFDIR;
        return 0;
    }
    assert(!strcmp(path,"/dev/shm/u0-Shm_12345678") || !strcmp(path,"/dev/shm/u0-Shm_abcdef"));
    *s=(struct statbuf){S_IFREG,1,0,strstr(path,"123")?102:103,26214416};
    ++checks;
    if (scenario==2) s->mode=S_IFLNK;
    if (scenario==3) s->nlink=2;
    if (scenario==4) s->uid=1;
    if (scenario==5) s->size--;
    if (scenario==6 || (scenario==7 && checks>2)) s->inode++;
    return 0;
}
static int generic_unlinkat(int at,const char *path) {
    assert(at==0 && (scenario==0 || scenario==10));
    assert(!strcmp(path,unlinks ? "/dev/shm/u0-Shm_abcdef" : "/dev/shm/u0-Shm_12345678"));
    ++unlinks;return scenario==10?-1:0;
}
void ideck_native_log_line(const char *line) {
    assert(strstr(line,scenario==0 ? "removed=2 logical_bytes=52428832" : "removed=0 logical_bytes=0"));
    ++receipts;
}
#include "LabColdShm.inc"
int main(void) {
    ideck_reclaim_cold_shm();
    ideck_arm_cold_shm();
    ideck_reclaim_cold_shm();
    assert(!receipts && !unlinks);
    for (scenario=0;scenario<=10;++scenario) {
        atomic_store(&cold_shm_state,0);
        unlinks=checks=receipts=index_=0;
        ideck_arm_cold_shm();
        ideck_reclaim_cold_shm();
        ideck_arm_cold_shm();
        ideck_reclaim_cold_shm();
        assert(receipts==1 && unlinks==(scenario==0?2:scenario==10?1:0));
    }
    puts("cold shm control passed");
}
