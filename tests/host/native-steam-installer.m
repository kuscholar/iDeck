// SPDX-License-Identifier: GPL-3.0-or-later
// Private package inputs stay in the temporary bundle. No network or real Documents access.
#import <Foundation/Foundation.h>
#include <assert.h>
static NSString *root;
static int requests;
static NSString *missing;
static bool corrupt;
@interface FixtureTask : NSObject
- (void)resume;
@end
@implementation FixtureTask
- (void)resume {}
@end
@interface FixtureSession : NSObject
+ (instancetype)sharedSession;
- (NSURLSessionTask *)downloadTaskWithRequest:(NSURLRequest *)r completionHandler:(void (^)(NSURL *, NSURLResponse *, NSError *))completion;
@end
@implementation FixtureSession
+ (instancetype)sharedSession { return [FixtureSession new]; }
- (NSURLSessionTask *)downloadTaskWithRequest:(NSURLRequest *)r completionHandler:(void (^)(NSURL *, NSURLResponse *, NSError *))completion {
    assert([r.URL.host isEqual:@"client-update.fastly.steamstatic.com"]);
    requests++;
    NSString *name = r.URL.lastPathComponent;
    NSString *path = [@"Server" stringByAppendingPathComponent:name];
    NSString *download = @"mock-download";
    NSData *data = [NSData dataWithContentsOfFile:path];
    if (corrupt && [name isEqual:@"webkit_osx.zip"]) data = NSData.data;
    [data writeToFile:download atomically:YES];
    NSInteger status = !data || [name isEqual:missing] ? 503 : 200;
    completion([NSURL fileURLWithPath:download], [[NSHTTPURLResponse alloc] initWithURL:r.URL statusCode:status HTTPVersion:@"HTTP/1.1" headerFields:nil], nil);
    return (NSURLSessionTask *)[FixtureTask new];
}
@end
void shell_note(const char *fmt, ...) {}
#define NSSearchPathForDirectoriesInDomains(kind, ...) @[(kind) == NSDocumentDirectory ? root : [root stringByAppendingString:@".cache"]]
#define NSURLSession FixtureSession
#import "ValveUpdate.m"

