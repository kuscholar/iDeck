/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#if IDECK_LAB_PLAY_ROUNDS && defined(IDECK_LAB_WINE_ROUND_TABLE)
int ideck_air_round_service(const char *path,unsigned step) {
    pthread_mutex_lock(&air.lock);
    int ok=air.owner && step>=1 && step<=IDECK_ROUNDS && step==air.step &&
        air.phase>=AIR_CLAIMED && air.phase<=AIR_ACK;
    pthread_mutex_unlock(&air.lock);
    if (!ok || ideck_air_exchange(path)<0) return -1;
    pthread_mutex_lock(&air.lock);
    int rc=!air.owner || air.phase>=AIR_DONE ? -1 :
        (air.phase==AIR_DELIVERED || air.step==step+1) ? 1 : 0;
    pthread_mutex_unlock(&air.lock);
    return rc;
}
#endif
