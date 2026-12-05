/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stddef.h>
#include <stdint.h>
#include "LabOwnedHTTP.h"

extern "C" void *dlopen(const char *, int);
extern "C" void *dlsym(void *, const char *);
extern "C" int dlclose(void *);
extern "C" long write(int, const void *, size_t);
extern "C" int open(const char *, int, ...);
extern "C" int close(int);
extern "C" size_t strlen(const char *);
extern "C" int dprintf(int, const char *, ...);
extern "C" int usleep(unsigned int);
extern "C" void *memcpy(void *, const void *, size_t);
extern "C" int memcmp(const void *, const void *, size_t);
extern "C" int strncmp(const char *, const char *, size_t);

class ISteamUser {
public:
    virtual int GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0;
};
enum EAccountType : int;
struct SteamIPAddress_t;
class ISteamGameServer;
class ISteamFriends;
enum EUniverse : int;
enum ENotificationPosition : int;
enum ESteamAPICallFailure : int;

// Slot order through GetAPICallResult matches the Valve SDK 1.65
// declaration for SteamUtils011. Only the last method is called.
class ISteamUtils {
public:
    virtual uint32_t GetSecondsSinceAppActive() = 0;
    virtual uint32_t GetSecondsSinceComputerActive() = 0;
    virtual EUniverse GetConnectedUniverse() = 0;
    virtual uint32_t GetServerRealTime() = 0;
    virtual const char *GetIPCountry() = 0;
    virtual bool GetImageSize(int, uint32_t *, uint32_t *) = 0;
    virtual bool GetImageRGBA(int, uint8_t *, int) = 0;
    virtual uint8_t GetCurrentBatteryPower() = 0;
    virtual uint32_t GetAppID() = 0;
    virtual void SetOverlayNotificationPosition(ENotificationPosition) = 0;
    virtual bool IsAPICallCompleted(uint64_t, bool *) = 0;
    virtual ESteamAPICallFailure GetAPICallFailureReason(uint64_t) = 0;
    virtual bool GetAPICallResult(uint64_t, void *, int, int, bool *) = 0;
};
class ISteamMatchmaking;
class ISteamMatchmakingServers;

enum EHTTPMethod : int { get_method = 1 };
using HTTPRequestHandle = uint32_t;
class ISteamHTTP {
public:
    virtual HTTPRequestHandle CreateHTTPRequest(EHTTPMethod, const char *) = 0;
    virtual bool SetHTTPRequestContextValue(HTTPRequestHandle, uint64_t) = 0;
    virtual bool SetHTTPRequestNetworkActivityTimeout(HTTPRequestHandle, uint32_t) = 0;
    virtual bool SetHTTPRequestHeaderValue(HTTPRequestHandle, const char *, const char *) = 0;
    virtual bool SetHTTPRequestGetOrPostParameter(HTTPRequestHandle, const char *, const char *) = 0;
    virtual bool SendHTTPRequest(HTTPRequestHandle, uint64_t *) = 0;
    virtual bool SendHTTPRequestAndStreamResponse(HTTPRequestHandle, uint64_t *) = 0;
    virtual bool DeferHTTPRequest(HTTPRequestHandle) = 0;
    virtual bool PrioritizeHTTPRequest(HTTPRequestHandle) = 0;
    virtual bool GetHTTPResponseHeaderSize(HTTPRequestHandle, const char *, uint32_t *) = 0;
    virtual bool GetHTTPResponseHeaderValue(HTTPRequestHandle, const char *, uint8_t *, uint32_t) = 0;
    virtual bool GetHTTPResponseBodySize(HTTPRequestHandle, uint32_t *) = 0;
    virtual bool GetHTTPResponseBodyData(HTTPRequestHandle, uint8_t *, uint32_t) = 0;
    virtual bool GetHTTPStreamingResponseBodyData(HTTPRequestHandle, uint32_t, uint8_t *, uint32_t) = 0;
    virtual bool ReleaseHTTPRequest(HTTPRequestHandle) = 0;
};

class ISteamClient {
public:
    virtual int CreateSteamPipe() = 0;
    virtual bool BReleaseSteamPipe(int) = 0;
    virtual int ConnectToGlobalUser(int) = 0;
    virtual int CreateLocalUser(int *, EAccountType) = 0;
    virtual void ReleaseUser(int, int) = 0;
    virtual ISteamUser *GetISteamUser(int, int, const char *) = 0;
    virtual ISteamGameServer *GetISteamGameServer(int, int, const char *) = 0;
    virtual void SetLocalIPBinding(const SteamIPAddress_t &, uint16_t) = 0;
    virtual ISteamFriends *GetISteamFriends(int, int, const char *) = 0;
    virtual ISteamUtils *GetISteamUtils(int, const char *) = 0;
    virtual ISteamMatchmaking *GetISteamMatchmaking(int, int, const char *) = 0;
    virtual ISteamMatchmakingServers *GetISteamMatchmakingServers(int, int, const char *) = 0;
    virtual void *GetISteamGenericInterface(int, int, const char *) = 0;
};

