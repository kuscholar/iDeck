/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_LAUNCH_PROTOCOL_H
#define IDECK_LAUNCH_PROTOCOL_H
#include <stdint.h>
#include <stddef.h>
#define IDECK_LAUNCH_MAGIC 0x314b4449u
#define IDECK_LAUNCH_VERSION 1u
#define IDECK_LAUNCH_MAX_ARGS 32u
#define IDECK_LAUNCH_ROOT "/mnt/ideck/SteamLibrary/steamapps/common/"
#define IDECK_LAUNCH_DEFAULT_ROOT "/Steam/steamapps/common/"
/* Fixed little-endian frame; ARM64 guest and iOS host are both little-endian.
 * No host pointer, pid, credentials or unconstrained environment values. */
struct ideck_launch_request {
    uint32_t magic, version, appid, verb, argc, argument_bytes;
    char install[1024], executable[1024], working[1024], compatdata[1024];
    char arguments[4096];
};
struct ideck_launch_response { uint32_t magic, version, appid, result; };
#define IDECK_PLAY_SDK_MAGIC 0x31534449u
enum ideck_play_sdk_stage {
    IDECK_PLAY_SDK_NO_MATCHING_APPID = 1,
    IDECK_PLAY_SDK_LOAD_FAILED,
    IDECK_PLAY_SDK_EXPORTS_MISSING,
    IDECK_PLAY_SDK_CLIENT_NOT_SEEN,
    IDECK_PLAY_SDK_INIT_FAILED,
    IDECK_PLAY_SDK_APPID_UNAVAILABLE,
    IDECK_PLAY_SDK_APPID_MATCHES,
    IDECK_PLAY_SDK_APPID_DIFFERS,
    /* Both stages require successful initialization and a matching AppID. */
    IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,
    IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED,
};
/* Observation from the opt-in guest probe. Never launch authorization. */
struct ideck_play_sdk_receipt { uint32_t magic, appid, stage; int32_t init_result; };
_Static_assert(sizeof(struct ideck_launch_request) == 8216, "launch ABI");
_Static_assert(sizeof(struct ideck_launch_response) == 16, "response ABI");
_Static_assert(sizeof(struct ideck_play_sdk_receipt) == 16, "SDK receipt ABI");
#ifdef IDECK_LAB_PLAY_RETIREMENT
/* One-shot Air diagnostic. Neither outcome represents a title exit.
 * Distinct size from the SDK receipt, terminal, and Play query. */
#define IDECK_PLAY_RELEASE_MAGIC 0x31524449u
struct ideck_play_release { uint32_t magic, version, appid, sequence, outcome; };
_Static_assert(sizeof(struct ideck_play_release) == 20, "Play release ABI");
#endif
/* Syntax-only validation. Never authorizes native file access or execution. */
int ideck_launch_validate(const void *frame, size_t size);
#endif
