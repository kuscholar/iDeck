#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Check Darwin program name ownership after an embedded Wine worker exits."""

from pathlib import Path
import subprocess
import tempfile

src = Path(__file__).resolve().parents[3]
with tempfile.TemporaryDirectory(prefix="ideck-name-") as output:
    here = Path(output)
    for tag, flag, outcome in [("default", 0, 1), ("lab", 1, 0)]:
        code=(src/'build/ntdll-unix/env_ios.c').read_text()
        f=code.index('static void set_process_name( const char *name )')
        impl=code[f:code.index('\n}',f)+2]
        program=r"""
#include <assert.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#define HAVE_SETPROGNAME 1
#define WINE_IOS 1
""" + impl + r"""
static uintptr_t worker_name;
static void *fixture(void *arg) {
        char exe_path[512] = "C:\\SteamLibrary\\Owned fixture\\bin\\owned.exe";
        worker_name = (uintptr_t)strrchr(exe_path,'\\')+1;
        set_process_name(exe_path);
        return NULL;
}
int main(void) {
        const char *original=getprogname();
        pthread_t thread;
        assert(!pthread_create(&thread, NULL, fixture, NULL));
        assert(!pthread_join(thread,NULL));
        /* Compare addresses only. Never read from the expired stack. */
        const char *after=getprogname();
        int stale=(uintptr_t)after==worker_name;
        assert(stale==EXPECT_BORROWED);
        int preserved=after==original;
        if(stale) setprogname(original);
        else assert(after==original);
        assert(getprogname()==original);
        sqlite3 *db;
        assert(sqlite3_open(":memory:",&db)==SQLITE_OK);
        assert(sqlite3_exec(db,"CREATE TABLE paths(path TEXT PRIMARY KEY);INSERT INTO paths VALUES('a');UPDATE OR REPLACE paths SET path='b' WHERE path='a';",0,0,0)==SQLITE_OK);
        assert(sqlite3_changes(db)==1 && !sqlite3_close(db));
        printf("worker_pointer_after_join=%d original_preserved=%d post_safe_name_rename=ok\n",stale,preserved);
        return 0;
}
"""
        obj=here/(tag+'-control')
        subprocess.run(['xcrun','clang','-x','c','-std=gnu11','-Wall','-Werror','-O2','-DIDECK_LAB_RETAINED_FRONTEND='+str(flag),'-DEXPECT_BORROWED='+str(outcome),'-','-lsqlite3','-o',obj],text=True,input=program,check=True)
        print(tag,subprocess.check_output([obj],text=True).strip())
