/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "ToolInstall.h"
#include "kernel/calls.h"
#include "kernel/task.h"
#include "fs/fd.h"
#include "fs/path.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#if IDECK_LAB_OWNED_HTTP
#include <stdatomic.h>
#include <stdlib.h>
#include "LabOwnedHTTP.h"
#include <CommonCrypto/CommonDigest.h>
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

int ideck_tool_install(const struct ideck_tool_payload *p,int *created) {
    if(created)*created=0;if(!created||!current||!valid(p))return -22;
    if(current->pid!=1)return -16;
    int r=directory("/Steam",0);if(r<0)return r;
    r=directory("/Steam/compatibilitytools.d",1);if(r<0)return r;
    const void *data[]={p->executable,p->compatibility,p->manifest};
    size_t sizes[]={p->executable_size,p->compatibility_size,p->manifest_size};char path[256];
    struct statbuf st;r=generic_statat(AT_PWD,IDECK_COMPAT_TOOL_DIR,&st,false);
    if(!r){if(!S_ISDIR(st.mode))return -17;
        for(unsigned i=0;i<3;i++){if(location(path,sizeof path,IDECK_COMPAT_TOOL_DIR,i)||matches(path,data[i],sizes[i],i==0))return -17;}return 0;}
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
