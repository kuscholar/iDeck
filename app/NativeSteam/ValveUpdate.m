// SPDX-License-Identifier: GPL-3.0-only
// Derived from DroidDeck-iOS app/ValveUpdate.m by Kurt Himebauch and contributors.
// https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
// iDeck changes: offline Wine runtime, cancellable installs, verified staged updates.
// The Madeira Converter Exception does not apply to this upstream component.

// Gets Steam's Mac client from Valve the way Steam's own updater does: reads the published list, downloads the packages whose hash changed, checks
// them, unpacks them unchanged into Documents/valve/<version>. A new version is used from the next start; one that never drew is not used again.
#import <Foundation/Foundation.h>
#include <CommonCrypto/CommonDigest.h>
#include <fcntl.h>
#include <dirent.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <stdatomic.h>
#include <sys/clonefile.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <zlib.h>

extern void shell_note(const char *fmt, ...);
#define probe_log shell_note
typedef void (^Tell)(double part);  // 0 to 1
typedef bool (^Cancel)(void);
static atomic_bool installing;
static bool stopped(Cancel cancel) { return cancel && cancel(); }
static NSString *const HOST = @"https://client-update.fastly.steamstatic.com/";
static NSString *base;       // Documents/valve
static NSString *in_use;     // version number
#define FM NSFileManager.defaultManager
#define EX __attribute__((visibility("default")))

static NSString *at(NSString *version, NSString *name) { return [[base stringByAppendingPathComponent:version] stringByAppendingPathComponent:name]; }
static bool has(NSString *version, NSString *name) { return [FM fileExistsAtPath:at(version, name)]; }
static bool mark(NSString *version, NSString *name) { return [NSData.data writeToFile:at(version, name) atomically:YES]; }

// Treat manifest values as single names. Updates may never name another container or a URL.
static bool consists(NSString *s, NSString *characters) {
    return [s isKindOfClass:NSString.class] && s.length && s.length <= 255 &&
        [s rangeOfCharacterFromSet:[NSCharacterSet characterSetWithCharactersInString:characters].invertedSet].location == NSNotFound;
}
static bool identifier(NSString *s) { return consists(s, @"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"); }
static bool version_number(NSString *s) { return consists(s, @"0123456789") && s.length <= 18 && s.longLongValue > 0; }
static bool valid_hash(NSString *s) { return consists(s, @"0123456789abcdef") && s.length == 64; }
static bool folder(NSString *path) {
    struct stat st;
    return !lstat(path.fileSystemRepresentation, &st) && S_ISDIR(st.st_mode);
}
static bool usable(NSString *path) {
    struct stat st;
    return !lstat(path.fileSystemRepresentation, &st) && S_ISREG(st.st_mode) && st.st_size > 0;
}
static bool publish(NSString *staging, NSString *live) {
    if (!folder(staging)) return false;
    // Same-volume commit. Never remove live data before a successful swap.
    unsigned flag = folder(live) ? RENAME_SWAP : RENAME_EXCL;
    return renamex_np(staging.fileSystemRepresentation, live.fileSystemRepresentation, flag) == 0;
}

// The programs, and everything meant for all systems (pages, pictures, sounds, texts)
static bool wanted(NSString *package) {
    static NSSet *programs;
    if (!programs) programs = [NSSet setWithArray:@[@"bins_osx", @"bins_client_osx", @"webhelpers_osx", @"webkit_osx"]];
    return [programs containsObject:package] || ([package hasSuffix:@"_all"] && ![package hasPrefix:@"bins_"]);
}
static bool shared(NSString *package) { return [package hasSuffix:@"_all"]; }
// What Windows games need of Steam. Only the Linux client brings it, as Proton is part of that one.
static NSString *const FOR_WINDOWS = @"bins_misc_linuxarm64";

static NSData *fetch(NSString *name, NSString *to, Tell part, Cancel cancel) {
    if (stopped(cancel) || !consists(name, @"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-") ||
        [name hasPrefix:@"."]) return nil;
    dispatch_semaphore_t done = dispatch_semaphore_create(0);
    __block NSData *data = nil;
    NSURL *url = [NSURL URLWithString:[HOST stringByAppendingString:name]];
    NSURLRequest *r = [NSURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:30];
    NSURLSessionTask *task = [NSURLSession.sharedSession downloadTaskWithRequest:r completionHandler:^(NSURL *file, NSURLResponse *answer, NSError *e) {
        if (e || ![answer isKindOfClass:NSHTTPURLResponse.class] || ((NSHTTPURLResponse *)answer).statusCode != 200 ||
            ![answer.URL.scheme.lowercaseString isEqual:@"https"]) {
            probe_log("update: %s refused or unavailable", name.UTF8String);
        } else if (to) {
            if (!rename(file.fileSystemRepresentation, to.fileSystemRepresentation))
                data = [NSData dataWithContentsOfFile:to options:NSDataReadingMappedAlways error:nil];
        } else data = [NSData dataWithContentsOfURL:file];
        dispatch_semaphore_signal(done);
    }];
    [task resume];
    bool interrupted = false;
    while (dispatch_semaphore_wait(done, dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC / 5))) {
        if (stopped(cancel)) { [task cancel]; interrupted = true; }
        else if (!interrupted && part) part(task.progress.fractionCompleted);
    }
    return interrupted || stopped(cancel) ? nil : data;
}
static NSString *sha256(NSData *d) {
    CC_SHA256_CTX c; CC_SHA256_Init(&c);
    for (size_t i = 0; i < d.length; i += 1 << 20) CC_SHA256_Update(&c, (const char *)d.bytes + i, (CC_LONG)MIN(d.length - i, 1 << 20));
    uint8_t h[32]; CC_SHA256_Final(h, &c);
    NSMutableString *s = [NSMutableString new];
    for (int i = 0; i < 32; i++) [s appendFormat:@"%02x", h[i]];
    return s;
}

