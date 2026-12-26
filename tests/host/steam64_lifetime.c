#include <mach/mach.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <errno.h>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>
static void *current;static int busy;
static int dead, ready, done;
static unsigned mask;
int ios_peb_is_dead(const void *p) {return p!=current && dead;}
static int ios_cef64_owned_layout(void){return 1;}
static int madeira_cef64_standalone_layout(void){return 1;}
static int ideck_registry_busy(const void *p){return busy;}
#include "ideck_lifetime.h"
struct file_view {void *base;size_t size;unsigned protect,ios_flags;};
static struct file_view mock[12];
static unsigned pagebits[12],freed;
#define VPROT_READ 1
#define VPROT_WRITE 2
#define VPROT_COMMITTED 32
static struct file_view *find_view(void *p,size_t n){
 unsigned i=((uintptr_t)p-0x7500000000ULL)>>22;
 assert(i<12);return &mock[i];
}
static int is_view_valloc(struct file_view *v){return 1;}
static unsigned get_page_vprot(void *b){return pagebits[((uintptr_t)b-0x7500000000ULL)>>22];}
static int free_pages(struct file_view *v,char *b,size_t n){
 assert(v==mock && v->base==b && n==0x400000);
 assert(!freed++);return 0;
}
#include "ideck_spans.h"
static void register_spans(void *owner) {
 for(unsigned i=0;i<12;++i){
  struct file_view *v=mock+i;
  v->base=(void *)(IDECK_GAME_LO+i*IDECK_GAME_SIZE);v->size=IDECK_GAME_SIZE;v->protect=3;
  ideck_record(v,owner,IDECK_GAME_LO,IDECK_GAME_END-1,IDECK_GAME_SIZE,i==6?0x3000:0x2000,4,i==7,3);
 }
 assert(!ideck_ticket_at(IDECK_GAME_LO-1) && !ideck_ticket_at(IDECK_GAME_LO+4096) && !ideck_ticket_at(IDECK_GAME_END));
 assert(ideck_ticket_at(IDECK_GAME_END-IDECK_GAME_SIZE)==&tickets[1407]);
 pagebits[0]=35;
 ideck_forget(mock+1);mock[2].size-=4096;mock[3].ios_flags=4;
 mock[4].protect=7;pagebits[5]=4;tickets[8].generation++;
 tickets[9].view=&mock[1];tickets[10].life=NULL;mock[11].base=NULL;
}
static void *worker(void *actor) {
 ideck_guest_boundary(actor,2,0);
 __atomic_add_fetch(&ready,1,__ATOMIC_RELEASE);
 while (!__atomic_load_n(&done,__ATOMIC_ACQUIRE)) usleep(500);
 assert(ideck_finished_worker(actor));
 pthread_exit(NULL);
 return 0;
}
static void *main_guest(void *actor){
 ideck_guest_boundary(actor,0,0);
 for(int i=0;i<2;i++) {
   pthread_t *t=((pthread_t *)actor)+i;
   ideck_guest_boundary(actor,1,0);
   assert(!pthread_create(t,0,worker,actor));
 }
 while (__atomic_load_n(&ready,__ATOMIC_ACQUIRE)!=2) usleep(500);
 ideck_retire_previous(actor);
 register_spans(actor);
 ideck_guest_boundary(actor,3,0);
 return 0;
}
static void *churn_worker(void *actor) {
 ideck_guest_boundary(actor,2,0);
 return NULL;
}
static void check_churn(void) {
 pthread_t worker;
 static int actor;
 ideck_guest_boundary(&actor,0,0);
 struct ideck_lifetime *l=lifetime_lookup(&actor);
 assert(l && l->entered==1);
 mach_port_t main_port=l->threads[0];
 /* One start still pending must survive compaction as a mismatch. */
 ideck_guest_boundary(&actor,1,0);
 for (unsigned i=0;i<IDECK_GAME_MAX_WORKERS+300;i++) {
  ideck_guest_boundary(&actor,1,0);
  assert(!pthread_create(&worker,NULL,churn_worker,&actor));
  assert(!pthread_join(worker,NULL));
 }
 assert(!l->invalid && l->expected==l->entered+1 && l->threads[0]==main_port);
 assert(ideck_ineligible(l,0,0,1)&8);
 assert(!pthread_create(&worker,NULL,churn_worker,&actor));
 assert(!pthread_join(worker,NULL));
 assert(!l->invalid && l->expected==l->entered && l->threads[0]==main_port);
 ideck_guest_boundary(&actor,3,0);
 assert(!l->entered);
 puts("PASS over 1300 sequential workers, pending start preserved, primary retained");
}
int main(void) {
 pthread_t main,children[2]; void *actor=children;
 assert(!pthread_create(&main,0,main_guest,actor));
 assert(!pthread_join(main,0));dead=1;
 current=&mask;
 ideck_guest_boundary(current,0,0);
 ideck_retire_previous(current);
 assert(!freed && lifetimes[0].expected==3 && lifetimes[0].entered==3);
 __atomic_store_n(&done,1,__ATOMIC_RELEASE);
 for(int i=0;i<2;i++) assert(!pthread_join(children[i],0));
 dead=0;ideck_retire_previous(current);assert(!freed);
 dead=1;lifetimes[0].expected++;ideck_retire_previous(current);assert(!freed);
 lifetimes[0].expected--;lifetimes[0].success=0;ideck_retire_previous(current);assert(!freed);
 lifetimes[0].success=1;busy=1;ideck_retire_previous(current);assert(!freed);
 busy=0;
 for(int i=0;i<100&&!freed;i++){usleep(2000);ideck_retire_previous(current);}
 assert(freed==1);
 ideck_retire_previous(current);assert(freed==1);
 ideck_guest_boundary(actor,0,0);assert(lifetimes[0].invalid && lifetimes[0].retired && !lifetimes[0].threads[1]);
 check_churn();
 puts("PASS private span generation, release once, registry veto, split, page, ownership and extent checks");
 puts("PASS live worker veto, joined and dead ports, active process veto, count mismatch, bad exit, reused owner");
}