struct CallbackPrefix {
    int32_t user;
    int32_t id;
    const uint8_t *payload;
    int32_t size;
};
static_assert(offsetof(CallbackPrefix, payload) == 8 && offsetof(CallbackPrefix, size) == 16,
              "The ARM64 callback prefix offsets must match the native callback ABI");
static_assert(sizeof(CallbackPrefix) == 24, "Use storage for the maximum 64-bit header size");


#pragma pack(push, 4)
struct SteamAPICallCompleted {
    uint64_t call;
    int32_t id;
    uint32_t size;
};
struct HTTPRequestCompleted {
    HTTPRequestHandle request;
    uint64_t context;
    uint8_t successful;
    int32_t status;
    uint32_t body_size;
};
#pragma pack(pop)
static_assert(sizeof(SteamAPICallCompleted) == 16, "Linux completion header");
static_assert(sizeof(HTTPRequestCompleted) == 24 &&
              offsetof(HTTPRequestCompleted, context) == 4 &&
              offsetof(HTTPRequestCompleted, status) == 16, "Linux HTTP result layout");

static int hex(char digit) {
    if (digit >= '0' && digit <= '9') return digit - '0';
    if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
    return -1;
}

static bool parse_token(const char *text, uint8_t *token) {
    if (strlen(text) != IDECK_LAB_HTTP_TOKEN_BYTES * 2) return false;
    for (size_t i = 0; i < IDECK_LAB_HTTP_TOKEN_BYTES; ++i) {
        const int high = hex(text[i * 2]), low = hex(text[i * 2 + 1]);
        if (high < 0 || low < 0) return false;
        token[i] = static_cast<uint8_t>(high * 16 + low);
    }
    return true;
}

static bool owned_url(const char *url) {
    constexpr char local_prefix[] = "http://127.0.0.1:";
    constexpr char route[] = "/ideck-lab-callback-";
    if (strncmp(url, local_prefix, sizeof local_prefix - 1) != 0) return false;
    const char *port = url + sizeof local_prefix - 1;
    unsigned value = 0, count = 0;
    while (*port >= '0' && *port <= '9' && count < 5) {
        value = value * 10 + (*port++ - '0');
        ++count;
    }
    if (!count || !value || value > 65535 || strncmp(port, route, sizeof route - 1) != 0) return false;
    const char *nonce = port + sizeof route - 1;
    if (strlen(nonce) != 24) return false;
    for (unsigned i = 0; i < 24; ++i) if (hex(nonce[i]) < 0) return false;
    return true;
}

