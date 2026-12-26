/* SPDX-License-Identifier: LGPL-2.1-or-later */
#ifndef IDECK_CEF64_GAME_RESERVE_H
#define IDECK_CEF64_GAME_RESERVE_H

/* Called under virtual_mutex after the normal guest spill scan failed.
 * Transfer only a never-claimed tail slot. The entire aligned 512 MiB
 * belongs to the game, including the last host page. Register only the
 * requested guest size. Only an exact full release followed by a fresh,
 * non-overwriting kernel reservation can return a slot to the bank. */
static PEB *ios_game_slot_owner[23]; /* protected by virtual_mutex */

/* Called only after releasing the guest view. A conflicting native
 * map keeps the slot claimed forever. No VM_FLAGS_OVERWRITE. */
static void ios_game_restore_native(unsigned slot, uint64_t base, uint64_t n)
{
    mach_vm_address_t actual = base;
    kern_return_t kr = mach_vm_map(mach_task_self(), &actual, n, 0, VM_FLAGS_FIXED,
        MEMORY_OBJECT_NULL, 0, 0, VM_PROT_NONE, VM_PROT_READ | VM_PROT_WRITE, VM_INHERIT_NONE);
    /* On failure keep the claim quarantined. Never unmap foreign memory. */
    ios_game_slot_owner[slot] = NULL;
    if (!kr && actual == base) madeira_cef64_hold_unclaim(slot);
    dprintf(2,"[ideck-game-rehold] slot=%u result=%d restored=%u\n",
            slot,(int)kr,(unsigned)(!kr && actual == base));
}

static void ios_game_rehold_locked(void *addr, SIZE_T requested, SIZE_T resolved,
                                   ULONG type, NTSTATUS status)
{
    uint64_t base = (uintptr_t)addr, held, n;
    if (status || type != 0x8000 || requested || resolved != UINT64_C(0x1ffff000) ||
        base < UINT64_C(0x7660000000) || base > UINT64_C(0x7760000000) ||
        (base & UINT64_C(0x1fffffff)) || !ios_cef64_owned_layout() ||
        !madeira_cef64_standalone_layout()) return;
    unsigned slot = 22 - (unsigned)((base - UINT64_C(0x7660000000)) >> 29);
    if (!ios_game_slot_owner[slot] || ios_game_slot_owner[slot] != ios_jit_current_peb() ||
        !madeira_cef64_hold_get(slot,&held,&n) || held != base ||
        n != UINT64_C(0x20000000) || find_view_range(addr,n)) return;
    ios_game_restore_native(slot,base,n);
}

#ifdef IDECK_GAME_LIFETIME
static void ideck_game_record(struct file_view *,PEB *,unsigned);
#endif

static PEB *ios_crab_game_owner(void)
{
    static const char suffix[] = "/steamapps/common/crab game/crab game.exe";
    PEB *peb = ios_jit_current_peb();
    RTL_USER_PROCESS_PARAMETERS *pp = peb ? peb->ProcessParameters : NULL;
    if (!pp || !pp->ImagePathName.Buffer || pp->ImagePathName.Length % sizeof(WCHAR))
        return NULL;
    SIZE_T len = pp->ImagePathName.Length / sizeof(WCHAR);
    if (len < sizeof(suffix) - 1) return NULL;
    for (unsigned i = 0; i < sizeof(suffix) - 1; i++) {
        WCHAR ch = pp->ImagePathName.Buffer[len - (sizeof(suffix) - 1) + i];
        if (ch == 92) ch = '/';
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
        if (ch != (WCHAR)suffix[i]) return NULL;
    }
    return peb;
}

/* The first no-access arena itself can be the first failed
 * low-window search. Let this precise unhinted request take the normal
 * guarded spill path even before the pressure signal is latched. */
static int ideck_first_game_arena(void *base, ULONG_PTR limit, SIZE_T size, ULONG type,
                                  ULONG protect)
{
    uint64_t b, n;
    return !base && !limit && size == UINT64_C(0x1ffff000) &&
           type == 0x2000 && protect == 1 && ios_cef64_owned_layout() &&
           madeira_cef64_standalone_layout() &&
           madeira_cef64_hold_get(22, &b, &n) && n == UINT64_C(0x20000000) &&
           b == UINT64_C(0x7660000000) && ios_crab_game_owner() != NULL;
}

