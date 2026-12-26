#!/usr/bin/env python3
"""Check the DXMT upload overlay on pinned sources, without modifying the submodule."""
from pathlib import Path
import os
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
src = Path(sys.argv[1]).resolve() if len(sys.argv) == 2 else root / "dxmt"
pin = "128b297c6e9a00014408dc68b4c2c2373b5813de"
patch = root / "build/dxmt-ios/texture-upload.patch"
paths = ("src/dxmt/dxmt_ring_bump_allocator.hpp", "src/dxmt/dxmt_resource_initializer.cpp",
         "src/d3d11/d3d11_texture_device.cpp")
def exercise():
    h='dxmt_ring_bump_allocator.hpp'
    for original in (True,False):
     s=(Path('originals' if original else 'dxmt/src/dxmt')/h).read_text()
     start=s.index('template <typename Allocator, size_t BlockSize =')
     body=s[start:s.index('\n};',s.index('  Allocator allocator_;',start))+3]
     impl=s[s.index('template <typename Allocator, size_t BlockSize, class mutex>'):s.rindex('} // namespace dxmt')]
     pre=r"""
    #include <cstdint>
    #include <mutex>
    #include <cstdio>
    #include <cassert>
    #include <algorithm>
    #include <queue>
    #define WARN(...)
    namespace dxmt {using mutex=std::mutex;}
    constexpr size_t kStagingBlockSize=64,kStagingBlockLifetime=32;
    static bool oversize;
    static size_t madeiraRingBlockSize(size_t size){return size;}
    static bool ringOversizeReuseEnabled(){return oversize;}
    static size_t align(size_t n,size_t a){return (n+a-1)&~(a-1);}
    struct Alloc {
     struct Block { unsigned id; };
     unsigned *n;
     Block allocate(size_t){unsigned i=++*n;return {i==1?0:i};}
    };
    """
     test=r"""
    int main(){
     for(bool use:{false,true})for(bool clean:{false,true})for(int size:{32,96}){
      oversize=use;
      unsigned n=0;
      RingBumpState<Alloc> q(Alloc{&n});
      assert(!q.allocate(1,0,size,4).first.id);
      q.mark_latest_failed();
      assert(q.allocate(2,0,64,4).first.id==2);
      if(clean)q.free_blocks(4);
      unsigned again=q.allocate(5,4,size,4).first.id;
      if(OLD && (size==32||use))assert(!again);
      else assert(again);
     }
     // A sealed, valid block stays reusable after completion.
     unsigned n=1;
     RingBumpState<Alloc> q(Alloc{&n});
     assert(q.allocate(1,0,8,4).first.id==2);
     q.seal_latest();
     assert(q.allocate(2,0,64,4).first.id==3);
     assert(q.allocate(4,3,8,4).first.id==2);
    }
    """
     if original:test=test.replace('mark_latest_failed','seal_latest')
     Path('ring.cc').write_text(pre+body+impl+test.replace('OLD',str(int(original))))
     subprocess.run(['xcrun','clang++','-std=c++20','-fsanitize=address,undefined','-fno-sanitize-recover=all','ring.cc','-o','ring'],check=True)
     subprocess.run(['./ring'],check=True)
     print('REPRODUCED: a sealed nil block can recirculate' if original else 'PASS: nil block retirement, coherent and oversized reuse, valid sealed blocks')

    orig=Path('originals/dxmt_resource_initializer.cpp').read_text()
    fixed=Path('dxmt/src/dxmt/dxmt_resource_initializer.cpp').read_text()
    def body(s):
     t=s[s.index('  if (upload_bytes_since_flush_ &&',s.index('ResourceInitializer::initWithData(')):]
     return t[:t.index('\n}')]
    pre=r'''
    #include <cassert>
    #include <cstdint>
    #include <cstdio>
    #include <cstdlib>
    #include <cstring>
    #include <algorithm>
    using std::size_t;
    #define ERR(...) ((void)0)
    struct wmtcmd_base;
    struct Link { wmtcmd_base *ptr; void set(wmtcmd_base *p){ptr=p;} };
    struct Dim {unsigned x,y,z;};
    struct wmtcmd_base {
     unsigned type;Link next;int src;size_t src_offset,bytes_per_row,bytes_per_image;
     Dim size;int dst;unsigned slice,level;Dim origin;
    };
    using wmtcmd_blit_copy_from_buffer_to_texture=wmtcmd_base;
    static constexpr unsigned WMTBlitCommandCopyFromBufferToTexture=3;
    static unsigned align(unsigned n,unsigned){return n;}
    static const char* ptr_add(const char* data,size_t off){return data+off;}
    namespace WMT {
    struct Buffer {int value;operator int()const{return value;} void updateContents(size_t off,const void*,size_t n){assert(value&&off==7&&n==16);}};
    }
    struct Owner {int texture(){return 55;}};
    struct Queue {
      Owner owner; Owner *allocation=&owner;
      size_t upload_bytes_since_flush_=0,kResourceInitializerFlushThreshold=32;
      wmtcmd_base head{},records[6];wmtcmd_base *blit_cmd_tail=&head;
      unsigned cursor=0,current_seq_id_=1,sent=0,bad=0,retainFailures=0,cpuFailures=0,gpuFailures=0;
      char data[16]={};
      size_t bytes_per_row_increment=4,bytes_per_row_needed=4,bytes_per_image_needed=16,bytes_per_image_valid=16;
      size_t bytes_per_row_valid=4,bytes_per_image_increment=16,total_bytes_needed=16;
      unsigned depth_sub=1,height_sub=4,width_sub=4,slice=1,level=2,block_size=1;
      bool is_3d_tex=false;
      struct Ring {unsigned seals=0;void mark_latest_failed(){++seals;}} gpu_command_heap_allocator;
      bool retainAllocation(Owner*){if(retainFailures){--retainFailures;return false;}return true;}
      template<class T> T* allocateCpuHeap(){if(cpuFailures){--cpuFailures;return nullptr;}
        assert(cursor<6);auto *p=&records[cursor++];memset(p,0xA5,sizeof(*p));return p;}
      bool allocateBlit(wmtcmd_base **out){auto *p=allocateCpuHeap<wmtcmd_base>();if(!p)return false;
        blit_cmd_tail->next.set(p);blit_cmd_tail=p;p->next.set(nullptr);*out=p;return true;}
      WMT::Buffer allocateGpuHeap(size_t n,size_t& off){upload_bytes_since_flush_+=n;off=7;
        if(gpuFailures){--gpuFailures;return {0};}return {42};}
      void flushInternal(){for(auto *p=head.next.ptr;p;p=p->next.ptr){
        if(p->type!=3){++bad;continue;}
        assert(p->src==42&&p->src_offset==7&&p->dst==55&&p->level==2&&p->size.x==4&&p->slice==1);++sent;}
        head.next.set(nullptr);blit_cmd_tail=&head;upload_bytes_since_flush_=0;current_seq_id_++;}
    '''
    post=r'''
    };
    int main(){
      Queue old;old.gpuFailures=1;assert(old.original()!=0&&old.bad==1&&old.sent==0);
      for(unsigned kind=0;kind<3;kind++)for(unsigned n=0;n<=2;n++){
        Queue q;assert(q.fixed()==1);
        (kind==0?q.gpuFailures:kind==1?q.cpuFailures:q.retainFailures)=n;
        auto result=q.fixed();
        assert((n<2)==(result!=0));q.flushInternal();
        assert(q.bad==0&&q.sent==(n==2?1u:2u));
        assert(q.gpu_command_heap_allocator.seals==(kind==0?n:0));
        assert(q.fixed());q.flushInternal();assert(q.bad==0&&q.sent==(n==2?2u:3u));
      }
      Queue q;for(unsigned i=0;i<5;++i)assert(q.fixed());q.flushInternal();assert(q.sent==5&&!q.bad);
      puts("Reproduced stale linked record. PASS retain/CPU/GPU faults, bounded retry, previous batch, recovery, threshold");
    }
    '''
    macros=orig[orig.index('#define ALLOC_BLIT'):orig.index('ResourceInitializer::ResourceInitializer')]
    assert all(m in fixed for m in ['blit_cmd_tail->next.set(cmd);','gpu_command_heap_allocator.mark_latest_failed();'])
    Path('upload-test.cpp').write_text(pre+macros+'\nuint64_t original(){\n'+body(orig)+'\n}\nuint64_t fixed(){\n'+body(fixed)+'\n}\n'+post)
    subprocess.run(['xcrun','clang++','-std=c++20','-O1','-fsanitize=address,undefined','-fno-sanitize-recover=all','upload-test.cpp','-o','upload-test'],check=True)
    subprocess.run(['./upload-test'],check=True)


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    (work / "originals").mkdir()
    for path in paths:
        data = subprocess.check_output(["git", "-C", src, "show", pin + ":" + path])
        dest = work / "dxmt" / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
        (work / "originals" / dest.name).write_bytes(data)
    # The test also works when TMPDIR is inside another git worktree.
    subprocess.run(["git", "apply", "--no-index", str(patch)], cwd=work / "dxmt", check=True)
    before = Path.cwd()
    try:
        os.chdir(work)
        exercise()
    finally:
        os.chdir(before)
