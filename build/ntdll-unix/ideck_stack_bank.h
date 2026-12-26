/* Called under virtual_mutex. Guarded user stacks grow from the low
 * end of the existing game slot, native kernel and emulator stacks
 * from the high end. Claims are in MiB units. Only the first unit
 * carries a length and view. Never recycle split or failed claims. */
#define IDECK_STACK_UNIT 0x100000u
#define IDECK_STACK_UNITS 512u
#define IDECK_GAME_STACK_BYTES 0x400000u
static uint64_t ideck_stack_base;
static unsigned ideck_stack_slot;
struct ideck_stack_slice { struct file_view *view; unsigned units; };
static struct ideck_stack_slice ideck_stack_slices[IDECK_STACK_UNITS];

static struct ideck_stack_slice *ideck_stack_match(struct file_view *v)
{
    uintptr_t b=(uintptr_t)v->base;
    if (!ideck_stack_slot || b<ideck_stack_base || b-ideck_stack_base>=0x20000000 ||
        (b&(IDECK_STACK_UNIT-1))) return NULL;
    struct ideck_stack_slice *s=ideck_stack_slices+(b-ideck_stack_base)/IDECK_STACK_UNIT;
    return s->view==v && (s->units==1 || s->units==4) &&
           v->size==s->units*IDECK_STACK_UNIT ? s : NULL;
}

static void ideck_stack_forget(struct file_view *v)
{
    struct ideck_stack_slice *s=ideck_stack_match(v);
    if (s) s->view=NULL;
}

static uintptr_t ideck_stack_deleting(struct file_view *v)
{
    if (!ideck_stack_match(v)) return 0;
    uintptr_t b=(uintptr_t)v->base;
    /* Wine marks a retiring stack at enqueue and keeps the mark until
     * delete_view. The rotating queue has already evicted the old entry
     * by the time it requests MEM_RELEASE. Never empty it ourselves. */
    for (unsigned i=0;i<IOS_STACKQ_N;i++)
        if ((uintptr_t)ios_stackq[i].base==b) return 0;
    if ((v->ios_flags & ~IOS_VIEW_QUARANTINED) ||
        v->protect!=(VPROT_READ|VPROT_WRITE|VPROT_COMMITTED)) return 0;
    return b;
}

static void ideck_stack_return(uintptr_t b)
{
    if (!ideck_stack_slot || b<ideck_stack_base || b-ideck_stack_base>=0x20000000 ||
        (b&(IDECK_STACK_UNIT-1))) return;
    unsigned index=(b-ideck_stack_base)/IDECK_STACK_UNIT;
    struct ideck_stack_slice *s=ideck_stack_slices+index;
    unsigned units=s->units;
    if (s->view || (units!=1 && units!=4) || index%units) return;
    SIZE_T bytes=(SIZE_T)units*IDECK_STACK_UNIT;
    if (find_view_range((void *)b,bytes)) return;
    mach_vm_address_t actual=b;
    kern_return_t kr=mach_vm_map(mach_task_self(), &actual, bytes, 0, VM_FLAGS_FIXED,
        MEMORY_OBJECT_NULL, 0, 0, VM_PROT_NONE, VM_PROT_READ|VM_PROT_WRITE, VM_INHERIT_NONE);
    if (!kr && actual==b)
        for (unsigned j=0;j<units;j++) s[j].units=0;
}

static int ideck_stack_place(struct file_view **out, SIZE_T size, ULONG_PTR low, ULONG_PTR high)
{
    uint64_t base,n;
    int native=size==IDECK_STACK_UNIT && low==UINT64_C(0x100000000);
    if ((!native && size!=IDECK_GAME_STACK_BYTES) || high || (low && low!=UINT64_C(0x100000000)) ||
        !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout()) return 0;
    PEB *owner=ios_crab_game_owner();
    if (!owner) return 0;
    unsigned held=0;
    for (unsigned i=14;i<=22;i++) if (ios_game_slot_owner[i]==owner) held++;
    if (held!=6 || !ideck_medium_slot) return 0;
    if (!ideck_stack_slot) {
        for (unsigned j=14;j<=22;j++) {
            if (j==ideck_medium_slot || ios_game_slot_owner[j] ||
                !madeira_cef64_hold_get(j,&base,&n) || n!=0x20000000 ||
                base!=UINT64_C(0x7660000000)+(22-j)*n ||
                find_view_range((void *)(uintptr_t)base,n) || !madeira_cef64_hold_claim(j)) continue;
            ideck_stack_slot=j;
            ideck_stack_base=base;
            break;
        }
    }
    if (!ideck_stack_slot || !madeira_cef64_hold_get(ideck_stack_slot,&base,&n) ||
        base!=ideck_stack_base || n!=0x20000000) return 0;
    unsigned units=size/IDECK_STACK_UNIT;
    SIZE_T guard=native ? 0 : 2*host_page_size;
    for (unsigned i=0;i<IDECK_STACK_UNITS;i+=units) {
        unsigned index=native ? IDECK_STACK_UNITS-1-i : i;
        struct ideck_stack_slice *s=ideck_stack_slices+index;
        uintptr_t b=base+(uintptr_t)index*IDECK_STACK_UNIT;
        unsigned j;
        for (j=0;j<units && !s[j].units;j++) {}
        if (j!=units || find_view_range((void *)b,size)) continue;
        s->units=units;
        for (j=1;j<units;j++) s[j].units=IDECK_STACK_UNITS;
        if (ios_sc2_none_only(b,b+size)!=1 || guard>=size ||
            mprotect((void *)(b+guard),size-guard,PROT_READ|PROT_WRITE))
            return 0;
        struct file_view *v;
        if (create_view(&v,(void *)b,size,VPROT_READ|VPROT_WRITE|VPROT_COMMITTED)) {
            mprotect((void *)b,size,PROT_NONE);
            return 0;
        }
        s->view=v;
        *out=v;
        return 1;
    }
    return 0;
}