static NTSTATUS ios_game_claim_tail(struct file_view **out, void *base, SIZE_T size,
        ULONG type, ULONG protect, unsigned vprot, ULONG_PTR low, ULONG_PTR high,
        ULONG_PTR alignment, ULONG attributes)
{
    uint64_t b, n;
    const unsigned last = 22;
    int accepted = size == UINT64_C(0x1ffff000) && protect == 1;
    if (base || !accepted ||
        type != 0x2000 || alignment || attributes ||
        low != UINT64_C(0x7400000000) || high != UINT64_C(0x7800000000) ||
        !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout() ||
        !madeira_cef64_hold_get(last, &b, &n) || n != UINT64_C(0x20000000) ||
        b != UINT64_C(0x7660000000))
        return STATUS_NO_MEMORY;
    PEB *peb = ios_crab_game_owner();
    if (!peb) return STATUS_NO_MEMORY;
    /* Six tables always remain dedicated to the browser. */
    for (unsigned slot = last; slot >= 14; --slot) {
        if (!madeira_cef64_hold_get(slot,&b,&n) || n != UINT64_C(0x20000000) ||
            b != UINT64_C(0x7660000000) + (22 - slot) * n ||
            b < low || b > high - n || find_view_range((void *)(uintptr_t)b,n) ||
            !madeira_cef64_hold_claim(slot)) continue;
        NTSTATUS status = create_view(out,(void *)(uintptr_t)b,size,vprot);
        if (status) madeira_cef64_hold_unclaim(slot);
        else {
            ios_game_slot_owner[slot] = peb;
#ifdef IDECK_GAME_LIFETIME
            if (!vprot) ideck_game_record(*out,peb,slot);
#endif
        }
        dprintf(2,"[ideck-game-reserve] slot=%u size=0x%lx status=0x%x\n",
                slot,(unsigned long)size,(unsigned)status);
        return status;
    }
    return STATUS_NO_MEMORY;
}

/* One native hold, independent exact-size reservations. The full hold
 * remains claimed by the bank for this app lifetime. Only an explicit full
 * free by the original owner can arm a slice for another request. */
struct ideck_medium_slice {
    uint64_t offset, length;
    PEB *owner;
    int quarantined;
};
static struct ideck_medium_slice ideck_medium[130] = {
    {0, 0x2b10000, NULL, 0},
    {0x3000000, 0x4810000, NULL, 0}
};
#ifdef IDECK_GAME_LIFETIME
static void ideck_heap_record(struct file_view *,PEB *,unsigned);
#define IDECK_GAME_HEAP_CAP 12
#else
#define IDECK_GAME_HEAP_CAP 4
#endif
static unsigned ideck_medium_count=2;
static uint64_t ideck_medium_cursor=0x8000000;
static unsigned ideck_medium_slot;
static uint64_t ideck_medium_base;

static NTSTATUS ideck_medium_reserve(struct file_view **out, void *base, SIZE_T size,
    ULONG type, ULONG protect, unsigned vprot, ULONG_PTR low, ULONG_PTR high,
    ULONG_PTR alignment, ULONG attributes)
{
    const int fixed_size = size == 0x2b10000 || size == 0x4810000;
    const int general = !low && !high;
    const int spill = low == UINT64_C(0x7400000000) && high == UINT64_C(0x7800000000);
    if (base || alignment || attributes || protect != 4 || type != 0x2000 ||
        (fixed_size ? !spill : (!general || size < 0x100000 || size >= 0x2000000 || (size & 0xfff))) ||
        !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout())
        return STATUS_NO_MEMORY;
    PEB *owner = ios_crab_game_owner();
    if (!owner) return STATUS_NO_MEMORY;
    unsigned index = fixed_size ? (size == 0x4810000) : 2;
    if (!fixed_size) {
        for (; index < ideck_medium_count; ++index) {
            struct ideck_medium_slice *candidate=&ideck_medium[index];
            if (candidate->length == size && !candidate->owner && !candidate->quarantined) break;
        }
    }
    if (index >= sizeof(ideck_medium)/sizeof(ideck_medium[0])) return STATUS_NO_MEMORY;
    struct ideck_medium_slice *s = &ideck_medium[index];
    uint64_t span = (size + 65535) & ~UINT64_C(65535);
    if (index == ideck_medium_count) {
        if (span > 0x20000000 - ideck_medium_cursor) return STATUS_NO_MEMORY;
        s->length=size;
        s->offset=ideck_medium_cursor;
    }
    if (s->owner || s->quarantined) return STATUS_NO_MEMORY;
    for (unsigned slot = 14; slot <= 22; ++slot) {
        uint64_t b,n;
        if (ideck_medium_slot && slot != ideck_medium_slot) continue;
        if (!madeira_cef64_hold_get(slot,&b,&n) || n != 0x20000000 ||
            b != UINT64_C(0x7660000000) + (22-slot)*n ||
            s->offset+span > n || (spill && (b < low || b > high-n))) continue;
        void *addr = (void *)(uintptr_t)(b+s->offset);
        if (ideck_medium_slot) {
            if (b != ideck_medium_base || find_view_range(addr,size)) return STATUS_NO_MEMORY;
        } else if (find_view_range((void *)(uintptr_t)b,n) || !madeira_cef64_hold_claim(slot)) continue;
        NTSTATUS status = create_view(out,addr,size,vprot);
        if (status) {
            if (!ideck_medium_slot) madeira_cef64_hold_unclaim(slot);
            return status;
        }
        ideck_medium_base = b;
        ideck_medium_slot = slot;
        if (index == ideck_medium_count) {
            ideck_medium_count++;
            ideck_medium_cursor+=span;
        }
        s->owner = owner;
#ifdef IDECK_GAME_LIFETIME
        if (size==0xfd0000 && vprot==3) ideck_heap_record(*out,owner,index);
#endif
        dprintf(2,"[game-medium] claim slot=%u size=%#lx base=%p\n",slot,(unsigned long)size,addr);
        return 0;
    }
    return STATUS_NO_MEMORY;
}