static uint32_t u16(const uint8_t *p) { return p[0] | p[1] << 8; }
static uint32_t u32(const uint8_t *p) { return u16(p) | u16(p + 2) << 16; }
static bool write_all(int f, const uint8_t *p, size_t n) {
    while (n) {
        ssize_t w = write(f, p, n);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) return false;
        p += w; n -= w;
    }
    return true;
}

static bool unpack_one(const uint8_t *from, uint32_t size, uint32_t expected, int method, uint32_t crc, int f, Cancel cancel) {
    enum { STEP = 1 << 18 };
    if (method == 0) {
        if (size != expected || crc32(0, from, size) != crc) return false;
        while (size) {
            unsigned n = MIN(size, STEP);
            if (stopped(cancel) || !write_all(f, from, n)) return false;
            size -= n; from += n;
        }
        return true;
    }
    if (method != 8) return false;
    z_stream z = {.next_in = (Bytef *)from, .avail_in = size};
    if (inflateInit2(&z, -15) != Z_OK) return false;
    uint8_t *out = malloc(STEP);
    int r = out ? Z_OK : Z_MEM_ERROR;
    uLong sum = 0;
    while (r == Z_OK && !stopped(cancel)) {
        z.next_out = out; z.avail_out = STEP;
        r = inflate(&z, Z_NO_FLUSH);
        size_t n = STEP - z.avail_out;
        sum = crc32(sum, out, (uInt)n);
        if (z.total_out > expected || !write_all(f, out, n)) r = Z_ERRNO;
    }
    bool ok = r == Z_STREAM_END && !z.avail_in && sum == crc && z.total_out == expected;
    inflateEnd(&z); free(out);
    return ok;
}

// The reader accepts classic ZIP archives in a private, empty staging directory.
// Create links last so a subsequent archive member never writes through a link.
static bool unpack(NSData *zip, NSString *into, bool (^want)(NSString *name), Tell tell, Cancel cancel) {
    const uint8_t *d = zip.bytes;
    size_t n = zip.length;
    if (n < 22 || !folder(into)) return false;
    size_t e = n - 22;
    while (e && n - e <= 65557 && u32(d + e) != 0x06054b50) e--;
    if (!e || u32(d + e) != 0x06054b50 || u32(d + e + 4) || e + 22 + u16(d + e + 20) != n) return false;
    size_t pos = u32(d + e + 16);
    uint32_t count = u16(d + e + 10);
    if (!count || count != u16(d + e + 8) || pos + u32(d + e + 12) != e) return false;
    NSMutableSet *made = [NSMutableSet new];
    NSMutableDictionary<NSString *, NSString *> *links = [NSMutableDictionary new];
    for (uint32_t i = 0; i < count; ++i) @autoreleasepool {
        if (stopped(cancel) || pos + 46 > e) return false;
        const uint8_t *c = d + pos;
        size_t len = u16(c + 28);
        pos += 46 + len + u16(c + 30) + u16(c + 32);
        if (u32(c) != 0x02014b50 || pos > e || (u16(c + 8) & 1) || !len || memchr(c + 46, 0, len)) return false;
        NSString *name = [[[NSString alloc] initWithBytes:c + 46 length:len encoding:NSUTF8StringEncoding] stringByReplacingOccurrencesOfString:@"\\" withString:@"/"];
        if (!name.length || [name hasPrefix:@"/"] || [name.pathComponents containsObject:@".."]) return false;
        if (want && !want(name)) continue;
        NSString *to = [into stringByAppendingPathComponent:name];
        BOOL directory = [name hasSuffix:@"/"];
        NSString *parent = directory ? to : to.stringByDeletingLastPathComponent;
        if (![made containsObject:parent]) {
            if (![FM createDirectoryAtPath:parent withIntermediateDirectories:YES attributes:nil error:nil]) return false;
            [made addObject:parent];
        }
        if (directory) continue;
        size_t offset = u32(c + 42), size = u32(c + 20);
        if (offset + 30 > e || u32(d + offset) != 0x04034b50) return false;
        const uint8_t *local = d + offset;
        offset += 30 + u16(local + 26) + u16(local + 28);
        if (offset + size > e || u16(local + 8) != u16(c + 10)) return false;
        bool link = (u32(c + 38) >> 28) == 10;
        const char *path = to.fileSystemRepresentation;
        int f = open(path, O_RDWR | O_CREAT | O_EXCL | O_NOFOLLOW, 0644);
        if (f < 0) return false;
        bool ok = unpack_one(d + offset, (uint32_t)size, u32(c + 24), u16(c + 10), u32(c + 16), f, cancel);
        if (ok && link) {
            char target[1024];
            size_t l = u32(c + 24);
            if (!l || l >= sizeof target || pread(f, target, l, 0) != (ssize_t)l || memchr(target, 0, l) || unlink(path)) ok = false;
            if (ok) {
                NSString *dest = [[NSString alloc] initWithBytes:target length:l encoding:NSUTF8StringEncoding];
                if (!dest.length || dest.absolutePath || [dest hasPrefix:@"~"]) ok = false;
                NSInteger depth = (NSInteger)name.pathComponents.count - 1;
                for (NSString *piece in dest.pathComponents) {
                    if ([piece isEqual:@".."]) depth--;
                    else if (![piece isEqual:@"."]) depth++;
                    if (depth < 0) { ok = false; break; }
                }
                if (ok) links[to] = dest;
            }
        }
        if (close(f) || !ok) return false;
        if (tell) tell((double)(i + 1) / count);
    }
    for (NSString *path in links) {
        if (stopped(cancel) || symlink(links[path].fileSystemRepresentation, path.fileSystemRepresentation)) return false;
    }
    return pos == e && !stopped(cancel);
}