static void put(NSString *path, NSString *value) {
    assert([FM createDirectoryAtPath:path.stringByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:nil]);
    assert([value writeToFile:path atomically:YES encoding:NSUTF8StringEncoding error:nil]);
}
static NSString *get(NSString *path) {
    return [NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:nil];
}
static void check_unchanged(void) {
    assert([get(@"Documents/windows/version") isEqual:@"previous"]);
    assert([get(@"Documents/windows/keep") isEqual:@"original"]);
    assert([get(@"Documents/steamapps/save") isEqual:@"precious"]);
    assert([get(@"Documents/windows.new/unrelated") isEqual:@"untouched"]);
}
static void check_legacy(bool restart) {
    NSString *marker = @"Documents/windows/version";
    NSString *dll = @"Documents/windows/compat/love/lua51.dll";
    if (!restart) put(marker, source131);
    assert(windows_needs_verification() && !windows_here());
    struct stat before, after;
    assert(!lstat(marker.fileSystemRepresentation, &before));
    int initial = requests;
    assert([ideck_verify_windows(^bool{ return true; }) isEqual:@"cancelled"]);
    assert(!ideck_verify_windows(nil));
    assert(!windows_needs_verification() && windows_here() && requests == initial);
    assert([get(marker) isEqual:source131]);
    assert(!lstat(marker.fileSystemRepresentation, &after) && before.st_ino == after.st_ino);
    if (restart) {
        assert(!valve_here());
        assert(!ideck_install_runtime(nil, nil) && requests > initial && valve_here());
        assert([get(marker) isEqual:source131]);
        puts("PASS new process requires fresh verification, explicit Steam install remains supported");
        return;
    }
    put(@"Documents/windows/compat/extra.dll", @"extra");
    assert(!windows_here() && ideck_install_runtime(nil, nil));
    assert([get(@"Documents/windows/compat/extra.dll") isEqual:@"extra"]);
    assert([FM removeItemAtPath:@"Documents/windows/compat/extra.dll" error:nil]);
    assert([FM moveItemAtPath:dll toPath:@"original" error:nil]);
    assert(ideck_install_runtime(nil, nil));
    assert(!symlink("../../../../original", dll.fileSystemRepresentation));
    assert(ideck_install_runtime(nil, nil));
    assert(!unlink(dll.fileSystemRepresentation));
    put(dll, @"altered");
    assert(ideck_install_runtime(nil, nil) && [get(dll) isEqual:@"altered"]);
    assert([FM removeItemAtPath:dll error:nil] && [FM moveItemAtPath:@"original" toPath:dll error:nil]);
    assert([FM createDirectoryAtPath:@"Documents/windows/extra" withIntermediateDirectories:NO attributes:nil error:nil]);
    assert(ideck_install_runtime(nil, nil) && folder(@"Documents/windows/extra"));
    assert([FM removeItemAtPath:@"Documents/windows/extra" error:nil]);
    assert([FM moveItemAtPath:@"Bundle/windows-files.json" toPath:@"inventory" error:nil]);
    assert(ideck_install_runtime(nil, nil) && !windows_here());
    assert([FM moveItemAtPath:@"inventory" toPath:@"Bundle/windows-files.json" error:nil]);
    assert([FM moveItemAtPath:@"Documents/valve" toPath:@"previous-valve" error:nil]);
    assert(!ideck_verify_windows(nil) && windows_here() && requests == initial && !valve_here());
    assert(!lstat(marker.fileSystemRepresentation, &after) && before.st_ino == after.st_ino);
    assert([get(marker) isEqual:source131]);
    puts("PASS 154-file read-only adoption, cancellation, extra entries, links, missing files, wrong hashes and absent inventory");
}
static void legacy_on_worker(bool restart) {
    dispatch_semaphore_t done = dispatch_semaphore_create(0);
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        check_legacy(restart);
        dispatch_semaphore_signal(done);
    });
    dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
}
int main(int argc, char **argv) {
  @autoreleasepool {
    root = [FM.currentDirectoryPath stringByAppendingPathComponent:@"Documents"];
    if (argc > 1) { legacy_on_worker(true); return 0; }
    put(@"Documents/windows/version", @"previous");
    put(@"Documents/windows/keep", @"original");
    put(@"Documents/windows.new/unrelated", @"untouched");
    put(@"Documents/windows.install/unrelated", @"untouched");
    put(@"Documents/steamapps/save", @"precious");
    assert(!windows_here() && !valve_here());
    for (NSString *name in @[@"invalid-path.zip", @"bad-offset.zip"]) {
        assert(!unpack([NSData dataWithContentsOfFile:name], root, nil, nil, nil));
        assert(![FM fileExistsAtPath:@"outside"]);
    }
    assert(!version_number(@"123/other") && !identifier(@"../bad") && !valid_hash(@"unknown"));
    NSString *asset = @"Bundle/DuoWindows.zip";
    assert([FM moveItemAtPath:asset toPath:@"untouched.zip" error:nil]);
    assert(ideck_install_runtime(nil, nil));
    put(asset, @"wrong digest");
    assert(ideck_install_runtime(nil, nil));
    check_unchanged();
    assert(!requests);
    assert([FM removeItemAtPath:asset error:nil]);
    assert([FM moveItemAtPath:@"untouched.zip" toPath:asset error:nil]);
    __block double last = -1;
    Tell tell = ^(double p) { assert(p >= 0 && p <= 1 && p > last); last = p; };
    NSString *error = ideck_install_runtime(tell, ^bool{ return last > .05; });
    assert([error isEqual:@"cancelled"] && last < .15 && !requests);
    check_unchanged();
    put(@"Documents.cache/com.ideck.native-windows.install/incomplete", @"scratch");
    missing = @"steam_client_linuxarm64";
    assert(ideck_install_runtime(nil, nil));
    assert(windows_here() && !valve_here() && requests == 2);
    assert(![FM fileExistsAtPath:@"Documents.cache/com.ideck.native-windows.install"]);
    assert([get(@"Documents/windows.install/unrelated") isEqual:@"untouched"]);
    missing = nil;
    last = -1;
    error = ideck_install_runtime(tell, ^bool{ return last > .20; });
    assert([error isEqual:@"cancelled"] && last < 1 && !valve_here());
    int first = requests;
    corrupt = true;
    assert(ideck_install_runtime(nil, nil));
    assert(!valve_here() && requests - first < 8);
    corrupt = false;
    last = -1;
    first = requests;
    // A previously verified package no longer has its required binary.
    assert([FM removeItemAtPath:@"Documents/valve/.install-100/bins_osx/steamui.dylib" error:nil]);
    assert(!ideck_install_runtime(tell, nil));
    assert(requests == first + 4 && last == 1 && valve_here());
    first = requests;
    assert(!ideck_install_runtime(nil, nil) && requests == first);
    put(@"steam/userdata/save", @"saved");
    put(@"steam/steamui/keep", @"unmanaged");
    put(@"steam/steamui/fixture.html", @"old");
    NSString *steam = [FM.currentDirectoryPath stringByAppendingPathComponent:@"steam"];
    assert(lay_shared(@"100", steam));
    assert([get(@"steam/steamui/fixture.html") isEqual:@"steamui_websrc_all"]);
    assert([get(@"steam/steamui/keep") isEqual:@"unmanaged"]);
    put(@"Documents/valve/100/steamui_websrc_all/userdata/save", @"unwanted");
    put(@"steam/laid_out", @"older");
    assert(!lay_shared(@"100", steam));
    assert([get(@"steam/userdata/save") isEqual:@"saved"]);
    assert([get(@"Documents/steamapps/save") isEqual:@"precious"]);
    assert([FM moveItemAtPath:@"Documents/windows/libwindows.dylib" toPath:@"missing" error:nil]);
    assert(!windows_here());
    assert([FM moveItemAtPath:@"missing" toPath:@"Documents/windows/libwindows.dylib" error:nil]);
    puts("PASS staged installs, cancellation, verification, resume, offline reuse and user-data preservation");
    legacy_on_worker(false);
  }
}