int main(int argc, char **argv) {
    constexpr uint64_t context = 0x696465636b6c6162ULL;
    constexpr int32_t call_completed = 703, http_completed = 2101;
    const char body[] = "iDeck-owned HTTP result\n";
    uint8_t token[IDECK_LAB_HTTP_TOKEN_BYTES];
    if (argc != 4 || !owned_url(argv[2]) || !parse_token(argv[3], token)) return 2;
    void *library = dlopen(argv[1], 2);
    if (!library) return 3;
    auto create = reinterpret_cast<void *(*)(const char *, int *)>(dlsym(library, "CreateInterface"));
    auto get = reinterpret_cast<int8_t (*)(int32_t, CallbackPrefix *, int32_t *)>(
        dlsym(library, "Steam_BGetCallback"));
    auto release = reinterpret_cast<void (*)(int32_t)>(dlsym(library, "Steam_FreeLastCallback"));
    int code = -1;
    auto *client = create ? static_cast<ISteamClient *>(create("SteamClient023", &code)) : nullptr;
    if (!client || code != 0 || !get || !release) return 4;

    int pipe = client->CreateSteamPipe();
    if (!pipe) {
        dprintf(3, "pipe_present=0\n");
        return dlclose(library) == 0 ? 0 : 5;
    }
    int user = client->ConnectToGlobalUser(pipe);
    auto *steam_user = user ? client->GetISteamUser(user, pipe, "SteamUser023") : nullptr;
    const bool logged_on = steam_user && steam_user->BLoggedOn();
    dprintf(3, "pipe_present=1 user_interface=%d logged_on=%d\n", steam_user != nullptr, logged_on);
    auto *utils = steam_user && !logged_on ? client->GetISteamUtils(pipe, "SteamUtils011") : nullptr;
    const bool unknown_utils_refused = utils && !client->GetISteamUtils(pipe, "SteamUtils999");
    dprintf(3, "utils011_interface=%d unknown_utils_refused=%d\n", utils != nullptr, unknown_utils_refused);
    auto *http = unknown_utils_refused ? static_cast<ISteamHTTP *>(client->GetISteamGenericInterface(
        user, pipe, "STEAMHTTP_INTERFACE_VERSION003")) : nullptr;
    HTTPRequestHandle request = http ? http->CreateHTTPRequest(get_method, argv[2]) : 0;
    uint64_t call = 0;
    bool started = request && http->SetHTTPRequestContextValue(request, context) &&
         http->SetHTTPRequestNetworkActivityTimeout(request, 5) &&
         http->SendHTTPRequest(request, &call);
    dprintf(3, "http_interface=%d request_created=%d request_sent=%d call_handle_present=%d\n",
            http != nullptr, request != 0, started, call != 0);
    // The one owned descriptor carries both records. No SDK pointer, live
    // account object or handle used for game authorization crosses it.
    const int mailbox = started && call ? open("/dev/ideck-madeira", 2) : -1;
    uint8_t submission[IDECK_LAB_HTTP_TOKEN_BYTES + IDECK_LAB_HTTP_SUBMISSION_BYTES]{};
    memcpy(submission, token, sizeof token);
    memcpy(submission + sizeof token, &call, sizeof call);
    memcpy(submission + sizeof token + 8, &request, sizeof request);
    memcpy(submission + sizeof token + 12, &context, sizeof context);
    const bool submitted_recorded = mailbox >= 0 &&
        write(mailbox, submission, sizeof submission) == sizeof submission;
    dprintf(3, "owned_mailbox_submission=%d\n", submitted_recorded);
    SteamAPICallCompleted matched_header{};
    bool matching_event = false, matching_shape = false;
    HTTPRequestCompleted completion{};
    bool failure = true;
    bool read = false;
    unsigned suppressed = 0, released = 0;
    for (unsigned i = 0; submitted_recorded && !matching_event && i < 64; ++i) {
        CallbackPrefix callback{};
        int32_t ignored = 0;
        if (!get(pipe, &callback, &ignored)) { usleep(80000); continue; }
        if (callback.id == call_completed && callback.payload &&
            callback.size == static_cast<int32_t>(sizeof(SteamAPICallCompleted))) {
            SteamAPICallCompleted completed{};
            memcpy(&completed, callback.payload, sizeof completed);
            matching_event = completed.call == call;
            matching_shape = matching_event && completed.id == http_completed &&
                             completed.size == sizeof(HTTPRequestCompleted);
            if (matching_shape) {
                matched_header = completed;
                read = utils->GetAPICallResult(call, &completion, sizeof completion, http_completed, &failure);
            }
        } else {
            ++suppressed;
        }
        release(pipe);
        ++released;
    }
    dprintf(3, "matching_completion=%d expected_result_shape=%d unrelated_callbacks=%u callbacks_released=%u\n",
            matching_event, matching_shape, suppressed, released);
    bool identity = read && completion.request == request && completion.context == context;
    bool expected_response = identity && completion.successful == 1 && completion.status == 200 &&
                             completion.body_size == sizeof body - 1;
    uint8_t response[sizeof body - 1]{};
    bool body_matches = expected_response &&
        http->GetHTTPResponseBodyData(request, response, sizeof response) &&
        memcmp(response, body, sizeof response) == 0;
    dprintf(3, "result_read=%d api_failed=%d matching_request_context=%d http_200=%d body_matches=%d\n",
            read, read && failure != 0, identity,
            identity && completion.status == 200 && completion.successful == 1, body_matches);
    // This payload contains only typed fields from the one owned loopback
    // request. Reserved Linux padding is scrubbed before leaving the guest.
    uint8_t result_bytes[sizeof matched_header + sizeof completion]{};
    static_assert(sizeof result_bytes == IDECK_LAB_HTTP_RESULT_BYTES, "owned callback record");
    memcpy(result_bytes, &matched_header, sizeof matched_header);
    memcpy(result_bytes + sizeof matched_header, &completion, sizeof completion);
    result_bytes[29] = result_bytes[30] = result_bytes[31] = 0;
    const bool captured = submitted_recorded && read && !failure && body_matches &&
        write(mailbox, result_bytes, sizeof result_bytes) == sizeof result_bytes;
    const bool mailbox_closed = mailbox >= 0 && close(mailbox) == 0;
    dprintf(3, "owned_mailbox_result=%d mailbox_closed=%d\n", captured, mailbox_closed);
    bool request_released = request && http->ReleaseHTTPRequest(request);
    if (user) client->ReleaseUser(pipe, user);
    bool pipe_released = client->BReleaseSteamPipe(pipe);
    int close_status = dlclose(library);
    dprintf(3, "http_request_released=%d pipe_released=%d dlclose_exit=%d\n",
            request_released, pipe_released, close_status);
    return captured && mailbox_closed && close_status == 0 && !logged_on && pipe_released && request_released ? 0 : 6;
}
