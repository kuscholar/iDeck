
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>


typedef uint32_t ULONG, NTSTATUS;
typedef uint64_t SIZE_T, ULONG_PTR;
typedef uint16_t WCHAR;
typedef struct { struct { WCHAR *Buffer; uint16_t Length; } ImagePathName, CommandLine; } RTL_USER_PROCESS_PARAMETERS;
typedef struct { RTL_USER_PROCESS_PARAMETERS *ProcessParameters; } PEB;
struct file_view { uint64_t base, size; unsigned protect,ios_flags; };
#define STATUS_NO_MEMORY UINT32_C(0xc0000017)
/* Only the nine game slots. They have the same addresses as the full
 * fifteen-table layout tested in check-cef64-twelve-transfer.py. */
#define SLOTS 23
struct ideck_cef64_slot { uint64_t base,size; };
static struct ideck_cef64_slot slots[SLOTS];
static struct file_view views[SLOTS];
static unsigned claims, live, fail_create;
static RTL_USER_PROCESS_PARAMETERS pp;
static PEB peb={&pp};
static int ios_cef64_owned_layout(void){return 1;}
static int madeira_cef64_standalone_layout(void){return 1;}
static PEB other={&pp}, *now=&peb;static PEB *ios_jit_current_peb(void){return now;}
static int madeira_cef64_hold_get(unsigned n,uint64_t *b,uint64_t *z){
 assert(n<23);if(n>=SLOTS)return 0;*b=slots[n].base;*z=slots[n].size;return 1;
}
static int madeira_cef64_hold_claim(unsigned n){
 assert(n<SLOTS);unsigned bit=1u<<n;if(claims&bit)return 0;claims|=bit;return 1;
}
static void madeira_cef64_hold_unclaim(unsigned n){
 assert(n<SLOTS && (claims&(1u<<n)));claims&=~(1u<<n);
}

static struct file_view medviews[130];
static int overlap;
static int find_view_range(void *base,SIZE_T size) {
 uint64_t b=(uintptr_t)base;
 if(overlap)return 1;
 for(int i=0;i<130;i++){
   struct file_view v=medviews[i];
   if(v.size && b<v.base+v.size && v.base<b+size)return 1;
 }
 return 0;
}
static NTSTATUS create_view(struct file_view **out,void *base,SIZE_T size,unsigned protect) {
 if(fail_create)return STATUS_NO_MEMORY;
 assert((protect==3 || protect==35 || (size==0x1ffff000 && !protect)) && !find_view_range(base,size));
 unsigned i=(size==0x4810000); if(size < 0x2000000 || size == 0x1ffff000){i=2;while(i<130 && medviews[i].size)i++;assert(i<130);}
 assert(!medviews[i].size);
 medviews[i]=(struct file_view){(uintptr_t)base,size,protect,0};
 *out=&medviews[i];return 0;
}
static void reset(void){
    static WCHAR path[]=u"steamwebhelper.exe";
    pp.ImagePathName.Buffer=path;
    pp.ImagePathName.Length=sizeof(path)-2;
    claims=live=fail_create=0;
    memset(views,0,sizeof(views));
    for(unsigned i=14;i<23;i++) {
        slots[i].size=0x20000000;
        slots[i].base=UINT64_C(0x7660000000)+(22-i)*slots[i].size;
    }
}
typedef uint64_t mach_vm_address_t;
typedef int kern_return_t;
static unsigned blocked;
#define mach_vm_map(...) blocked

