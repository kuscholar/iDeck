#!/usr/bin/env python3
"""Use synthetic views and real macOS thread rights. No guest or device required."""
from pathlib import Path
import subprocess
import tempfile

host = Path(__file__).resolve().parent
root = host.parents[1]
with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    s=(root/'build/ntdll-unix/virtual_ios.c').read_text()
    i=s.index('static int ios_fixed_in_split_gap(')
    f=s[i:s.index('#endif',i)]
    assert s.index('if ((ios_fixed_in_split_gap',i)<s.index('LIST_FOR_EACH_ENTRY',s.index('static NTSTATUS map_fixed_area(',i))
    (work/'gap.c').write_text('#include <stdint.h>\n#include <stddef.h>\n#include <assert.h>\n'+f+r'''
    int main(void){
        const uintptr_t rx=0x148000000,lo=0x26000000,hi=0x275d8000,span=0x2d5d8000;
        #define CHECK(b,n) ios_fixed_in_split_gap(b,n,rx,span,lo,hi)
        assert(CHECK(0x16f3a0000,0x8000));
        assert(!CHECK(0x1792b0000,0xc000));
        assert(!CHECK(rx+lo-0x4000,0x4000));
        assert(CHECK(rx+lo-0x4000,0x8000));
        assert(CHECK(rx+lo,1) && !CHECK(rx+hi,1) && CHECK(rx+hi-1,1));
        assert(!CHECK(rx+lo,0));
        assert(!ios_fixed_in_split_gap(rx+lo,1,rx,span,0,0));
        assert(!ios_fixed_in_split_gap(rx+lo,1,rx,span,hi,lo));
        assert(!ios_fixed_in_split_gap(rx+lo,1,rx,span,lo,span));
        assert(!ios_fixed_in_split_gap(rx+lo,1,UINTPTR_MAX,span,lo,hi));
        for(uintptr_t a=rx+lo-0x200000;a<=rx+hi+0x200000;a+=4096)
          for(size_t n=0x4000;n<=0x200000;n+=0x4000)
             assert(CHECK(a,n)==(a<rx+hi && a+n>rx+lo));
    }
    ''')

    for source, flags in [(work/'gap.c', []), (host/'steam64_lifetime.c', []),
                          (host/'steam64_reservations.c', []),
                          (host/'steam64_reservations.c', ['-DTEST_STACK'])]:
        subprocess.run(['clang', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                        '-I', str(root/'build/ntdll-unix'), *flags, str(source),
                        '-o', str(work/'check')], check=True)
        subprocess.run([str(work/'check')], check=True)