/* Isolate the repeated Wine heap growth shape before it fragments the
 * ordinary gap. Eligibility is only a placement hint. A rejected claim
 * must still reach map_view with the unchanged request. Never assume the
 * old owner's objects are dead. All checks run under virtual_mutex. */
static int ideck_try_heap_region(struct file_view **out, void *base, SIZE_T size,
    ULONG type, ULONG protect, unsigned vprot, ULONG_PTR low, ULONG_PTR high,
    ULONG_PTR alignment, ULONG attributes)
{
    if (size != 0xfd0000 || base || type != 0x2000 || protect != 4 || vprot != 3 ||
        low || high || alignment || attributes || !ios_cef64_owned_layout() ||
        !madeira_cef64_standalone_layout()) return 0;
    PEB *owner = ios_crab_game_owner();
    if (!owner) return 0;
    unsigned held = 0, assigned = 0;
    for (unsigned i = 14; i <= 22; ++i)
        if (ios_game_slot_owner[i] == owner) ++held;
    if (held < 6) return 0;
    for (unsigned i = 2; i < ideck_medium_count; ++i)
        if (ideck_medium[i].owner == owner && ideck_medium[i].length == size) ++assigned;
    if (assigned >= IDECK_GAME_HEAP_CAP) return 0;
    struct file_view *v = NULL;
    if (ideck_medium_reserve(&v, NULL, size, type, protect, vprot, 0, 0, 0, 0))
        return 0;
    *out = v;
    return 1;
}

static void ideck_heap_restore(struct ideck_medium_slice *s,uint64_t base,SIZE_T resolved)
{
        mach_vm_address_t actual=base;
        kern_return_t kr=mach_vm_map(mach_task_self(), &actual, resolved, 0, VM_FLAGS_FIXED,
            MEMORY_OBJECT_NULL, 0, 0, VM_PROT_NONE, VM_PROT_READ | VM_PROT_WRITE, VM_INHERIT_NONE);
        s->quarantined=kr || actual!=base;
        s->owner=NULL;
        dprintf(2,"[game-medium] release slot=%u size=%#lx restored=%d\n",
                ideck_medium_slot,(unsigned long)resolved,!s->quarantined);
}

static void ideck_medium_release(void *addr,SIZE_T requested,SIZE_T resolved,
                                 ULONG type,NTSTATUS status)
{
    if (!ideck_medium_slot || status || type != 0x8000 || requested) return;
    for (unsigned i=0; i<ideck_medium_count; ++i) {
        struct ideck_medium_slice *s=&ideck_medium[i];
        uint64_t base=ideck_medium_base+s->offset;
        if (!s->owner || s->owner != ios_jit_current_peb() || s->quarantined ||
            (uintptr_t)addr != base || resolved != s->length || find_view_range(addr,resolved)) continue;
        ideck_heap_restore(s,base,resolved);
    }
}

static NTSTATUS ios_game_reserve_tail(struct file_view **out, void *base, SIZE_T size,
        ULONG type, ULONG protect, unsigned vprot, ULONG_PTR low, ULONG_PTR high,
        ULONG_PTR alignment, ULONG attributes, NTSTATUS prior)
{
    if (prior != STATUS_NO_MEMORY) return prior;
    if (size == 0x2b10000 || size == 0x4810000 || (size >= 0x100000 && size < 0x2000000))
        return ideck_medium_reserve(out,base,size,type,protect,vprot,low,high,alignment,attributes);
    return ios_game_claim_tail(out,base,size,type,protect,vprot,low,high,alignment,attributes);
}


#endif