static NSArray<NSString *> *required(void) {
    return @[@"bins_osx", @"bins_client_osx", @"webhelpers_osx", @"webkit_osx", @"steamui_websrc_all", FOR_WINDOWS];
}
static bool package_ready(NSString *path, NSString *name) {
    if (!folder(path)) return false;
    if ([name isEqual:@"bins_osx"]) return usable([path stringByAppendingPathComponent:@"steamui.dylib"]);
    if ([name isEqual:@"bins_client_osx"]) return usable([path stringByAppendingPathComponent:@"steamclient.dylib"]);
    if ([name isEqual:FOR_WINDOWS]) return folder([path stringByAppendingPathComponent:@"legacycompat"]);
    return true;
}
static bool complete(NSString *v) {
    if (!folder(at(v, @"")) || !has(v, @"complete")) return false;
    for (NSString *p in required())
        if (!usable(at(v, [@"have/" stringByAppendingString:p])) || !package_ready(at(v, p), p)) return false;
    return true;
}

static NSArray<NSString *> *versions(void) {  // complete ones, newest first
    NSMutableArray *a = [NSMutableArray new];
    for (NSString *v in [FM contentsOfDirectoryAtPath:base error:nil]) if (version_number(v) && complete(v)) [a addObject:v];
    [a sortUsingComparator:^(NSString *x, NSString *y) { return x.longLongValue < y.longLongValue ? NSOrderedDescending : NSOrderedAscending; }];
    return a;
}

