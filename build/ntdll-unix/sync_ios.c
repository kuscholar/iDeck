/* SPDX-License-Identifier: GPL-3.0-or-later
 * Madeira Converter Exception: see LICENSE-EXCEPTION.md
 * Keep implicit keyed events local to each isolated Wine pseudo-process.
 * Original Wine source retains its own copyright/licensing through inclusion. */
#define NtWaitForKeyedEvent ios_original_NtWaitForKeyedEvent
#define NtReleaseKeyedEvent ios_original_NtReleaseKeyedEvent
#define NtCreateSection ios_original_NtCreateSection
#define NtWaitForAlertByThreadId ios_original_NtWaitForAlertByThreadId
#include "../../wine/dlls/ntdll/unix/sync.c"
#undef NtWaitForAlertByThreadId
#undef NtWaitForKeyedEvent
#undef NtReleaseKeyedEvent
#undef NtCreateSection
#include <pthread.h>

/* Numeric-only discriminator for a same-file second load rejected before the
 * image mapper. Never log object names, command lines or file contents, and
 * never perform an extra server call or change the original operation/result. */
NTSTATUS WINAPI NtCreateSection(HANDLE *handle, ACCESS_MASK access,
    const OBJECT_ATTRIBUTES *attr, const LARGE_INTEGER *size, ULONG protect,
    ULONG sec_flags, HANDLE file)
{
    NTSTATUS status=ios_original_NtCreateSection(handle,access,attr,size,protect,sec_flags,file);
    const char *trace=getenv("MADEIRA_CEF64_SECTION_TRACE"),*session=getenv("MADEIRA_STEAM_UI_SESSION");
    if((sec_flags & SEC_IMAGE) && trace && !strcmp(trace,"1") &&
       session && !strcmp(session,"1"))
    {
        static unsigned records;
        if(__sync_add_and_fetch(&records,1)<=2048)
            dprintf(2,"[cef64-section-create] tid=%04x pid=%04x peb=%p file=%p mapping=%p flags=%x status=%x\n",
                (unsigned)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread,
                (unsigned)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueProcess,
                NtCurrentTeb()->Peb,file,!status && handle?*handle:NULL,(unsigned)sec_flags,(unsigned)status);
    }
    return status;
}

/* Native globals are shared by iOS pseudo-processes, but server handles are
 * process-local. Never pass the main process default handle into a child.
 * Entries live for this bounded lab session; Wine closes handles on process
 * exit. Do not reuse entries for other identities or fall back on exhaustion. */
static pthread_mutex_t ios_keyed_lock = PTHREAD_MUTEX_INITIALIZER;
static struct { PEB *peb; HANDLE pid, event; } ios_keyed_processes[128];
static NTSTATUS ios_keyed_resolve(HANDLE *handle)
{
    const char *lab = getenv("MADEIRA_STEAM_UI_SESSION");
    TEB *teb; unsigned i; NTSTATUS status=STATUS_NO_MEMORY;
    if (*handle || !lab || strcmp(lab,"1")) return STATUS_SUCCESS;
    teb=NtCurrentTeb();
    pthread_mutex_lock(&ios_keyed_lock);
    for(i=0;i<128;i++) {
        if(ios_keyed_processes[i].peb==teb->Peb &&
           ios_keyed_processes[i].pid==teb->ClientId.UniqueProcess) {
            *handle=ios_keyed_processes[i].event;status=STATUS_SUCCESS;break;
        }
        if(!ios_keyed_processes[i].peb) {
            status=NtCreateKeyedEvent(handle,GENERIC_READ|GENERIC_WRITE,NULL,0);
            if(!status) {
                ios_keyed_processes[i].peb=teb->Peb;
                ios_keyed_processes[i].pid=teb->ClientId.UniqueProcess;
                ios_keyed_processes[i].event=*handle;
                dprintf(2,"[steam-ui-keyed-event-local] pid=%04x ready\n",
                        (unsigned)(ULONG_PTR)teb->ClientId.UniqueProcess);
            }
            break;
        }
    }
    pthread_mutex_unlock(&ios_keyed_lock);
    return status;
}

static void ios_keyed_observe(HANDLE requested, NTSTATUS status, const char *operation)
{
    const char *lab = getenv("MADEIRA_STEAM_UI_SESSION");
    static unsigned samples;
    if (!requested && (status & 0x80000000U) && lab && !strcmp(lab,"1") &&
        __atomic_fetch_add(&samples,1,__ATOMIC_RELAXED)<32)
        dprintf(2,"[steam-ui-keyed-event] op=%s status=%08x pid=%04x default_handle=%p\n",
                operation,(unsigned)status,(unsigned)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueProcess,keyed_event);
}
NTSTATUS WINAPI NtWaitForKeyedEvent(HANDLE h,const void *key,BOOLEAN alertable,const LARGE_INTEGER *timeout)
{
    HANDLE requested=h;
    NTSTATUS status=ios_keyed_resolve(&h);
    if(!status) status=ios_original_NtWaitForKeyedEvent(h,key,alertable,timeout);
    ios_keyed_observe(requested,status,"wait");return status;
}
NTSTATUS WINAPI NtReleaseKeyedEvent(HANDLE h,const void *key,BOOLEAN alertable,const LARGE_INTEGER *timeout)
{
    HANDLE requested=h;
    NTSTATUS status=ios_keyed_resolve(&h);
    if(!status) status=ios_original_NtReleaseKeyedEvent(h,key,alertable,timeout);
    ios_keyed_observe(requested,status,"release");return status;
}


/* A completed alert wait must not return into a retired PE image.
 * No handle closing, no callbacks into guest code and no external
 * thread termination. Only a registered worker can exit itself. */
NTSTATUS WINAPI NtWaitForAlertByThreadId(const void *address, const LARGE_INTEGER *timeout)
{
    extern int ideck_finished_worker(void *);
    extern pthread_key_t ios_teb_tls_key;
    TEB *teb=NtCurrentTeb();
    void *owner=teb ? teb->Peb : NULL;
    NTSTATUS result=ios_original_NtWaitForAlertByThreadId(address,timeout);
    /* Pinned ARM64EC runtime stamps the held lock in Instrumentation[8]
     * and the in-flight flag in the following byte. */
    if (owner && teb==NtCurrentTeb() && teb->Peb==owner &&
        !*(volatile unsigned long long *)((char *)teb+0x16f8) &&
        !*(volatile unsigned char *)((char *)teb+0x1700) &&
        ideck_finished_worker(owner)) {
        if (!pthread_setspecific(ios_teb_tls_key,NULL))
            pthread_exit(NULL);
    }
    return result;
}
