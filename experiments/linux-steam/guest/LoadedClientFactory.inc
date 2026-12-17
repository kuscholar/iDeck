/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Only the original Linux Play SDK thread can borrow this reference.
 * Never load a missing module or transfer client objects out of Linux. */
extern void *dlopen(const char *, int);
extern int dlclose(void *);

static unsigned check_loaded_factory(void *sdk_client) {
    enum { linux_lazy = 1, linux_noload = 4 };
    void *module=dlopen("/Steam/linuxarm64/steamclient.so",linux_lazy|linux_noload);
    if (!module) return 10;
    void *(*factory)(const char *,int *)=dlsym(module,"CreateInterface");
    unsigned status=0;
    if (!factory) status=11;
    else if (!dlsym(module,"Steam_BGetCallback") ||
             !dlsym(module,"Steam_FreeLastCallback") ||
             !dlsym(module,"Steam_GetAPICallResult") ||
             !dlsym(module,"Steam_IsKnownInterface") ||
             !dlsym(module,"Steam_NotifyMissingInterface") ||
             !dlsym(module,"Steam_ReleaseThreadLocalMemory")) status=12;
    else {
        int rc=-1;
        void *current=factory("SteamClient023",&rc);
        if (!current || rc) status=13;
        else if (current!=sdk_client) status=14;
        else {
            rc=-1;
            if (!factory("SteamClient017",&rc) || rc) status=15;
        }
    }
    /* SDK shutdown remains the sole owner of the original user and pipe. */
    if (dlclose(module)) return 16;
    return status;
}
