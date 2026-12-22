/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_PLAY_FACTORY_METHOD_H
#define IDECK_PLAY_FACTORY_METHOD_H
#include <stddef.h>
#include "PlayPipe.h"
#ifndef IDECK_LAB_FACTORY_CALLS
#error Only the split, owned Play probe uses this input codec
#endif
/* Packed Wine x64 input blocks. Only the original caller owns and
 * supplies storage. No pointer from a block is ever dereferenced.
 * These calls observe acceptance. They do not return an artificial
 * client, Steam pipe, user or success code to any game. */
struct ideck_factory_inputs {
    char temp[4096];
    char app[8];
    char name[15];
    int32_t rc;
    uint32_t thread;
    unsigned next;
};
enum { IDECK_INIT_CODE=0, IDECK_FACTORY_CODE=4, IDECK_PIPE_CODE=3457 };
static inline uint64_t input_word(const unsigned char *src) {
    uint64_t v;
    __builtin_memcpy(&v,src,sizeof v);
    return v;
}
static inline __attribute__((always_inline)) bool ideck_factory_method(struct ideck_factory_inputs *f,uint32_t thread,
        unsigned code,const void *args,size_t size,
        unsigned (*exchange)(unsigned,uint32_t *)) {
    if (!f || !thread || f->thread!=thread || !args || !exchange) return false;
    const unsigned char *b=args;
    unsigned step=f->next;
    f->next=0;
    if (step==IDECK_OPEN) {
        static const char app[]="2949320";
        if (code!=IDECK_INIT_CODE || size!=26 || input_word(b)!=(uintptr_t)f->temp ||
            input_word(b+8)!=(uintptr_t)f->app || b[16] || input_word(b+17) || b[25]!=1)
            return false;
        for (size_t i=0;i<sizeof app;i++) if (app[i]!=f->app[i]) return false;
    } else if (step==IDECK_FACTORY) {
        static const char client[]="SteamClient023";
        if (code!=IDECK_FACTORY_CODE || size!=24 || input_word(b) ||
            input_word(b+8)!=(uintptr_t)f->name || input_word(b+16)!=(uintptr_t)&f->rc)
            return false;
        for (size_t i=0;i<sizeof client;i++) if (client[i]!=f->name[i]) return false;
    } else if (step==IDECK_CREATE) {
        if (code!=IDECK_PIPE_CODE || size!=12 || input_word(b)!=(uintptr_t)f ||
            b[8] || b[9] || b[10] || b[11]) return false;
    } else return false;
    uint32_t value=0;
    if (exchange(step,&value) || value!=2949320 || f->thread!=thread || f->next) return false;
    if (step<IDECK_CREATE) f->next=step+1;
    return true;
}
#endif
