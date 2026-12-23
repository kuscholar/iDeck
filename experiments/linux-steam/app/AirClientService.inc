/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Native half of the private Wine client. The Linux owner reads and
 * writes only the original descriptor, with a bounded message count.
 * Never wait with the descriptor lock held. */
#include <time.h>
#ifndef IDECK_LAB_FACTORY_CALLS
#error The native client needs the factory protocol
#endif
int ideck_air_client_step(unsigned step, uint32_t *value) {
    struct ideck_play_query request={1,step,round_kind(step),2949320};
    if (!value || !round_request(&request,step) || !ideck_wine_client_caller()) return 0;
    pthread_mutex_lock(&air.lock);
    struct transaction *owner=air.owner;
#ifdef IDECK_LAB_APPS_SESSION
    unsigned seq=air.step;
    if (!owner || air.phase!=AIR_CLAIMED || !session_allowed(seq,step)) {
#else
    unsigned seq=step;
    if (!owner || air.phase!=AIR_CLAIMED || air.step!=seq) {
#endif
        pthread_mutex_unlock(&air.lock);
        return 0;
    }
#ifdef IDECK_LAB_APPS_SESSION
    request.sequence=seq;
#endif
    air.message=request;
    air.phase=AIR_SENT;
    pthread_mutex_unlock(&air.lock);

    /* Bounded by the Linux owner's independent 120-second lifetime.
     * Use a local deadline as well, including time spent off CPU. */
    struct timespec start, now;
    int started=!clock_gettime(CLOCK_MONOTONIC,&start);
    for (unsigned poll=0;poll<501;poll++) {
        int active=started && poll<500 && !clock_gettime(CLOCK_MONOTONIC,&now) &&
            (now.tv_sec-start.tv_sec)*1000000000LL+now.tv_nsec-start.tv_nsec<5000000000LL &&
            ideck_wine_client_caller();
        pthread_mutex_lock(&air.lock);
        if (owner!=air.owner || air.phase>=AIR_DONE) {
            pthread_mutex_unlock(&air.lock);
            return 0;
        }
        if (!active || air.step!=seq ||
            (air.phase!=AIR_SENT && air.phase!=AIR_READ && air.phase!=AIR_ACK)) {
            air.phase=AIR_DONE;
            pthread_mutex_unlock(&air.lock);
            return 0;
        }
        if (air.phase==AIR_ACK) {
#ifdef IDECK_LAB_APPS_SESSION
            int ok=session_reply(&air.message,seq,step,true);
#else
            int ok=round_success(&air.message,step);
#endif
            if (ok) *value=air.message.appid;
            if (ok && step!=IDECK_CLOSE) {
                ++air.step;
                air.phase=AIR_CLAIMED;
            } else air.phase=AIR_DELIVERED;
            pthread_mutex_unlock(&air.lock);
            return ok;
        }
        pthread_mutex_unlock(&air.lock);
        const struct timespec interval={0,10000000};
        nanosleep(&interval,NULL);
    }
    return 0;
}
