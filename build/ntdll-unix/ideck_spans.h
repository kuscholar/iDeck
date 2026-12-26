/* All table operations require virtual_mutex. Only exact
 * private reservations created through the observed rpmalloc request.
 * Never scan for unowned holes. A view removed or split loses its ticket. */
#define IDECK_GAME_LO UINT64_C(0x7500000000)
#define IDECK_GAME_END UINT64_C(0x7660000000)
#define IDECK_GAME_SIZE UINT64_C(0x400000)
struct ideck_ticket {
    struct file_view *view;
    struct ideck_lifetime *life;
    unsigned generation;
};
static struct ideck_ticket tickets[(IDECK_GAME_END-IDECK_GAME_LO)/IDECK_GAME_SIZE];
static struct ideck_ticket *ideck_ticket_at(uintptr_t b)
{
    if (b<IDECK_GAME_LO || b>=IDECK_GAME_END || (b&(IDECK_GAME_SIZE-1))) return NULL;
    return tickets+(b-IDECK_GAME_LO)/IDECK_GAME_SIZE;
}
static void ideck_forget(struct file_view *view)
{
    struct ideck_ticket *t=ideck_ticket_at((uintptr_t)view->base);
    if (t) *t=(struct ideck_ticket){0};
}
static int ideck_same_view(struct file_view *v,uintptr_t b)
{
    return v && (uintptr_t)v->base==b && v->size==IDECK_GAME_SIZE &&
        v->protect==3 && !v->ios_flags && is_view_valloc(v);
}
static void ideck_record(struct file_view *v,void *actor,uintptr_t low,uintptr_t high,
                       uintptr_t align,unsigned type,unsigned prot,unsigned attr,unsigned vp)
{
    struct ideck_ticket *t=ideck_ticket_at((uintptr_t)v->base);
    if (!t || !actor || low!=IDECK_GAME_LO || high!=IDECK_GAME_END-1 || align!=IDECK_GAME_SIZE ||
        type!=0x2000 || prot!=4 || attr || vp!=3 || !ideck_same_view(v,(uintptr_t)v->base))
        return;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(actor);
    if (l && l->index && !l->stopped && !l->invalid)
        *t=(struct ideck_ticket){v,l,l->index};
    pthread_mutex_unlock(&lifetime_lock);
}
/* Called during a distinct verified game launch with virtual_mutex then
 * lifetime_lock held. Each right must be a dead name, no live registry
 * member, no missing create events or re-registration, normal exit only. */
static unsigned ideck_release_spans(struct ideck_lifetime *l)
{
    unsigned count=0;
    for (unsigned i=0;i<sizeof(tickets)/sizeof(*tickets);i++) {
        struct ideck_ticket *t=tickets+i;
        if (t->life!=l || t->generation!=l->index || !t->view) continue;
        uintptr_t b=IDECK_GAME_LO+i*IDECK_GAME_SIZE;
        struct file_view *v=find_view((void *)b,IDECK_GAME_SIZE);
        if (v!=t->view || !ideck_same_view(v,b)) continue;
        uintptr_t p=b;
        for (;p<b+IDECK_GAME_SIZE;p+=0x1000) {
            unsigned prot=get_page_vprot((void *)p);
            if (prot & ~(VPROT_READ | VPROT_WRITE | VPROT_COMMITTED)) break;
        }
        if (p!=b+IDECK_GAME_SIZE) continue;
        *t=(struct ideck_ticket){0};
        if (!free_pages(v,(char *)b,IDECK_GAME_SIZE)) ++count;
    }
    return count;
}
