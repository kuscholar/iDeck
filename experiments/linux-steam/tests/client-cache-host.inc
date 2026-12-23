/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host OS and allocator fixtures for the pinned upstream interface cache.
 * Only the Wine fixture thread touches the cache. */
struct list { struct list *next,*prev; };
#define LIST_INIT(head) { &(head), &(head) }
#define LIST_FOR_EACH_ENTRY(pos,head,type,field) \
    for (struct list *it=(head)->next; it!=(head) && \
         ((pos)=(type *)((char *)it - offsetof(type,field))); it=it->next)
static void list_add_tail(struct list *head,struct list *node) {
    node->next=head;
    node->prev=head->prev;
    node->prev->next=node;
    head->prev=node;
}
static int steamclient_cs;
#define EnterCriticalSection(p) assert((p)==&steamclient_cs && !steamclient_cs++)
#define LeaveCriticalSection(p) assert((p)==&steamclient_cs && steamclient_cs--==1)
#define HeapAlloc(h,f,n) malloc(n)
#define ERR(...) ((void)0)
typedef struct w_iface *(*iface_constructor)(struct u_iface);
static unsigned client_constructions,app_constructions;
static struct w_iface *new_client(struct u_iface u) {
    static struct w_iface replacement;
    struct w_iface *w=client_constructions++ ? &replacement : &wclient;
    w->u_iface=u;
    return w;
}
static struct w_iface *new_apps(struct u_iface u) {
    assert(!app_constructions++);
    wapps.u_iface=u;
    return &wapps;
}
#ifdef IDECK_LAB_PIPE_VIEWS
static struct w_iface wuser,wutils;
static struct w_iface *new_user(struct u_iface u) {
    assert(!wuser.u_iface.handle && u.handle==IDECK_GET_USER);
    wuser.u_iface=u;
    return &wuser;
}
static struct w_iface *new_utils(struct u_iface u) {
    assert(!wutils.u_iface.handle && u.handle==IDECK_GET_UTILS);
    wutils.u_iface=u;
    return &wutils;
}
#endif
static iface_constructor find_iface_constructor(const char *name) {
#ifdef IDECK_LAB_PIPE_VIEWS
    if (!strcmp(name,"SteamUser023")) return new_user;
    if (!strcmp(name,"SteamUtils011")) return new_utils;
#endif
    if (!strcmp(name,exact_name)) return new_client;
    if (!strcmp(name,exact_apps)) return new_apps;
    return NULL;
}
static int allocated_from_steamclient_dll(const void *p) {
    return mode==192 && p==&wclient;
}
#include "PinnedClientCache.inc"
#undef ERR
#undef HeapAlloc
#undef LeaveCriticalSection
#undef EnterCriticalSection
#undef LIST_FOR_EACH_ENTRY
#undef LIST_INIT
static void free_fixture_cache(void) {
    assert(!steamclient_cs);
    struct list *head=&steamclient_interfaces;
    while (head->next!=head) {
        struct steamclient_interface *entry=(void *)head->next;
        head->next=entry->entry.next;
        free((void *)entry->name);
        free(entry);
    }
    head->prev=head;
}
