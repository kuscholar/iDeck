/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private Wine Unix library for a single retained Play. Only the admitted
 * initial thread may touch the local views. Linux owns the real factory,
 * dedicated pipe, global-user connection and Apps009. Local references
 * index those objects for this one lifetime. No account data on the wire. */
#include "PlayPipe.h"
#include "ClientUnixTypes.h"
#if !defined(IDECK_LAB_FACTORY_CALLS) || !defined(IDECK_LAB_GLOBAL_PIPE)
#error Requires the retained Linux factory
#endif

/* The Wine mapper alone can publish a verified base. The selector
 * associates it with this initial thread before the first call. */
extern int ideck_client_mapped(const void *);
static const void *client_image;
int ideck_wine_client_image(const void *module) {
    if (!ideck_client_mapped(module) || !ideck_wine_client_caller()) return 0;
    pthread_mutex_lock(&lock);
    int ok=lab_caller_locked() && ideck_client_mapped(module) &&
        (module==client_image || (!client_image && !lab_calls.calls));
    if (ok) client_image=module;
    pthread_mutex_unlock(&lock);
    return ok;
}
int ideck_wine_client_caller(void) {
    struct stat st;
    return ideck_wine_round_caller() && !lstat(lab_calls.path,&st) &&
        S_ISDIR(st.st_mode) && st.st_dev==lab_calls.dev && st.st_ino==lab_calls.ino &&
        st.st_uid==geteuid() && !(st.st_mode&077);
}

/* No PE arguments are accepted without a caller-provided region check.
 * A module name, thread ID or AppID alone does not admit a call. */