// Valve's list: "name" { "file" "..." "sha2" "..." }. Returns its version.
static NSString *read_list(NSString *system, NSMutableDictionary *files, NSMutableDictionary *hashes, NSMutableDictionary *sizes, Cancel cancel) {
    NSString *channel = [[NSString stringWithContentsOfFile:[base stringByAppendingPathComponent:@"channel"] encoding:NSUTF8StringEncoding error:nil]
        stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if (channel.length && !identifier(channel)) return nil;
    NSData *raw = fetch(channel.length ? [NSString stringWithFormat:@"steam_client_%@_%@", channel, system] : [@"steam_client_" stringByAppendingString:system], nil, nil, cancel);
    NSString *list = raw ? [[NSString alloc] initWithData:raw encoding:NSUTF8StringEncoding] : nil;
    if (!list) return nil;
    NSString *version = nil;
    NSScanner *s = [NSScanner scannerWithString:list];
    NSMutableArray *words = [NSMutableArray new];
    while (!s.atEnd) {
        NSString *w = nil;
        [s scanUpToString:@"\"" intoString:nil];
        if (![s scanString:@"\"" intoString:nil]) break;
        [s scanUpToString:@"\"" intoString:&w]; [s scanString:@"\"" intoString:nil];
        [words addObject:w ?: @""];
    }
    NSString *package = nil;
    for (NSUInteger i = 0; i + 1 < words.count; i++) {
        if ([words[i] isEqual:@"version"] && !version) version = words[i + 1];
        if ([words[i] isEqual:@"file"] && i) { package = words[i - 1]; files[package] = words[i + 1]; }
        if ([words[i] isEqual:@"sha2"] && package) hashes[package] = words[i + 1];
        if ([words[i] isEqual:@"size"] && package) sizes[package] = words[i + 1];
    }
    if (!version_number(version) || !files.count) { probe_log("update: Valve's list is not understood"); return nil; }
    return version;
}

// Returns the version now installed completely, or nil.
static NSString *update(Tell tell, Cancel cancel) {
    NSMutableDictionary *files = [NSMutableDictionary new], *hashes = [NSMutableDictionary new], *sizes = [NSMutableDictionary new];
    NSString *version = read_list(@"osx", files, hashes, sizes, cancel);
    if (!version || stopped(cancel)) return nil;
    if (complete(version)) return version;
    // The Windows compatibility DLLs are required. Never publish an incomplete
    // Mac-only install after a transient failure of the second manifest.
    NSMutableDictionary *linuxFiles = [NSMutableDictionary new], *linuxHashes = [NSMutableDictionary new], *linuxSizes = [NSMutableDictionary new];
    if (!read_list(@"linuxarm64", linuxFiles, linuxHashes, linuxSizes, cancel)) return nil;
    files[FOR_WINDOWS] = linuxFiles[FOR_WINDOWS];
    hashes[FOR_WINDOWS] = linuxHashes[FOR_WINDOWS];
    sizes[FOR_WINDOWS] = linuxSizes[FOR_WINDOWS];
    for (NSString *p in required()) if (!files[p]) return nil;
    NSArray *names = [[files.allKeys filteredArrayUsingPredicate:[NSPredicate predicateWithBlock:^BOOL(NSString *p, NSDictionary *x) {
        return wanted(p) || [p isEqual:FOR_WINDOWS];
    }]] sortedArrayUsingSelector:@selector(compare:)];
    double all = 0, sofar = 0;
    for (NSString *p in names) {
        if (!identifier(p) || !valid_hash(hashes[p]) || !version_number(sizes[p])) return nil;
        all += [sizes[p] doubleValue];
    }
    NSString *before = versions().firstObject;
    NSString *stage = [@".install-" stringByAppendingString:version];
    if (![FM createDirectoryAtPath:at(stage, @"have") withIntermediateDirectories:YES attributes:nil error:nil] ||
        !folder(at(stage, @"")) || !folder(at(stage, @"have"))) return nil;
    probe_log("update: Steam %s, %lu packages", version.UTF8String, (unsigned long)names.count);
    for (NSString *p in names) @autoreleasepool {
        if (stopped(cancel)) return nil;
        double start = sofar, size = [sizes[p] doubleValue];
        sofar += size;
        NSString *to = at(stage, p), *note = [@"have/" stringByAppendingString:p], *hash = hashes[p];
        // A package becomes resumable only once extraction and marker writing succeeded.
        if (package_ready(to, p) && [[NSString stringWithContentsOfFile:at(stage, note) encoding:NSUTF8StringEncoding error:nil] isEqual:hash]) {
            tell(sofar / all); continue;
        }
        if (unlink(at(stage, note).fileSystemRepresentation) && errno != ENOENT) return nil;
        if ([FM fileExistsAtPath:to] && ![FM removeItemAtPath:to error:nil]) return nil;
        if (before && [[NSString stringWithContentsOfFile:at(before, note) encoding:NSUTF8StringEncoding error:nil] isEqual:hash] &&
            !clonefile(at(before, p).fileSystemRepresentation, to.fileSystemRepresentation, CLONE_NOFOLLOW)) {
            probe_log("update: %s unchanged", p.UTF8String);
        } else {
            NSString *zip = at(stage, @"package.zip");
            NSData *d = fetch(files[p], zip, ^(double part) { tell((start + size * part * .9) / all); }, cancel);
            unlink(zip.fileSystemRepresentation);
            if (!d || stopped(cancel) || d.length != (uint64_t)[sizes[p] longLongValue] || ![sha256(d) isEqual:hash]) {
                probe_log("update: %s download incomplete or invalid", p.UTF8String);
                return nil;
            }
            if (![FM createDirectoryAtPath:to withIntermediateDirectories:NO attributes:nil error:nil]) return nil;
            bool (^keep)(NSString *) = nil;
            if ([p isEqual:FOR_WINDOWS]) keep = ^bool(NSString *f) {
                return [f hasPrefix:@"legacycompat/"] || (![f containsString:@"/"] && [f hasSuffix:@".dll"]);
            };
            if (!unpack(d, to, keep, nil, cancel)) return nil;
        }
        if (!package_ready(to, p) || ![hash writeToFile:at(stage, note) atomically:YES encoding:NSUTF8StringEncoding error:nil]) return nil;
        tell(sofar / all);
    }
    if (stopped(cancel) || !mark(stage, @"complete") || !complete(stage)) return nil;
    if (!publish(at(stage, @""), at(version, @""))) return nil;
    // Only the replaced (incomplete) package cache can still be at this path.
    if (folder(at(stage, @""))) [FM removeItemAtPath:at(stage, @"") error:nil];
    probe_log("update: Steam %s is ready", version.UTF8String);
    return version;
}

// Puts the shared packages into Steam's folder. File clones: no extra space, and Steam may write to them.
// Merge into private, cloned roots. Do not remove live directories to lay
// out packages, even if a download, copy, or subsequent update is interrupted.
static bool lay(NSString *from, NSString *to) {
    if (!clonefile(from.fileSystemRepresentation, to.fileSystemRepresentation, CLONE_NOFOLLOW)) return true;
    if (errno != EEXIST) return false;
    if (!folder(from)) {
        if (folder(to) || unlink(to.fileSystemRepresentation)) return false;
        return !clonefile(from.fileSystemRepresentation, to.fileSystemRepresentation, CLONE_NOFOLLOW);
    }
    if (!folder(to)) return false;
    NSArray *children = [FM contentsOfDirectoryAtPath:from error:nil];
    if (!children) return false;
    for (NSString *n in children)
        if (!lay([from stringByAppendingPathComponent:n], [to stringByAppendingPathComponent:n])) return false;
    return true;
}
static bool lay_shared(NSString *version, NSString *steam) {
    if (![FM createDirectoryAtPath:steam withIntermediateDirectories:YES attributes:nil error:nil] || !folder(steam)) return false;
    NSString *note = [steam stringByAppendingPathComponent:@"laid_out"];
    if ([[NSString stringWithContentsOfFile:note encoding:NSUTF8StringEncoding error:nil] isEqual:version]) return true;
    NSString *stage = [steam stringByAppendingPathComponent:[@".ideck-" stringByAppendingString:NSUUID.UUID.UUIDString]];
    if (![FM createDirectoryAtPath:stage withIntermediateDirectories:NO attributes:nil error:nil]) return false;
    NSMutableSet *roots = [NSMutableSet new];
    NSSet *reserved = [NSSet setWithArray:@[@"steamapps", @"userdata", @"config", @"appcache", @"logs", @"dumps", @"laid_out"]];
    bool ok = true;
    NSArray *packages = [[FM contentsOfDirectoryAtPath:at(version, @"") error:nil] sortedArrayUsingSelector:@selector(compare:)];
    for (NSString *p in packages) {
        if (!shared(p)) continue;
        NSArray *items = [FM contentsOfDirectoryAtPath:at(version, p) error:nil];
        if (!items) { ok = false; break; }
        for (NSString *n in items) {
            if ([reserved containsObject:n.lowercaseString] || [n hasPrefix:@".ideck-"]) { ok = false; break; }
            NSString *live = [steam stringByAppendingPathComponent:n], *dst = [stage stringByAppendingPathComponent:n];
            if (![roots containsObject:n]) {
                [roots addObject:n];
                if ([FM fileExistsAtPath:live] && !lay(live, dst)) { ok = false; break; }
            }
            if (!lay([at(version, p) stringByAppendingPathComponent:n], dst)) { ok = false; break; }
        }
        if (!ok) break;
    }
    ok = ok && roots.count;
    // Never trust an earlier version's marker after a partially completed merge.
    if (ok && unlink(note.fileSystemRepresentation) && errno != ENOENT) ok = false;
    if (ok) for (NSString *n in roots) {
        NSString *live = [steam stringByAppendingPathComponent:n], *dst = [stage stringByAppendingPathComponent:n];
        unsigned flag = [FM fileExistsAtPath:live] ? RENAME_SWAP : RENAME_EXCL;
        if (renamex_np(dst.fileSystemRepresentation, live.fileSystemRepresentation, flag)) { ok = false; break; }
    }
    if (ok) ok = [version writeToFile:note atomically:YES encoding:NSUTF8StringEncoding error:nil];
    [FM removeItemAtPath:stage error:nil];
    return ok;
}

static NSString *choose(void) {
    for (NSString *v in versions()) if (has(v, @"good") || !has(v, @"tried")) return v;
    return versions().firstObject;
}
static void set_base(void) {
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        base = [NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES)[0] stringByAppendingPathComponent:@"valve"];
    });
}
static bool prepare_base(void) {
    set_base();
    if (![FM createDirectoryAtPath:base withIntermediateDirectories:YES attributes:nil error:nil] || !folder(base)) return false;
    [[NSURL fileURLWithPath:base isDirectory:YES] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
    return true;
}
bool valve_here(void) { set_base(); return folder(base) && choose(); }
void valve_forget(void) {
    if (in_use || atomic_exchange(&installing, true)) return;
    set_base();
    // Reset the install state. Keep complete packages and user data for recovery.
    if (folder(base)) {
        NSString *save = [base stringByAppendingFormat:@".saved-%@", NSUUID.UUID.UUIDString];
        [FM moveItemAtPath:base toPath:save error:nil];
    }
    atomic_store(&installing, false);
}
bool valve_download(Tell tell) {
    if (atomic_exchange(&installing, true)) return false;
    bool ok = prepare_base() && update(tell ?: ^(double p){}, nil);
    atomic_store(&installing, false);
    return ok;
}
// The folder with Valve's packages to start from, with the shared ones put into Steam's folder; nil if that failed. Later it looks for an update.
NSString *valve_use(NSString *steam) {
    set_base();
    NSString *use = choose();
    if (!use || !lay_shared(use, steam)) return nil;
    mark(use, @"tried");
    in_use = use;
    probe_log("Steam %s%s", use.UTF8String, has(use, @"good") ? "" : ", first start");
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 20 * NSEC_PER_SEC), dispatch_get_global_queue(QOS_CLASS_UTILITY, 0), ^{ valve_download(nil); });
    return at(use, @"");
}

