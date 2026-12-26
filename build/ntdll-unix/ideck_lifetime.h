/* No worker is suspended or signalled. */
#define IDECK_GAME_MAX_TASKS 64
#define IDECK_GAME_MAX_WORKERS 1024
static pthread_mutex_t lifetime_lock = PTHREAD_MUTEX_INITIALIZER;
struct ideck_lifetime {
    void *peb;
    unsigned index, expected, entered, invalid, game, stopped, success, retired, probes;
    mach_port_t threads[IDECK_GAME_MAX_WORKERS];
};
static struct ideck_lifetime lifetimes[IDECK_GAME_MAX_TASKS];
static unsigned lifetime_count;
static struct ideck_lifetime *lifetime_lookup(void *peb)
{
    for (unsigned i=0; i<lifetime_count; ++i)
        if (lifetimes[i].peb==peb) return lifetimes+i;
    return NULL;
}
/* The array bounds simultaneous evidence, not all threads ever started.
 * Keep slot zero (the primary) and every live or uncertain port. Under
 * lifetime_lock, retire only matched create/entry pairs for which Mach
 * has already reported a dead name. Subtracting both counters preserves
 * any pending starts. No guest allocation is released here. */
static void lifetime_compact(struct ideck_lifetime *life)
{
    if (life->invalid || life->stopped || life->expected < life->entered ||
        life->entered < 2) return;
    unsigned kept=1;
    for (unsigned i=1; i<life->entered; ++i) {
        mach_port_t port=life->threads[i];
        mach_port_type_t type=0;
        if (mach_port_type(mach_task_self(),port,&type)==KERN_SUCCESS &&
            (type & MACH_PORT_TYPE_DEAD_NAME) &&
            mach_port_deallocate(mach_task_self(),port)==KERN_SUCCESS)
            continue;
        life->threads[kept++]=port;
    }
    life->expected-=life->entered-kept;
    for (unsigned i=kept; i<life->entered; ++i) life->threads[i]=MACH_PORT_NULL;
    life->entered=kept;
}
static void lifetime_pin(struct ideck_lifetime *life)
{
    if (life->entered==IDECK_GAME_MAX_WORKERS) lifetime_compact(life);
    if (life->entered>=IDECK_GAME_MAX_WORKERS) { life->invalid=1;return; }
    thread_t port=mach_thread_self();
    if (!MACH_PORT_VALID(port)) {life->invalid=1;return;}
    life->threads[life->entered++]=port;
}
void ideck_guest_boundary(void *peb, unsigned kind, int status)
{
    if (!peb || !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout()) return;
    int saved=errno;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(peb);
    if (!kind) {
        if (l) l->invalid=1;
        else if (peb && lifetime_count<IDECK_GAME_MAX_TASKS) {
            l=lifetimes+lifetime_count++;
            l->index=lifetime_count;
            l->peb=peb;
            l->expected=1;
            lifetime_pin(l);
        }
    } else if (l) {
        if (l->stopped) l->invalid=1;
        if (kind==1) l->expected++;
        if (kind==2 && !l->invalid) lifetime_pin(l);
        if (kind==3) {
            l->stopped=1;
            l->success=!status;
            if (!l->game || !l->success) {
                l->invalid=1;
                for (unsigned j=0;j<l->entered;j++)
                    mach_port_deallocate(mach_task_self(),l->threads[j]);
                l->entered=0;
            }
        }
        if (kind==4) l->invalid=1;
    }
    pthread_mutex_unlock(&lifetime_lock);
    errno=saved;
}
static unsigned ideck_ineligible(const struct ideck_lifetime *l,unsigned live,unsigned failed,int dead)
{
    return (l->invalid ? 1:0) | (!l->stopped ? 2:0) | (!l->success ? 4:0) |
           (l->expected!=l->entered ? 8:0) | (live ? 16:0) | (failed ? 32:0) |
           (!dead ? 64:0) | (!l->entered ? 128:0);
}
static unsigned ideck_release_spans(struct ideck_lifetime *);
#ifdef IDECK_GAME_LIFETIME
static unsigned ideck_release_bank(struct ideck_lifetime *);
static unsigned ideck_release_heap(struct ideck_lifetime *);
#endif
static void ideck_retire_previous(void *actor)
{
    extern int ios_peb_is_dead(const void *);
    int saved=errno;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *next=lifetime_lookup(actor);
    for (unsigned i=0;i<lifetime_count;i++) {
        struct ideck_lifetime *l=lifetimes+i;
        if (l->peb==actor) { l->game=1; continue; }
        if (!l->game || l->retired) continue;
        unsigned live=0, failed=0;
        for (unsigned j=0;j<l->entered;j++) {
            mach_port_type_t type=0;
            if (mach_port_type(mach_task_self(),l->threads[j],&type)!=KERN_SUCCESS) ++failed;
            else if (!(type & MACH_PORT_TYPE_DEAD_NAME)) ++live;
        }
        unsigned bad=ideck_ineligible(l,live,failed,ios_peb_is_dead(l->peb));
        if (!bad && !l->retired && next && next!=l && next->index>l->index &&
            !next->invalid && !next->stopped && next->entered &&
            next->entered==next->expected && !ios_peb_is_dead(actor) &&
            !ideck_registry_busy(l->peb) && ios_peb_is_dead(l->peb)) {
            ideck_release_spans(l);
#ifdef IDECK_GAME_LIFETIME
            ideck_release_bank(l);
            ideck_release_heap(l);
#endif
            l->retired=1;
            /* Release only our own extra references after every name was
             * verified dead. Never drop a registry-owned reference. */
            for (unsigned j=0;j<l->entered;j++) {
                mach_port_deallocate(mach_task_self(),l->threads[j]);
                l->threads[j]=MACH_PORT_NULL;
            }
        }
    }
    pthread_mutex_unlock(&lifetime_lock);
    errno=saved;
}

int ideck_finished_worker(void *peb)
{
    extern int ios_peb_is_dead(const void *);
    if (!peb || !ios_cef64_owned_layout() || !madeira_cef64_standalone_layout() || !ios_peb_is_dead(peb)) return 0;
    int ok=0;
    pthread_mutex_lock(&lifetime_lock);
    struct ideck_lifetime *l=lifetime_lookup(peb);
    if (l && l->game && l->stopped && l->success && !l->invalid && !l->retired &&
        l->expected==l->entered && ios_peb_is_dead(peb)) {
        thread_t me=pthread_mach_thread_np(pthread_self());
        if (MACH_PORT_VALID(me) && me!=l->threads[0])
            for (unsigned i=1;i<l->entered;i++)
                if (l->threads[i]==me) {
                    ok=1;
                    break;
                }
    }
    pthread_mutex_unlock(&lifetime_lock);
    return ok;
}
