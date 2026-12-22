/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
        /* Private x64 staging only. The ordinary Lab and installed titles
         * retain their original selectors. A basename is insufficient.
         * The loader must admit the exact verified image for this Play. */
        if (!wow && modname && !strcmp(modname,"lsteamclient.dll") &&
            (!up || !strcmp(up,"lsteamclient.so"))) {
            extern int ideck_wine_client_image(const void *);
            extern int32_t (*const ideck_wine_client_table[4096])(void *);
            if (!ideck_wine_client_image(module)) return STATUS_ACCESS_DENIED;
            libname = "lsteamclient";
            funcs64 = (const void *)ideck_wine_client_table;
        } else
