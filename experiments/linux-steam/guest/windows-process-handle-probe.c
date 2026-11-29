/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
 * Own parent/child Windows fixture. The staging directory must be private
 * and contain the pinned windows-exit-probe.c child as ideck-owned-child.exe.
 */
#include <windows.h>

enum { REPORT_MAGIC = 0x484b4449, REPORT_VERSION = 1, CHILD_EXIT = 7 };
enum probe_exit {
    BAD_PATH = 101,
    CREATE_FAILED,
    BAD_HANDLE,
    WAIT_FAILED_OR_TIMED_OUT,
    EXIT_UNAVAILABLE,
    REPORT_FAILED,
    UNEXPECTED_EXIT,
    MATCHED_EXIT = 44
};

static BOOL sibling_path(wchar_t *path, DWORD capacity, DWORD directory, const wchar_t *basename) {
    for (DWORD i = directory; i < capacity; ++i) {
        path[i] = basename[i - directory];
        if (!path[i]) return TRUE;
    }
    return FALSE;
}

static BOOL write_receipt(wchar_t *path, DWORD capacity, DWORD directory, DWORD child_pid,
                          DWORD child_exit) {
    const DWORD fields[] = {REPORT_MAGIC, REPORT_VERSION, GetCurrentProcessId(), child_pid, child_exit};
    DWORD written = 0;
    wchar_t final_path[MAX_PATH];
    for (DWORD i = 0; i < directory; ++i) final_path[i] = path[i];
    if (!sibling_path(path,capacity,directory,L"ideck-child-terminal.pending") ||
        !sibling_path(final_path,MAX_PATH,directory,L"ideck-child-terminal.bin"))
        return FALSE;

    HANDLE output = CreateFileW(path,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if (output == INVALID_HANDLE_VALUE) return FALSE;
    BOOL ready = WriteFile(output,fields,sizeof fields,&written,NULL) &&
        written == sizeof fields && FlushFileBuffers(output);
    if (!CloseHandle(output)) return FALSE;
    return ready && MoveFileW(path,final_path);
}

static unsigned run_probe(void) {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL,path,MAX_PATH);
    if (length < 4 || length >= MAX_PATH || path[1] != L':' || path[2] != L'\\') return BAD_PATH;
    DWORD directory = length;
    while (directory && path[directory - 1] != L'\\') --directory;
    if (directory <= 3 || !sibling_path(path,MAX_PATH,directory,L"ideck-owned-child.exe"))
        return BAD_PATH;

    STARTUPINFOW startup = {.cb = sizeof startup};
    PROCESS_INFORMATION child;
    if (!CreateProcessW(path,NULL,NULL,NULL,FALSE,0,NULL,NULL,&startup,&child))
        return CREATE_FAILED;

    unsigned result;
    DWORD code = 0;
    if (!CloseHandle(child.hThread) || !child.dwProcessId ||
        GetProcessId(child.hProcess) != child.dwProcessId)
        result = BAD_HANDLE;
    else if (WaitForSingleObject(child.hProcess,10000) != WAIT_OBJECT_0)
        result = WAIT_FAILED_OR_TIMED_OUT;
    else if (!GetExitCodeProcess(child.hProcess,&code) || code == STILL_ACTIVE)
        result = EXIT_UNAVAILABLE;
    else
        result = code == CHILD_EXIT ? MATCHED_EXIT : UNEXPECTED_EXIT;

    if (!CloseHandle(child.hProcess)) return BAD_HANDLE;
    if ((result == MATCHED_EXIT || result == UNEXPECTED_EXIT) &&
        !write_receipt(path,MAX_PATH,directory,child.dwProcessId,code))
        return REPORT_FAILED;
    return result;
}

void mainCRTStartup(void) { ExitProcess(run_probe()); }
