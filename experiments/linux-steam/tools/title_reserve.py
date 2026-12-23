# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Apply only to a private title build with the Lab span owner linked.

Pass the text emitted by the client loader. Keep SDK selection independent.
The insertion follows cross-process dispatch in local NtAllocateVirtualMemory.
"""


def stage_title_reserve(source: str) -> str:
    anchor = '        /* task #35 DEMAND CENSUS:'
    if source.count(anchor) != 1 or 'ideck_title_span_on_reserve' in source:
        raise ValueError('Review Wine reserve site')
    code = r'''        if (!*ret && !zero_bits && !limit && *size_ptr == 0x1ffff000 &&
            type == MEM_RESERVE && protect == PAGE_NOACCESS)
        {
            extern int ideck_title_span_on_reserve(void);
            int released = ideck_title_span_on_reserve();
            if (released >= 0)
                dprintf(2, "[lab-title-span] first reserve release=%d\n", released);
        }
'''
    return source.replace(anchor, code + anchor)
