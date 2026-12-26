/* All table operations require virtual_mutex. Record exact private arena requests
 * at creation. The caller has already identified the game executable.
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
/* The game also reserves guarded return stacks and commits private
 * thread buffers directly. A dead thread need not have run its destructor.
 * Each view covers at least 2 MiB, so no two live starts share a bucket.
 * Retain exact addresses since only 64 KiB alignment is guaranteed. */
#define IDECK_BUFFER_UNIT 0x200000u
#define IDECK_RETURN_STACK 0x802000u
struct ideck_buffer_ticket {
    struct ideck_ticket ticket;
    uintptr_t base, bytes;
};
static struct ideck_buffer_ticket ideck_buffers[(IDECK_GAME_END-IDECK_GAME_LO)/IDECK_BUFFER_UNIT];

static struct ideck_buffer_ticket *ideck_buffer_at(uintptr_t b)
{
    if (b<IDECK_GAME_LO || b>=IDECK_GAME_END || (b&0xffff)) return NULL;
    return ideck_buffers+(b-IDECK_GAME_LO)/IDECK_BUFFER_UNIT;
}

static void ideck_record_buffer(struct file_view *v,void *actor,uintptr_t low,uintptr_t high,
                                uintptr_t align,unsigned type,unsigned prot,unsigned attr,unsigned vp)
{
    uintptr_t b=(uintptr_t)v->base, n=v->size;
    struct ideck_buffer_ticket *slot=ideck_buffer_at(b);
    const unsigned rw=VPROT_READ|VPROT_WRITE|VPROT_COMMITTED;
    if (!slot || !actor || low!=IDECK_GAME_LO || high!=IDECK_GAME_END-1 ||
        (align && align!=0x10000) || attr || n>IDECK_GAME_END-b ||
        v->ios_flags || !is_view_valloc(v) || v->protect!=vp) return;
    if (n==IDECK_RETURN_STACK) {
        if (type!=0x2000 || prot!=1 || vp) return;
    } else if ((n!=IDECK_BUFFER_UNIT && n!=2*IDECK_BUFFER_UNIT) ||
               type!=0x3000 || prot!=4 || vp!=rw) return;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(actor);
    if (l && l->index && !l->stopped && !l->invalid && !l->retired)
        *slot=(struct ideck_buffer_ticket){{v,l,l->index},b,n};
    pthread_mutex_unlock(&lifetime_lock);
}

static void ideck_release_buffers(struct ideck_lifetime *l)
{
    unsigned stacks=0, caches=0;
    const unsigned rw=VPROT_READ|VPROT_WRITE|VPROT_COMMITTED;
    for (unsigned i=0;i<sizeof(ideck_buffers)/sizeof(*ideck_buffers);i++) {
        struct ideck_buffer_ticket *slot=ideck_buffers+i;
        struct ideck_ticket *t=&slot->ticket;
        if (t->life!=l || t->generation!=l->index || !t->view) continue;
        uintptr_t b=slot->base, n=slot->bytes;
        struct file_view *v=find_view((void *)b,n);
        int stack=n==IDECK_RETURN_STACK;
        if (v!=t->view || (uintptr_t)v->base!=b || v->size!=n ||
            v->protect!=(stack?0:rw) || v->ios_flags || !is_view_valloc(v)) continue;
        uintptr_t off;
        for (off=0;off<n;off+=0x1000) {
            int guard=stack && (!off || off==n-0x1000);
            if (get_page_vprot((void *)(b+off))!=(guard?0:rw)) break;
        }
        if (off!=n) continue;
        *slot=(struct ideck_buffer_ticket){0};
        if (!free_pages(v,(char *)b,n)) {
            if (stack) ++stacks;
            else caches+=(unsigned)(n>>20);
        }
    }
    dprintf(2,"[ideck-game-buffers] retired generation=%u guarded=%u buffers=%uMiB\n",
            l->index,stacks,caches);
}

static void ideck_forget(struct file_view *view)
{
    struct ideck_ticket *t=ideck_ticket_at((uintptr_t)view->base);
    struct ideck_buffer_ticket *slot=ideck_buffer_at((uintptr_t)view->base);
    if (slot && slot->ticket.view==view) *slot=(struct ideck_buffer_ticket){0};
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
    ideck_release_buffers(l);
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
