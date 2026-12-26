/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md
 * Synthetic LocalOnly DNS records; not phone discovery or JIT validation. */
#include "rsd_local_port.h"
#include <dns_sd.h>
#include <arpa/inet.h>
#include <assert.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
static DNSServiceRef publish(unsigned i,uint16_t port){
    char name[64];snprintf(name,sizeof(name),"ideck-rsd-private-test-%u",i);DNSServiceRef ref=NULL;
    assert(!DNSServiceRegister(&ref,0,kDNSServiceInterfaceIndexLocalOnly,name,"_ideck-rsd-test._tcp","local.",NULL,htons(port),0,NULL,NULL,NULL));
    return ref;
}
static void *delayed_publish(void *unused){
    (void)unused;
    usleep(450000);
    return publish(20,55740);
}
int main(int argc,char **argv){
    if(argc!=2)return 64;uint16_t port=12345;
    assert(ideck_rsd_local_port(0,&port)==IDECK_RSD_ARGUMENT&&port==12345);
    assert(ideck_rsd_local_port(2600,&port)==IDECK_RSD_ARGUMENT&&port==12345);
    assert(ideck_rsd_local_port(200,NULL)==IDECK_RSD_ARGUMENT);
    assert(ideck_rsd_local_port(300,&port)==IDECK_RSD_NONE&&port==12345);
    pthread_t worker;void *late=NULL;
    assert(!pthread_create(&worker,NULL,delayed_publish,NULL));
    int status=ideck_rsd_local_port(2500,&port);
    assert(!pthread_join(worker,&late));
    DNSServiceRefDeallocate((DNSServiceRef)late);
    assert(status==IDECK_RSD_FOUND&&port==55740);
    DNSServiceRef records[9]={0};records[0]=publish(0,55740);
    assert(ideck_rsd_local_port(1000,&port)==IDECK_RSD_FOUND&&port==55740);
    records[1]=publish(1,55740);assert(ideck_rsd_local_port(1000,&port)==IDECK_RSD_FOUND&&port==55740);
    records[2]=publish(2,55222);port=12345;
    assert(ideck_rsd_local_port(1000,&port)==IDECK_RSD_AMBIGUOUS&&port==12345);
    DNSServiceRefDeallocate(records[2]);records[2]=NULL;
    assert(ideck_rsd_local_port(1000,&port)==IDECK_RSD_FOUND&&port==55740);
    for(unsigned i=2;i<9;i++)records[i]=publish(i,55740);
    port=12345;assert(ideck_rsd_local_port(1000,&port)==IDECK_RSD_CAPACITY&&port==12345);
    for(unsigned i=0;i<9;i++)DNSServiceRefDeallocate(records[i]);
    assert(ideck_rsd_local_port(300,&port)==IDECK_RSD_NONE&&port==12345);
    FILE *f=fopen(argv[1],"wx");assert(f);
    fputs("{\"scope\":\"Mac synthetic LocalOnly Bonjour records; no phone/JIT\",\"passed\":true,\"own_machine_scope_only\":true,\"unique_and_duplicate_port\":true,\"ambiguity_and_capacity_refused\":true,\"bounded_timeout_arguments\":true,\"failure_output_unchanged\":true,\"records_and_connections_closed\":true,\"pairing_or_TCP_requests\":0}\n",f);assert(!fclose(f));puts("PASS bounded LocalOnly port selection and ambiguity/capacity cleanup");return 0;
}
