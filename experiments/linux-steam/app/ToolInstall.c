/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "ToolInstall.h"
#include "kernel/calls.h"
#include "kernel/task.h"
#include "kernel/errno.h"
#include "fs/fd.h"
#include "fs/path.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <CommonCrypto/CommonDigest.h>
#if IDECK_LAB_STEAM_RUNTIME_LAUNCHER
#include <stdatomic.h>
#include <stdlib.h>
#endif
#if IDECK_LAB_OWNED_HTTP
#include <stdatomic.h>
#include <stdlib.h>
#include "LabOwnedHTTP.h"
#endif
static const char *names[]={"ideck-madeira","compatibilitytool.vdf","toolmanifest.vdf"};
static int text(const void *data,size_t size) {
    if(!data||!size||size>4096)return 0;
    const unsigned char *p=data;
    for(size_t i=0;i<size;i++)if((p[i]<32&&p[i]!='\n'&&p[i]!='\r'&&p[i]!='\t')||p[i]>126)return 0;
    return 1;
}
static int arm64_elf(const unsigned char *e) {
    return !memcmp(e,"\177ELF",4)&&e[4]==2&&e[5]==1&&e[6]==1&&
        (e[16]==2||e[16]==3)&&e[17]==0&&e[18]==183&&e[19]==0;
}
static int valid(const struct ideck_tool_payload *p) {
    if(!p||!p->executable||p->executable_size<64||p->executable_size>262144)return 0;
    return arm64_elf(p->executable)&&text(p->compatibility,p->compatibility_size)&&
        text(p->manifest,p->manifest_size);
}
static int directory(const char *path,int create) {
    struct statbuf st;int r=generic_statat(AT_PWD,path,&st,false);
    if(r==-2&&create){r=generic_mkdirat(AT_PWD,path,0700);if(r<0)return r;r=generic_statat(AT_PWD,path,&st,false);}
    if(r<0)return r;return S_ISDIR(st.mode)?0:-20;
}
static int location(char *out,size_t size,const char *base,unsigned index) {
    int n=snprintf(out,size,"%s/%s",base,names[index]);return n<0||(size_t)n>=size?-36:0;
}
static int matches(const char *path,const void *data,size_t size,int executable) {
    struct statbuf st;int r=generic_statat(AT_PWD,path,&st,false);
    if(r<0||!S_ISREG(st.mode)||(uint64_t)st.size!=(uint64_t)size||(executable&&!(st.mode&0111)))return -17;
    struct fd *fd=generic_open(path,O_RDONLY_|O_NOFOLLOW_,0);if(IS_ERR(fd))return -17;
    unsigned char buffer[4096];size_t offset=0;int equal=1;
    while(offset<size){size_t count=size-offset;if(count>sizeof buffer)count=sizeof buffer;
        ssize_t n=fd->ops->read(fd,buffer,count);if(n<=0||(size_t)n>count||memcmp(buffer,(const char *)data+offset,(size_t)n)){equal=0;break;}offset+=(size_t)n;}
    int closed=fd_close(fd);return equal&&offset==size&&closed>=0?0:-17;
}
static int write_new(const char *path,const void *data,size_t size,int executable,int *created) {
    *created=0;struct fd *fd=generic_open(path,O_WRONLY_|O_CREAT_|O_EXCL_|O_NOFOLLOW_,0600);
    if(IS_ERR(fd))return (int)PTR_ERR(fd);*created=1;size_t offset=0;int error=0;
    while(offset<size){ssize_t n=fd->ops->write(fd,(const char *)data+offset,size-offset);
        if(n<0){error=(int)n;break;}if(!n||(size_t)n>size-offset){error=-5;break;}offset+=(size_t)n;}
    int closed=fd_close(fd);if(!error&&closed<0)error=closed;
    if(!error)error=generic_setattrat(AT_PWD,path,make_attr(mode,S_IFREG|(executable?0755:0644)),false);
    return error;
}
#if IDECK_LAB_OWNED_HTTP
int ideck_cache_owned_libnm(const void *data, size_t size) {
    static const unsigned char expected[] = {
        0x08, 0x42, 0x02, 0xc4, 0xc7, 0xb5, 0x3f, 0x30, 0x35, 0x2b, 0xc2, 0xad, 0x50, 0x48, 0x47, 0x9a,
        0x24, 0x61, 0x98, 0xe1, 0xa1, 0xef, 0x20, 0x57, 0x63, 0xa1, 0x8c, 0xb5, 0xe9, 0x07, 0xb8, 0x61
    };
    if (!current || current->pid != 1 || !data || size != 426116) return _EINVAL;
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    CC_SHA256(data, (CC_LONG)size, digest);
    if (memcmp(digest, expected, sizeof expected)) return _EINVAL;

    static const char *const parents[] = {"/var", "/var/cache", "/var/cache/apt", "/var/cache/apt/archives"};
    for (unsigned index=0; index<sizeof parents/sizeof parents[0]; index++) {
        int checked = directory(parents[index], 0);
        if (checked) return checked;
    }
    const char *path = "/var/cache/apt/archives/libnm0_1.52.1-1_arm64.deb";
    int created = 0;
    int error = write_new(path, data, size, 0, &created);
    if (!error || error == _EEXIST) error = matches(path, data, size, 0);
    if (error && created) (void)generic_unlinkat(AT_PWD, path);
    return error;
}

static struct {
    void *bytes;
    size_t size;
    char url[sizeof("http://127.0.0.1:65535/ideck-lab-callback-000000000000000000000000")];
    char token[33];
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    _Atomic unsigned state;
} owned_probe;

static int owned_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
}

