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
static struct file_view mock[12], thread_buffers[16];
#define TEST_BUFFERS 0x7510010000ULL
#define TEST_STRIDE 0x1000000
static unsigned buffer_mask;
static unsigned pagebits[12],freed;
#define VPROT_READ 1
#define VPROT_WRITE 2
#define VPROT_COMMITTED 32
static struct file_view *find_view(void *p,size_t n){
 if ((uintptr_t)p>=TEST_BUFFERS) {
  unsigned index=((uintptr_t)p-TEST_BUFFERS)/TEST_STRIDE;
  assert(index<16);
  return thread_buffers+index;
 }
 unsigned i=((uintptr_t)p-0x7500000000ULL)>>22;
 assert(i<12);return &mock[i];
}
static int is_view_valloc(struct file_view *v){return 1;}
static unsigned get_page_vprot(void *b){
 if ((uintptr_t)b>=TEST_BUFFERS) {
  unsigned i=((uintptr_t)b-TEST_BUFFERS)/TEST_STRIDE;
  uintptr_t off=((uintptr_t)b-TEST_BUFFERS)%TEST_STRIDE;
  if (i==5 && off==0x3000) return 4; /* executable page */
  if (i==6 && !off) return 35; /* damaged guard */
  if (i==7 && off==0x801000) return 35;
  return thread_buffers[i].size==0x802000 && (!off || off==0x801000) ? 0 : 35;
 }
 return pagebits[((uintptr_t)b-0x7500000000ULL)>>22];}
static int free_pages(struct file_view *v,char *b,size_t n){
 if ((uintptr_t)b>=TEST_BUFFERS) {
  unsigned i=((uintptr_t)b-TEST_BUFFERS)/TEST_STRIDE;
  assert(i<3 && v==thread_buffers+i && n==v->size && v->base==b);
  assert(!(buffer_mask&(1u<<i)));
  buffer_mask|=1u<<i;
  return 0;
 }
 assert(v==mock && v->base==b && n==0x400000);
 assert(!freed++);return 0;
}
#include "ideck_spans.h"
static void register_spans(void *owner) {
 assert(!ideck_buffer_at(IDECK_GAME_LO-1) && !ideck_buffer_at(IDECK_GAME_END));
 assert(!ideck_buffer_at(TEST_BUFFERS+4096));
 for(unsigned i=0;i<16;++i) {
  struct file_view *v=thread_buffers+i;
  int stack=i!=1 && i!=2;
  v->base=(void *)(TEST_BUFFERS+i*TEST_STRIDE);
  v->size=stack?IDECK_RETURN_STACK:i*IDECK_BUFFER_UNIT;
  v->protect=stack?0:35;
  ideck_record_buffer(v,owner,IDECK_GAME_LO,IDECK_GAME_END-1-(i==11),
                      i==12?0x400000:0,stack?0x2000:0x3000,stack?1:4,i==13,v->protect);
  struct ideck_buffer_ticket *b=ideck_buffer_at((uintptr_t)v->base);
  if (i>=11 && i<=13) assert(!b->ticket.view);
  else assert(b->ticket.view==v);
  if (i==3) ideck_forget(v);
  if (i==4) v->size-=4096;
  if (i==8) b->ticket.generation++;
  if (i==9) v->ios_flags=1;
  if (i==10) b->ticket.view=thread_buffers;
  if (i==14) v->protect=35;
  if (i==15) b->ticket.life=NULL;
 }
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
 assert(!buffer_mask);
 busy=0;
 for(int i=0;i<100&&!freed;i++){usleep(2000);ideck_retire_previous(current);}
 assert(freed==1 && buffer_mask==7);
 ideck_retire_previous(current);assert(freed==1);
 ideck_guest_boundary(actor,0,0);assert(lifetimes[0].invalid && lifetimes[0].retired && !lifetimes[0].threads[1]);
 check_churn();
 puts("PASS exact guarded stacks and caches, guard damage, alignment, owner, generation and page checks");
 puts("PASS private span generation, release once, registry veto, split, page, ownership and extent checks");
 puts("PASS live worker veto, joined and dead ports, active process veto, count mismatch, bad exit, reused owner");
}
