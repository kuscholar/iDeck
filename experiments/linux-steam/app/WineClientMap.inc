/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private Wine virtual_ios.c staging only. The mapper, not guest code,
 * identifies the exact file and its one live view. Do not call the Lab
 * or acquire the Air/owner locks from inside Wine's virtual_mutex. */
#include <CommonCrypto/CommonDigest.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

enum {
    CLIENT_PE_BYTES = 2039296,
    CLIENT_PE_SIZE = 0x1f9000,
    CLIENT_TEXT_RVA = 0x1000,
    CLIENT_TEXT_BYTES = 0xe2d16
};

static const unsigned char client_pe_hash[32] = {
    0xe6,0xd1,0x4f,0xbe,0x42,0xdb,0x9f,0xf1,0xa1,0x9e,0x5e,0x26,0x59,0xaf,0xee,0x5d,
    0xa1,0x23,0x15,0xa5,0x3d,0x2d,0x82,0xde,0x25,0xce,0xe9,0x98,0xc3,0xd2,0xdc,0x6c
};
static const unsigned char client_text_hash[32] = {
    0x03,0x90,0xc3,0xd2,0x8a,0xfc,0xa7,0x4a,0xfe,0x5d,0x54,0xc7,0xdc,0x6c,0x91,0x62,
    0x24,0xaa,0xa1,0xe6,0x0d,0x8e,0xcf,0x07,0xaa,0x67,0xfa,0x0e,0x81,0xb6,0x81,0xd1
};
static uintptr_t client_view_base;

int ideck_client_mapped(const void *base) {
    return (uintptr_t)base>1 &&
        __atomic_load_n(&client_view_base,__ATOMIC_ACQUIRE)==(uintptr_t)base;
}

/* Called under virtual_mutex before deletion. Never accept a second view
 * even at the identical virtual address in this one-shot process. */
static void client_unmap(const void *base) {
    if (ideck_client_mapped(base))
        __atomic_store_n(&client_view_base,1,__ATOMIC_RELEASE);
}

static int client_same_file(int fd,const struct stat *before) {
    struct stat after;
    return !fstat(fd,&after) && after.st_dev==before->st_dev &&
        after.st_ino==before->st_ino && after.st_size==before->st_size &&
        after.st_mtimespec.tv_sec==before->st_mtimespec.tv_sec &&
        after.st_mtimespec.tv_nsec==before->st_mtimespec.tv_nsec &&
        after.st_ctimespec.tv_sec==before->st_ctimespec.tv_sec &&
        after.st_ctimespec.tv_nsec==before->st_ctimespec.tv_nsec;
}

/* Hash the mapping's existing descriptor before entering virtual_mutex.
 * pread leaves the loader's file position unchanged. */
static int client_pin_file(int fd,struct stat *stamp) {
    if (__atomic_load_n(&client_view_base,__ATOMIC_ACQUIRE) ||
        fstat(fd,stamp) || !S_ISREG(stamp->st_mode) || stamp->st_size!=CLIENT_PE_BYTES ||
        (fcntl(fd,F_GETFL)&O_ACCMODE)!=O_RDONLY) return 0;
    unsigned char block[4096], digest[32];
    CC_SHA256_CTX hash;
    if (!CC_SHA256_Init(&hash)) return 0;
    for (off_t pos=0;pos<CLIENT_PE_BYTES;) {
        size_t n=CLIENT_PE_BYTES-pos;
        if (n>sizeof block) n=sizeof block;
        if (pread(fd,block,n,pos)!=(ssize_t)n ||
            !CC_SHA256_Update(&hash,block,(CC_LONG)n)) return 0;
        pos+=n;
    }
    return CC_SHA256_Final(digest,&hash) && !memcmp(digest,client_pe_hash,sizeof digest) &&
        client_same_file(fd,stamp);
}

/* Only after successful mapping and server registration. The x64 PE has
 * exactly one executable section. Reject a changed or unreadable view. */
static int client_publish_view(const void *base,size_t bytes,int fd,const struct stat *stamp,
                               unsigned status) {
    if (status!=STATUS_SUCCESS && status!=STATUS_IMAGE_NOT_AT_BASE) return 0;
    if (!base || bytes<CLIENT_PE_SIZE || (uintptr_t)base>UINTPTR_MAX-bytes ||
        __atomic_load_n(&client_view_base,__ATOMIC_ACQUIRE)) return 0;
    const unsigned char *text=(const unsigned char *)base+CLIENT_TEXT_RVA;
    unsigned char digest[32];
    if (!virtual_check_buffer_for_read(text,CLIENT_TEXT_BYTES) ||
        !CC_SHA256(text,CLIENT_TEXT_BYTES,digest) ||
        memcmp(digest,client_text_hash,sizeof digest) || !client_same_file(fd,stamp)) return 0;
    __atomic_store_n(&client_view_base,(uintptr_t)base,__ATOMIC_RELEASE);
    return 1;
}