int ideck_lab_owned_http_probe_configure(const void *bytes, size_t size, uint16_t port,
                                        const char *nonce, const uint8_t *token) {
    if (!bytes || size < 64 || size > 262144 || !arm64_elf(bytes) || !port ||
        !nonce || strnlen(nonce, 25) != 24 || !token) return _EINVAL;
    for (size_t i = 0; i < 24; i++) if (!owned_hex(nonce[i])) return _EINVAL;
    void *copy = malloc(size);
    if (!copy) return _ENOMEM;
    memcpy(copy, bytes, size);
    unsigned expected = 0;
    if (!atomic_compare_exchange_strong(&owned_probe.state, &expected, 1)) {
        free(copy);
        return _EBUSY;
    }
    owned_probe.bytes = copy;
    owned_probe.size = size;
    CC_SHA256(copy, (CC_LONG)size, owned_probe.digest);
    snprintf(owned_probe.url, sizeof owned_probe.url, "http://127.0.0.1:%u/ideck-lab-callback-%s",
             (unsigned)port, nonce);
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < IDECK_LAB_HTTP_TOKEN_BYTES; i++) {
        owned_probe.token[2*i] = hex[token[i] >> 4];
        owned_probe.token[2*i+1] = hex[token[i] & 15];
    }
    atomic_store_explicit(&owned_probe.state, 2, memory_order_release);
    return 0;
}

int ideck_owned_http_probe_install(void) {
    unsigned expected = 2;
    if (!atomic_compare_exchange_strong_explicit(&owned_probe.state, &expected, 3,
                                                  memory_order_acq_rel, memory_order_acquire))
        return expected == 0 ? 0 : _EBUSY;
    int result = _EBUSY;
    if (current && current->pid == 1) {
        result = directory("/ideck-diagnostics", 1);
        if (!result) {
            int created;
            result = write_new(IDECK_OWNED_HTTP_PROBE_FILE, owned_probe.bytes, owned_probe.size, 1, &created);
            if (!result || result == _EEXIST)
                result = matches(IDECK_OWNED_HTTP_PROBE_FILE, owned_probe.bytes, owned_probe.size, 1);
        }
    }
    free(owned_probe.bytes);
    owned_probe.bytes = NULL;
    atomic_store_explicit(&owned_probe.state, result ? 4 : 5, memory_order_release);
    return result ? result : 1;
}

int ideck_owned_http_probe_arguments(char *out, size_t capacity, const char *base, size_t size) {
    static const char arg0[] = "ideck-owned-http";
    if (atomic_load_explicit(&owned_probe.state, memory_order_acquire) != 5) return _EINVAL;
    size_t url = strlen(owned_probe.url) + 1;
    if (capacity < size || capacity - size < sizeof arg0 + url + sizeof owned_probe.token + 1) return _E2BIG;
    memcpy(out, base, size);
    memcpy(out + size, arg0, sizeof arg0);
    memcpy(out + size + sizeof arg0, owned_probe.url, url);
    memcpy(out + size + sizeof arg0 + url, owned_probe.token, sizeof owned_probe.token);
    out[size + sizeof arg0 + url + sizeof owned_probe.token] = '\0';
    return 0;
}
#endif

#if IDECK_LAB_OWNED_HTTP
int ideck_owned_http_probe_restart_arguments(char *out, size_t capacity, const char *base, size_t size) {
    if (atomic_load_explicit(&owned_probe.state, memory_order_acquire) != 5 ||
        !ideck_lab_owned_http_pending()) return 0;

    const char *path = IDECK_OWNED_HTTP_PROBE_FILE;
    struct statbuf observed;
    if (generic_statat(AT_PWD, path, &observed, false) || !S_ISREG(observed.mode) ||
        observed.nlink != 1 || !(observed.mode & 0111) ||
        (uint64_t)observed.size != owned_probe.size) return _ESTALE;
    struct fd *fd = generic_open(path, O_RDONLY_ | O_NOFOLLOW_, 0);
    if (IS_ERR(fd)) return (int)PTR_ERR(fd);
    unsigned char *buffer = malloc(owned_probe.size);
    if (!buffer) { fd_close(fd); return _ENOMEM; }
    size_t offset = 0;
    while (offset < owned_probe.size) {
        size_t available = owned_probe.size - offset;
        ssize_t count = fd->ops->read(fd, buffer + offset, available);
        if (count <= 0 || (size_t)count > available) break;
        offset += (size_t)count;
    }
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    int closed = fd_close(fd);
    if (offset == owned_probe.size) CC_SHA256(buffer, (CC_LONG)offset, digest);
    free(buffer);
    if (closed < 0 || offset != owned_probe.size ||
        memcmp(digest, owned_probe.digest, sizeof digest)) return _ESTALE;
    if (!ideck_lab_owned_http_pending()) return 0;
    int error = ideck_owned_http_probe_arguments(out, capacity, base, size);
    return error ? error : 1;
}
#endif

/* The signed Lab v1 and v2 tools, plus the separately enabled Play probe.
 * A known digest and a single executable pathname are required for upgrades. */
struct tool_pin {
    size_t size;
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
};

