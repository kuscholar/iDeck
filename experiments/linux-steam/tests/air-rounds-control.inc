/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdio.h>
int main(int argc,char **argv) {
    assert(argc==2);
    struct transaction other={0},actual={1,1};
    assert(ideck_air_arm());
    air_bind(&actual,&match);
    assert(ideck_air_claim()==1);
    const char *req[]={"x64-query.bin","x64-stats.bin","x64-result.bin","x64-close.bin"};
    const char *res[]={"linux-reply.bin","linux-stats.bin","linux-result.bin","linux-close.bin"};
    unsigned types[]={IDECK_REPLY_VIEWS,IDECK_REPLY_EVENT,IDECK_REPLY_PLAYERS,IDECK_REPLY_CLOSE};
    int dir=open(argv[1],O_RDONLY|O_DIRECTORY|O_NOFOLLOW);
    assert(dir>=0);
    for (unsigned i=0;i<4;i++) {
        struct ideck_play_query q={1,i+1,round_kind(i+1),2949320}, copy={0};
        assert(ideck_air_exchange(argv[1])==0);
        int fd=openat(dir,req[i],O_CREAT|O_EXCL|O_WRONLY,0600);
        assert(fd>=0 && write(fd,&q,sizeof q)==sizeof q && !close(fd));
        assert(ideck_air_exchange(argv[1])==0 && air_io(&other,&copy,NULL)==0);
        assert(air_io(&actual,&copy,NULL)==sizeof copy && !memcmp(&copy,&q,sizeof q));
        assert(air_io(&actual,&copy,NULL)==_EAGAIN);
        struct ideck_play_query r={1,i+2,types[i],i==1 ? 1107 : i==2 ? 37:2949320};
        assert(air_io(&actual,NULL,&r)==_EINVAL);
        r.sequence--;
        assert(air_io(&actual,NULL,&r)==sizeof r && air_io(&actual,NULL,&r)==_EINVAL);
        assert(ideck_air_exchange(argv[1])==(i==3));
        fd=openat(dir,res[i],O_RDONLY|O_NOFOLLOW);
        assert(fd>=0 && read(fd,&copy,sizeof copy)==sizeof copy && !memcmp(&copy,&r,sizeof r) && !close(fd));
    }
    assert(!close(dir) && ideck_air_finish()==AIR_DELIVERED && !ideck_air_live());
    air_retire(&actual);
    assert(!ideck_air_arm() && ideck_air_exchange(argv[1])<0);
    puts("PASS one transaction, four file pairs, rejected stale and duplicate replies, terminal close");
}
