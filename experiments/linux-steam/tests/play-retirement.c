/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host-only control. Real wrapper, SDK observer and descriptor operations.
 * File policy, dlopen and terminal faults are local test doubles. */
#include <assert.h>
#include "LabBridge.c"
#include "SteamPlaySDK.h"
static struct fd owner, other;
static struct ideck_play_sdk_receipt receipt;
enum scenario { NORMAL, NO_QUERY, SDK_UNLOAD_ERROR, BAD_TERMINAL, PARTIAL_READ,
    MISSING_REPORT, WRONG_APP, WRONG_SEQ, BAD_MAGIC, BAD_VERSION, SHORT_REPORT,
    WRONG_RESULT, CLOSED_EARLY, TIMEOUT, NO_EOF, STALE_RESPONSE };
static enum scenario scenario;
static int view, active, shutdowns, unloads, closes, queries, reports;
static const uint32_t appid = 2949320;
static const char install[] = IDECK_LAUNCH_ROOT "Control";

void ideck_native_log_line(const char *line) { assert(line); }
int ideck_game_file_policy_observation(struct ideck_game_file_observation *o) {
    *o = (struct ideck_game_file_observation){.submitted=1, .completed_sequence=1,
        .pending_shared_sequence=1, .machine=0x8664, .appid=appid};
    return 0;
}
void ideck_game_file_policy_inspect_with_receipt(const struct ideck_launch_request *r,
                                                bool shared,struct ideck_game_file_observation *o) {
    assert(!shared && r->appid == appid);
    ideck_game_file_policy_observation(o);
}
int ideck_game_file_policy_bind_sdk_waiter(uint64_t n) { assert(n == 1); return 0; }
void ideck_game_file_policy_note_sdk(uint64_t n, const struct ideck_play_sdk_receipt *r) {
    assert(n == 1 && active); receipt = *r;
}
int ideck_game_file_policy_read_sdk_waiter(uint64_t n, struct ideck_play_sdk_receipt *r) {
    assert(n == 1); *r = receipt; return 0;
}
void ideck_game_file_policy_retire_sdk_waiter(uint64_t n) {
    assert(n <= 1);
    if (n && scenario != CLOSED_EARLY) assert(ideck_air_retirement() == 0);
}

