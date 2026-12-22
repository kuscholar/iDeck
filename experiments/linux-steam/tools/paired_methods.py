# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Private build only. Extract unmodified 64-bit Linux method bodies
and their exact packed argument types at the client017_abi.py revision.
Keep the generated output with upstream notices outside the repository.
"""
from client017_abi import pinned
from pathlib import Path

CURRENT = ('ISteamClient_SteamClient023', 'ISteamUser_SteamUser023', 'ISteamUtils_SteamUtils011')
UNITS = {
    CURRENT[0]: (
        '6338e896cdf7a0bf350aac8c17a35293088f4cc848f490ada8c7cd466830bc27',
        ('GetISteamUtils', 'GetISteamUser')),
    CURRENT[1]: (
        '2f876b2beca8948d058d1d0a4138c35fc66dd8cac000067283e78a9ed90b4ff3',
        ('BLoggedOn',)),
    CURRENT[2]: (
        '04d0713bceb4069f7bfdee4d597994ac818c6ab707819d5433dbaea3360f0622',
        ('GetAppID',)),
    'ISteamApps_STEAMAPPS_INTERFACE_VERSION008': (
        '664efdf186d559e87c9791446f60406dd52aaeb3b18841eec887729d3fa1c860',
        ('BIsSubscribed', 'GetAppBuildId')),
    'ISteamApps_STEAMAPPS_INTERFACE_VERSION009': (
        '20e64818d61320bd98e52256725b920c7ee036d91939ad1d4b7268a40d6bdb1e',
        ('GetAppBuildId', 'BIsSubscribed')),
    'ISteamClient_SteamClient017': (
        'c9cf661549901991baa68bd4fd46c4067cfabc4935b3872602fda850ef9be795',
        ('GetISteamUtils', 'GetISteamApps')),
    'ISteamUtils_SteamUtils009': (
        'b7dd814619d0df187faa5ed0979834f3b4d550bf4109e7de578a380bb5f641c1',
        ('GetAppID',)),
}


def part(text, prefix, suffix):
    if text.count(prefix) != 1:
        raise ValueError(prefix)
    start = text.index(prefix)
    return text[start:text.index(suffix, start) + len(suffix)]


def emit_methods(root, dest, *, with_current=False):
    structs = pinned(root / 'steamclient_structs.h',
                     '8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688')
    params = pinned(root / 'unixlib_generated.h',
                    'eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15')
    types = pinned(root / 'unix_private_generated.h',
                   '7e5e6798fe54f649d35b000903436b77e8ff5ad2deae214a66ca0bf64a2c1cd0')
    apps = part(types, '\nstruct u_ISteamApps_STEAMAPPS_INTERFACE_VERSION009\n', '\n};')
    current = [part(types, '\nstruct u_' + name + '\n', '\n};') for name in CURRENT] if with_current else []
    extra = ''
    if with_current:
        extra = 'struct SteamNetworkingIdentity_144;'
        for name in ('CGameID', 'SteamIPAddress_t'):
            line, = (s for s in structs.splitlines() if s.endswith('} ' + name + ';'))
            extra += line + '\n'
    iface = part(structs, '\nstruct u_iface\n', '\n};')
    calls, blocks = [], []
    for unit, (digest, methods) in UNITS.items():
        if not with_current and unit in CURRENT:
            continue
        if not with_current and unit.endswith('INTERFACE_VERSION009'):
            methods = ('GetAppBuildId',)
        src = pinned(root / ('cpp' + unit + '.cpp'), digest)
        for method in methods:
            name = unit + '_' + method
            blocks.append(part(params, '\nstruct ' + name + '_params\n', '\n};'))
            calls.append(part(src, '\nNTSTATUS ' + name + '( void *args )\n', '\n}'))
    with dest.open('x') as f:
        f.write('// Private lsteamclient excerpts. Retain upstream LICENSE.\n')
        f.write('#pragma once\n#include "Client017ABI.h"\n')
        f.write('using UINT64=uint64_t; using UINT_PTR=uintptr_t; using NTSTATUS=int32_t;\n')
        f.write(apps + extra + "".join(current) + iface + '\n#pragma pack(push,1)\n')
        f.write('\n'.join(blocks) + '\n#pragma pack(pop)\n')
        f.write('#ifdef IDECK_DEFINE_GUEST_METHODS\nnamespace paired {\n' + '\n'.join(calls) + '\n}\n#endif\n')
    return [apps, *current] if with_current else apps


if __name__ == '__main__':
    import sys
    emit_methods(Path(sys.argv[1]), Path(sys.argv[2]) / 'PairedMethods.h')