/* Original diagnostic wrapper found in Lab containers upgraded in place. */
static const struct tool_pin legacy_lab_tool = {3152, {
    0x5d, 0x18, 0xe8, 0xd9, 0x29, 0xee, 0x79, 0xc7,
    0x6c, 0xa0, 0x09, 0x27, 0x85, 0x07, 0x60, 0xe4,
    0x60, 0x5b, 0xa3, 0x69, 0x16, 0x1e, 0x43, 0xe7,
    0x24, 0x66, 0x44, 0x7e, 0x16, 0x9c, 0x40, 0x72
}};
static const struct tool_pin tool_v1 = {3200, {
    0xd5, 0x23, 0xcb, 0x29, 0x2e, 0xf6, 0x15, 0x3b,
    0xaf, 0x58, 0xab, 0x39, 0x17, 0x5b, 0xf6, 0x79,
    0x2d, 0xeb, 0xcc, 0x0b, 0x36, 0x92, 0xb8, 0xda,
    0x84, 0x49, 0x56, 0x06, 0x40, 0xb5, 0xcd, 0x77
}};
static const struct tool_pin tool_v2 = {3432, {
    0x5e, 0xf9, 0x81, 0xf8, 0x1a, 0xa7, 0xe4, 0x48,
    0xbd, 0xdc, 0x23, 0x9c, 0x5e, 0x96, 0x06, 0x77,
    0x77, 0x8c, 0x1b, 0x83, 0x56, 0x2d, 0x72, 0xf3,
    0x6f, 0x4e, 0x2c, 0x06, 0xa4, 0xa5, 0xa3, 0xa6
}};
static const struct tool_pin previous_play_probe = {7192, {
    0xf9, 0x11, 0xc2, 0x14, 0x25, 0x57, 0x64, 0x4a,
    0xf2, 0xea, 0x35, 0xe4, 0x78, 0x53, 0xfb, 0xe6,
    0x9a, 0x49, 0x54, 0xfa, 0xe8, 0xf4, 0x2f, 0xe4,
    0x1e, 0x45, 0x74, 0x80, 0xd5, 0xfe, 0x3e, 0xfe
}};
static const struct tool_pin play_probe = {6704, {
    0x68, 0x3e, 0x50, 0xf2, 0xc9, 0x6a, 0x8a, 0x99,
    0x1a, 0x7a, 0x38, 0x4e, 0x74, 0x83, 0x57, 0x88,
    0xef, 0xe4, 0xbb, 0x22, 0xc8, 0x9d, 0x2d, 0xfe,
    0x39, 0x7e, 0x46, 0xa2, 0x02, 0x7c, 0x03, 0xba
}};
static const struct tool_pin subscribed_play_probe = {5480, {
    0x0b, 0xbf, 0x7e, 0x8f, 0x3a, 0xf3, 0x5d, 0xba,
    0x2e, 0x12, 0xaf, 0xef, 0x15, 0x2f, 0x21, 0x13,
    0x51, 0x3c, 0x25, 0xfe, 0x07, 0x83, 0x96, 0xcf,
    0x7f, 0x77, 0x97, 0x9e, 0x68, 0x79, 0x5a, 0xb3
}};
static const struct tool_pin retained_sdk_play_probe = {5592, {
    0x7b, 0xf2, 0xa2, 0x74, 0xbb, 0x79, 0x23, 0xaf,
    0xd8, 0xcd, 0xd4, 0x7e, 0xd9, 0xda, 0xaf, 0x2c,
    0x42, 0xe9, 0x66, 0x5c, 0xc8, 0xf6, 0xca, 0x9a,
    0xb0, 0xe0, 0x9c, 0xc1, 0x7b, 0xd8, 0xff, 0xc6
}};
static const struct tool_pin air_query_probe = {5864, {
    0x4c, 0xe6, 0x93, 0x43, 0xf0, 0x3d, 0x68, 0xf7, 0x9c, 0xff, 0x52, 0xdd, 0xc3, 0x85, 0x9d, 0x0a, 0xe2, 0x11, 0x2f, 0xa6, 0x87, 0x3d, 0x93, 0x96, 0x30, 0xbe, 0xfd, 0xd9, 0xaf, 0x85, 0x70, 0xb0
}};
static const struct tool_pin air_dispatch_probe = {7112, {
    0x54, 0x82, 0x35, 0xbd, 0x29, 0xa9, 0x1c, 0xd5, 0x2a, 0x7b, 0x43, 0xc8, 0xf9, 0x04, 0x6c, 0x3f, 0x96, 0x05, 0x01, 0x69, 0x5b, 0xff, 0xb3, 0x13, 0x38, 0x96, 0xf5, 0xa4, 0x54, 0xca, 0xc6, 0x0c
}};
static const struct tool_pin air_views_probe = {6744, {
    0xf0, 0xc3, 0x50, 0xe4, 0x20, 0xb0, 0x21, 0xb0, 0x82, 0x53, 0xdf, 0xd1, 0x59, 0x59, 0xef, 0xfe, 0xc3, 0xa5, 0x80, 0x99, 0x75, 0x10, 0x06, 0x2a, 0x15, 0xfa, 0x08, 0xe2, 0x99, 0x43, 0x8d, 0xdf
}};
static const struct tool_pin air_factory_probe = {7352, {
    0x24, 0x20, 0x74, 0xe4, 0x0e, 0x30, 0x52, 0x8e, 0x42, 0x10, 0x9d, 0xad, 0x1a, 0xff, 0xb8, 0x63, 0xab, 0x9d, 0xa9, 0x9a, 0xd4, 0x29, 0xde, 0x71, 0x59, 0xf4, 0x40, 0xbb, 0x38, 0xf3, 0xbc, 0x0e
}};
static const struct tool_pin air_versioned_probe = {7384, {
    0xab, 0x20, 0xd6, 0xf9, 0x97, 0x85, 0x02, 0xb2, 0x7f, 0x04, 0x74, 0x34, 0x86, 0x9c, 0xe5, 0x6b, 0x43, 0xe6, 0x5f, 0x0f, 0xb1, 0xbc, 0xbb, 0xa7, 0x69, 0x92, 0x4b, 0x12, 0x54, 0x00, 0x34, 0xd4
}};
static const struct tool_pin air_rounds_probe = {9624, {
    0xc0, 0xb1, 0x72, 0x78, 0x96, 0xa5, 0xdd, 0x23, 0x35, 0xdb, 0x52, 0xbe, 0x73, 0x74, 0xcc, 0x9f, 0x2b, 0x9a, 0x95, 0x93, 0xe1, 0x26, 0xa1, 0xb9, 0x3c, 0xf6, 0xce, 0x59, 0x3b, 0x54, 0x00, 0x08
}};
static const struct tool_pin air_borrow_probe = {10232, {
    0xf7, 0x45, 0x09, 0x50, 0x07, 0x0a, 0x27, 0x13, 0x1c, 0x47, 0xf6, 0x96, 0x14, 0x71, 0xcf, 0x1f, 0xfc, 0x9e, 0xba, 0x39, 0x4d, 0xb3, 0x84, 0xb1, 0x24, 0xd1, 0xda, 0x64, 0x71, 0x8e, 0xe5, 0x03
}};
static const struct tool_pin air_pipe_probe = {9288, {
    0x24, 0x60, 0x83, 0xd1, 0x96, 0xab, 0x6e, 0xae, 0x94, 0x1d, 0x50, 0xdd, 0xf8, 0xfc, 0xdb, 0xc6, 0x9f, 0x5b, 0x88, 0x54, 0x82, 0xfc, 0x5c, 0xa1, 0x93, 0x8e, 0xea, 0x1e, 0x40, 0xe6, 0x19, 0xf3
}};
static const struct tool_pin air_account_probe = {9416, {
    0x33, 0x28, 0xa5, 0xb9, 0x11, 0x13, 0x07, 0x84, 0x20, 0x5b, 0xc4, 0xee, 0xe3, 0x0b, 0xd1, 0x51, 0x20, 0x6c, 0x06, 0xf8, 0x0b, 0x6c, 0x63, 0x51, 0x85, 0xb6, 0x8e, 0xcd, 0xe9, 0xb4, 0xd6, 0x30
}};
static const struct tool_pin air_continuity_probe = {9656, {
    0xda, 0x23, 0xc9, 0x03, 0x13, 0xc2, 0x99, 0x16, 0xa7, 0xe6, 0x97, 0x8a, 0xd0, 0x76, 0x3a, 0x59, 0xd9, 0x3d, 0x17, 0x8d, 0x2a, 0x49, 0x52, 0x84, 0xdf, 0x76, 0x1d, 0x04, 0x81, 0x8c, 0x58, 0x24
}};
static const struct tool_pin air_app_build_probe = {9928, {
    0xb4, 0x32, 0xf5, 0xd6, 0x7b, 0x01, 0xe2, 0xb4, 0xb2, 0x10, 0x9a, 0xd3, 0xb0, 0x39, 0x6f, 0x79, 0xea, 0x77, 0x4b, 0x39, 0xfb, 0x6f, 0xe6, 0x18, 0xb0, 0xf5, 0x0e, 0xf2, 0x48, 0xb5, 0x0c, 0x9d
}};
static const struct tool_pin air_apps_view_probe = {10184, {
    0x03, 0x62, 0xdd, 0xd6, 0x15, 0x7a, 0x0a, 0xf1, 0xcf, 0x66, 0x7e, 0x78, 0xdf, 0x46, 0x4f, 0xf9, 0xa1, 0x3c, 0x25, 0x1c, 0xce, 0xdf, 0x70, 0x14, 0x49, 0x82, 0xd3, 0x25, 0x82, 0xe0, 0x9d, 0xa0
}};
static const struct tool_pin air_bound_factory_probe = {10376, {
    0x9e, 0xfd, 0x3a, 0x75, 0xe4, 0xb0, 0x43, 0xeb, 0x68, 0xba, 0x1f, 0xb9, 0xf0, 0xb1, 0x47, 0xfa, 0x6f, 0x1a, 0x7e, 0xe5, 0x89, 0xa5, 0x57, 0xf6, 0xfe, 0xbe, 0xe1, 0xd8, 0xf5, 0xea, 0xd8, 0x26
}};
static const struct tool_pin air_split_probe = {11960, {
    0xed, 0x2d, 0x9c, 0xdb, 0xc7, 0x07, 0x26, 0xc5, 0x96, 0x1d, 0xe4, 0x66, 0x98, 0x2b, 0x99, 0x73, 0x76, 0x50, 0x19, 0x79, 0x7e, 0xa3, 0xf7, 0x18, 0x01, 0xd8, 0x32, 0x4e, 0xdc, 0x09, 0x65, 0x78
}};
static const struct tool_pin air_client017_probe = {11744, {
    0x79, 0xe7, 0x8c, 0xd3, 0x83, 0xbc, 0xe5, 0xcc, 0x80, 0x02, 0xe9, 0x86, 0x13, 0xc7, 0xde, 0xc0, 0x3e, 0x7f, 0x7a, 0x1e, 0xcc, 0x0c, 0x08, 0x86, 0x1b, 0x8c, 0x6c, 0xa3, 0x87, 0x1a, 0xc1, 0x17
}};
static const struct tool_pin air_paired_probe = {12192, {
    0x14, 0xe6, 0xcd, 0xe4, 0x3d, 0x90, 0x5f, 0x7e, 0xb0, 0xb2, 0x64, 0x88, 0xee, 0x97, 0x7e, 0xd8, 0x0e, 0xbe, 0xd4, 0x39, 0x76, 0x78, 0x08, 0xb9, 0x33, 0x78, 0x14, 0x23, 0x46, 0x4b, 0x3b, 0xb1
}};
static const struct tool_pin air_subscription_probe = {11712, {
    0x9f, 0x86, 0xd4, 0x9b, 0xfe, 0x41, 0xf9, 0x67, 0x75, 0x1a, 0x24, 0xe7, 0x01, 0xb9, 0xb2, 0xdd, 0x02, 0x22, 0x60, 0x4c, 0xd0, 0x78, 0x6b, 0x9f, 0x0a, 0x7c, 0x86, 0x8c, 0xab, 0xcd, 0xa3, 0x5f
}};
static const struct tool_pin play_sdk = {390376, {
    0x60, 0x10, 0xff, 0x50, 0x49, 0xf0, 0x15, 0x4a,
    0x27, 0x00, 0x92, 0xcb, 0x93, 0x72, 0x9f, 0x1f,
    0xc6, 0x91, 0xd2, 0x8e, 0x3b, 0x8a, 0x6f, 0x5f,
    0xc6, 0xf8, 0xfc, 0xcc, 0xfb, 0xd1, 0xe5, 0x08
}};