extern int ideck_client_region(const void *,size_t,int);
enum { CLIENT_DENIED=(int32_t)0xc0000022, CLIENT_ERROR=(int32_t)0xc0000001 };
static struct {
    uint64_t client,apps;
#ifdef IDECK_LAB_PIPE_EVENTS
    w_CallbackMsg_t *message;
    unsigned event,cookie;
#endif
    int32_t pipe,user;
    int busy;
} views;
static int client_text(const char *s,const char *expected,size_t len) {
    return s && ideck_client_region(s,len,0) && !memcmp(s,expected,len);
}
#ifdef IDECK_LAB_PIPE_EVENTS
/* Local phases, never valid wire methods. */
enum { EVENT_COPIED=64, EVENT_VALIDATED };
#endif
enum client_entry { ENTRY_REFUSED, ENTRY_FIRST, ENTRY_REPEAT, ENTRY_VERSION };
static enum client_entry client_enter(unsigned previous,void *block,size_t bytes) {
    if (!ideck_wine_client_caller() || !block || !ideck_client_region(block,bytes,1)) return 0;
    pthread_mutex_lock(&lock);
    enum client_entry entry=ENTRY_FIRST;
#ifdef IDECK_LAB_REPEAT_FACTORY
    /* Permit one more init/factory pair after the subscription read.
     * Select the transition while holding the same lock as admission. */
    if ((previous==0 && lab_calls.completed==IDECK_APP_SUBSCRIBED) ||
        (previous==IDECK_OPEN && lab_calls.completed==IDECK_RECHECK)) {
        previous=lab_calls.completed;
        entry=ENTRY_REPEAT;
    }
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (previous==0 && lab_calls.completed==IDECK_RESELECT) {
        previous=IDECK_RESELECT;
        entry=ENTRY_VERSION;
    }
#endif
#ifdef IDECK_LAB_APPS_SESSION
    /* A second PE init revalidates the same connection and must be
     * followed by exactly one factory or version lookup. */
    unsigned last=lab_calls.completed;
    bool connected=last==IDECK_CONNECT || last==IDECK_APP_BUILD ||
        last==IDECK_APP_SUBSCRIBED || last==IDECK_RESELECT || session_query(last);
#ifdef IDECK_LAB_PIPE_EVENTS
    if (last==EVENT_COPIED) connected=true;
#endif
    if ((!previous && connected) || (previous==IDECK_OPEN && last==IDECK_RECHECK)) {
        previous=last;
        entry=ENTRY_REPEAT;
    } else if (connected &&
#ifdef IDECK_LAB_PIPE_EVENTS
               last!=EVENT_COPIED &&
#endif
               (previous==IDECK_CONNECT || previous==IDECK_APP_BUILD ||
                             previous==IDECK_APP_SUBSCRIBED)) previous=last;
    const unsigned limit=IDECK_SESSION_LIMIT;
#else
    const unsigned limit=IDECK_ROUNDS;
#endif
    /* Local and wire calls share the original admission ceiling. */
    int ok=ideck_client_mapped(client_image) && lab_caller_locked() && !views.busy &&
        lab_calls.completed==previous && lab_calls.calls<limit+1;
    if (ok) { views.busy=1; ++lab_calls.calls; }
    else ++lab_calls.denied;
    pthread_mutex_unlock(&lock);
    return ok ? entry : ENTRY_REFUSED;
}
static int32_t client_leave(int ok,unsigned step) {
    pthread_mutex_lock(&lock);
    views.busy=0;
    if (!lab_caller_locked() || !ideck_client_mapped(client_image)) ok=0;
    if (ok) lab_calls.completed=step;
    if (!ok || step==IDECK_CLOSE) {
        views=(__typeof__(views)){0};
        client_image=NULL;
        lab_calls.done=1;
    }
    pthread_mutex_unlock(&lock);
    if (!ok) ideck_air_finish();
    return ok ? 0 : CLIENT_ERROR;
}
static int client_send(unsigned step,uint32_t *value) {
    return ideck_air_client_step(step,value) && ideck_wine_client_caller() &&
        ideck_client_mapped(client_image);
}
static int retained_client_views(void) {
    return views.client==IDECK_FACTORY && views.pipe==IDECK_CREATE &&
        views.user==IDECK_CONNECT &&
#ifdef IDECK_LAB_APPS_SESSION
        /* Linux already checked Apps009 at connect. The PE can ask
         * about its version before obtaining a local Apps view. */
        (!views.apps || views.apps==IDECK_APP_BUILD);
#else
        views.apps==IDECK_APP_BUILD;
#endif
}
static int32_t client_init(void *block) {
    struct steamclient_init_params *p=block;
    enum client_entry entry=client_enter(0,p,sizeof *p);
    if (!entry) return CLIENT_DENIED;
    unsigned step=IDECK_OPEN;
#if defined(IDECK_LAB_REPEAT_FACTORY) || defined(IDECK_LAB_APPS_SESSION)
    if (entry==ENTRY_REPEAT) step=IDECK_RECHECK;
#ifdef IDECK_LAB_PIPE_EVENTS
    /* FreeLastCallback first reloads the client. Revalidate the pipe's
     * User view before the PE frees its copy. Linux already released. */
    if (entry==ENTRY_REPEAT && views.event) step=IDECK_GET_USER;
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (entry==ENTRY_VERSION) step=IDECK_VERSION_OPEN;
#endif
#endif
    uint32_t result;
    int ok=(entry==ENTRY_FIRST || retained_client_views()) &&
        p->g_tmppath && !p->steam_app_id_unset &&
        client_text(p->steam_app_id,"2949320",8) &&
        p->ignore_child_processes_unset==1 && !p->ignore_child_processes &&
        client_send(step,&result);
#ifdef IDECK_LAB_PIPE_EVENTS
    if (step==IDECK_GET_USER) return client_leave(ok && result==1,EVENT_VALIDATED);
#endif
    return client_leave(ok,step);
}
static int32_t client_factory(void *block) {
    struct steamclient_CreateInterface_params *p=block;
    enum client_entry entry=client_enter(IDECK_OPEN,p,sizeof *p);
    if (!entry) return CLIENT_DENIED;
    unsigned step=IDECK_FACTORY;
#if defined(IDECK_LAB_REPEAT_FACTORY) || defined(IDECK_LAB_APPS_SESSION)
    if (entry==ENTRY_REPEAT) step=IDECK_RESELECT;
#endif
    uint32_t result;
    int ok=(entry==ENTRY_FIRST || retained_client_views()) &&
        !p->_ret.handle && client_text(p->name,"SteamClient023",sizeof "SteamClient023") &&
        (!p->return_code || ideck_client_region(p->return_code,sizeof(int),1)) &&
        client_send(step,&result);
    if (ok) {
        /* Linux's bind_factory already requires CreateInterface rc==0. */
        if (p->return_code) *p->return_code=0;
        if (entry==ENTRY_FIRST) views.client=IDECK_FACTORY;
        p->_ret.handle=views.client;
    }
    return client_leave(ok,step);
}
static int32_t client_create(void *block) {
    struct ISteamClient_SteamClient023_CreateSteamPipe_params *p=block;
    if (!client_enter(IDECK_FACTORY,p,sizeof *p)) return CLIENT_DENIED;
    uint32_t result;
    int ok=views.client && p->u_iface.handle==views.client && !p->_ret &&
        client_send(IDECK_CREATE,&result);
    if (ok) p->_ret=views.pipe=IDECK_CREATE;
    return client_leave(ok,IDECK_CREATE);
}
static int32_t client_connect(void *block) {
    struct ISteamClient_SteamClient023_ConnectToGlobalUser_params *p=block;
    if (!client_enter(IDECK_CREATE,p,sizeof *p)) return CLIENT_DENIED;
    uint32_t result;
    int ok=views.client && p->u_iface.handle==views.client && views.pipe &&
        p->hSteamPipe==views.pipe && !p->_ret && client_send(IDECK_CONNECT,&result);
    if (ok) p->_ret=views.user=IDECK_CONNECT;
    return client_leave(ok,IDECK_CONNECT);
}
#ifdef IDECK_LAB_PIPE_VIEWS
/* Local interface keys select a view on this live attempt only. Each
 * lookup, including a Windows cache hit, requires a fresh Linux reply. */
