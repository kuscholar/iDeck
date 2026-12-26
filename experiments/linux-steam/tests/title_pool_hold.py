# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Apply only to the Lab copy after the retained-frontend and title stages."""
import hashlib


def changed(source, digest, old, new):
    if hashlib.sha256(source).hexdigest() != digest or source.count(old) != 1:
        raise ValueError("unexpected staged Lab source")
    return source.replace(old, new)


def allocator(source):
    # Limit the initial *inaccessible* placeholder, never the runtime request.
    # Keep the existing size search when the executable window is not held.
    return changed(source, "6a1515bc52607cbb26c82bd369a15b1591c5d9d052a837530914f8ca66d4a67f",
        b"    for (sz = 1024ul << 20; sz >= minimum; sz -= (16ul << 20)) {",
        b"""    vm_size_t maximum = 1024ul << 20;
    if (minimum == (128ul << 20)) {
        char **args = *_NSGetArgv();
        int count = *_NSGetArgc();
        for (int i = 1; i < count; ++i)
            if (args[i] && !strcmp(args[i], "linux-steam-original-ratatan"))
                maximum = 512ul << 20;
    }
    for (sz = maximum; sz >= minimum; sz -= (16ul << 20)) {""")


def startup(source):
    return changed(source, "f6b4eaa372a3660d0c38b9b38e79724ef8cb663137cc1b5e89db9938a59b8b9f",
        b'                    hold = ideck_title_span_prepare();',
        b'''                    hold = ideck_title_span_prepare();
                    snprintf(receipt, sizeof receipt,
                             "IDECK_LAB_POOL_HOLD_V1 early_bytes=%lu spare_status=%d spare_bytes=%llu",
                             madeira_early_pool_size, spare_status,
                             title_spare ? (unsigned long long)spare_bytes : 0ull);
                    ideck_native_log_line(receipt);''')
