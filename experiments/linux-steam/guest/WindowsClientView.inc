/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private x64 caller of the pinned upstream Windows factory and vtables.
 * No constructor or replacement exports. Inspect the title SDK separately. */
struct w_iface;
typedef void *(*client_factory_fn)(const char *,int *);
typedef int32_t (*client_pipe_fn)(struct w_iface *);
typedef int8_t (*client_release_fn)(struct w_iface *,int32_t);
typedef int32_t (*client_connect_fn)(struct w_iface *,int32_t);
typedef void *(*client_apps_fn)(struct w_iface *,int32_t,int32_t,const char *);
typedef int8_t (*apps_subscribed_fn)(struct w_iface *);
typedef int32_t (*apps_build_fn)(struct w_iface *);

typedef int8_t (*known_interface_fn)(const char *);
static unsigned probe_client(client_factory_fn factory, int (*observe)(uint32_t),
                             known_interface_fn known) {
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (!known) return 92;
#else
    (void)known;
#endif
    int result=-1;
    if (!factory || !observe) return 80;
    struct w_iface *client=factory("SteamClient023",&result);
    if (!client || result!=0) return 81;
    void **table;
    __builtin_memcpy(&table,client,sizeof table);
    if (!table || !table[0] || !table[1] || !table[2] || !table[15]) return 82;
    int32_t pipe=((client_pipe_fn)table[0])(client);
    if (pipe<=0) return 83;
    int32_t user=((client_connect_fn)table[2])(client,pipe);
    if (user<=0) return 84;
    struct w_iface *apps=((client_apps_fn)table[15])(
        client,user,pipe,"STEAMAPPS_INTERFACE_VERSION009");
    if (!apps) return 85;
    void **methods;
    __builtin_memcpy(&methods,apps,sizeof methods);
    if (!methods || !methods[0] || !methods[23]) return 86;
    int32_t build=((apps_build_fn)methods[23])(apps);
    if (build<=0) return 87;
    if (((apps_subscribed_fn)methods[0])(apps)!=1) return 90;
#ifdef IDECK_LAB_REPEAT_FACTORY
    /* Go back through the Windows export, including load_steamclient.
     * Require the cached view and keep the original pipe for release. */
    result=-1;
    if (factory("SteamClient023",&result)!=client || result!=0) return 91;
#endif
#ifdef IDECK_LAB_KNOWN_INTERFACE
    if (known("STEAMAPPS_INTERFACE_VERSION009")!=1) return 93;
#endif
    int saved=observe((uint32_t)build);
    if (!((client_release_fn)table[1])(client,pipe)) return 88;
    /* The probe result says the receipt was written. Only the receipt
     * itself describes how far the unmodified title SDK got. */
    return saved ? 0 : 89;
}