// Duo 132 ships its Wine payload locally. The application bundle supplies both
// the archive and its pinned digest. A missing asset never falls back to a URL.
static NSString *windows_folder(void) {
    return [NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES)[0] stringByAppendingPathComponent:@"windows"];
}
static NSDictionary *windows_pack(void) {
    NSString *path = [NSBundle.mainBundle pathForResource:@"windows-pack" ofType:@"json"];
    NSData *d = path ? [NSData dataWithContentsOfFile:path] : nil;
    id pack = d ? [NSJSONSerialization JSONObjectWithData:d options:0 error:nil] : nil;
    if (![pack isKindOfClass:NSDictionary.class] || ![pack[@"asset"] isEqual:@"DuoWindows.zip"] ||
        !valid_hash(pack[@"sha256"]) || ![pack[@"size"] isKindOfClass:NSNumber.class] ||
        !version_number([pack[@"size"] stringValue])) return nil;
    return pack;
}
// The upstream and locally repacked ZIPs have different digests. Never rewrite
// a 131 marker. A signed inventory in our bundle describes every allowed entry.
// A verification receipt is deliberately process-local, never restored from
// preferences or device backups. A new process must hash the complete tree.
static NSString *const source131 = @"6a2cbeba77b752bae2e47dcc60096674d2b8cf9c8baff68ae6590c90aa4adc62";
static NSString *const sourceError = @"Existing Windows files differ from the bundled inventory. The original installation was left untouched.";
static NSString *verifiedSource;

