/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "steam_api_common.h"
#if defined(IDECK_HOST_PRETEND_WINDOWS_PACKING) && !defined(_WIN32)
#undef VALVE_CALLBACK_PACK_SMALL
#define VALVE_CALLBACK_PACK_LARGE
#elif !defined(_WIN32)
#error Host controls must explicitly select the Windows layout.
#endif
#include "isteamhttp.h"
#include "isteamutils.h"

static_assert(sizeof(SteamAPICallCompleted_t) == 16, "Windows completion layout");
static_assert(sizeof(HTTPRequestCompleted_t) == 32, "Windows HTTP result layout");
static_assert(sizeof(bool) == 1, "SDK bool layout");
static_assert(offsetof(SteamAPICallCompleted_t, m_hAsyncCall) == 0 &&
              offsetof(SteamAPICallCompleted_t, m_iCallback) == 8 &&
              offsetof(SteamAPICallCompleted_t, m_cubParam) == 12, "Windows completion fields");
static_assert(offsetof(HTTPRequestCompleted_t, m_hRequest) == 0 &&
              offsetof(HTTPRequestCompleted_t, m_ulContextValue) == 8 &&
              offsetof(HTTPRequestCompleted_t, m_bRequestSuccessful) == 16 &&
              offsetof(HTTPRequestCompleted_t, m_eStatusCode) == 20 &&
              offsetof(HTTPRequestCompleted_t, m_unBodySize) == 24, "Windows HTTP result fields");

constexpr char submission_magic[] = "IDECK-LIVE-SUB2 ";
constexpr char result_magic[] = "IDECK-LIVE-RES2 ";
constexpr size_t magic_size = 16, report_size = 32, prefix_size = magic_size + report_size;
static_assert(sizeof submission_magic == magic_size + 1 && sizeof result_magic == magic_size + 1);
constexpr size_t submission_size = prefix_size + 20;
constexpr size_t result_size = prefix_size + sizeof(SteamAPICallCompleted_t) + sizeof(HTTPRequestCompleted_t);
constexpr uint64_t owned_context = 0x696465636b6c6162ULL;
constexpr char owned_body[] = "iDeck-owned HTTP result\n";
constexpr char submission_name[] = "ideck-owned-abi-submission.bin";
constexpr char result_name[] = "ideck-owned-abi.bin";

// Child status 7 is the existing owned parent fixture's expected success.
enum Outcome {
    matched = 7, bad_invocation = 100, bad_submission_file = 101,
    bad_result_file = 102, bad_protocol = 103, wrong_report = 104,
    bad_layout = 105, wrong_call = 106, wrong_request = 107, wrong_result = 108,
};

template<typename T>
static T read_value(const uint8_t *bytes) {
    T value;
    memcpy(&value, bytes, sizeof value);
    return value;
}

template<size_t N>
static bool read_exact(const char *path, uint8_t (&bytes)[N]) {
    FILE *file = fopen(path, "rb");
    if (!file) return false;
    const bool complete = fread(bytes, 1, N, file) == N && fgetc(file) == EOF && !ferror(file);
    return fclose(file) == 0 && complete;
}

static bool report_from_module(char *module, char (&report)[report_size]) {
    char *child = strrchr(module, '\\');
    if (!child || strcmp(child + 1, "ideck-owned-child.exe") != 0) return false;
    *child = '\0';
    const char *folder = strrchr(module, '\\');
    constexpr char prefix[] = "\\ideck-owned-handle-";
    if (!folder || strncmp(folder, prefix, sizeof prefix - 1) != 0) return false;
    const char *uuid = folder + sizeof prefix - 1;
    if (strlen(uuid) != 36) return false;
    size_t output = 0;
    for (size_t i = 0; i < 36; ++i) {
        const char digit = uuid[i];
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (digit != '-') return false;
        } else {
            if ((digit < '0' || digit > '9') && (digit < 'a' || digit > 'f')) return false;
            report[output++] = digit;
        }
    }
    return output == report_size;
}

static int verify(const char *directory, const char (&report)[report_size]) {
    char path[512];
    uint8_t submission[submission_size], result[result_size];
    int size = snprintf(path, sizeof path, "%s\\%s", directory, submission_name);
    if (size < 0 || static_cast<size_t>(size) >= sizeof path || !read_exact(path, submission))
        return bad_submission_file;
    size = snprintf(path, sizeof path, "%s\\%s", directory, result_name);
    if (size < 0 || static_cast<size_t>(size) >= sizeof path || !read_exact(path, result))
        return bad_result_file;
    if (memcmp(submission, submission_magic, magic_size) || memcmp(result, result_magic, magic_size))
        return bad_protocol;
    if (memcmp(submission + magic_size, report, report_size) || memcmp(result + magic_size, report, report_size))
        return wrong_report;

    const auto expected_call = read_value<uint64_t>(submission + prefix_size);
    const auto expected_request = read_value<uint32_t>(submission + prefix_size + 8);
    const auto expected_context = read_value<uint64_t>(submission + prefix_size + 12);
    const auto completion = read_value<SteamAPICallCompleted_t>(result + prefix_size);
    if (completion.m_iCallback != HTTPRequestCompleted_t::k_iCallback ||
        completion.m_cubParam != sizeof(HTTPRequestCompleted_t)) return bad_layout;
    if (!expected_call || expected_call != completion.m_hAsyncCall) return wrong_call;

    const uint8_t *payload = result + prefix_size + sizeof completion;
    // Check the byte before reading the SDK bool. Status is read as its wire
    // integer so invalid data never enters a C++ enum.
    const uint8_t success = payload[offsetof(HTTPRequestCompleted_t, m_bRequestSuccessful)];
    if (success > 1) return bad_layout;
    const auto request = read_value<uint32_t>(payload + offsetof(HTTPRequestCompleted_t, m_hRequest));
    const auto context = read_value<uint64_t>(payload + offsetof(HTTPRequestCompleted_t, m_ulContextValue));
    if (!expected_request || expected_request != request || expected_context != context ||
        context != owned_context) return wrong_request;
    const auto status = read_value<int32_t>(payload + offsetof(HTTPRequestCompleted_t, m_eStatusCode));
    const auto body_size = read_value<uint32_t>(payload + offsetof(HTTPRequestCompleted_t, m_unBodySize));
    return success == 1 && status == k_EHTTPStatusCode200OK && body_size == sizeof owned_body - 1
        ? matched : wrong_result;
}

#ifdef IDECK_OWNED_D3D11_READBACK
#ifndef _WIN32
#error D3D11 readback belongs to the owned Windows child.
#endif
int ideck_owned_d3d11_readback();
#endif

int main(int argc, char **argv) {
    char module[512], report[report_size];
#ifdef _WIN32
    if (argc != 1) return bad_invocation;
    (void)argv;
    const DWORD count = GetModuleFileNameA(nullptr, module, sizeof module);
    if (!count || count >= sizeof module) return bad_invocation;
#else
    if (argc != 2 || strlen(argv[1]) >= sizeof module) return bad_invocation;
    memcpy(module, argv[1], strlen(argv[1]) + 1);
#endif
    if (!report_from_module(module, report)) return bad_invocation;
    const int result = verify(module, report);
#ifdef IDECK_OWNED_D3D11_READBACK
    if (result == matched) return ideck_owned_d3d11_readback();
#endif
    return result;
}