static int init(char (*error)[1024]) { assert(!active && !error); active = 1; return 0; }
static void shutdown_sdk(void) { assert(active && !closes); active = 0; shutdowns++; }
static bool running(void) { return true; }
static void *access_view(void) { assert(active); return &view; }
static uint32_t get_app(void *v) { assert(active && v == &view); return appid; }
static bool subscribed(void *v) { assert(active && v == &view); return true; }
void *control_dlopen(const char *path, int mode) {
    assert(mode == 2 && !strcmp(path,"/ideck-diagnostics/play-sdk/libsteam_api.so")); return &view;
}
int control_dlclose(void *v) {
    assert(v == &view && !active && shutdowns == 1 && !closes); unloads++;
    return scenario == SDK_UNLOAD_ERROR;
}
void *control_dlsym(void *v, const char *name) {
    assert(v == &view && !unloads);
    if (!strcmp(name,"SteamAPI_InitFlat")) return (void *)init;
    if (!strcmp(name,"SteamAPI_Shutdown")) return (void *)shutdown_sdk;
    if (!strcmp(name,"SteamAPI_IsSteamRunning")) return (void *)running;
    if (!strcmp(name,"SteamAPI_SteamUtils_v011")) return (void *)access_view;
    if (!strcmp(name,"SteamAPI_ISteamUtils_GetAppID")) return (void *)get_app;
    if (!strcmp(name,"SteamAPI_SteamApps_v009")) return (void *)access_view;
    assert(!strcmp(name,"SteamAPI_ISteamApps_BIsSubscribed")); return (void *)subscribed;
}
long call(long n, long a, long b, long c, long d) {
    (void)d;
    if (n == 17) { assert(b >= (long)sizeof install); memcpy((void *)a,install,sizeof install); return sizeof install; }
    if (n == 56) { assert(!open_bridge(242,0,&owner)); return 9; }
    if (n == 113) {
        int64_t now[] = {scenario == TIMEOUT && queries ? 122 : 1, 0};
        memcpy((void *)b,now,sizeof now); return 0;
    }
    if (n == 101) return 0;
    assert(a == 9 && !closes && (scenario == CLOSED_EARLY || !ideck_air_retirement()));
    void *bytes = (void *)b;
    if (n == 64 && c == sizeof(struct ideck_play_release)) {
        assert(!active && unloads == 1 && !reports++);
        struct ideck_play_release r;
        memcpy(&r,bytes,sizeof r);
        assert(r.outcome == (scenario == NO_QUERY || scenario == TIMEOUT ||
                             scenario == PARTIAL_READ || scenario == NO_EOF || scenario == CLOSED_EARLY ? 126u : 125u));
        assert(write_bridge(&other,&r,c) == _EINVAL);
        if (scenario == MISSING_REPORT) return -5;
        if (scenario == WRONG_APP) r.appid++;
        if (scenario == WRONG_SEQ) r.sequence++;
        if (scenario == BAD_MAGIC) r.magic++;
        if (scenario == BAD_VERSION) r.version++;
        if (scenario == SHORT_REPORT) c--;
        if (scenario == WRONG_RESULT) r.outcome = 126;
        if (scenario == STALE_RESPONSE) ((struct transaction *)owner.data)->response.appid++;
        long rc = write_bridge(&owner,&r,c);
        assert(write_bridge(&owner,&r,c) == _EINVAL);
        assert(scenario == CLOSED_EARLY || !ideck_air_retirement());
        return rc;
    }
    if (n == 64) {
        long rc = write_bridge(&owner,bytes,c);
        assert(rc == c);
        if (c == sizeof receipt) {
            assert(ideck_air_claim() == 1);
            if (scenario == CLOSED_EARLY) air_retire(owner.data);
            else if (scenario == NO_QUERY) ideck_air_finish();
            else {
                air.message = (struct ideck_play_query){1,1,IDECK_QUERY_APP_ID,appid};
                air.phase = AIR_SENT;
            }
        } else if (c == sizeof(struct ideck_play_query)) {
            assert(air.phase == AIR_ACK && active);
            if (scenario != TIMEOUT) assert(ideck_air_finish() == AIR_ACK);
        }
        return rc;
    }
    if (n == 63) {
        assert(active);
        if (c == sizeof(struct ideck_play_query)) {
            queries++;
            if (scenario == NO_EOF && queries == 2) return -5;
        }
        if (scenario == PARTIAL_READ && c == 12) return -5;
        if (scenario == PARTIAL_READ && c == 16) c = 4;
        long rc = read_bridge(&owner,bytes,c);
        if (scenario == BAD_TERMINAL && c == 16) ((struct ideck_launch_response *)bytes)->appid++;
        return rc;
    }
    assert(n == 57 && !active && unloads == 1);
    closes++;
    return close_bridge(&owner);
}
int control_main(int, char **, char **);
int main(int argc, char **args) {
    assert(argc == 2);
    scenario = atoi(args[1]);
    assert(ideck_air_arm() && !open_bridge(242,0,&other));
    char *argv[] = {"ideck-madeira","waitforexitandrun",IDECK_LAUNCH_ROOT "Control/fixture.exe",NULL};
    char *vars[] = {"STEAM_COMPAT_APP_ID=2949320","SteamAppId=2949320",
                    "STEAM_COMPAT_INSTALL_PATH=" IDECK_LAUNCH_ROOT "Control",NULL};
    int rc = control_main(3,argv,vars);
    assert(rc == (scenario == NORMAL ? 125 : 126));
    assert(shutdowns == 1 && unloads == 1 && closes == 1 && !active && !ideck_air_live());
    assert(!close_bridge(&other));
    assert(ideck_air_retirement() == (scenario == NORMAL ? 125 : scenario == NO_QUERY ? 126 : -1));
    assert(!ideck_air_arm());
    printf("%d %d %d\n", scenario,rc,ideck_air_retirement());
}