static int pinned(const struct tool_pin *pin, const void *bytes, size_t size) {
    if (!bytes || size != pin->size) return 0;
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    CC_SHA256(bytes, (CC_LONG)size, digest);
    return !memcmp(digest, pin->digest, sizeof digest);
}

#if IDECK_LAB_STEAM_RUNTIME_LAUNCHER
static const struct {
    const char *name;
    struct tool_pin pin;
} runtime_launcher_files[] = {
    {"steam-runtime-launcher-service", {199192, {
        0x5a, 0xc0, 0xd6, 0xb7, 0xee, 0x54, 0xa4, 0x4b,
        0x91, 0xbb, 0x75, 0x9e, 0xa1, 0x35, 0x52, 0xca,
        0xac, 0x97, 0xe0, 0x84, 0x87, 0x29, 0x69, 0xf3,
        0xab, 0x99, 0xb4, 0x7d, 0xab, 0x30, 0x7b, 0xa6
    }}},
    {"steam-runtime-launch-client", {164672, {
        0x50, 0xbe, 0x2d, 0x4c, 0xc4, 0xf7, 0xac, 0x17,
        0x1d, 0xe6, 0xfe, 0x2e, 0xc3, 0x45, 0x76, 0x4f,
        0x0e, 0x38, 0x0a, 0x21, 0x8a, 0xb9, 0xbe, 0x96,
        0xcc, 0x6f, 0x06, 0xbe, 0x54, 0x1b, 0xfb, 0x75
    }}},
};

