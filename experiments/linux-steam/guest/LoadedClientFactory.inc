/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Only the original Linux Play SDK thread can borrow this reference.
 * Never load a missing module or transfer client objects out of Linux. */
extern void *dlopen(const char *, int);
extern int dlclose(void *);

struct loaded_client_factory {
    void *module;
#ifdef IDECK_LAB_PLAY_RETIREMENT
    int *release_failed;
#endif
#ifdef IDECK_LAB_CLIENT017
    void *client017;
#endif
    void *client;
    void *(*create)(const char *,int *);
};

/* The module reference outlives all borrowed interfaces and the dedicated
 * pipe. It never owns the original SDK user, pipe, or login. */
static bool release_factory(struct loaded_client_factory *f) {
    void *module=f->module;
#ifdef IDECK_LAB_PLAY_RETIREMENT
    int *failed=f->release_failed;
#endif
    *f=(struct loaded_client_factory){0};
    bool ok=!module || !dlclose(module);
#ifdef IDECK_LAB_PLAY_RETIREMENT
    if (!ok && failed) *failed=1;
#endif
    return ok;
}

static unsigned bind_factory(struct loaded_client_factory *f,void *sdk_client) {
    enum { linux_lazy = 1, linux_noload = 4 };
    if (f->module || !sdk_client) return 10;
    void *module=dlopen("/Steam/linuxarm64/steamclient.so",linux_lazy|linux_noload);
    if (!module) return 10;
    f->module=module;
    f->create=dlsym(module,"CreateInterface");
    unsigned status=0;
    if (!f->create) status=11;
    else if (!dlsym(module,"Steam_BGetCallback") ||
             !dlsym(module,"Steam_FreeLastCallback") ||
             !dlsym(module,"Steam_GetAPICallResult") ||
             !dlsym(module,"Steam_IsKnownInterface") ||
             !dlsym(module,"Steam_NotifyMissingInterface") ||
             !dlsym(module,"Steam_ReleaseThreadLocalMemory")) status=12;
    else {
        int rc=-1;
        void *current=f->create("SteamClient023",&rc);
        if (!current || rc) status=13;
        else if (current!=sdk_client) status=14;
        else {
            rc=-1;
#ifdef IDECK_LAB_CLIENT017
            f->client017=f->create("SteamClient017",&rc);
            if (!f->client017 || rc) status=15;
#else
            if (!f->create("SteamClient017",&rc) || rc) status=15;
#endif
            else f->client=current;
        }
    }
    if (status && !release_factory(f)) return 16;
    return status;
}

#ifdef IDECK_LAB_GLOBAL_PIPE
static bool same_factory(const struct loaded_client_factory *f,void *sdk) {
    void *(*view)(const char *)=dlsym(sdk,"SteamInternal_CreateInterface");
    int rc=-1;
    return f->module && f->create && f->client && view &&
        view("SteamClient023")==f->client && f->create("SteamClient023",&rc)==f->client && !rc;
}
#else
static unsigned check_loaded_factory(void *sdk_client) {
    struct loaded_client_factory f={0};
    unsigned status=bind_factory(&f,sdk_client);
    return release_factory(&f) ? status : 16;
}
#endif
