// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
#import "LabMetalDrain.h"
LabRootCenterSample LabSampleRootCenter(NSData *pixels, uint16_t width, uint16_t height) {
    LabRootCenterSample result = {0};
    const NSUInteger edge = 8;
    if (width < edge || height < edge || pixels.length != (NSUInteger)width * height * 4) return result;
    const uint8_t *bytes = pixels.bytes;
    NSUInteger left = (width - edge) / 2;
    NSUInteger top = (height - edge) / 2;
    for (NSUInteger y = top; y < top + edge; y++) {
        for (NSUInteger x = left; x < left + edge; x++) {
            const uint8_t *p = bytes + 4 * (y * width + x);
            if (p[0] >= 245 && p[1] >= 245 && p[2] >= 245) result.nearWhite++;
            if (p[0] <= 10 && p[1] <= 10 && p[2] <= 10) result.nearBlack++;
        }
    }
    result.sampled = edge * edge;
    return result;
}

@interface LabMetalDrain ()
@property(nonatomic,readwrite) BOOL closed;
@property(nonatomic,readwrite) NSUInteger pending;
@property(nonatomic,strong) NSMutableArray *waiters;
@property(nonatomic) BOOL notifying;
@end
@implementation LabMetalDrain
- (instancetype)init { if((self=[super init])) _waiters=[NSMutableArray new]; return self; }
- (void)assertQueue { NSAssert(NSThread.isMainThread || dispatch_get_specific((const void *)&LabMetalDrainQueueKey), @"Metal admission belongs to main thread/queue"); }
static char LabMetalDrainQueueKey;
+ (void)initialize {
    if(self==LabMetalDrain.class) dispatch_queue_set_specific(dispatch_get_main_queue(),&LabMetalDrainQueueKey,&LabMetalDrainQueueKey,NULL);
}
- (void)notifyIfDrained {
    [self assertQueue];
    if(!self.closed || self.pending || self.notifying) return;
    NSArray *ready=[self.waiters copy]; [self.waiters removeAllObjects];
    self.notifying=YES;
    for(dispatch_block_t callback in ready) callback();
    self.notifying=NO;
    if(self.waiters.count) dispatch_async(dispatch_get_main_queue(), ^{[self notifyIfDrained];});
}
- (BOOL)trackCommand:(id<MTLCommandBuffer>)command completion:(void (^)(id<MTLCommandBuffer>))body {
    [self assertQueue];
    if(self.closed || !command || command.status!=MTLCommandBufferStatusNotEnqueued) return NO;
    self.pending++;
    [command addCompletedHandler:^(id<MTLCommandBuffer> completed){
        dispatch_async(dispatch_get_main_queue(), ^{
            body(completed); // Existing per-view resource accounting first.
            NSAssert(self.pending>0,@"Unbalanced tracked Metal command");
            self.pending--;
            [self notifyIfDrained]; // Last tracked main-queue work, never before body.
        });
    }];
    return YES; // Caller must commit; absent completion stays pending, never faked.
}
- (void)closeWithCompletion:(dispatch_block_t)completion {
    [self assertQueue]; self.closed=YES;
    [self.waiters addObject:[completion copy]]; [self notifyIfDrained];
}
- (BOOL)reopen {
    [self assertQueue];
    if(self.pending || self.waiters.count || self.notifying) return NO;
    self.closed=NO; return YES;
}
@end