static void *runtime_launcher_bytes[2];
static _Atomic unsigned runtime_launcher_state;

int ideck_runtime_launcher_configure(const void *service, size_t service_size,
                                     const void *client, size_t client_size) {
    if (!pinned(&runtime_launcher_files[0].pin, service, service_size) ||
        !pinned(&runtime_launcher_files[1].pin, client, client_size)) return _EINVAL;
    unsigned expected = 0;
    if (!atomic_compare_exchange_strong(&runtime_launcher_state, &expected, 1)) return _EBUSY;
    runtime_launcher_bytes[0] = malloc(service_size);
    runtime_launcher_bytes[1] = malloc(client_size);
    if (!runtime_launcher_bytes[0] || !runtime_launcher_bytes[1]) {
        for (unsigned i = 0; i < 2; i++) {
            free(runtime_launcher_bytes[i]);
            runtime_launcher_bytes[i] = NULL;
        }
        atomic_store(&runtime_launcher_state, 0);
        return _ENOMEM;
    }
    memcpy(runtime_launcher_bytes[0], service, service_size);
    memcpy(runtime_launcher_bytes[1], client, client_size);
    atomic_store_explicit(&runtime_launcher_state, 2, memory_order_release);
    return 0;
}

static int publish_runtime_launcher(void) {
    int error = directory(IDECK_RUNTIME_LAUNCHER_DIR, 1);
    if (error) return error;
    struct statbuf status;
    error = generic_statat(AT_PWD, IDECK_RUNTIME_LAUNCHER_DIR, &status, false);
    if (error) return error;
    if (status.uid || (status.mode & 0777) != 0700) return _EPERM;

    // Check the complete pair before writing either file. An exact existing
    // file can be reused, including a partial install interrupted previously.
    char target[2][128], stage[2][128];
    bool missing[2] = {false, false};
    for (unsigned i = 0; i < 2; i++) {
        const char *name = runtime_launcher_files[i].name;
        const size_t size = runtime_launcher_files[i].pin.size;
        snprintf(target[i], sizeof target[i], IDECK_RUNTIME_LAUNCHER_DIR "/%s", name);
        snprintf(stage[i], sizeof stage[i], IDECK_RUNTIME_LAUNCHER_DIR "/.%s.installing", name);
        error = generic_statat(AT_PWD, stage[i], &status, false);
        if (error != _ENOENT) return error ? error : _EEXIST;
        error = generic_statat(AT_PWD, target[i], &status, false);
        if (error == _ENOENT) missing[i] = true;
        else if (error) return error;
        else if (matches(target[i], runtime_launcher_bytes[i], size, 1)) return _EEXIST;
    }
    for (unsigned i = 0; i < 2; i++) {
        if (!missing[i]) continue;
        const size_t size = runtime_launcher_files[i].pin.size;
        int created = 0;
        error = write_new(stage[i], runtime_launcher_bytes[i], size, 1, &created);
        if (!error) error = matches(stage[i], runtime_launcher_bytes[i], size, 1);
        if (!error) error = generic_linkat(AT_PWD, stage[i], AT_PWD, target[i]);
        if (created) {
            int cleanup = generic_unlinkat(AT_PWD, stage[i]);
            if (!error) error = cleanup;
        }
        if (error) return error;
    }
    return 0;
}

