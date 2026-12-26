/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md
 * Synthetic replies only. No live device lookup. */
#include <assert.h>
#include <stdio.h>
#include "rsd_local_port.c"
static void update(struct local_records *r, unsigned index, int add) {
    browse(NULL,add?kDNSServiceFlagsAdd:0,index,0,"fixture","_example._tcp","local.",r);
}
int main(void) {
    const unsigned loop=if_nametoindex("lo0");
    assert(loop);
    struct local_records r={0};
    update(&r,loop,1);
    assert(r.count==1);
    update(&r,loop,1);
    assert(r.count==1);
    update(&r,kDNSServiceInterfaceIndexLocalOnly,1);
    assert(r.count==2);
    update(&r,loop,0);
    assert(r.count==1&&r.items[0].index==kDNSServiceInterfaceIndexLocalOnly);
    update(&r,kDNSServiceInterfaceIndexUnicast,1);
    update(&r,kDNSServiceInterfaceIndexP2P,1);
    assert(r.filtered&&r.count==1);
    struct port_reply good={0},bad={0},denied={0};
    resolved(NULL,0,loop,0,NULL,NULL,htons(55001),0,NULL,&good);
    assert(good.done&&!good.status&&good.port==55001);
    resolved(NULL,0,kDNSServiceInterfaceIndexUnicast,0,NULL,NULL,htons(55001),0,NULL,&bad);
    assert(bad.done&&bad.status==IDECK_RSD_INVALID_REPLY&&!bad.port);
    resolved(NULL,0,loop,kDNSServiceErr_NoAuth,NULL,NULL,htons(55001),0,NULL,&denied);
    assert(denied.done&&denied.status==kDNSServiceErr_NoAuth&&!denied.port);
    puts("PASS local interface, duplicate, removal, restricted scope and error");
}