static int32_t client_view(unsigned op,uint64_t client,int32_t pipe,int32_t user,
                           const char *version,struct u_iface *out) {
    uint32_t found=0;
    int ok=retained_client_views() && client==views.client && pipe==views.pipe &&
        user==views.user && !out->handle &&
        (op==IDECK_GET_USER ? client_text(version,"SteamUser023",sizeof "SteamUser023") :
                              client_text(version,"SteamUtils011",sizeof "SteamUtils011")) &&
        client_send(op,&found) && found==1;
    int32_t status=client_leave(ok,op);
    if (!status) out->handle=op;
    return status;
}
static int32_t client_user(void *block) {
    struct ISteamClient_SteamClient023_GetISteamUser_params *p=block;
    if (!client_enter(IDECK_CONNECT,p,sizeof *p)) return CLIENT_DENIED;
    return client_view(IDECK_GET_USER,p->u_iface.handle,p->hSteamPipe,p->hSteamUser,
                       p->pchVersion,&p->_ret);
}
static int32_t client_utils(void *block) {
    struct ISteamClient_SteamClient023_GetISteamUtils_params *p=block;
    if (!client_enter(IDECK_CONNECT,p,sizeof *p)) return CLIENT_DENIED;
    return client_view(IDECK_GET_UTILS,p->u_iface.handle,p->hSteamPipe,views.user,
                       p->pchVersion,&p->_ret);
}
#endif
static int32_t client_apps(void *block) {
    struct ISteamClient_SteamClient023_GetISteamApps_params *p=block;
    if (!client_enter(IDECK_CONNECT,p,sizeof *p)) return CLIENT_DENIED;
    /* CONNECT resolved Apps009 on the dedicated pipe. Only expose that
     * view once. Its identity is rechecked by the next Linux method. */
    int ok=views.client && p->u_iface.handle==views.client && views.pipe && views.user &&
        p->hSteamPipe==views.pipe && p->hSteamUser==views.user && !p->_ret.handle &&
        !views.apps && client_text(p->pchVersion,"STEAMAPPS_INTERFACE_VERSION009",
                                    sizeof "STEAMAPPS_INTERFACE_VERSION009") &&
        ideck_wine_client_caller();
    if (ok) p->_ret.handle=views.apps=IDECK_APP_BUILD;
    return client_leave(ok,IDECK_CONNECT);
}
static int32_t client_build(void *block) {
    struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params *p=block;
    if (!client_enter(IDECK_CONNECT,p,sizeof *p)) return CLIENT_DENIED;
    uint32_t result;
    int ok=views.apps && p->u_iface.handle==views.apps && !p->_ret &&
        client_send(IDECK_APP_BUILD,&result);
    if (ok) p->_ret=(int32_t)result;
    return client_leave(ok,IDECK_APP_BUILD);
}
static int32_t client_subscribed(void *block) {
    struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed_params *p=block;
    if (!client_enter(IDECK_APP_BUILD,p,sizeof *p)) return CLIENT_DENIED;
    uint32_t result;
    int ok=views.apps && p->u_iface.handle==views.apps && !p->_ret &&
        client_send(IDECK_APP_SUBSCRIBED,&result);
    if (ok) p->_ret=(int8_t)result;
    return client_leave(ok,IDECK_APP_SUBSCRIBED);
}
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
/* Check the fixed prefix before reading a full candidate name. A
 * shorter string can end at a page boundary. Never forward PE text. */
