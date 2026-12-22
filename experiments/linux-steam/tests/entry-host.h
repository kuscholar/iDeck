/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Win32 call fixtures for the private entry sites. No Winsock or real client. */
#define UINT64 uint64_t
#define WCHAR uint16_t
#define CDECL
#define __thiscall
#define TRUE 1
#define FALSE 0
#define SetLastError(e) (errno=(int)(e))
typedef struct { int unused; } WSADATA;
static int starts,stops;
static int WSAStartup(int version,WSADATA *data) {
    assert(version==0x202 && data && !starts);
    ++starts;
    return mode==134 ? 10091 : 0;
}
static int WSACleanup(void) {
    assert(starts==1 && !stops);
    ++stops;
    return mode==135 ? -1 : 0;
}
#undef GetEnvironmentVariableW
static unsigned fixture_env(const uint16_t *name,uint16_t *out,unsigned cap) {
    if (name[0]=='I') return mode==131 ? 4096 : mode==132 && out ? 1 : 0;
    assert(name[0]=='S' && cap>=8);
    if (mode==133) return 0;
    memcpy(out,mode==130 ? u"2949321" : u"2949320",16);
    return 7;
}
#define GetEnvironmentVariableW fixture_env