#include <pthread.h>
#define IDECK_GAME_LIFETIME 1
#include "cef64_game_reserve.h"
struct ideck_lifetime { void *peb; unsigned index,invalid,stopped; };
static struct ideck_lifetime tasks[6];
struct ideck_ticket {struct file_view *view;struct ideck_lifetime *life;unsigned generation;};
static pthread_mutex_t lifetime_lock=PTHREAD_MUTEX_INITIALIZER;
static struct ideck_lifetime *lifetime_lookup(void *p) {
 for (int i=0;i<6;i++) if(tasks[i].peb==p)return tasks+i;
 return NULL;
}
static struct file_view *find_view(void *p,size_t n){
 for(int i=0;i<130;i++)
  if(medviews[i].base==(uintptr_t)p&&medviews[i].size==n)return medviews+i;
 return NULL;
}
static unsigned bits,freed;
#define get_page_vprot(x) bits
#define VPROT_READ 1
#define VPROT_WRITE 2
#define VPROT_COMMITTED 32
#define is_view_valloc(x) 1
static int free_pages(struct file_view *,char *,size_t);
#include "ideck_bank.h"
static int free_pages(struct file_view *v,char *b,size_t n){
 assert(v && v->size==n && (uintptr_t)b==v->base && (n==0x1ffff000||n==0xfd0000));
 ++freed;ideck_game_forget(v);v->size=0;return 0;
}
#define SMALL() ideck_try_heap_region(&v,0,0xfd0000,0x2000,4,3,0,0,0,0)
#define LARGE() ios_game_reserve_tail(&v,0,0x1ffff000,0x2000,1,0,0x7400000000,0x7800000000,0,0,STATUS_NO_MEMORY)


#ifdef TEST_STACK
#define host_page_size 16384
#define IOS_STACKQ_N 8
#define IOS_VIEW_QUARANTINED 4
static struct { void *base;size_t size; } ios_stackq[IOS_STACKQ_N];
#define PROT_READ 1
#define PROT_WRITE 2
#define PROT_NONE 0
static int mode=1;
static int check_protect(void *addr,size_t n,int prot){
 if (n==0x100000) {
   assert((prot==3 || !prot) && !((uintptr_t)addr%0x100000));
   return prot==3 && mode==3;
 }
 if (prot==3) {
   assert(n==4194304-32768 && ((uintptr_t)addr%4194304)==32768);
   return mode==3;
 }
 assert(prot==0 && n==4194304 && !((uintptr_t)addr%4194304));return 0;
}
#define mprotect check_protect
#define ios_sc2_none_only(x,y) (mode==2 ? -1 : 1)
#include "ideck_stack_bank.h"
#define STACK() ideck_stack_place(&v,0x400000,0,0)
int main(void){
 reset();struct file_view *v=NULL;
 assert(!STACK());
 const char *name="C:/steamapps/common/Crab Game/Crab Game.exe";
 WCHAR path[128]={0};for(unsigned i=0;name[i];i++)path[i]=name[i];
 pp.ImagePathName.Buffer=path;pp.ImagePathName.Length=2*strlen(name);
 assert(!STACK());
 for (int i=17;i<=22;i++) ios_game_slot_owner[i]=now;
 assert(!STACK());
 ideck_medium_slot=14;claims=1u<<14;
 assert(!ideck_stack_place(&v,0x200000,0,0));
 assert(!ideck_stack_place(&v,0x400000,0,0x100000000));
 assert(!ideck_stack_place(&v,0x400000,123,0));
 overlap=1;assert(!STACK()&&!ideck_stack_slot);overlap=0;
 claims|=1u<<15;
 mode=2;assert(!STACK()&&ideck_stack_slot==16);
 mode=3;assert(!STACK());mode=1;
 fail_create=1;assert(!STACK());fail_create=0;
 assert(STACK()&&v->base==ideck_stack_base+3*IDECK_GAME_STACK_BYTES);
 uintptr_t first=v->base;
 for(int i=0;i<5;i++){
  v->ios_flags=IOS_VIEW_QUARANTINED;
  ios_stackq[i].base=(void *)first;
  assert(!ideck_stack_deleting(v));
  ios_stackq[i].base=0;
  assert(ideck_stack_deleting(v)==first);
  ideck_stack_forget(v);v->size=0;
  ideck_stack_return(first);ideck_stack_return(first);
  assert(STACK()&&v->base==first);
 }
 v->ios_flags=1;assert(!ideck_stack_deleting(v));
 ideck_stack_forget(v);v->size=0;
 assert(STACK()&&v->base==first+IDECK_GAME_STACK_BYTES);
 first=v->base;ideck_stack_forget(v);v->size=0;
 blocked=1;ideck_stack_return(first);blocked=0;
 assert(STACK()&&v->base==first+IDECK_GAME_STACK_BYTES);
 first=v->base;ideck_stack_forget(v);v->size=0;overlap=1;ideck_stack_return(first);overlap=0;
 assert(!ideck_stack_place(&v,0x100000,0,0));
 assert(!ideck_stack_place(&v,0x100000,0x100000000,1));
 #define NATIVE() ideck_stack_place(&v,0x100000,0x100000000,0)
 assert(NATIVE() && v->base==ideck_stack_base+0x1ff00000);
 struct file_view *top=v;
 assert(NATIVE() && v->base==ideck_stack_base+0x1fe00000);
 uintptr_t upper=ideck_stack_deleting(top);
 assert(upper==top->base);
 ideck_stack_forget(top);top->size=0;ideck_stack_return(upper);
 assert(NATIVE() && v->base==upper);
 top=v;
 for(unsigned j=6;j<127;j++)assert(STACK()&&v->base==ideck_stack_base+j*IDECK_GAME_STACK_BYTES);
 assert(!STACK());
 uintptr_t lower=ideck_stack_base+0x1fe00000;
 for(unsigned i=0;i<130;i++)if(medviews[i].base==lower && medviews[i].size){
    assert(ideck_stack_deleting(medviews+i)==lower);
    ideck_stack_forget(medviews+i);medviews[i].size=0;ideck_stack_return(lower);
 }
 assert(!STACK());
 assert(ideck_stack_deleting(top)==upper);
 ideck_stack_forget(top);top->size=0;ideck_stack_return(upper);
 puts("PASS support stacks from high end, exact release, no overlap with guarded user stacks");
 for(unsigned j=127;j<128;j++)assert(STACK()&&v->base==ideck_stack_base+j*IDECK_GAME_STACK_BYTES);
 assert(!STACK());
 puts("PASS 5 queue vetoes followed by 5 post-eviction reuses, native two-page exclusion, ownership, low/high, foreign slots, holes, RW and view failures, quarantine, saturation");
}

