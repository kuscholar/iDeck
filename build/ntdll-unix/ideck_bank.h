/* Only exact reservations issued by this game bank are eligible.
 * Entries are invalidated on unregister, including partial frees. */
static struct ideck_ticket bank[23];
static struct ideck_ticket heap_bank[130];
static void ideck_heap_record(struct file_view *v,PEB *owner,unsigned index)
{
    if (index<2 || index>=130 || !v || !owner) return;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(owner);
    if (l && l->index && !l->invalid && !l->stopped)
        heap_bank[index]=(struct ideck_ticket){v,l,l->index};
    pthread_mutex_unlock(&lifetime_lock);
}
static void ideck_game_record(struct file_view *v,PEB *owner,unsigned slot)
{
    if (slot<14 || slot>22 || !v || !owner) return;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(owner);
    if (l && l->index && !l->invalid && !l->stopped)
        bank[slot]=(struct ideck_ticket){v,l,l->index};
    pthread_mutex_unlock(&lifetime_lock);
}
static void ideck_game_forget(struct file_view *view)
{
    uintptr_t b=(uintptr_t)view->base;
    if (ideck_medium_slot && b>=ideck_medium_base && b-ideck_medium_base<0x20000000) {
        for (unsigned j=2;j<ideck_medium_count;j++)
            if (heap_bank[j].view==view) heap_bank[j]=(struct ideck_ticket){0};
    }
    if (b<UINT64_C(0x7660000000) || b>UINT64_C(0x7760000000) ||
        (b & UINT64_C(0x1fffffff))) return;
    unsigned slot=22-(unsigned)((b-UINT64_C(0x7660000000))>>29);
    bank[slot]=(struct ideck_ticket){0};
}
/* Only called under both locks after the worker death checks. */
static unsigned ideck_release_bank(struct ideck_lifetime *l)
{
    if (!ios_cef64_owned_layout() || !madeira_cef64_standalone_layout()) return 0;
    unsigned count=0;
    for (unsigned slot=14;slot<=22;slot++) {
        struct ideck_ticket *t=bank+slot;
        uint64_t b,n;
        if (!t->view || t->life!=l || !l->index || t->generation!=l->index ||
            ios_game_slot_owner[slot]!=l->peb ||
            !madeira_cef64_hold_get(slot,&b,&n) || n!=UINT64_C(0x20000000) ||
            b!=UINT64_C(0x7660000000)+(22-slot)*n) continue;
        struct file_view *v=find_view((void *)(uintptr_t)b,n-4096);
        if (!v || v!=t->view || (uintptr_t)v->base!=b || v->size!=n-4096 ||
            v->protect || v->ios_flags || !is_view_valloc(v) ||
            find_view_range((void *)(uintptr_t)(b+n-4096),4096)) continue;
        /* Refuse executable, guard, shared copy or write-watch pages. */
        uint64_t end=b+n-4096, i=b;
        for (;i<end;i+=4096)
            if (get_page_vprot((void *)(uintptr_t)i) &
                ~(VPROT_READ|VPROT_WRITE|VPROT_COMMITTED)) break;
        if (i!=end) continue;
        *t=(struct ideck_ticket){0};
        if (free_pages(v,(char *)(uintptr_t)b,n-4096) ||
            find_view_range((void *)(uintptr_t)b,n)) continue;
        ios_game_restore_native(slot,b,n);
        ++count;
    }
    return count;
}


/* Only the original 0xfd0000 private allocation shape. Validate the
 * surviving lease, exact view, registered generation and page state
 * before handing the same address back to the existing heap bank. */
static unsigned ideck_release_heap(struct ideck_lifetime *l)
{
    uint64_t start,n;
    if (ideck_medium_slot<14 || ideck_medium_slot>22 ||
        !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout() ||
        !madeira_cef64_hold_get(ideck_medium_slot,&start,&n) ||
        start!=ideck_medium_base || n!=UINT64_C(0x20000000) ||
        start!=UINT64_C(0x7660000000)+(22-ideck_medium_slot)*n ||
        ideck_medium_count>130) return 0;
    unsigned count=0;
    for (unsigned j=2;j<ideck_medium_count;j++) {
        struct ideck_ticket *t=heap_bank+j;
        struct ideck_medium_slice *s=ideck_medium+j;
        if (!t->view || t->life!=l || !l->index || t->generation!=l->index ||
            s->quarantined || s->owner!=l->peb || s->length!=0xfd0000 ||
            s->offset<0x8000000 || (s->offset&65535) || s->offset>n-s->length) continue;
        uintptr_t b=start+s->offset;
        struct file_view *v=find_view((void *)b,s->length);
        if (!v || v!=t->view || (uintptr_t)v->base!=b || v->size!=s->length ||
            v->protect!=3 || v->ios_flags || !is_view_valloc(v)) continue;
        uintptr_t end=b+s->length,i=b;
        for (;i<end;i+=4096)
            if (get_page_vprot((void *)i)&~(VPROT_READ|VPROT_WRITE|VPROT_COMMITTED)) break;
        if (i!=end) continue;
        *t=(struct ideck_ticket){0};
        if (free_pages(v,(char *)b,s->length) || find_view_range((void *)b,s->length)) continue;
        ideck_heap_restore(s,b,s->length);
        if (!s->quarantined) ++count;
    }
    return count;
}