static NSString *runtime_marker(NSString *root) {
    NSString *path = [root stringByAppendingPathComponent:@"version"];
    if (!folder(root) || !usable(path)) return nil;
    return [NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:nil];
}
static bool source_runtime(void) { return [runtime_marker(windows_folder()) isEqual:source131]; }
static NSString *source_stamp(NSDictionary *pack) {
    if (![pack[@"source_pack"] isEqual:source131] || !source_runtime()) return nil;
    struct stat st;
    NSString *root = windows_folder();
    NSMutableString *key = [pack[@"sha256"] mutableCopy];
    // Only the directories and marker are checked on UI polls. Replacing an
    // entry, adding a file or changing the marker invalidates this receipt.
    for (NSString *name in @[@"", @"version", @"aarch64-windows", @"arm64ec-windows", @"i386-windows", @"compat", @"compat/love"]) {
        if (lstat([root stringByAppendingPathComponent:name].fileSystemRepresentation, &st) ||
            ([name isEqual:@"version"] ? !S_ISREG(st.st_mode) : !S_ISDIR(st.st_mode))) return nil;
        [key appendFormat:@"/%d:%llu:%ld:%ld", st.st_dev, (unsigned long long)st.st_ino,
                          (long)st.st_ctimespec.tv_sec, st.st_ctimespec.tv_nsec];
    }
    return key;
}

static bool matches_file(int fd, NSString *expected, Cancel cancel) {
    struct stat before, after;
    if (fstat(fd, &before) || !S_ISREG(before.st_mode) || before.st_nlink != 1) return false;
    CC_SHA256_CTX ctx;
    CC_SHA256_Init(&ctx);
    uint8_t buf[64 * 1024], bytes[CC_SHA256_DIGEST_LENGTH];
    while (!stopped(cancel)) {
        ssize_t n = read(fd, buf, sizeof buf);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) return false;
        if (!n) break;
        CC_SHA256_Update(&ctx, buf, (CC_LONG)n);
    }
    if (stopped(cancel) || fstat(fd, &after) || before.st_size != after.st_size ||
        before.st_ctimespec.tv_sec != after.st_ctimespec.tv_sec ||
        before.st_ctimespec.tv_nsec != after.st_ctimespec.tv_nsec) return false;
    CC_SHA256_Final(bytes, &ctx);
    NSMutableString *digest = [NSMutableString new];
    for (unsigned i = 0; i < sizeof bytes; i++) [digest appendFormat:@"%02x", bytes[i]];
    return [digest isEqual:expected];
}