#else
int main(void){
 reset();struct file_view *v;
 PEB actors[6];
 const char *name="C:/steamapps/common/Crab Game/Crab Game.exe";
 WCHAR path[128]={0};for (unsigned i=0;name[i];i++)path[i]=name[i];
 pp.ImagePathName.Buffer=path;pp.ImagePathName.Length=2*strlen(name);
 for(unsigned r=0;r<6;r++){
   actors[r].ProcessParameters=&pp;
   now=&actors[r];tasks[r].peb=now;tasks[r].index=r+1;
   assert(!LARGE());
   if (r>0){
     struct ideck_lifetime *old=&tasks[r-1];
     struct ideck_lifetime copy=*old;
     assert(!ideck_release_bank(&copy));
     bits=4;assert(!ideck_release_bank(old));bits=0;
     overlap=1;assert(!ideck_release_bank(old));overlap=0;
     ++old->index;assert(!ideck_release_bank(old));--old->index;
     blocked=r==5;
     assert(ideck_release_bank(old)==1 && freed==r+(r-1)*10);
     bits=4;assert(!ideck_release_heap(old));bits=0;
     ++old->index;assert(!ideck_release_heap(old));--old->index;
     assert(ideck_release_heap(old)==(blocked?0:10));
     assert(!ideck_release_heap(old));
     assert(!ideck_release_bank(old));
     if (blocked) {assert(__builtin_popcount(claims)==3);break;}
     assert(__builtin_popcount(claims)==2);
   }
   struct file_view *livebig[6];
   for(int i=1;i<6;i++){ assert(!LARGE());livebig[i]=v; }
   for(int h=0;h<10;h++)assert(SMALL());assert(ideck_medium_cursor==0x8000000+10*0xfd0000);
   for(int i=1;i<6;i++){
      v=livebig[i];void *ptr=(void *)(uintptr_t)v->base;
      ideck_game_forget(v);v->size=0;
      ios_game_rehold_locked(ptr,0,0x1ffff000,0x8000,0);
   }

 }
 puts("PASS ten reused exact heaps per round and retired exact bank lease, 5 starts, generation, executable, overlap, conflicting hold and duplicate release");
}

#endif
