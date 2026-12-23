# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Private lsteamclient ABI selection for the Wine client transport.
Use the same upstream source pin and notice as pe_entry.py.
"""
from pathlib import Path
import re
from client017_abi import pinned
from paired_methods import part
from pe_entry import emit

CLIENT = 'ISteamClient_SteamClient023_'
SUB = 'ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed'
METHODS = {
    SUB: (151, 9),
    'steamclient_init': (0, 26),
    'steamclient_CreateInterface': (4, 24),
    'ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId': (174, 12),
    CLIENT + 'CreateSteamPipe': (3457, 12),
    CLIENT + 'BReleaseSteamPipe': (3458, 13),
    CLIENT + 'ConnectToGlobalUser': (3459, 16),
    CLIENT + 'GetISteamApps': (3472, 32),
}


def generate(root, out, *, known_interface=False, pipe_views=False, pipe_events=False):
    methods = dict(METHODS)
    if pipe_events:
        if not (known_interface and pipe_views):
            raise ValueError('Pipe events require pipe views')
        methods['steamclient_Steam_BGetCallback'] = (6, 29)
        methods['steamclient_callback_message_receive'] = (7, 16)
        methods['steamclient_Steam_FreeLastCallback'] = (8, 5)
    slots_client = {0: 'CreateSteamPipe', 1: 'BReleaseSteamPipe',
                    2: 'ConnectToGlobalUser', 15: 'GetISteamApps'}
    if pipe_views:
        methods[CLIENT + 'GetISteamUser'] = (3462, 32)
        methods[CLIENT + 'GetISteamUtils'] = (3466, 28)
        slots_client.update({5: 'GetISteamUser', 9: 'GetISteamUtils'})
    if known_interface:
        methods['steamclient_Steam_IsKnownInterface'] = (10, 9)
    client = pinned(root / 'winISteamClient.c',
                    '36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50')
    types = pinned(root / 'unixlib_generated.h',
                   'eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15')
    codes = re.findall(r'^    unix_(\w+),', types.split('enum unix_funcs\n{')[1], re.M)
    if len(codes) != 6556 or any(codes[v[0]] != k for k, v in methods.items()):
        raise ValueError('Review upstream dispatch changes')
    apps = pinned(root / 'winISteamApps.c',
                  '9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf')
    for source, prefix, slots in [
        (client, CLIENT, slots_client),
        (apps, 'ISteamApps_STEAMAPPS_INTERFACE_VERSION009_', {0: 'BIsSubscribed', 23: 'GetAppBuildId'}),
    ]:
        entries = re.findall(r'VTABLE_ADD_FUNC\(win' + prefix + r'(\w+)\)', source)
        if any(entries[index] != method for index, method in slots.items()):
            raise ValueError('Review upstream Windows vtables')
    emit(root, out)
    entry = (out / 'PrivateEntry.inc').read_text()
    blocks = [entry.split('#pragma pack(push,1)')[1].split('#pragma pack(pop)')[0]]
    sites = [entry.split('#else\n')[-1].rsplit('#endif', 1)[0]]
    if known_interface:
        unix = pinned(root / 'unixlib.h',
                      '38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787')
        main = pinned(root / 'steamclient_main.c',
                      'b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9')
        blocks.append(part(unix, '\nstruct steamclient_Steam_IsKnownInterface_params\n', '\n};'))
        sites.append('static ' + part(main, '\nint8_t CDECL Steam_IsKnownInterface(', '\n}'))
    if pipe_events:
        structs = pinned(root / 'steamclient_structs_generated.h',
                         'b193d004f55886175079931683c072e676245e98353ad524a3078ffb97185633')
        msg = part(structs, '\nstruct w64_CallbackMsg_t\n', '\n};')
        msg = msg.replace('W64_PTR(uint8_t *m_pubParam, m_pubParam, uint8_t *);', 'uint8_t *m_pubParam;')
        blocks.extend(['#pragma pack(push,8)', msg, '#pragma pack(pop)',
                       'typedef struct w64_CallbackMsg_t w_CallbackMsg_t;',
                       '_Static_assert(sizeof(w_CallbackMsg_t)==24,"Windows x64 callback");'])
        for name in ('Steam_BGetCallback', 'callback_message_receive', 'Steam_FreeLastCallback'):
            blocks.append(part(unix, '\nstruct steamclient_' + name + '_params\n', '\n};'))
        sites.append('static void *last_callback_data;')
        for name in ('Steam_FreeLastCallback', 'Steam_BGetCallback'):
            sites.append('static ' + part(main, '\nint8_t CDECL ' + name + '(', '\n}'))
    for name in methods:
        if name.startswith(CLIENT) or name == SUB:
            blocks.append(part(types, '\nstruct ' + name + '_params\n', '\n};'))
            start = re.findall(r'^.*__thiscall win' + name + r'\(', apps if name == SUB else client, re.M)
            if len(start) != 1:
                raise ValueError(name)
            sites.append('static ' + part(apps if name == SUB else client, start[0], '\n}'))
    checks = [f'_Static_assert(sizeof(struct {k}_params)=={v[1]},"{k}");'
              for k, v in methods.items()]
    enum = [f'    unix_{k}={v[0]},' for k, v in methods.items()]
    header = ['// Private lsteamclient declarations. Retain lsteamclient.LICENSE.',
              '#pragma once', '#include <stdint.h>', 'typedef uint64_t UINT64;',
              '#pragma pack(push,1)', *blocks, '#pragma pack(pop)',
              'enum {', *enum, '};', *checks]
    for n, lines in [('ClientUnixTypes.h', header), ('ClientEntryCalls.inc', sites)]:
        with (out / n).open('x') as f:
            f.write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    import sys
    generate(Path(sys.argv[1]), Path(sys.argv[2]))
