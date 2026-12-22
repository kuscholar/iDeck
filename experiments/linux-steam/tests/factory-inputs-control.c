/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "PlayFactoryMethod.h"

static unsigned sends,fault;
static unsigned transfer(unsigned step,uint32_t *out) {
    ++sends;
    assert(step>=1 && step<=3);
    *out=fault==2 ? 1 : 2949320;
    return fault==1;
}

int main(void) {
    static const unsigned codes[]={0,4,3457};
    static const size_t lengths[]={26,24,12};
    struct ideck_factory_inputs f={.name="SteamClient023",.app="2949320",.thread=7};
    unsigned corrupt=0;
    for (unsigned i=0;i<3;i++) {
        unsigned char unaligned[28]={0},*args=unaligned+1;
        uint64_t fields[][4]={{(uintptr_t)f.temp,(uintptr_t)f.app,0,0},
                               {0,(uintptr_t)f.name,(uintptr_t)&f.rc,0},
                               {(uintptr_t)&f,0,0,0}};
        size_t n=lengths[i];
        unsigned code=codes[i];
        memcpy(args,fields[i],n);
        if (!i) args[25]=1;
        sends=0;
        for (size_t j=0;j<n;j++) {
            f.next=i+1;
            args[j]^=1;
            assert(!ideck_factory_method(&f,7,code,args,n,transfer));
            args[j]^=1;
            assert(!f.next && !sends);
            ++corrupt;
        }
        for (unsigned j=0;j<6556;j++) if (j!=code) {
            f.next=i+1;
            assert(!ideck_factory_method(&f,7,j,args,n,transfer));
        }
        f.next=i+1;
        assert(!ideck_factory_method(&f,7,code,args,n-1,transfer));
        f.next=i+1;
        assert(!ideck_factory_method(&f,7,code,args,n+1,transfer));
        f.next=i+1;
        assert(!ideck_factory_method(&f,8,code,args,n,transfer));
        assert(!ideck_factory_method(&f,7,code,NULL,n,transfer));
        assert(!ideck_factory_method(&f,7,code,args,n,NULL));
        if (i<2) {
            char *s=i ? f.name : f.app;
            const size_t len=i ? sizeof f.name : sizeof f.app;
            for (size_t j=0;j<len;j++) {
                f.next=i+1;
                s[j]^=1;
                assert(!ideck_factory_method(&f,7,code,args,n,transfer));
                s[j]^=1;
            }
        }
        assert(!sends);
        for (fault=0;fault<3;fault++) {
            f.next=i+1;
            assert(ideck_factory_method(&f,7,code,args,n,transfer)==(!fault));
            assert(f.next==(!fault && i<2 ? i+2 : 0));
            assert(!ideck_factory_method(&f,7,code,args,n,transfer));
            assert(sends==fault+1);
        }
    }
    assert(corrupt==62);
    for (unsigned i=1;i<=6;i++) {
        struct ideck_play_query q={1,i,round_kind(i),2949320};
        assert(round_request(&q,i));
        for (unsigned j=1;j<=6;j++) if(i!=j) assert(!round_request(&q,j));
        for (unsigned j=0x41;j<=0x47;j++) {
            q.kind=(j<<24)|0x515149;
            assert(!round_request(&q,i));
            q.kind+=0x10000;
            assert(!round_reply(&q,i));
        }
    }
    puts("62 byte mutations, 23 string mutations, 19665 other codes and stale frames refused");
}