static unsigned client_version_method(const char *name) {
#ifdef IDECK_LAB_VERSION_VIEWS
    if (!name || !ideck_client_region(name,7,0)) return 0;
    if (!memcmp(name,"SteamUt",7))
        return client_text(name,"SteamUtils011",sizeof "SteamUtils011") ? IDECK_KNOWN_UTILS : 0;
    if (!memcmp(name,"SteamUs",7))
        return client_text(name,"SteamUser023",sizeof "SteamUser023") ? IDECK_KNOWN_USER : 0;
    if (memcmp(name,"STEAMAP",7)) return 0;
#endif
    return client_text(name,"STEAMAPPS_INTERFACE_VERSION009",
                       sizeof "STEAMAPPS_INTERFACE_VERSION009") ? IDECK_KNOWN_APPS : 0;
}
static int32_t client_known_interface(void *block) {
    struct steamclient_Steam_IsKnownInterface_params *p=block;
#ifdef IDECK_LAB_APPS_SESSION
    if (!client_enter(IDECK_RECHECK,p,sizeof *p)) return CLIENT_DENIED;
#else
    if (!client_enter(IDECK_VERSION_OPEN,p,sizeof *p)) return CLIENT_DENIED;
#endif
    uint32_t result=0;
    unsigned method=retained_client_views() && !p->_ret ? client_version_method(p->version) : 0;
    int ok=method && client_send(method,&result) && result==1;
    int32_t status=client_leave(ok,method);
    p->_ret=status ? 0 : (int8_t)result;
    return status;
}
#endif
#ifdef IDECK_LAB_PIPE_EVENTS
/* Slot 6 exposes only a fieldless callback from this poll. No callbacks
 * from a different pipe or earlier call are eligible for slot 7. */
