/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Lab only, appended to WineInitialJoin.c in the disposable source tree.
 * An ordinal has no arguments. The only payloads are the checked 24-byte
 * files in the already pinned private attempt directory. No guest address
 * is treated as a native buffer or an SDK handle. */
#include <limits.h>
#include <stdatomic.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "AirPlayQuery.h"
static struct {
    char token[37];
    char path[PATH_MAX];
    dev_t dev;
    ino_t ino;
    unsigned calls, completed, denied;
    int prepared, done;
} lab_calls;
extern int ideck_title_storage_active(void);
int ideck_wine_round_prepare(const char *path, const char *token) {
    struct ideck_wine_report_identity id;
    if (!path || !*path || !token || ideck_lab_wine_report_identity(&id,1,token) ||
        !ideck_title_storage_active() || !ideck_air_live()) return 0;
    const char *base=strrchr(path,'/');
    if (!base || strcmp(base+1,token) || strlen(path)>=sizeof lab_calls.path) return 0;
    struct stat st;
    if (lstat(path,&st) || !S_ISDIR(st.st_mode) || st.st_uid!=geteuid() || (st.st_mode&077)) return 0;
    pthread_mutex_lock(&lock);
    int ok=!lab_calls.prepared && !state.generation;
    if (ok) {
        memcpy(lab_calls.token,id.report_token,37);
        memcpy(lab_calls.path,path,strlen(path)+1);
        lab_calls.dev=st.st_dev;
        lab_calls.ino=st.st_ino;
        lab_calls.prepared=1;
    }
    pthread_mutex_unlock(&lock);
    return ok;
}
static int lab_caller_locked(void) {
    return lab_calls.prepared && !lab_calls.done && owner==getpid() &&
        state.phase==IDECK_WINE_INITIAL_ACTIVE && state.generation==1 &&
        state.initial_created && !state.initial_joined && !state.body_result_source &&
        pthread_equal(initial_thread,pthread_self()) && state.report.capture_sequence==1 &&
        !memcmp(state.report.report_token,lab_calls.token,sizeof lab_calls.token);
}
int ideck_wine_round_caller(void) {
    pthread_mutex_lock(&lock);
    int ok=lab_caller_locked();
    pthread_mutex_unlock(&lock);
    return ok && ideck_air_live() && ideck_title_storage_active();
}
#ifdef IDECK_LAB_CLIENT_UNIX
#include "WineClientUnix.inc"
#else
#ifdef IDECK_LAB_FACTORY_CALLS
#define LAB_LAST_STEP 6
#else
#define LAB_LAST_STEP 4
#endif
static int32_t lab_pump(unsigned step,void *args) {
    pthread_mutex_lock(&lock);
    int allowed=!args && lab_caller_locked() && step==lab_calls.completed+1 &&
        lab_calls.calls<2000;
    if (allowed) ++lab_calls.calls;
    else ++lab_calls.denied;
    pthread_mutex_unlock(&lock);
    if (!allowed) return (int32_t)0xc0000022;
    struct stat st;
    if (!ideck_title_storage_active() || !ideck_air_live() || lstat(lab_calls.path,&st) ||
        !S_ISDIR(st.st_mode) || st.st_dev!=lab_calls.dev || st.st_ino!=lab_calls.ino ||
        st.st_uid!=geteuid() || (st.st_mode&077)) return (int32_t)0xc0000022;
    int rc=ideck_air_round_service(lab_calls.path,step);
    pthread_mutex_lock(&lock);
    if (rc==1) {
        lab_calls.completed=step;
        lab_calls.done=step==LAB_LAST_STEP;
    } else if (rc<0) lab_calls.done=1;
    pthread_mutex_unlock(&lock);
    return rc<0 ? (int32_t)0xc0000001 : rc ? 0 : 0x103;
}
#define LAB_STEP(n) static int32_t lab_round_##n(void *args) {return lab_pump(n,args);}
LAB_STEP(1)
LAB_STEP(2)
LAB_STEP(3)
LAB_STEP(4)
#ifdef IDECK_LAB_FACTORY_CALLS
LAB_STEP(5)
LAB_STEP(6)
#endif
#undef LAB_STEP
/* Match the dispatcher's upper bound. All unused slots stay null. */
int32_t (*const ideck_wine_round_table[4096])(void *)={
    lab_round_1,lab_round_2,lab_round_3,lab_round_4,
#ifdef IDECK_LAB_FACTORY_CALLS
    lab_round_5,lab_round_6,
#endif
};
#endif
unsigned ideck_wine_round_counter(unsigned key) {
    pthread_mutex_lock(&lock);
    unsigned value=key==0 ? lab_calls.completed : key==1 ? lab_calls.calls : lab_calls.denied;
    pthread_mutex_unlock(&lock);
    return value;
}