int ideck_runtime_launcher_install(void) {
    if (!current || current->pid != 1) return _EBUSY;
    unsigned expected = 2;
    if (!atomic_compare_exchange_strong_explicit(&runtime_launcher_state, &expected, 3,
                                                  memory_order_acq_rel, memory_order_acquire)) return _EINVAL;
    int result = publish_runtime_launcher();
    for (unsigned i = 0; i < 2; i++) {
        free(runtime_launcher_bytes[i]);
        runtime_launcher_bytes[i] = NULL;
    }
    return result;
}
#endif

static const struct tool_pin *installed_tool(void) {
    const char *path = IDECK_COMPAT_TOOL_EXE;
    unsigned char payload[12288];
    struct statbuf info;
    if (generic_statat(AT_PWD, path, &info, false) || !S_ISREG(info.mode) ||
        !(info.mode & 0111) || info.nlink != 1 || info.size <= 0 ||
        (uint64_t)info.size > sizeof payload) return NULL;
    size_t size = (size_t)info.size;
    struct fd *fd = generic_open(path, O_RDONLY_ | O_NOFOLLOW_, 0);
    if (IS_ERR(fd)) return NULL;
    size_t offset = 0;
    while (offset < size) {
        ssize_t count = fd->ops->read(fd, payload + offset, size - offset);
        if (count <= 0 || (size_t)count > size - offset) break;
        offset += (size_t)count;
    }
    int closed = fd_close(fd);
    if (closed || offset != size) return NULL;
    const struct tool_pin *const known[] = {
        &legacy_lab_tool, &tool_v1, &tool_v2, &previous_play_probe, &play_probe, &subscribed_play_probe,
        &retained_sdk_play_probe, &air_query_probe, &air_dispatch_probe, &air_views_probe, &air_factory_probe, &air_versioned_probe, &air_rounds_probe, &air_borrow_probe, &air_pipe_probe, &air_account_probe, &air_continuity_probe, &air_app_build_probe, &air_apps_view_probe, &air_bound_factory_probe, &air_split_probe, &air_client017_probe, &air_paired_probe, &air_subscription_probe
    };
    for (unsigned index = 0; index < sizeof known / sizeof known[0]; index++)
        if (pinned(known[index], payload, size)) return known[index];
    return NULL;
}

static int upgrade_tool(const struct ideck_tool_payload *payload, int use_play_sdk, int *created) {
    const struct tool_pin *old = installed_tool();
    if (use_play_sdk) {
        const int upgrading_play_probe =
            (old == &air_views_probe &&
             pinned(&air_factory_probe, payload->executable, payload->executable_size)) ||
            (old == &air_factory_probe &&
             pinned(&air_versioned_probe, payload->executable, payload->executable_size)) ||
            (old == &air_versioned_probe &&
             pinned(&air_rounds_probe, payload->executable, payload->executable_size)) ||
            (old == &air_rounds_probe &&
             pinned(&air_borrow_probe, payload->executable, payload->executable_size)) ||
            (old == &air_paired_probe &&
             pinned(&air_subscription_probe, payload->executable, payload->executable_size)) ||
            (old == &air_client017_probe &&
             pinned(&air_paired_probe, payload->executable, payload->executable_size)) ||
            ((old == &air_bound_factory_probe || old == &air_split_probe) &&
             pinned(&air_client017_probe, payload->executable, payload->executable_size)) ||
            (old == &air_bound_factory_probe &&
             pinned(&air_split_probe, payload->executable, payload->executable_size)) ||
            (old == &air_apps_view_probe &&
             pinned(&air_bound_factory_probe, payload->executable, payload->executable_size)) ||
            (old == &air_app_build_probe &&
             pinned(&air_apps_view_probe, payload->executable, payload->executable_size)) ||
            (old == &air_continuity_probe &&
             pinned(&air_app_build_probe, payload->executable, payload->executable_size)) ||
            (old == &air_account_probe &&
             pinned(&air_continuity_probe, payload->executable, payload->executable_size)) ||
            (old == &air_pipe_probe &&
             pinned(&air_account_probe, payload->executable, payload->executable_size)) ||
            (old == &air_borrow_probe &&
             pinned(&air_pipe_probe, payload->executable, payload->executable_size)) ||
            (old == &air_dispatch_probe &&
             pinned(&air_views_probe, payload->executable, payload->executable_size)) ||
            (old == &air_query_probe &&
             pinned(&air_dispatch_probe, payload->executable, payload->executable_size)) ||
            (old == &retained_sdk_play_probe &&
             pinned(&air_query_probe, payload->executable, payload->executable_size)) ||
            (old == &play_probe &&
             pinned(&subscribed_play_probe, payload->executable, payload->executable_size)) ||
            ((old == &play_probe || old == &subscribed_play_probe) &&
             pinned(&retained_sdk_play_probe, payload->executable, payload->executable_size));
        if (old != &legacy_lab_tool && old != &tool_v1 && old != &tool_v2 &&
            old != &previous_play_probe && !upgrading_play_probe) return _EEXIST;
    } else {
        if ((old != &tool_v1 && old != &previous_play_probe && old != &play_probe &&
             old != &subscribed_play_probe && old != &retained_sdk_play_probe) ||
            !pinned(&tool_v2, payload->executable, payload->executable_size)) return _EEXIST;
    }

    const char *stage = IDECK_COMPAT_TOOL_DIR "/.ideck-madeira-appid-installing";
    int staged;
    int error = write_new(stage, payload->executable, payload->executable_size, 1, &staged);
    if (!error) error = matches(stage, payload->executable, payload->executable_size, 1);
    if (!error && installed_tool() != old) error = _EEXIST;
    if (!error) error = generic_renameat(AT_PWD, stage, AT_PWD, IDECK_COMPAT_TOOL_EXE);
    if (!error) *created = 1;
    else if (staged) (void)generic_unlinkat(AT_PWD, stage);
    return error;
}

