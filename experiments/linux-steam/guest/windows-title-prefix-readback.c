/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
 * Owned Windows control. No Steam API, account, cloud or game operation. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static const wchar_t program_path[] =
    L"C:\\SteamLibrary\\steamapps\\common\\Owned fixture\\bin\\owned.exe";
static const wchar_t working_path[] =
    L"C:\\SteamLibrary\\steamapps\\common\\Owned fixture\\data";

static int path_matches(const wchar_t *actual, const wchar_t *expected) {
    if (actual[0] == L'\\' && actual[1] == L'\\' && actual[2] == L'?' && actual[3] == L'\\')
        actual += 4;
    return CompareStringOrdinal(actual, -1, expected, -1, TRUE) == CSTR_EQUAL;
}

static int file_bytes(const wchar_t *name, const char *expected, DWORD count) {
    HANDLE handle = CreateFileW(name, GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (handle == INVALID_HANDLE_VALUE) return 0;
    char bytes[32];
    DWORD size = 0;
    int result = count <= sizeof bytes &&
                 ReadFile(handle, bytes, count, &size, NULL) &&
                 size == count;
    for (DWORD i = 0; result && i < count; ++i)
        if (bytes[i] != expected[i]) result = 0;
    CloseHandle(handle);
    return result;
}

static int run_control(void) {
    wchar_t path[MAX_PATH];
    DWORD size = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (!size || size >= MAX_PATH || !path_matches(path, program_path)) return 21;
    size = GetCurrentDirectoryW(MAX_PATH, path);
    if (!size || size >= MAX_PATH || !path_matches(path, working_path)) return 22;
    if (!file_bytes(L"readback-marker.txt", "ideck-owned-bind", 16)) return 23;
    if (!file_bytes(program_path, "MZ", 2)) return 24;

    HANDLE sibling = CreateFileW(
        L"C:\\SteamLibrary\\steamapps\\common\\Other title\\other.exe",
        GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (sibling != INVALID_HANDLE_VALUE) { CloseHandle(sibling); return 25; }
    DWORD error = GetLastError();
    if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) return 26;
    static const char receipt[] = "owned-win32-paths-v1";
    HANDLE result = CreateFileW(L"windows-path-readback.txt", GENERIC_WRITE, 0,
                                NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (result == INVALID_HANDLE_VALUE) return 27;
    DWORD written = 0;
    BOOL success = WriteFile(result, receipt, sizeof receipt - 1, &written, NULL);
    BOOL closed = CloseHandle(result);
    return success && written == sizeof receipt - 1 && closed ? 0 : 28;
}

void mainCRTStartup(void) {
    ExitProcess((UINT)run_control());
}
