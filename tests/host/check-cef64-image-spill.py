#!/usr/bin/env python3
"""Compile production fallback policy and native integration with mock map_view.

No actual game/Metal/device mapping is claimed by this host contract test.
"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / 'build/ntdll-unix/virtual_ios.c').read_text()
signature = 'static NTSTATUS ios_cef64_image_spill_map('
start = source.index(signature)
wrapper = source[start:source.index('\n}', start) + 2]
call = 'status = ios_cef64_image_spill_map(&view, image_info, size, limit_low, limit_high, alloc_type, status, main_image ? nt_name : NULL);'
assert source.count(call) == 1
site = source[source.index(call) - 110:source.index(call) + len(call)]
assert 'if (status == STATUS_NO_MEMORY)' in site
assert source.index(call) < source.index('status = map_image_into_view( view, nt_name')
for forbidden in ('mprotect(', 'munmap(', 'mach_vm_', 'hold_claim(', 'hold_unclaim(', 'map_fixed_area('):
    assert forbidden not in wrapper

harness = r'''
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "cef64_image_spill.h"
#include <cef64_layout_probe.h>
typedef uint16_t WCHAR;
typedef size_t SIZE_T;
typedef uintptr_t ULONG_PTR;
typedef uint32_t ULONG, NTSTATUS;
#define STATUS_NO_MEMORY UINT32_C(0xc0000017)
#define MEM_TOP_DOWN 0x100000
#define SEC_IMAGE 0x1000000
#define SEC_FILE 0x800000
#define VPROT_COMMITTED 0x20
#define VPROT_READ 1
#define VPROT_EXEC 4
#define VPROT_WRITECOPY 8
struct file_view { void *base; };
struct pe_image_info { uint16_t machine,image_charact; uint32_t image_flags; unsigned wine_builtin,is_hybrid,contains_code,dll_charact; };
#define IMAGE_FILE_DLL 0x2000
#define IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE 0x40
static int standalone=1;
static int madeira_cef64_standalone_layout(void){return standalone;}
typedef struct { WCHAR *Buffer; uint16_t Length; } UNICODE_STRING;
typedef struct { UNICODE_STRING ImagePathName; } RTL_USER_PROCESS_PARAMETERS;
typedef struct { RTL_USER_PROCESS_PARAMETERS *ProcessParameters; } PEB;
static RTL_USER_PROCESS_PARAMETERS pp;
static PEB peb={&pp},*current=&peb;
static int owned=1,extra=0,calls,occupied;
static NTSTATUS map_status;
static SIZE_T primary_gap;
static struct cef64_image_interval holds[23];
static PEB *ios_jit_current_peb(void){return current;}
static int ios_cef64_owned_layout(void){return owned;}
static int madeira_cef64_hold_get(unsigned i,uint64_t *b,uint64_t *n) {
 if(i==23)return extra;
 assert(i<23);*b=holds[i].base;*n=holds[i].size;return *n!=0;
}
static NTSTATUS map_view(struct file_view **view,void *base,SIZE_T size,
 unsigned alloc,unsigned vprot,ULONG_PTR low,ULONG_PTR high,SIZE_T align) {
 static struct file_view result;
 assert(base==NULL && alloc==MEM_TOP_DOWN && !align);
 assert(vprot==(SEC_IMAGE|SEC_FILE|VPROT_COMMITTED|VPROT_READ|VPROT_EXEC|VPROT_WRITECOPY));
 int tail=low==UINT64_C(0x77e0000000) && high==UINT64_C(0x77fffeffff);
 assert((low==UINT64_C(0x7160000000) && high==UINT64_C(0x717ffeffff)) || (tail && calls==1));
 assert(size>0 && size<=0x4000000);
 calls++;if(map_status)return map_status;
 if(occupied||(!tail && primary_gap && size>primary_gap))return STATUS_NO_MEMORY;
 result.base=(void *)(uintptr_t)((high-size+1)&~UINT64_C(0xffff));
 assert((uintptr_t)result.base>=low && (uintptr_t)result.base+size-1<=high);
 *view=&result;return 0;
}
static int quiet(int fd,const char *fmt,...){(void)fd;(void)fmt;return 0;}
#define dprintf quiet
'''

# Compile the separate one-way, non-executable native placement path.
# The ordinary spill mapper above still has no right to claim a hold.
start = source.index('static NTSTATUS ideck_game_image_view(')
bank = source[start:source.index('\n}', start) + 2]
assert 'hold_unclaim' not in bank and 'munmap(' not in bank and 'PROT_EXEC | PROT_WRITE' not in bank
assert 'if (status == STATUS_NO_MEMORY && !main_image)\n        status = ideck_game_image_view(' in source
bank_mock = r'''
#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
static int game, busy, conflict, denied, fail_create, claims, grants, revoked;
static int ios_map_resource_view;
static int ios_wow_base(void){return 0;}
static int ios_x64_image_nocopy_enabled(void){return 1;}
static int ios_crab_game_owner(void){return game;}
static int ios_crab_assembly_data(const UNICODE_STRING *n,size_t s){return n && s==0x223d000;}
static int ios_crab_player_data(const UNICODE_STRING *n,size_t s){return n && s==0x1bc2000;}
static int ios_crab_client_data(const UNICODE_STRING *n,size_t s){return n && s==0x18ba000;}
static int madeira_cef64_hold_claim(unsigned i){assert(i==16);claims++;return !busy;}
static int find_view_range(void *p,size_t n){
 assert((uintptr_t)p>=0x7720000000 && (uintptr_t)p+n<=0x7740000000);
 return conflict;
}
static uintptr_t next=0x7720000000;
static int mprotect(void *addr,size_t span,int prot){
 if(!prot){assert((uintptr_t)addr+span==next);revoked++;return 0;}
 assert(prot==(PROT_READ|PROT_WRITE) && !((uintptr_t)addr&65535) && !(span&65535));
 assert((uintptr_t)addr==next && next+span<=0x7740000000);
 next+=span;grants++;return denied;
}
static NTSTATUS create_view(struct file_view **v,void *addr,size_t n,unsigned prot){
 static struct file_view result;
 assert((uintptr_t)addr+n<=next && next-((uintptr_t)addr+n)<65536);
 assert(prot==(SEC_IMAGE|SEC_FILE|VPROT_COMMITTED|VPROT_READ|VPROT_EXEC|VPROT_WRITECOPY));
 if(fail_create)return STATUS_NO_MEMORY;
 result.base=addr;*v=&result;return 0;
}
'''
tests = r'''
static void owner(const char *s) {
 static WCHAR path[1024];size_t n=strlen(s);assert(n<1024);
 for(size_t i=0;i<n;i++)path[i]=(unsigned char)s[i];
 pp.ImagePathName.Buffer=path;pp.ImagePathName.Length=(uint16_t)(2*n);
}
static void setup(void) {
 memset(holds,0,sizeof(holds));
 holds[0]=(struct cef64_image_interval){UINT64_C(0x7100000000),0x40000000};
 holds[1]=(struct cef64_image_interval){UINT64_C(0x717fff0000),0x40010000};
 holds[2]=(struct cef64_image_interval){UINT64_C(0x7200000000),UINT64_C(0x200000000)};
 holds[3]=(struct cef64_image_interval){UINT64_C(0x7500000000),UINT64_C(0x260000000)};
 holds[8]=(struct cef64_image_interval){UINT64_C(0x7140000000),0x20000000};
 holds[16]=(struct cef64_image_interval){UINT64_C(0x7760000000),0x20000000};
 owner("C:\\Program Files\\Steam\\steamapps\\common\\Hot Roads\\hr.exe");
 setenv("MADEIRA_CEF64_IMAGE_SPILL","1",1);setenv("MADEIRA_CEF64_SOURCE_LAYOUT","1",1);
 current=&peb;peb.ProcessParameters=&pp;owned=1;extra=0;calls=0;occupied=0;map_status=0;
}
static int range(uint32_t status,uint16_t machine,uint16_t chars,uint32_t flags,
 uint64_t size,uint64_t low,uint64_t high,uint32_t alloc,uint64_t *a,uint64_t *b) {
 return cef64_image_spill_range("1","1",1,1,0,status,machine,chars,flags,size,low,high,alloc,holds,a,b);
}
int main(void) {
 setup();uint64_t low=1,high=2;
 assert(range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0x10000,0,0,&low,&high));
 assert(low==UINT64_C(0x7160000000)&&high==UINT64_C(0x717ffeffff));
 assert(range(STATUS_NO_MEMORY,0x8664,0x2000,4,0x549000,0,0,0,&low,&high));
 assert(range(STATUS_NO_MEMORY,0xaa64,0x2000,4,0x4000000,0,0,MEM_TOP_DOWN,&low,&high));
 assert(!range(0,0xa641,0x2000,4,0x477000,0,0,0,&low,&high));
 assert(!range(0xc0000018,0xa641,0x2000,4,0x477000,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0x14c,0x2000,4,0x477000,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2001,4,0x477000,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0,4,0x477000,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,0,0x477000,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x4000001,0,0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0,UINT64_C(0x717fffffff),0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,UINT64_C(0x7160000001),0,0,&low,&high));
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0,0,0x4000,&low,&high));
 /* Every native interval is checked; future/corrupt/compact layouts fail closed. */
 for(unsigned i=0;i<23;i++) {
  setup();holds[i]=(struct cef64_image_interval){UINT64_C(0x7161000000),0x10000};
  low=123;high=456;assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0,0,0,&low,&high));
  assert(low==123&&high==456);
 }
 setup();holds[16]=(struct cef64_image_interval){UINT64_MAX-4096,8192};
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0,0,0,&low,&high));
 setup();holds[0].base=UINT64_C(0x7140000000);holds[1].base=UINT64_C(0x70ffff0000);
 assert(!range(STATUS_NO_MEMORY,0xa641,0x2000,4,0x477000,0,0,0,&low,&high));
 setup();struct pe_image_info image={0xa641,0x2000,4,0,0,0,0};struct file_view *view=NULL;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==0);
 assert(view&&calls==1);calls=0;
 const char *bad[]={"","0","true","11"};
 for(unsigned i=0;i<4;i++) {
  setenv("MADEIRA_CEF64_IMAGE_SPILL",bad[i],1);
  assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 }
 unsetenv("MADEIRA_CEF64_IMAGE_SPILL");
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 assert(calls==0);setup();owned=0;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 owned=1;extra=1;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 extra=0;current=NULL;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 current=&peb;
 const char *not_games[]={"C:\\Steam\\steam.exe","C:\\Steam\\bin\\steamwebhelper.exe", "C:\\notsteamapps\\common\\hr.exe", "C:\\steamapps\\common", "C:\\steamapps\\common\\"};
 for(unsigned i=0;i<sizeof(not_games)/sizeof(*not_games);i++){
  owner(not_games[i]);assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 }
 assert(calls==0);owner("C:/STEAMAPPS/COMMON/Hot Roads/hr.exe");
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==0&&calls==1);
 occupied=1;assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 occupied=0;map_status=0xc0000018;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 calls=0;
 assert(ios_cef64_image_spill_map(&view,&image,0x477000,0,0,0,0xc0000018,NULL)==0xc0000018&&calls==0);
 /* 753 launch 3. The primary window's biggest gap was smaller than UnityPlayer. */
 setup(); image.machine=0x8664;
 struct ideck_cef64_slot layout[23];
 ideck_cef64_fill_tail_fifteen_slots(layout);
 for(unsigned i=0;i<23;i++)
   holds[i]=(struct cef64_image_interval){layout[i].base,layout[i].size};
 struct pe_image_info dll={.machine=0x8664,.image_charact=0x2000,.image_flags=4};
 #define BANK(n) ideck_game_image_view(&view,&dll,&pp.ImagePathName,n,0,0,0)
 assert(BANK(0x223d000)==STATUS_NO_MEMORY);
 game=1;dll.is_hybrid=1;assert(BANK(0x223d000)==STATUS_NO_MEMORY);
 dll.is_hybrid=0;dll.image_charact|=1;assert(BANK(0x223d000)==STATUS_NO_MEMORY);
 dll.image_charact=0x2000;assert(BANK(0x980000)==STATUS_NO_MEMORY);
 assert(ideck_game_image_view(&view,&dll,&pp.ImagePathName,0x223d000,0,1,0)==STATUS_NO_MEMORY);
 holds[16].base++;assert(BANK(0x223d000)==STATUS_NO_MEMORY);holds[16].base--;
 struct cef64_image_interval old=holds[15];holds[15]=holds[16];
 assert(BANK(0x223d000)==STATUS_NO_MEMORY);holds[15]=old;
 conflict=1;assert(BANK(0x223d000)==STATUS_NO_MEMORY && !claims);conflict=0;
 busy=1;assert(BANK(0x223d000)==STATUS_NO_MEMORY && !grants);busy=0;
 for(unsigned j=0;j<5;j++){
   assert(!BANK(0x1bc2000));assert(!BANK(0x223d000));assert(!BANK(0x18ba000));
 }
 assert(grants==15 && claims==2);
 conflict=1;assert(BANK(0x18ba000)==STATUS_NO_MEMORY && grants==15);conflict=0;
 denied=1;assert(BANK(0x18ba000)==STATUS_NO_MEMORY);denied=0;
 fail_create=1;assert(BANK(0x18ba000)==STATUS_NO_MEMORY && revoked==1);fail_create=0;
 assert(BANK(0x223d000)==STATUS_NO_MEMORY && grants==17 && claims==2);
 #undef BANK
 primary_gap=0x1424000;
 assert(!ios_cef64_image_spill_map(&view,&image,0x1bc2000,0,0,0,STATUS_NO_MEMORY,NULL) && calls==2);
 assert((uintptr_t)view->base==UINT64_C(0x77fe420000));
 calls=0;
 assert(!ios_cef64_image_spill_map(&view,&image,0x130000,0,0,0,STATUS_NO_MEMORY,NULL) && calls==1);
 calls=0;occupied=1;
 assert(ios_cef64_image_spill_map(&view,&image,0x1bc2000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY && calls==2);
 calls=0;occupied=0;map_status=0xc0000018;
 assert(ios_cef64_image_spill_map(&view,&image,0x1bc2000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY && calls==1);
 calls=0;map_status=0;image.machine=0xa641;
 assert(ios_cef64_image_spill_map(&view,&image,0x1bc2000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY && calls==1);
 for(unsigned i=0;i<23;i++) {
   struct cef64_image_interval original=holds[i];
   holds[i]=(struct cef64_image_interval){UINT64_C(0x77fffe0000),0x10000};
   assert(!cef64_image_tail_range(holds,&low,&high));
   holds[i].size=0;
   assert(!cef64_image_tail_range(holds,&low,&high));
   holds[i]=original;
 }
 setup();current=&peb;primary_gap=0;extra=0;map_status=0;occupied=0;calls=0;
 owner("C:/Program Files/Steam/SteamApps/Common/Crab Game/Crab Game.exe");
 UNICODE_STRING main_name=pp.ImagePathName;
 image=(struct pe_image_info){0x8664,0x22,4,0,0,1,0x8160};
 current=NULL; /* the launcher PEB is not evidence of image identity */
 #define MAIN_MAP(n) ios_cef64_image_spill_map(&view,&image,n,0,0,0,STATUS_NO_MEMORY,&main_name)
 assert(!MAIN_MAP(0xa5000)&&calls==1);
 assert(MAIN_MAP(0xa4000)==STATUS_NO_MEMORY);
 assert(ios_cef64_image_spill_map(&view,&image,0xa5000,0,0,0,STATUS_NO_MEMORY,NULL)==STATUS_NO_MEMORY);
 image.image_flags=0;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);image.image_flags=4;
 image.dll_charact=0;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);image.dll_charact=0x8160;
 image.image_charact=0x23;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);image.image_charact=0x22;
 image.is_hybrid=1;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);image.is_hybrid=0;
 standalone=0;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);standalone=1;
 main_name.Length--;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);main_name.Length++;
 main_name.Buffer[1]=0;assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY);
 owner("C:/Program Files/Steam/SteamApps/Common/OtherGame/Crab Game.exe");
 main_name=pp.ImagePathName;
 assert(MAIN_MAP(0xa5000)==STATUS_NO_MEMORY&&calls==1);
 #undef MAIN_MAP
 puts("PASS production 64-bit relocatable DLL and Crab Game main image spill: exact gates/layout, all 23 lease exclusions, caller constraints, overflow, ordinary/CEF/WoW refusals, mapper failure preservation (ASan/UBSan); no device claim");
}
'''

with tempfile.TemporaryDirectory() as directory:
    directory = Path(directory)
    layout = (root / 'build/diagnostics/cef64_layout_probe.h').read_text()
    geometry = layout[layout.index('struct ideck_cef64_slot'):layout.index('#ifndef IDECK_CEF64_TOUCH_PAGE')]
    (directory / 'cef64_layout_probe.h').write_text(geometry)
    c = directory / 'spill.c'
    c.write_text(harness + bank_mock + bank + wrapper + tests)
    subprocess.run(['clang', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined',
                    '-isystem', str(directory), '-I', str(root / 'build/ntdll-unix'), str(c), '-o', str(directory / 'test')], check=True)
    subprocess.run([str(directory / 'test')], check=True)
