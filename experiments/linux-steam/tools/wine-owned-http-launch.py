#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Adapt only the disposable app bridge for the signed owned HTTP fixture."""


def replace_once(source, old, new):
    assert source.count(old) == 1, f"Private Wine bridge anchor changed: {old}"
    return source.replace(old, new)


def patched(source):
    signature = 'static void *wine_process_thread(void *arg) {'
    source = replace_once(source, signature, 'static char owned_fixture_marker;\n\n' + signature)
    steam_env = 'if ((dock_session && dock_session[0]'
    source = replace_once(source, steam_env, "if (arg == &owned_fixture_marker || (dock_session && dock_session[0]")
    args = '        if (madeira_args && *madeira_args) {'
    source = replace_once(source, args, r'''        char fixture_label[] = "--label=\"quoted value\"";
        char fixture_empty[] = "";
        char fixture_path[] = "C:\\two words\\";
        if (arg == &owned_fixture_marker) {
            extra_argv[extra_argc++] = fixture_label;
            extra_argv[extra_argc++] = fixture_empty;
            extra_argv[extra_argc++] = fixture_path;
        } else if (madeira_args && *madeira_args) {''')
    old_start = 'static int lab_wine_process_start(const char *prefix_path, const struct ideck_wine_report_identity *report) {'
    source = replace_once(source, old_start, old_start[:-3] + ', void *fixture) {')
    source = replace_once(source, 'wine_process_thread, NULL, report);', 'wine_process_thread, fixture, report);')
    source = replace_once(source, 'lab_wine_process_start(prefix_path, NULL);', 'lab_wine_process_start(prefix_path, NULL, NULL);')
    source = replace_once(source, '    return lab_wine_process_start(prefix_path, &report);\n}', r'''    return lab_wine_process_start(prefix_path, &report, NULL);
}

int ideck_lab_wine_start_owned_typed_fixture(const char *prefix_path, uint64_t sequence, const char *token)
{
    struct ideck_wine_report_identity report;
    if (!prefix_path || sequence != 1 || ideck_lab_wine_report_identity(&report, sequence, token)) return -1;
    const char *exe = getenv("MADEIRA_EXE");
    char expected[128];
    int length = snprintf(expected, sizeof expected, "C:\\ideck-owned-handle-%s\\ideck-owned-parent.exe",
                          report.report_token);
    if (!exe || length < 0 || (size_t)length >= sizeof expected || strcmp(exe, expected) ||
        getenv("MADEIRA_ARGS") || getenv("MADEIRA_DESKTOP") || getenv("MADEIRA_WORKDIR")) return -1;
    return lab_wine_process_start(prefix_path, &report, &owned_fixture_marker);
}

/* Read only this process's exception coverage. Port names stay private and
 * all returned rights are balanced, including multiple entries for one port. */
int ideck_lab_owned_wine_exception_coverage(uint32_t *coverage)
{
    exception_mask_t masks[EXC_TYPES_COUNT] = {0};
    exception_handler_t ports[EXC_TYPES_COUNT] = {0};
    exception_behavior_t behaviors[EXC_TYPES_COUNT];
    thread_state_flavor_t flavors[EXC_TYPES_COUNT];
    mach_msg_type_number_t count = EXC_TYPES_COUNT;
    const exception_mask_t tracked = EXC_MASK_BAD_ACCESS | EXC_MASK_BAD_INSTRUCTION | EXC_MASK_BREAKPOINT;
    mach_port_t task = mach_task_self();
    kern_return_t result = task_get_exception_ports(task, tracked, masks, &count, ports, behaviors, flavors);
    if (result != KERN_SUCCESS) return result;
    *coverage = 0;
    for (mach_msg_type_number_t index = 0; index < count; index++) {
        if (!MACH_PORT_VALID(ports[index])) continue;
        *coverage |= masks[index] & tracked;
        mach_port_deallocate(task, ports[index]);
    }
    return 0;
}''')
    return '#include <mach/mach.h>\n' + source