static int install_tool(const struct ideck_tool_payload *p, int use_play_sdk, int *created) {
    if(created)*created=0;if(!created||!current||!valid(p))return -22;
    if(current->pid!=1)return -16;
    if (!use_play_sdk && (pinned(&air_subscription_probe, p->executable, p->executable_size) ||
                          pinned(&air_paired_probe, p->executable, p->executable_size) ||
                          pinned(&air_client017_probe, p->executable, p->executable_size) ||
                          pinned(&air_split_probe, p->executable, p->executable_size) ||
                          pinned(&air_bound_factory_probe, p->executable, p->executable_size) ||
                          pinned(&air_apps_view_probe, p->executable, p->executable_size) ||
                          pinned(&air_app_build_probe, p->executable, p->executable_size) ||
                          pinned(&air_continuity_probe, p->executable, p->executable_size) ||
                          pinned(&air_account_probe, p->executable, p->executable_size) ||
                          pinned(&air_pipe_probe, p->executable, p->executable_size) ||
                          pinned(&air_borrow_probe, p->executable, p->executable_size) ||
                          pinned(&air_rounds_probe, p->executable, p->executable_size) ||
                          pinned(&air_versioned_probe, p->executable, p->executable_size) ||
                          pinned(&air_factory_probe, p->executable, p->executable_size) ||
                          pinned(&air_views_probe, p->executable, p->executable_size) ||
                          pinned(&air_dispatch_probe, p->executable, p->executable_size) ||
                          pinned(&air_query_probe, p->executable, p->executable_size) ||
                          pinned(&play_probe, p->executable, p->executable_size) ||
                          pinned(&previous_play_probe, p->executable, p->executable_size) ||
                          pinned(&subscribed_play_probe, p->executable, p->executable_size) ||
                          pinned(&retained_sdk_play_probe, p->executable, p->executable_size))) return _EINVAL;
    int r=directory("/Steam",0);if(r<0)return r;
    r=directory("/Steam/compatibilitytools.d",1);if(r<0)return r;
    const void *data[]={p->executable,p->compatibility,p->manifest};
    size_t sizes[]={p->executable_size,p->compatibility_size,p->manifest_size};char path[256];
    struct statbuf st;r=generic_statat(AT_PWD,IDECK_COMPAT_TOOL_DIR,&st,false);
    if (!r) {
        if (!S_ISDIR(st.mode)) return -17;
        for (unsigned i = 1; i < 3; i++) {
            if (location(path, sizeof path, IDECK_COMPAT_TOOL_DIR, i) ||
                matches(path, data[i], sizes[i], 0)) return -17;
        }
        if (!matches(IDECK_COMPAT_TOOL_EXE, p->executable, p->executable_size, 1)) return 0;
        return upgrade_tool(p, use_play_sdk, created);
    }
    if(r!=-2)return r;
    r=generic_mkdirat(AT_PWD,IDECK_COMPAT_TOOL_STAGE,0700);if(r<0)return r; // Never remove a pre-existing stage.
    unsigned owned=0;
    for(unsigned i=0;i<3;i++){
        r=location(path,sizeof path,IDECK_COMPAT_TOOL_STAGE,i);if(r<0)break;
        int made=0;r=write_new(path,data[i],sizes[i],i==0,&made);if(made)owned|=1u<<i;
        if(!r)r=matches(path,data[i],sizes[i],i==0);if(r<0)break;
    }
    if(!r)r=generic_renameat(AT_PWD,IDECK_COMPAT_TOOL_STAGE,AT_PWD,IDECK_COMPAT_TOOL_DIR);
    if(!r){*created=1;return 0;}
    for(unsigned i=0;i<3;i++)if((owned&(1u<<i))&&!location(path,sizeof path,IDECK_COMPAT_TOOL_STAGE,i))generic_unlinkat(AT_PWD,path);
    generic_rmdirat(AT_PWD,IDECK_COMPAT_TOOL_STAGE);return r;
}


#if IDECK_LAB_STABLE_CHANNEL
#include "NativeKernelLog.h"
#if !IDECK_LAB_RETAINED_FRONTEND || !IDECK_LAB_NATIVE_LOG || !IDECK_LAB_COMPAT_TOOL
#error Stable channel control requires the retained Lab, native receipts and compatibility tool
#endif

