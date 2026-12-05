#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Generate opt-in pinned RFB completion boundary; never modify upstream.

Keep decoder and input admission under one recursive native lock, track actual
GCD block lifetimes including their autorelease pools, then notify main after
all blocks return. Foreign queued callbacks remain the controller's responsibility.
"""
import argparse,hashlib,json,subprocess
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__);p.add_argument('output',type=Path);p.add_argument('--checked-frame-snapshot',action='store_true');p.add_argument('--frame-snapshot-pool',action='store_true');a=p.parse_args()
assert not (a.checked_frame_snapshot and a.frame_snapshot_pool),'Select one explicit snapshot policy'
repo=Path(__file__).resolve().parents[3];src=repo/'vendor/LinuxRunner';pin='d1419782da2e299fe22f1ddb85c70ae3d1e276b1'
assert subprocess.check_output(['git','-C',str(src),'rev-parse','HEAD'],text=True).strip()==pin
assert not subprocess.check_output(['git','-C',str(src),'status','--porcelain','--untracked-files=no'],text=True).strip()
relative='app/LinuxRunner/RFBClient.m';original=subprocess.check_output(['git','-C',str(src),'show',pin+':'+relative]);assert (src/relative).read_bytes()==original
out=a.output.resolve();assert str(out).startswith('/Volumes/easystore/') and not out.exists();out.mkdir(parents=True)
body='#import "LabRFBCompletion.h"\n'+original.decode()
def replace(old,new):
 global body
 assert body.count(old)==1,(old,body.count(old));body=body.replace(old,new)
if a.checked_frame_snapshot:
 body='#import "CheckedFrameSnapshot.h"\n'+body
 replace('NSData *snapshot=_pixels.copy;','''NSData *snapshot=ideck_checked_frame_snapshot(_pixels,_width,_height);
                if(!snapshot){[self fail:@"Framebuffer snapshot allocation failed; Linux session preserved"];return NO;}''')
if a.frame_snapshot_pool:
 body='#import "FrameSnapshotPool.h"\n'+body
 replace('NSData *snapshot=_pixels.copy;','''NSData *snapshot=[_ideckFramePool snapshotPixels:_pixels width:_width height:_height];
                if(!snapshot){[self fail:@"Framebuffer snapshot pool unavailable; Linux session preserved"];return NO;}''')
 # Own extension is declared before the copied @implementation. Synthesizing the
 # strong ivar binds the actual decoder; controller prepares it before any guest.
 body=body.replace('@implementation LRRFBClient {','''@interface LRRFBClient ()
@property(nonatomic,strong) IDECKFrameSnapshotPool *ideckFramePool;
@end
@implementation LRRFBClient {''',1)
replace('@implementation LRRFBClient {','@implementation LRRFBClient {\n    NSRecursiveLock *_ideckAdmission;\n    dispatch_group_t _ideckTasks;\n    BOOL _ideckClosing;\n    NSUUID *_ideckInputOwner;\n    BOOL _ideckInputReleased;\n    BOOL _ideckInputWriteFailed;\n    unsigned _ideckRefreshCount;\n    BOOL _ideckRefreshWriting;\n    double _ideckLastRefreshWrite;\n    uint64_t _ideckRefreshDecodeBaseline;\n    _Atomic uint32_t _ideckRequestedExtent;\n    _Atomic uint64_t _ideckUpdatesStarted,_ideckUpdatesDecoded;')
replace('_password=[password copy];_socket=-1;','_password=[password copy];_socket=-1;\n        _ideckAdmission=[NSRecursiveLock new];_ideckTasks=dispatch_group_create();')
if a.frame_snapshot_pool:
 replace('- (instancetype)initWithPort:', '@synthesize ideckFramePool=_ideckFramePool;\n- (instancetype)initWithPort:')
replace('- (void)start {','''- (void)start {
    [_ideckAdmission lock];
    if(!_ideckClosing)[self ideckStartOriginal];
    [_ideckAdmission unlock];
}
- (void)ideckStartOriginal {''')
replace('dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),','dispatch_group_async(_ideckTasks,dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),')
replace('- (void)stop {','''- (void)stop {
    [_ideckAdmission lock];_ideckClosing=YES;[self ideckStopOriginal];[_ideckAdmission unlock];
}
- (void)ideckStopWithCompletion:(dispatch_block_t)completion {
    [self stop];
    dispatch_group_notify(_ideckTasks,dispatch_get_main_queue(),^{
        /* Retain self through completion, after all tracked blocks leave. */
        (void)self; if(completion)completion();
    });
}
- (void)ideckStopOriginal {''')
replace('- (BOOL)request:(BOOL)incremental {','''- (BOOL)request:(BOOL)incremental {
    // The decoder owns width/height, including DesktopSize updates. Publish a
    // single consistent extent to the control queue before the normal write.
    atomic_store(&_ideckRequestedExtent,((uint32_t)_width<<16)|_height);''')
replace('- (BOOL)update {','''- (IDECKRFBDecodeProgress)ideckDecodeProgress {
    // Read decoded first; its increment follows the reader's started increment.
    uint64_t decoded=atomic_load(&_ideckUpdatesDecoded);
    return (IDECKRFBDecodeProgress){atomic_load(&_ideckUpdatesStarted),decoded};
}
- (BOOL)ideckRequestFullRefreshWithCompletion:(void (^)(BOOL))completion {
    if(!completion)return NO;
    [_ideckAdmission lock];
    uint32_t extent=atomic_load(&_ideckRequestedExtent);
    uint64_t decoded=atomic_load(&_ideckUpdatesDecoded);
    BOOL first=_ideckRefreshCount==0;
    BOOL readyForSecond=_ideckRefreshCount==1&&_ideckLastRefreshWrite>0&&
        LRTransportClock()-_ideckLastRefreshWrite>=3.0&&decoded>_ideckRefreshDecodeBaseline;
    if(_ideckClosing||_ideckRefreshWriting||(!first&&!readyForSecond)||!atomic_load(&_ready)||atomic_load(&_stopped)||!extent){
        [_ideckAdmission unlock];return NO;
    }
    _ideckRefreshCount++;
    _ideckRefreshWriting=YES;
    _ideckRefreshDecodeBaseline=decoded;
    dispatch_group_async(_ideckTasks,_inputQueue,^{@autoreleasepool{
        uint8_t packet[10]={3,0,0,0,0,0,(uint8_t)(extent>>24),(uint8_t)(extent>>16),
                            (uint8_t)(extent>>8),(uint8_t)extent};
        BOOL written=[self write:packet count:sizeof packet];
        [_ideckAdmission lock];
        _ideckLastRefreshWrite=written?LRTransportClock():0;
        _ideckRefreshWriting=NO;
        [_ideckAdmission unlock];
        completion(written);
    }});
    [_ideckAdmission unlock];
    return YES;
}
- (BOOL)update {''')
replace('    void (^metrics)(NSDictionary *)=self.transportMetricsHandler;\n    double decodeBegin=',
        '    atomic_fetch_add(&_ideckUpdatesStarted,1);\n    void (^metrics)(NSDictionary *)=self.transportMetricsHandler;\n    double decodeBegin=')
replace('    if(changed){_frames++;', '    atomic_fetch_add(&_ideckUpdatesDecoded,1);\n    if(changed){_frames++;')
replace('- (void)enqueue:(NSData *)data keySymbols:(BOOL)keySymbols motion:(BOOL)motion {','''- (void)enqueue:(NSData *)data keySymbols:(BOOL)keySymbols motion:(BOOL)motion {
    [_ideckAdmission lock];
    if(!_ideckClosing&&!_ideckInputOwner)[self ideckEnqueue:data keySymbols:keySymbols motion:motion];
    [_ideckAdmission unlock];
}
- (void)ideckEnqueue:(NSData *)data keySymbols:(BOOL)keySymbols motion:(BOOL)motion {''')
replace('- (void)pointerX:(uint16_t)x y:(uint16_t)y buttons:(uint8_t)buttons {','''- (void)pointerX:(uint16_t)x y:(uint16_t)y buttons:(uint8_t)buttons {
    [_ideckAdmission lock];
    if(!_ideckClosing&&!_ideckInputOwner)[self ideckPointerX:x y:y buttons:buttons];
    [_ideckAdmission unlock];
}
- (void)ideckPointerX:(uint16_t)x y:(uint16_t)y buttons:(uint8_t)buttons {''')
replace('- (BOOL)update {','''- (BOOL)ideckHoldInput:(NSUUID *)owner x:(uint16_t)x y:(uint16_t)y
           completion:(void (^)(BOOL))completion {
    if(!owner||!completion)return NO;
    [_ideckAdmission lock];
    if(_ideckClosing||_ideckInputOwner||!atomic_load(&_ready)||atomic_load(&_stopped)){
        [_ideckAdmission unlock];return NO;
    }
    _ideckInputOwner=owner;
    // Existing queued motion is still written in order. Refuse coalescing or
    // updating button state until this ownership transfer is resolved.
    os_unfair_lock_lock(&_motionLock);
    _openMotion=nil;
    _lastButtons=0;
    os_unfair_lock_unlock(&_motionLock);
    dispatch_group_async(_ideckTasks,_inputQueue,^{@autoreleasepool{
        uint8_t packet[6]={5,0,(uint8_t)(x>>8),(uint8_t)x,(uint8_t)(y>>8),(uint8_t)y};
        BOOL written=[self write:packet count:sizeof packet]&&!self->_ideckInputWriteFailed;
        dispatch_async(dispatch_get_main_queue(),^{
            [self->_ideckAdmission lock];
            BOOL released=written&&!self->_ideckClosing&&atomic_load(&self->_ready)&&!atomic_load(&self->_stopped);
            self->_ideckInputReleased=released;
            if(!released)self->_ideckInputOwner=nil;
            [self->_ideckAdmission unlock];
            completion(released);
        });
    }});
    [_ideckAdmission unlock];
    return YES;
}
- (BOOL)ideckResumeInput:(NSUUID *)owner {
    [_ideckAdmission lock];
    BOOL matched=owner&&[_ideckInputOwner isEqual:owner]&&_ideckInputReleased&&
                 !_ideckClosing&&atomic_load(&_ready)&&!atomic_load(&_stopped);
    if(matched){_ideckInputOwner=nil;_ideckInputReleased=NO;}
    [_ideckAdmission unlock];
    return matched;
}
- (BOOL)update {''')
replace('dispatch_async(_inputQueue,','dispatch_group_async(_ideckTasks,_inputQueue,')
replace('        if(metrics)metrics(@{@"stage":@"rfb_input_write",',
        '        if(!ok)self->_ideckInputWriteFailed=YES;\n        if(metrics)metrics(@{@"stage":@"rfb_input_write",')
body='/* Pinned GPL LinuxRunner source, notices retained; own opt-in completion additions. */\n'+body
target=out/'LabRFBJoined.generated.inc';target.write_text(body)
(out/'evidence.json').write_text(json.dumps(dict(scope='Generated copied RFB lifetime component, NOT execution/App/device proof',checked_frame_snapshot=a.checked_frame_snapshot,frame_snapshot_pool=a.frame_snapshot_pool,linuxrunner=pin,original_sha256=hashlib.sha256(original).hexdigest(),generated_sha256=hashlib.sha256(target.read_bytes()).hexdigest(),generator_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest()),indent=2)+'\n')
print('Copied RFB completion source generated; original source unchanged')