// Take ownership of fd. Walk one name at a time relative to an already opened
// directory. Neither a link nor a special file may substitute for a payload.
static bool verify_directory(int fd, NSString *prefix, NSMutableDictionary *files,
                             NSMutableSet *dirs, Tell tell, Cancel cancel) {
    if (fd < 0) return false;
    DIR *dir = fdopendir(fd);
    if (!dir) { close(fd); return false; }
    bool ok = false;
    while (!stopped(cancel)) @autoreleasepool {
        errno = 0;
        struct dirent *entry = readdir(dir);
        if (!entry) { ok = !errno; break; }
        if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..")) continue;
        NSString *leaf = [NSString stringWithUTF8String:entry->d_name];
        if (!leaf) break;
        NSString *name = prefix.length ? [prefix stringByAppendingPathComponent:leaf] : leaf;
        int flags = O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC;
        if ([dirs containsObject:name]) {
            [dirs removeObject:name];
            if (!verify_directory(openat(fd, entry->d_name, flags | O_DIRECTORY), name, files, dirs, tell, cancel)) break;
        } else {
            if (!files[name]) break;
            int file = openat(fd, entry->d_name, flags);
            if (file < 0) break;
            bool matches = matches_file(file, files[name], cancel);
            close(file);
            if (!matches) break;
            [files removeObjectForKey:name];
            if (tell) tell((155. - files.count) / 155.);
        }
    }
    closedir(dir);
    return ok;
}

