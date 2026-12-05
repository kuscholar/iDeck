/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#import "RFBClient.h"
#if IDECK_LAB_RFB_LIFETIME
typedef struct {
    uint64_t started;
    uint64_t decoded;
} IDECKRFBDecodeProgress;

@interface LRRFBClient (LabCompletion)
/* Completion runs on main AFTER the decoder and all admitted input blocks
 * return, including callbacks/autorelease pools. No future starts/input admitted.
 * No timer-based success, group wait on main or Linux/game quiescence claim.
 */
- (void)ideckStopWithCompletion:(dispatch_block_t)completion;
/* At most two explicit non-incremental requests per connected viewer.
 * A second requires a quiet interval and decode progress after the first was
 * admitted. Completion runs on the input queue and reports local write only. */
- (BOOL)ideckRequestFullRefreshWithCompletion:(void (^)(BOOL written))completion;
/* Connection counters. A decoded message can contain zero rectangles.
 * RFB replies do not identify their originating request. */
- (IDECKRFBDecodeProgress)ideckDecodeProgress;
/* Admit one owner, then queue a pointer release behind input already accepted.
 * Completion on main reports the local write only. Resume requires the exact
 * owner after successful completion. Frame delivery keeps running. */
- (BOOL)ideckHoldInput:(NSUUID *)owner x:(uint16_t)x y:(uint16_t)y
           completion:(void (^)(BOOL released))completion;
- (BOOL)ideckResumeInput:(NSUUID *)owner;
@end
#endif
