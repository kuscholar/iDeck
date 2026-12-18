#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Exercise Madeira's by-module fallback when no Unix shared object was loaded.

Host only. Other linked libraries are represented by distinct addresses.
No app, prefix, Steam client or game is opened. A change to the expected
fallback should trigger a new capability test before using the adapter.
"""
import re
import subprocess
import tempfile
from pathlib import Path


def between(source, begin, end):
    start = source.index(begin)
    return source[start:source.index(end, start)]


def harness(source):
    stubs = between(source, "static NTSTATUS ios_stub_unix_call(",
                    "/* DXMT's unix call table")
    bind = between(source, "static NTSTATUS ios_bind_unixlib_table(", "\n#endif")
    load = between(source, "static NTSTATUS load_builtin_unixlib(", "\n#endif\n    return status;")
    select = load[load.index("    if (status == STATUS_DLL_NOT_FOUND)"):]
    if "status = ios_bind_unixlib_table(" not in select:
        raise ValueError("Review the updated iOS binder")
    tables = sorted(set(re.findall(r"\(const void \*\)(\w+_unix_call_(?:wow64_)?funcs);", select)))
    declarations = "".join("static char " + table + "[1];\n" for table in tables)
    return r"""
#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
typedef int BOOL;
typedef uint32_t NTSTATUS;
typedef NTSTATUS (*unixlib_entry_t)(void *);
#define STATUS_NOT_SUPPORTED 0xc00000bbU
#define STATUS_DLL_NOT_FOUND 0xc0000135U
#define STATUS_SUCCESS 0
#define WARN_(module) ignore_warning
static void ignore_warning(const char *format, ...) {}
#define ios_wg_64bit_opted_in() 0
#define ios_dnsapi_unixlib_enabled() 0
#define win32u_unix_lib_init() abort_status()
static NTSTATUS abort_status(void) { abort(); }
struct builtin_module { const char *unix_path; };
struct image { const char *name; struct builtin_module builtin; };
static struct builtin_module *get_builtin_module(struct image *im) { return &im->builtin; }
static const char *ios_module_export_name(struct image *im) { return im->name; }
static int ios_module_mapped_file_name(struct image *im, char *buf, size_t n) { abort(); }
""" + declarations + stubs + bind + r"""
static NTSTATUS choose(struct image *module, BOOL wow, const void **funcs)
{
    struct builtin_module *builtin;
    NTSTATUS status = STATUS_DLL_NOT_FOUND;
""" + select + r"""
    return status;
}
int main(void)
{
    struct image metal = {"winemetal.dll", {NULL}};
    const void *table = NULL;
    if (choose(&metal, 0, &table) || table != dxmt_winemetal_unix_call_funcs) return 1;
    struct image cases[] = {
        {"steamclient64.dll", {NULL}},
        {"steamclient.dll", {NULL}},
        {"lsteamclient.dll", {NULL}},
        {"steamclient64.dll", {"lsteamclient.so"}}
    };
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        table = NULL;
        if (choose(&cases[i], 0, &table) || table != ios_stub_unix_call_table) return 2;
        uint32_t value = 0x12345678;
        for (size_t slot = 0; slot < IOS_STUB_TABLE_SIZE; ++slot) {
            if (ios_stub_unix_call_table[slot](&value) != STATUS_NOT_SUPPORTED ||
                value != 0x12345678) return 3;
        }
    }
    table = NULL;
    if (choose(&cases[1], 1, &table) != STATUS_NOT_SUPPORTED || table) return 4;
    printf("Metal selected, 4 x64 fallbacks, %d unsupported slots each, wow64 refused\n",
           IOS_STUB_TABLE_SIZE);
    return 0;
}
"""


def main():
    root = Path(__file__).resolve().parents[3]
    source = (root / "build/ntdll-unix/virtual_ios.c").read_text()
    with tempfile.TemporaryDirectory() as temp:
        exe = Path(temp) / "selection"
        subprocess.run(["cc", "-std=gnu11", "-fsanitize=address,undefined",
                        "-fno-sanitize-recover=all", "-pthread", "-x", "c", "-",
                        "-o", str(exe)], input=harness(source), text=True, check=True)
        result = subprocess.run([str(exe)], stderr=subprocess.PIPE, text=True, timeout=10)
        if result.returncode:
            raise SystemExit(result.stderr or f"selector failed at check {result.returncode}")


if __name__ == "__main__":
    main()