static NSString *verify_source(Tell tell, Cancel cancel) {
    @synchronized (source131) { verifiedSource = nil; }
    if (stopped(cancel)) return @"cancelled";
    if (NSThread.isMainThread) return @"Verify Windows files on a background queue.";
    NSDictionary *pack = windows_pack();
    NSString *stamp = source_stamp(pack);
    NSString *path = [NSBundle.mainBundle pathForResource:@"windows-files" ofType:@"json"];
    NSData *payload = path ? [NSData dataWithContentsOfFile:path] : nil;
    id inventory = payload ? [NSJSONSerialization JSONObjectWithData:payload options:0 error:nil] : nil;
    if (![inventory isKindOfClass:NSDictionary.class] || [inventory count] != 154 || inventory[@"version"])
        return @"The bundled Windows file inventory is missing or invalid. No files were changed.";
    if (!stamp) return sourceError;
    NSMutableDictionary *files = [inventory mutableCopy];
    NSMutableSet *dirs = [NSMutableSet new];
    for (NSString *name in files) {
        if (!name.length || name.absolutePath || [name hasPrefix:@"~"] || [name containsString:@"\\"] ||
            [name.pathComponents containsObject:@".."] || [name.pathComponents containsObject:@"."] || !valid_hash(files[name])) return sourceError;
        for (NSString *p = name.stringByDeletingLastPathComponent; p.length; p = p.stringByDeletingLastPathComponent)
            [dirs addObject:p];
    }
    files[@"version"] = sha256([source131 dataUsingEncoding:NSUTF8StringEncoding]);
    int fd = open(windows_folder().fileSystemRepresentation, O_DIRECTORY | O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
    bool ok = verify_directory(fd, @"", files, dirs, tell, cancel);
    if (stopped(cancel)) return @"cancelled";
    if (!ok || files.count || dirs.count || ![stamp isEqual:source_stamp(pack)]) return sourceError;
    @synchronized (source131) { verifiedSource = stamp; }
    return nil;
}

bool windows_needs_verification(void) {
    if (!source_runtime()) return false;
    NSString *stamp = source_stamp(windows_pack());
    @synchronized (source131) { return ![verifiedSource isEqual:stamp]; }
}
NSString *ideck_verify_windows(Cancel cancel) {
    if (atomic_exchange(&installing, true)) return @"Another installation is in progress.";
    @try { return verify_source(nil, cancel); }
    @finally { atomic_store(&installing, false); }
}

static bool windows_ready(NSString *root, NSString *hash) {
    if (!folder(root) || !hash) return false;
    NSString *marker = runtime_marker(root);
    if (![marker isEqual:hash]) return false;
    for (NSString *n in @[@"libwindows.dylib", @"windows.state", @"aarch64-windows/ntdll.dll", @"arm64ec-windows/ntdll.dll", @"i386-windows/ntdll.dll"])
        if (!usable([root stringByAppendingPathComponent:n])) return false;
    return true;
}
bool windows_here(void) {
    NSDictionary *pack = windows_pack();
    if (!source_runtime()) return windows_ready(windows_folder(), pack[@"sha256"]);
    NSString *stamp = source_stamp(pack);
    @synchronized (source131) { return [verifiedSource isEqual:stamp]; }
}

static NSString *install_windows(Tell tell, Cancel cancel) {
    if (source_runtime()) return verify_source(tell, cancel);
    struct stat marker;
    NSString *markerPath = [windows_folder() stringByAppendingPathComponent:@"version"];
    if (!lstat(markerPath.fileSystemRepresentation, &marker) && !S_ISREG(marker.st_mode)) return sourceError;
    NSDictionary *pack = windows_pack();
    NSString *hash = pack[@"sha256"];
    NSURL *local = [NSBundle.mainBundle URLForResource:@"DuoWindows" withExtension:@"zip"];
    if (!local || !pack) return @"The bundled Windows runtime or its manifest is missing or invalid.";
    NSData *d = [NSData dataWithContentsOfURL:local options:NSDataReadingMappedIfSafe error:nil];
    if (!d || d.length != [pack[@"size"] unsignedLongLongValue] || ![sha256(d) isEqual:hash])
        return @"The bundled Windows runtime failed the size or SHA-256 check.";
    tell(.15);
    if (stopped(cancel)) return @"cancelled";
    NSString *live = windows_folder();
    // Staging is app-private and purgeable, outside the user-facing Documents tree.
    NSString *cache = NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES)[0];
    NSString *fresh = [cache stringByAppendingPathComponent:@"com.ideck.native-windows.install"];
    if (folder(fresh) && ![FM removeItemAtPath:fresh error:nil]) return @"Could not clean up an interrupted Windows install.";
    if (![FM createDirectoryAtPath:fresh withIntermediateDirectories:YES attributes:nil error:nil] || !folder(fresh))
        return @"Could not create the Windows staging directory.";
    bool ok = unpack(d, fresh, nil, ^(double p) { tell(.15 + .8 * p); }, cancel) &&
        [hash writeToFile:[fresh stringByAppendingPathComponent:@"version"] atomically:YES encoding:NSUTF8StringEncoding error:nil] &&
        windows_ready(fresh, hash);
    if (ok && !stopped(cancel) && !source_runtime()) ok = publish(fresh, live);
    else ok = false;
    if (ok) [[NSURL fileURLWithPath:live isDirectory:YES] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
    // On failure fresh contains only scratch data. After a swap it is the old
    // runtime. No live path is removed on any error or cancellation.
    [FM removeItemAtPath:fresh error:nil];
    if (!ok) return stopped(cancel) ? @"cancelled" : @"Could not install the Windows runtime. Check free space and retry.";
    tell(1);
    return nil;
}
bool windows_download(Tell tell) {
    if (atomic_exchange(&installing, true)) return false;
    bool ok = !install_windows(tell ?: ^(double p){}, nil);
    atomic_store(&installing, false);
    return ok;
}

// Synchronous. Run on a worker queue, with a thread-safe cancellation flag.
// A cancelled install may keep verified packages and an already committed
// runtime. Progress reaches 1 only after both parts can be selected offline.
NSString *ideck_install_runtime(Tell progress, Cancel cancel) {
    if (atomic_exchange(&installing, true)) return @"Another installation is in progress.";
    @try {
        __block double last = -1;
        Tell report = ^(double p) {
            if (progress && p > last) { last = p; progress(p); }
        };
        report(0);
        if (stopped(cancel)) return @"cancelled";
        if (source_runtime() || !windows_here()) {
            NSString *error = install_windows(^(double p){ report(.15 * p); }, cancel);
            if (error) return error;
        }
        report(.15);
        if (stopped(cancel)) return @"cancelled";
        if (!valve_here() && (!prepare_base() || !update(^(double p){ report(.15 + .84 * MIN(1., p)); }, cancel)))
            return stopped(cancel) ? @"cancelled" : @"Steam download or verification failed. Check your connection and storage, then retry.";
        report(1);
        return nil;
    } @finally {
        atomic_store(&installing, false);
    }
}

// Steam's own Windows files, as the Linux client has them in legacycompat.
EX NSString *valve_for_windows(void) { return in_use ? at(in_use, [FOR_WINDOWS stringByAppendingPathComponent:@"legacycompat"]) : nil; }
// Steam's pages are on screen: this version works. Only it and one older working version are kept.
EX void valve_works(void) {
    if (!in_use || has(in_use, @"good") || !mark(in_use, @"good")) return;
    probe_log("Steam %s works", in_use.UTF8String);
    if (atomic_exchange(&installing, true)) return;
    int older = 0;
    for (NSString *v in versions())
        if (v.longLongValue < in_use.longLongValue && (!has(v, @"good") || older++)) [FM removeItemAtPath:at(v, @"") error:nil];
    atomic_store(&installing, false);
}
