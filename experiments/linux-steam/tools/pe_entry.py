# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Select PE-side call sites from the pinned lsteamclient source.
Private builds only. Retain the upstream license alongside the output.
"""
from client017_abi import pinned
from paired_methods import part
from pathlib import Path

# ValveSoftware/Proton e78e12322b45bb31e95420a98d41e9aa13c2c07f
def emit(root, dest):
    license_text = pinned(root / 'LICENSE',
                          '80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1')
    main = pinned(root / 'steamclient_main.c',
                  'b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9')
    apps = pinned(root / 'winISteamApps.c',
                  '9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf')
    unix = pinned(root / 'unixlib.h',
                  '38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787')
    structs = pinned(root / 'steamclient_structs.h',
                     '8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688')
    methods = pinned(root / 'unixlib_generated.h',
                     'eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15')
    method = 'ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId'
    types = [part(structs, '\nstruct u_iface\n', '\n};'),
             part(unix, '\nstruct steamclient_init_params\n', '\n};'),
             part(unix, '\nstruct steamclient_CreateInterface_params\n', '\n};'),
             part(methods, '\nstruct ' + method + '_params\n', '\n};')]
    sites = [part(main, '\nstatic BOOL get_env_win(', '\n}'),
             part(main, '\nstatic int load_steamclient(', '\n}'),
             'static ' + part(main, '\nvoid *CDECL CreateInterface(', '\n}'),
             'static ' + part(apps, '\nint32_t __thiscall win' + method + '(', '\n}')]
    selected = '// Private upstream excerpts. Keep lsteamclient.LICENSE.\n'
    selected += '#ifdef IDECK_ENTRY_TYPES\n#pragma pack(push,1)\n'
    selected += '\n'.join(types) + '\n#pragma pack(pop)\n#else\n'
    selected += '\n'.join(sites) + '\n#endif\n'
    with (dest / 'lsteamclient.LICENSE').open('x') as f:
        f.write(license_text)
    with (dest / 'PrivateEntry.inc').open('x') as f:
        f.write(selected)


if __name__ == '__main__':
    import sys
    emit(Path(sys.argv[1]), Path(sys.argv[2]))
