/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_GAME_FILE_POLICY_H
#define IDECK_GAME_FILE_POLICY_H
#include <stdbool.h>
#include <stdint.h>
struct ideck_launch_request;
struct ideck_play_sdk_receipt;
/* Host-only registration API; a guest cannot register a native descriptor.
 * Call before guest execution. Retains one root capability for this one native
 * lifetime; no reusable teardown or all-native-clean certificate is implied.
 */
int ideck_game_file_policy_start(int data_directory);
/* Native shared-library root is explicit; never resolve it through fakefs data. */
int ideck_game_file_policy_start_shared(int data_directory,int shared_library_directory);
/* Observe a request synchronously; opens/validates/closes native game handles.
 * Always diagnostic: there is NO Wine/shell/process launch in this component.
 */
void ideck_game_file_policy_inspect(const struct ideck_launch_request *request);
struct ideck_game_file_observation {
    uint64_t submitted,completed_sequence;
    /* Zero unless the current capture came from the physical shared library.
     * The capture persists independently of the latest inspection outcome. */
    uint64_t pending_shared_sequence;
    uint32_t appid;
    int status,library;
    unsigned machine;
    uint64_t sdk_sequence;
    uint32_t sdk_appid,sdk_stage;
    int32_t sdk_init_result;
    int compat_prefix_status; /* Negative errno, or 0 for a verified open. */
};
/* Snapshot for this inspection only. submitted and completed_sequence identify
 * the same request. pending_shared_sequence is set only if this request
 * captured the shared slot at completion. With shared_capture_only, only an
 * inspection through the native shared capability can retain the slot.
 * Later global state may have changed.
 */
void ideck_game_file_policy_inspect_with_receipt(const struct ideck_launch_request *request,
                                               bool shared_capture_only,
                                               struct ideck_game_file_observation *receipt);
int ideck_game_file_policy_observation(struct ideck_game_file_observation *out);
/* The bridge supplies the sequence and AppID from its validated transaction.
 * Keep the latest SDK observation separately from newer file-check outcomes. */
void ideck_game_file_policy_note_sdk(uint64_t sequence,const struct ideck_play_sdk_receipt *receipt);
/* Native bridge only. Bind the exact shared capture to its original descriptor.
 * Reading yields one SDK observation while the descriptor is awaiting reply.
 * It returns -EAGAIN before the observation, -ENODATA without a bound waiter,
 * -ECANCELED after the first reply bytes or close, and -ESTALE for another capture.
 * The snapshot can expire immediately; it grants neither a lease nor permission
 * to launch, and makes no claim that a guest SDK context remained initialized.
 */
int ideck_game_file_policy_bind_sdk_waiter(uint64_t sequence);
int ideck_game_file_policy_read_sdk_waiter(uint64_t sequence, struct ideck_play_sdk_receipt *out);
void ideck_game_file_policy_retire_sdk_waiter(uint64_t sequence);
/* One bounded owned request snapshot. Diagnostic receipt only, NOT exclusive
 * storage/Wine/licensing permission. A second successful inspection remains
 * busy until native discard. Arguments stay in app memory for the launch contract;
 * never log/persist raw frames or interpret this receipt as a game exit. */
int ideck_game_file_policy_pending(struct ideck_launch_request *,uint64_t *sequence);
/* Read-only check through the shared physical library after guest drain.
 * If capture opened an existing compatibility prefix, its pinned directory
 * must still be the canonical one. An absent prefix stays unverified.
 * This supplies no exclusive lease or game/license proof. */
int ideck_game_file_policy_revalidate_pending_shared(uint64_t sequence);
#if IDECK_LAB_PLAY_PREFIX
/* Requires exclusive storage ownership and a private, fully extracted
 * staging tree. Reuse only the pinned prefix if it still maps the
 * original title. On success the caller owns a duplicate descriptor.
 * An observed SDK result never grants execution permission. */
int ideck_game_file_policy_prepare_prefix(uint64_t sequence, uint32_t appid,
                                         int staging_parent, const char *staging_name,
                                         int *out_prefix);
#endif
int ideck_game_file_policy_discard(uint64_t sequence);
#endif
