/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md
 * Own bounded discovery, not copied from upstream StikJIT. */
#include "rsd_local_port.h"
#include <dns_sd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <poll.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#ifndef IDECK_RSD_SERVICE_TYPE
#define IDECK_RSD_SERVICE_TYPE "_remotepairing._tcp"
#endif
#define MAX_RECORDS 8u
struct registration {char name[256];uint32_t index;};
struct local_records {struct registration items[MAX_RECORDS];unsigned count,capacity,filtered;int status;};
struct port_reply {unsigned done;int status;uint16_t port;};
// Both queries below use LocalOnly. The callback index describes the
// registration, which may be advertised on a local interface (dns_sd.h).
// Never feed it back as the scope of a new query.
static int local_registration(uint32_t index){
    if(index==kDNSServiceInterfaceIndexLocalOnly||index==kDNSServiceInterfaceIndexAny)return 1;
    if(index>=kDNSServiceInterfaceIndexP2P)return 0;
    char interface_name[IF_NAMESIZE];
    return if_indextoname(index,interface_name)!=NULL;
}
static uint64_t milliseconds(void){
    struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return 0;
    return (uint64_t)t.tv_sec*1000+(unsigned)t.tv_nsec/1000000;
}
static int process_until(DNSServiceRef ref,uint64_t deadline,unsigned *done){
    int fd=DNSServiceRefSockFD(ref);if(fd<0)return -1;
    for(;;){
        if(done&&*done)return 0;
        uint64_t now=milliseconds();if(!now)return -1;if(now>=deadline)return 0;
        unsigned left=(unsigned)(deadline-now);if(left>50)left=50;
        struct pollfd p={fd,POLLIN,0};int ready=poll(&p,1,(int)left);
        if(ready<0){if(errno==EINTR)continue;return -1;}
        if(!ready)continue;
        if((p.revents&(POLLERR|POLLHUP|POLLNVAL))||!(p.revents&POLLIN))return IDECK_RSD_ERROR;
        DNSServiceErrorType error=DNSServiceProcessResult(ref);
        if(error)return error;
    }
}
static void browse(DNSServiceRef ref,DNSServiceFlags flags,uint32_t index,DNSServiceErrorType error,
                   const char *name,const char *type,const char *domain,void *raw){
    (void)ref;(void)type;(void)domain;struct local_records *r=raw;
    if(r->status)return;
    if(error){r->status=error;return;}
    if(!local_registration(index)){
        if(flags&kDNSServiceFlagsAdd)r->filtered=1;
        return;
    }
    unsigned i=0;for(;i<r->count;i++)
        if(r->items[i].index==index&&!strcmp(name,r->items[i].name))break;
    if(!(flags&kDNSServiceFlagsAdd)){
        if(i<r->count){
            if(i+1<r->count)memmove(&r->items[i],&r->items[i+1],(r->count-i-1)*sizeof(r->items[0]));
            r->count--;
        }
        return;
    }
    if(i<r->count)return;
    size_t bytes=strnlen(name,sizeof(r->items[0].name));
    if(!bytes||bytes==sizeof(r->items[0].name)){r->status=IDECK_RSD_INVALID_REPLY;return;}
    if(r->count==MAX_RECORDS){r->capacity=1;return;}
    r->items[r->count].index=index;
    memcpy(r->items[r->count++].name,name,bytes+1);
}
static void resolved(DNSServiceRef ref,DNSServiceFlags flags,uint32_t index,DNSServiceErrorType error,
                     const char *full,const char *host,uint16_t network_port,uint16_t txt_bytes,
                     const unsigned char *txt,void *raw){
    (void)ref;(void)flags;(void)full;(void)host;(void)txt_bytes;(void)txt;
    struct port_reply *r=raw;r->done=1;
    uint16_t port=ntohs(network_port);
    if(error){r->status=error;return;}
    if(!local_registration(index)||port<1024){r->status=IDECK_RSD_INVALID_REPLY;return;}
    r->port=port;
}
int ideck_rsd_local_port(unsigned timeout_ms,uint16_t *port){
    if(!port||timeout_ms<100||timeout_ms>2500)return IDECK_RSD_ARGUMENT;
    uint64_t now=milliseconds();if(!now)return IDECK_RSD_ERROR;
    uint64_t deadline=now+timeout_ms;
    struct local_records records={0};DNSServiceRef ref=NULL;
    DNSServiceErrorType error=DNSServiceBrowse(&ref,0,kDNSServiceInterfaceIndexLocalOnly,IDECK_RSD_SERVICE_TYPE,"local.",browse,&records);
    if(error)return error;
    // Leave the final fifth for resolution. Never extend the shared deadline.
    uint64_t collect=now+(timeout_ms<400?timeout_ms/2:timeout_ms*4/5);
    int status=process_until(ref,collect,NULL);DNSServiceRefDeallocate(ref);
    if(records.status)return records.status;
    if(status)return status;
    if(records.capacity)return IDECK_RSD_CAPACITY;
    if(!records.count)return records.filtered?IDECK_RSD_SCOPE_FILTERED:IDECK_RSD_NONE;
    uint16_t selected=0;
    for(unsigned i=0;i<records.count;i++){
        struct port_reply reply={0};ref=NULL;
        error=DNSServiceResolve(&ref,0,kDNSServiceInterfaceIndexLocalOnly,records.items[i].name,IDECK_RSD_SERVICE_TYPE,"local.",resolved,&reply);
        if(error)return error;
        status=process_until(ref,deadline,&reply.done);DNSServiceRefDeallocate(ref);
        // Do not select a partial subset if a sibling record could not resolve.
        if(reply.status)return reply.status;
        if(status)return status;
        if(!reply.done)return IDECK_RSD_RESOLVE_TIMEOUT;
        if(selected&&selected!=reply.port)return IDECK_RSD_AMBIGUOUS;
        selected=reply.port;
    }
    *port=selected;return IDECK_RSD_FOUND;
}