// Restore the Lab overlay's missing channel selector once, in the guest VFS,
// before starting Steam. Never edit the updater manifests or change a selection.
// The pinned manifest is a scope check only. Steam still verifies its own files.
static int seed_stable_channel(int *published) {
    static const char manifest[] = "/Steam/package/steam_client_steamdeck_stable_linuxarm64.manifest";
    static const char installed[] = "/Steam/package/steam_client_steamdeck_stable_linuxarm64.installed";
    static const char target[] = "/Steam/package/beta";
    static const char stage[] = "/Steam/package/.ideck-lab-channel-stage";
    static const char stable[] = "steamdeck_stable\n";
    static const unsigned char pin[CC_SHA256_DIGEST_LENGTH] = {
        0xdd,0x8c,0x64,0x95,0xa4,0xdd,0x51,0x99,0x32,0xc3,0x09,0x3f,0x20,0x45,0x5e,0x1b,
        0x77,0xaf,0xbd,0xe7,0xa3,0x76,0x20,0x05,0xf2,0xcc,0x15,0xb4,0x4c,0x99,0x0d,0x57
    };
    *published = 0;
    if (!current || current->pid != 1) return _EBUSY;
    int err = directory("/Steam", 0);
    if (!err) err = directory("/Steam/package", 0);
    if (err) return err;
    struct statbuf st;
    err = generic_statat(AT_PWD, target, &st, false);
    if (!err) {
        if (!S_ISREG(st.mode)) return _EEXIST;
        // Preserve either spelling of the same selection, including no LF.
        return matches(target, stable, sizeof stable - 1, 0) &&
               matches(target, stable, sizeof stable - 2, 0) ? _EEXIST : 0;
    }
    if (err != _ENOENT) return err;
    err = generic_statat(AT_PWD, installed, &st, false);
    if (err) return err;
    if (!S_ISREG(st.mode) || st.size <= 0) return _ESTALE;
    err = generic_statat(AT_PWD, manifest, &st, false);
    if (err) return err;
    if (!S_ISREG(st.mode) || st.size != 12582) return _ESTALE;
    struct fd *fd = generic_open(manifest, O_RDONLY_ | O_NOFOLLOW_, 0);
    if (IS_ERR(fd)) return (int)PTR_ERR(fd);
    CC_SHA256_CTX ctx;
    CC_SHA256_Init(&ctx);
    unsigned char bytes[4096], digest[CC_SHA256_DIGEST_LENGTH];
    size_t left = (size_t)st.size;
    while (left) {
        size_t count = left < sizeof bytes ? left : sizeof bytes;
        ssize_t n = fd->ops->read(fd, bytes, count);
        if (n <= 0 || (size_t)n > count) break;
        CC_SHA256_Update(&ctx, bytes, (CC_LONG)n);
        left -= (size_t)n;
    }
    int complete = !left && fd->ops->read(fd, bytes, 1) == 0;
    int closed = fd_close(fd);
    CC_SHA256_Final(digest, &ctx);
    if (!complete || closed < 0 || memcmp(pin, digest, sizeof pin)) return _ESTALE;

    int made = 0;
    err = write_new(stage, stable, sizeof stable - 1, 0, &made);
    if (!err) err = matches(stage, stable, sizeof stable - 1, 0);
    if (!err) err = generic_linkat(AT_PWD, stage, AT_PWD, target);
    if (!err) *published = 1;
    if (made) {
        int removed = generic_unlinkat(AT_PWD, stage);
        if (!err) err = removed;
    }
    if (!err) err = matches(target, stable, sizeof stable - 1, 0);
    return err;
}
#endif

static int install_play_probe(const struct ideck_tool_payload *payload,
                                   const void *sdk, size_t sdk_size, int *created) {
    static const char sdk_path[] = "/ideck-diagnostics/play-sdk/libsteam_api.so";
    static const char stage[] = "/ideck-diagnostics/play-sdk/.libsteam_api.installing";
    if (created) *created = 0;
    if (!created || !current || !valid(payload) ||
        (!pinned(&air_subscription_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_paired_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_client017_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_split_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_bound_factory_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_apps_view_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_app_build_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_continuity_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_account_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_pipe_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_borrow_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_rounds_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_versioned_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_factory_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_views_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_dispatch_probe, payload->executable, payload->executable_size) &&
         !pinned(&air_query_probe, payload->executable, payload->executable_size) &&
         !pinned(&play_probe, payload->executable, payload->executable_size) &&
         !pinned(&subscribed_play_probe, payload->executable, payload->executable_size) &&
         !pinned(&retained_sdk_play_probe, payload->executable, payload->executable_size)) ||
        !pinned(&play_sdk, sdk, sdk_size)) return _EINVAL;
    if (current->pid != 1) return _EBUSY;
    int error = directory("/ideck-diagnostics", 1);
    if (!error) error = directory("/ideck-diagnostics/play-sdk", 1);
    if (error) return error;

    struct statbuf existing;
    error = generic_statat(AT_PWD, sdk_path, &existing, false);
    int published = 0;
    if (error == _ENOENT) {
        int staged;
        error = write_new(stage, sdk, sdk_size, 0, &staged);
        if (!error) error = matches(stage, sdk, sdk_size, 0);
        if (!error) {
            error = generic_linkat(AT_PWD, stage, AT_PWD, sdk_path);
            published = !error;
        }
        if (staged) {
            int cleanup = generic_unlinkat(AT_PWD, stage);
            if (!error) error = cleanup;
        }
    } else if (!error) {
        error = matches(sdk_path, sdk, sdk_size, 0);
    }
    if (!error) error = install_tool(payload, 1, created);
    if (error && published && !matches(sdk_path, sdk, sdk_size, 0))
        (void)generic_unlinkat(AT_PWD, sdk_path);
#if IDECK_LAB_STABLE_CHANNEL
    if (!error) {
        int published = 0;
        error = seed_stable_channel(&published);
        char line[112];
        snprintf(line, sizeof line, "IDECK_LAB_CHANNEL_V1 error=%d published=%d", error, published);
        ideck_native_log_line(line);
    }
#endif
    return error;
}

int ideck_tool_install(const struct ideck_tool_payload *payload, int *created) {
    if (payload && (payload->play_sdk || payload->play_sdk_size))
        return install_play_probe(payload, payload->play_sdk, payload->play_sdk_size, created);
    return install_tool(payload, 0, created);
}
