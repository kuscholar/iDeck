/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "PlayFactoryMethod.h"
/* Build only the three known input shapes of the owned probe. All
 * pointers remain PE-local. No general Wine dispatcher is registered. */
static bool lab_factory_inputs(const WCHAR *appid) {
    static struct ideck_factory_inputs f;
    if (f.thread) return false;
    __builtin_memcpy(f.name,"SteamClient023",sizeof f.name);
    f.next=IDECK_OPEN;
    f.rc=-1;
    f.thread=GetCurrentThreadId();
    for (unsigned i=0;i<sizeof f.app;i++) {
        if (appid[i]>127) return false;
        f.app[i]=(char)appid[i];
    }
    uint64_t init[4]={(uintptr_t)f.temp,(uintptr_t)f.app,0,0};
    ((unsigned char *)init)[25]=1;
    uint64_t lookup[3]={0,(uintptr_t)f.name,(uintptr_t)&f.rc};
    uint64_t create[2]={(uintptr_t)&f,0};
    return ideck_factory_method(&f,GetCurrentThreadId(),IDECK_INIT_CODE,init,26,exchange) &&
           ideck_factory_method(&f,GetCurrentThreadId(),IDECK_FACTORY_CODE,lookup,24,exchange) &&
           ideck_factory_method(&f,GetCurrentThreadId(),IDECK_PIPE_CODE,create,12,exchange);
}
