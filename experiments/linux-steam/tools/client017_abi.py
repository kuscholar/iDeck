# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Extract three unmodified type declarations into a private build directory.

ValveSoftware/Proton e78e12322b45bb31e95420a98d41e9aa13c2c07f, lsteamclient.
Keep upstream source, licenses, derived headers and linked binaries private.
"""
import hashlib
from pathlib import Path

NAMES = ('u_ISteamClient_SteamClient017', 'u_ISteamUtils_SteamUtils009',
         'u_ISteamApps_STEAMAPPS_INTERFACE_VERSION008')


def pinned(path, digest):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(path.name)
    return data.decode()


def declarations(root):
    types = pinned(root / 'steamclient_structs.h',
                   '8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688')
    source = pinned(root / 'unix_private_generated.h',
                    '7e5e6798fe54f649d35b000903436b77e8ff5ad2deae214a66ca0bf64a2c1cd0')
    sid, = [ln for ln in types.splitlines() if ln.endswith('} CSteamID;')]
    parts = []
    for name in NAMES:
        start = source.index('struct ' + name + '\n')
        parts.append(source[start:source.index('\n};', start)+3])
    return sid, parts


def emit(root, dest):
    sid, parts = declarations(root)
    with dest.open('x') as f:
        f.write('#pragma once\n#include <stdint.h>\n')
        f.write('#if !defined(__aarch64__) && !defined(__x86_64__)\n#error Requires 64-bit ABI\n#endif\n')
        f.write('#if defined(__x86_64__)\n#define U_CDECL __attribute__((sysv_abi))\n#else\n#define U_CDECL\n#endif\n')
        f.write(sid+'\nextern "C" {\n'+'\n'.join(parts)+'\n}\n#undef U_CDECL\n')
        f.write('static_assert(sizeof(void *)==8 && sizeof(CSteamID)==8, "Unexpected ABI");\n')


if __name__ == '__main__':
    import sys
    emit(Path(sys.argv[1]), Path(sys.argv[2]) / 'Client017ABI.h')
