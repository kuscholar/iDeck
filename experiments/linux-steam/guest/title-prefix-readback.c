/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
static long sys(long n, long a, long b, long c) {
    register long x0 __asm__("x0")=a, x1 __asm__("x1")=b, x2 __asm__("x2")=c, x8 __asm__("x8")=n;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory","cc");
    return x0;
}
static long guest_open(const char *p, long flags) {
    __asm__ volatile("" ::: "memory");
    register long x0 __asm__("x0")=-100, x1 __asm__("x1")=(long)p;
    register long x2 __asm__("x2")=flags, x3 __asm__("x3")=0600, x8 __asm__("x8")=56;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1),"r"(x2),"r"(x3),"r"(x8) : "memory","cc");
    return x0;
}
static long open_read(const char *p) { return guest_open(p,0); }
static void finish(int status) { sys(94,status,0,0); __builtin_unreachable(); }
#define ROOT "/mnt/ideck/SteamLibrary/steamapps/"
#define PFX ROOT "compatdata/480/pfx/"
#define BOUND PFX "drive_c/SteamLibrary/steamapps/common/"

void _start(void) {
    long original = open_read(ROOT "common/Owned fixture/bin/owned.exe");
    long via_prefix = open_read(BOUND "Owned fixture/bin/owned.exe");
    if (original < 0 || via_prefix < 0) finish(1);
    char a[2048], b[2048];
    unsigned total=0;
    for (;;) {
        long n=sys(63,original,(long)a,sizeof a), m=sys(63,via_prefix,(long)b,sizeof b);
        if (n < 0 || n != m) finish(2);
        if (!total && (n < 2 || a[0]!='M' || a[1]!='Z')) finish(3);
        if (!n) break;
        for (long i=0;i<n;i++) if (a[i]!=b[i]) finish(4);
        total+=(unsigned)n;
        if (total>1048576) finish(5);
    }
    if (sys(57,original,0,0) || sys(57,via_prefix,0,0)) finish(6);
    if (open_read(BOUND "Other title/other.exe") != -2) finish(7);
    long registry=open_read(PFX "system.reg");
    if (registry<0 || sys(63,registry,(long)a,4)!=4 ||
        a[0]!='W' || a[1]!='I' || a[2]!='N' || a[3]!='E') finish(8);
    if (sys(57,registry,0,0)) finish(9);
    static const char ok[]="guest_prefix_and_pe_bytes_match=1 sibling_hidden=1\n";
    long mark=open_read(BOUND "Owned fixture/data/readback-marker.txt");
    if (mark<0 || sys(63,mark,(long)a,16)!=16) finish(10);
    for (int i=0;i<16;i++) if (a[i]!="ideck-owned-bind"[i]) finish(11);
    if (sys(57,mark,0,0)) finish(12);
    long report=guest_open("/control-result",0xc1);
    if (report<0 || sys(64,report,(long)ok,sizeof ok-1)!=sizeof ok-1 ||
        sys(57,report,0,0)) finish(13);
    finish(0);
}
