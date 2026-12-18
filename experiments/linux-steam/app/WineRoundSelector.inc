        if (!wow && modname && !strcmp(modname,"ideck-lab-rounds.exe") &&
            (!up || !strcmp(up,"ideck-lab-rounds.so"))) {
            extern int ideck_wine_round_caller(void);
            extern int32_t (*const ideck_wine_round_table[4096])(void *);
            if (!ideck_wine_round_caller()) return STATUS_ACCESS_DENIED;
            libname = "ideck-lab-rounds";
            funcs64 = (const void *)ideck_wine_round_table;
        } else
