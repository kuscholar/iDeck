#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Generate one disposable Wine translation unit for private Lab builds."""
import hashlib
from pathlib import Path


def stage(stock, app):
    if hashlib.sha256(stock).hexdigest() != (
            '8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b'):
        raise ValueError('Review Wine mapper changes')
    source = stock.decode()

    def insert(anchor, code):
        nonlocal source
        if source.count(anchor) != 1:
            raise ValueError(anchor)
        source = source.replace(anchor, code + anchor)

    insert('static NTSTATUS load_builtin_unixlib( void *module, BOOL wow, const void **funcs )',
           (app / 'WineClientMap.inc').read_text() + '\n')
    insert('        if (match && strstr(match, "winemetal")) {',
           (app / 'WineClientSelector.inc').read_text())
    insert("    ios_vh_note( 'd', view );", '    client_unmap(view->base);\n')
    insert('    if (!image_info->map_addr &&\n        (image_info->image_charact & IMAGE_FILE_DLL)',
           """    struct stat client_stamp;
    int client_pinned = !offset && shared_fd == -1 &&
        image_info->machine == IMAGE_FILE_MACHINE_AMD64 &&
        size >= CLIENT_PE_SIZE && size < CLIENT_PE_SIZE + 0x10000 &&
        client_pin_file(unix_fd, &client_stamp);

""")
    insert('#endif\n        *addr_ptr = view->base;\n        *size_ptr = size;\n        VIRTUAL_DEBUG_DUMP_VIEW( view );',
           """        if (client_pinned)
            client_publish_view(view->base, view->size, unix_fd, &client_stamp, status);
""")
    return source + '\n' + (app / 'WineClientRegion.inc').read_text()


if __name__ == '__main__':
    import sys
    source, output = map(Path, sys.argv[1:])
    text = stage(source.read_bytes(), Path(__file__).resolve().parents[1] / 'app')
    with output.open('x') as f:
        f.write(text)
