/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only, link the actual initial-thread owner and the native gate. */
#include "WineInitialJoin.h"
#include "AirPlayQuery.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
extern int32_t (*const ideck_wine_round_table[4096])(void *);
extern int ideck_wine_round_caller(void);
static const char token[]="aaaaaaaa-bbbb-cccc-dddd-000000000001";
static int storage=1,live=1,service;
static const char *dir;
static int mismatch;
int ideck_title_storage_active(void){return storage;}
int ideck_air_live(void){return live;}
int ideck_air_round_service(const char *p,unsigned step) {
    assert(!strcmp(p,dir) && step==(unsigned)service/2+1);
    return (service++)%2;
}
static void *wrong(void *unused) {
    (void)unused;
    assert(!ideck_wine_round_caller() && ideck_wine_round_table[0](NULL)<0);
    return NULL;
}
static void *initial(void *unused) {
    (void)unused;
    if (mismatch) return wrong(NULL);
    assert(ideck_wine_round_caller());
    pthread_t other;
    assert(!pthread_create(&other,NULL,wrong,NULL) && !pthread_join(other,NULL));
    assert(ideck_wine_round_table[0]((void*)1)<0 && ideck_wine_round_table[1](NULL)<0);
    storage=0;assert(ideck_wine_round_table[0](NULL)<0);storage=1;
    live=0;assert(ideck_wine_round_table[0](NULL)<0);live=1;
    assert(!chmod(dir,0755));assert(ideck_wine_round_table[0](NULL)<0);assert(!chmod(dir,0700));
    assert(!service);
    for (unsigned i=0;i<4;i++) {
        assert(ideck_wine_round_table[i](NULL)==0x103);
        assert(!ideck_wine_round_table[i](NULL));
        assert(ideck_wine_round_table[i](NULL)<0);
    }
    assert(!ideck_wine_round_caller());
    return NULL;
}
int main(int argc,char **argv) {
    assert(argc==3);
    dir=argv[1]; mismatch=atoi(argv[2]);
    assert(!ideck_wine_round_prepare(dir,"wrong"));
    assert(ideck_wine_round_prepare(dir,token) && !ideck_wine_round_prepare(dir,token));
    wrong(NULL);
    struct ideck_wine_report_identity report;
    assert(!ideck_lab_wine_report_identity(&report,1,token));
    if(mismatch) report.report_token[1]='b';
    pthread_t thread;
    assert(!ideck_lab_wine_initial_create(&thread,NULL,initial,NULL,&report));
    struct ideck_wine_initial_snapshot s;
    for(int i=0;i<500;i++){
        assert(!ideck_lab_wine_initial_snapshot(&s));
        if(s.initial_joined)break;
        usleep(10000);
    }
    assert(s.initial_joined && !s.observer_error);
    wrong(NULL);
    assert(ideck_wine_round_counter(0)==(mismatch?0u:4u));
    assert(service==(mismatch?0:8));
    puts(mismatch?"refused mismatched attempt":"initial thread, no arguments, four steps, rejected replay and foreign thread");
}