static int event_output(w_CallbackMsg_t *msg,void *args,size_t n) {
    uintptr_t m=(uintptr_t)msg, a=(uintptr_t)args;
    return msg && !(m%_Alignof(w_CallbackMsg_t)) &&
        (m<a ? a-m>=sizeof *msg : m-a>=n) &&
        ideck_client_region(msg,sizeof *msg,1);
}
static int32_t client_poll(void *block) {
    struct steamclient_Steam_BGetCallback_params *p=block;
    if (!client_enter(IDECK_RECHECK,p,sizeof *p)) return CLIENT_DENIED;
    w_CallbackMsg_t *msg=p->w_msg;
    uint32_t id=0;
    int ok=retained_client_views() && !views.event && !p->ignored &&
        !p->_ret && !p->cookie && p->pipe==(uint32_t)views.pipe &&
        lab_calls.calls+4<=IDECK_SESSION_LIMIT+1 && event_output(msg,p,sizeof *p) &&
        client_send(IDECK_POLL,&id) && event_output(msg,p,sizeof *p) && p->w_msg==msg;
    if (ok && id==IDECK_NO_EVENT) return client_leave(1,IDECK_CONNECT);
    if (!ok || !session_event(id)) return client_leave(0,IDECK_POLL);
    views.event=id;
    views.message=msg;
    views.cookie=lab_calls.calls;
    int32_t status=client_leave(1,IDECK_POLL);
    if (!status) {
        *msg=(w_CallbackMsg_t){.m_hSteamUser=views.user,.m_iCallback=(int32_t)id,.m_cubParam=1};
        p->cookie=views.cookie;
        p->_ret=1;
    }
    return status;
}
static int32_t client_receive(void *block) {
    struct steamclient_callback_message_receive_params *p=block;
    if (!client_enter(IDECK_POLL,p,sizeof *p)) return CLIENT_DENIED;
    w_CallbackMsg_t *msg=p->w_msg;
    int ok=views.cookie && p->cookie==views.cookie && msg==views.message &&
        event_output(msg,p,sizeof *p) && msg->m_hSteamUser==views.user &&
        msg->m_iCallback==(int32_t)views.event && msg->m_cubParam==1 &&
        msg->m_pubParam;
    /* The one Windows byte is padding. It must be independent of
     * both parameter blocks. Never read Linux event memory. */
    if (ok) {
        uint8_t *byte=msg->m_pubParam;
        ok=(uintptr_t)byte-(uintptr_t)p>=sizeof *p &&
            (uintptr_t)byte-(uintptr_t)msg>=sizeof *msg && ideck_client_region(byte,1,1);
        if (ok) *byte=0;
    }
    views.message=NULL;
    views.cookie=0;
    return client_leave(ok,EVENT_COPIED);
}
static int32_t client_free_event(void *block) {
    struct steamclient_Steam_FreeLastCallback_params *p=block;
    if (!client_enter(EVENT_VALIDATED,p,sizeof *p)) return CLIENT_DENIED;
    int ok=retained_client_views() && session_event(views.event) && !p->_ret &&
        p->pipe==(uint32_t)views.pipe;
    views.event=0;
    int32_t status=client_leave(ok,IDECK_GET_USER);
    if (!status) p->_ret=1;
    return status;
}
#endif
static int32_t client_release(void *block) {
    struct ISteamClient_SteamClient023_BReleaseSteamPipe_params *p=block;
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (!client_enter(IDECK_KNOWN_APPS,p,sizeof *p)) return CLIENT_DENIED;
#elif defined(IDECK_LAB_REPEAT_FACTORY)
    if (!client_enter(IDECK_RESELECT,p,sizeof *p)) return CLIENT_DENIED;
#else
    if (!client_enter(IDECK_APP_SUBSCRIBED,p,sizeof *p)) return CLIENT_DENIED;
#endif
    uint32_t result;
    int ok=views.client && p->u_iface.handle==views.client && views.pipe &&
        p->hSteamPipe==views.pipe && !p->_ret && client_send(IDECK_CLOSE,&result);
    if (ok) p->_ret=1;
    return client_leave(ok,IDECK_CLOSE);
}
/* Unused calls retain Madeira's unsupported result. Never truncate
 * indices, widen the Wine guard, or route a Steam module to lab_pump. */
int32_t (*const ideck_wine_client_table[4096])(void *)={
#if defined(IDECK_LAB_KNOWN_INTERFACE) || defined(IDECK_LAB_APPS_SESSION)
#ifdef IDECK_LAB_PIPE_EVENTS
    [6]=client_poll, [7]=client_receive, [8]=client_free_event,
#endif
    [10]=client_known_interface,
#endif
    [0]=client_init, [4]=client_factory, [151]=client_subscribed, [174]=client_build,
    [3457]=client_create, [3458]=client_release, [3459]=client_connect,
#ifdef IDECK_LAB_PIPE_VIEWS
    [3462]=client_user, [3466]=client_utils,
#endif
    [3472]=client_apps
};
