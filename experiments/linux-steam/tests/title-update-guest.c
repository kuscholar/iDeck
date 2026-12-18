/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host synthetic test in a disposable shared library. */
#define ROOT "/mnt/ideck/SteamLibrary/steamapps/"
#define PFX ROOT "compatdata/2949320/pfx/"
static long invoke(long n,long a,long b,long c,long d) {
    register long x0 __asm__("x0")=a,x1 __asm__("x1")=b,x2 __asm__("x2")=c,x3 __asm__("x3")=d,x8 __asm__("x8")=n;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1),"r"(x2),"r"(x3),"r"(x8) : "memory","cc");
    return x0;
}
static long guest_open(const char *path,long mode){return invoke(56,-100,(long)path,mode,0600);}
static int verify(void){
    long fd=guest_open(PFX "system.reg",0);
    if (fd<0 || invoke(57,fd,0,0,0)) return 1;
    if (guest_open(PFX "system.reg",513)!=-30) return 2;
    if (guest_open(PFX "new",65)!=-30) return 3;
    if (invoke(34,-100,(long)PFX "new-dir",0700,0)!=-30) return 4;
    if (invoke(35,-100,(long)PFX "system.reg",0,0)!=-30) return 5;
    if (invoke(38,-100,(long)ROOT "compatdata/2949320",-100,(long)ROOT "changed")!=-30) return 6;
#if TEST_UPDATE_MODE
    fd=guest_open(ROOT "common/Ratatan/game.exe",2);
    if (fd<0 || invoke(57,fd,0,0,0)) return 7;
    fd=guest_open(ROOT "common/Ratatan/update.tmp",65);
    if (fd<0 || invoke(57,fd,0,0,0)) return 10;
    if (invoke(38,-100,(long)ROOT "common/Ratatan/update.tmp",-100,(long)PFX "bad")!=-30) return 11;
    if (invoke(35,-100,(long)ROOT "common/Ratatan/update.tmp",0,0)) return 12;
#else
    if (guest_open(ROOT "common/Ratatan/game.exe",2)!=-30) return 7;
#endif
    if (guest_open(ROOT "common/Ratatan/game.exe",0)<0) return 8;
    fd=guest_open(ROOT "control",65);
    if (fd<0 || invoke(57,fd,0,0,0)) return 9;
    return 0;
}
void _start(void){invoke(94,verify(),0,0,0);__builtin_unreachable();}
