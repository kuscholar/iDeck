#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Adapt only the disposable app bridge for the signed owned HTTP fixture."""


def replace_once(source, old, new):
    assert source.count(old) == 1, f"Private Wine bridge anchor changed: {old}"
    return source.replace(old, new)


def patched_server(source):
    """Keep the pre-Wine server handle tied to the owned report identity."""
    signature = 'int wineserver_start(const char *prefix_path) {'
    source = replace_once(source, signature, 'static '+signature.replace('wineserver_start', 'start_wineserver'))
    before, stop = source.split('void wineserver_stop(void) {', 1)
    assert 'ideck_server_zero_token' in before and 'IDECK_WINE_SERVER_MAIN_RETURNED_ZERO' in stop
    assert stop.rstrip().endswith('}') and stop.count('pthread_join(t, &value)') == 1
    return '#include <errno.h>\n#include <string.h>\n' + before + r'''
/* Scoped to the owned fixture, with no Windows game or Steam authorization. */
static pthread_mutex_t owned_server_lock = PTHREAD_MUTEX_INITIALIZER;
static struct ideck_wine_report_identity owned_server_report;
static pthread_t owned_server_thread;

int wineserver_start(const char *prefix_path) {
    pthread_mutex_lock(&owned_server_lock);
    int result = owned_server_thread || (g_wineserver_thread && !g_wineserver_running)
        ? -1 : start_wineserver(prefix_path);
    pthread_mutex_unlock(&owned_server_lock);
    return result;
}

int ideck_lab_owned_wineserver_start(const char *prefix, uint64_t sequence, const char *token) {
    struct ideck_wine_report_identity report;
    if (!prefix || ideck_lab_wine_report_identity(&report, sequence, token)) return EINVAL;
    pthread_mutex_lock(&owned_server_lock);
    struct ideck_wine_initial_snapshot observed;
    int error = ideck_lab_wine_initial_snapshot(&observed);
    if (!error && (observed.generation || owned_server_thread ||
                   g_wineserver_running || g_wineserver_thread)) error = EBUSY;
    if (!error) {
        if (start_wineserver(prefix)) error = EIO;
        else {
            owned_server_report = report;
            owned_server_thread = g_wineserver_thread;
        }
    }
    pthread_mutex_unlock(&owned_server_lock);
    return error;
}

/* Called with the owned server lock held. Keep a failed join observable and
 * preserve the handle until it can be positively joined. */
static int join_wineserver(unsigned *outcome) {
    *outcome = IDECK_WINE_SERVER_MAIN_UNKNOWN;
    pthread_t thread = g_wineserver_thread;
    if (!thread) return ENOENT;
    g_wineserver_should_stop = 1;
    void *value = NULL;
    int error = pthread_join(thread, &value);
    if (error) return error;
    if (value == &ideck_server_zero_token) *outcome = IDECK_WINE_SERVER_MAIN_RETURNED_ZERO;
    if (value == &ideck_server_nonzero_token) *outcome = IDECK_WINE_SERVER_MAIN_RETURNED_NONZERO;
    g_wineserver_thread = NULL;
    g_wineserver_running = 0;
    owned_server_thread = NULL;
    owned_server_report = (struct ideck_wine_report_identity){0};
    return 0;
}

void wineserver_stop(void) {
    pthread_mutex_lock(&owned_server_lock);
    unsigned outcome;
    int error = join_wineserver(&outcome);
    pthread_mutex_unlock(&owned_server_lock);
    if (error == ENOENT) (void)ideck_lab_wine_initial_report_server_join(0, 0, outcome);
    else (void)ideck_lab_wine_initial_report_server_join(1, error, outcome);
}

int ideck_lab_owned_wineserver_stop(uint64_t sequence, const char *token) {
    struct ideck_wine_report_identity report;
    if (ideck_lab_wine_report_identity(&report, sequence, token)) return EINVAL;
    pthread_mutex_lock(&owned_server_lock);
    struct ideck_wine_initial_snapshot observed;
    int error = ideck_lab_wine_initial_snapshot(&observed);
    if (!error && observed.generation) error = EBUSY;
    if (!error && (!owned_server_thread || g_wineserver_thread != owned_server_thread ||
                   owned_server_report.capture_sequence != report.capture_sequence ||
                   strcmp(owned_server_report.report_token, report.report_token))) error = ESTALE;
    if (!error) {
        unsigned outcome;
        error = join_wineserver(&outcome);
        if (!error && outcome != IDECK_WINE_SERVER_MAIN_RETURNED_ZERO) error = EIO;
    }
    pthread_mutex_unlock(&owned_server_lock);
    return error;
}
'''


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
