## Air 4, December 27 — Build 242 failed while presenting the JIT prompt

Keep 241 as the loader control. On disposable copies only, changed
title_span_bytes from 1280U to 1440U MiB in tests/LabTitleReserve.inc
and the expected retained size from 1216ULL to 1376ULL MiB in
tests/title-span-control.c. The 64 MiB loader tail and launch flags
stayed the same. All ten host ASan/UBSan span controls passed.

Matched both signed executables and profiles. A lost HTTP/2 foreground
reply stopped the first precheck. A fresh check showed the idle 241
Steam screensaver, the same joined error and six pointer jobs. Upgraded
only that Lab in place. Discarded the residual 241 startup as evidence.
Home with no Lab owner preceded the new 242 launch. Its new receipt and
sole owner matched. The cold scan again removed two stale files, totaling
52,428,832 bytes. The game manifest matched before and after preparation.
Lab usage was 7,507,566,592 bytes after the run. Air free space was
10,824,556,544 bytes. Keep live files until eligible at cold start.

The title hold succeeded at 1,509,949,440 bytes. Steam logged on at
06:43:46 UTC without interaction. In Big Picture one card tap from
Recent Games moved to Ratatan with two pointer jobs. Cloud showed out
of sync without a conflict choice. No save action. The Lab Prepare tap
at 06:48:14 UTC produced one new successful stage 1 prefix receipt.
Both subsequent foreground reads showed Home. No Lab owner remained.
No Enable JIT tap, arm receipt, Play, SDK request or game submission.

The matching iOS crash report at 06:48:15 UTC records main-thread
SIGSEGV at address 8 in QuartzCore CA::AttrList::copy_() +120 during
UIAlertController layout. LabOwnedTitlePath.prepare dispatches
requestJIT immediately after that receipt. No matching Jetsam report
in the sampled window. The crash report shows the 1.4G and 2G holds.
It does not establish remaining usable address space or the cause of
the invalid access. The last sampled physical footprint was smaller
than in the successful 241 preparation. No conclusion about the later
Wine section mapping is possible on this run.

Next keep the 241 loader control and measure the map immediately before
presenting the JIT alert, including total and largest usable holes,
before changing reservation timing. Keep the explicit action and all
admission checks. No qualified cycles. See run83.dec27_b242_air.

## Air 4, December 27 — Build 239 storage and return control

The old HTTP diagnostic root and the retained Steam guest are separate.
The old root was idle. Archived and rechecked 25,076 single-link regular
files against a sorted metadata inventory and per-file digests, then
retired just that root and removed the verified files and empty directories.
Two unreadable hard-linked entries remain in place inside the retired
tree. The first step removed 4,038,560,813 logical bytes. Air free space
went from 566,894,592 to 4,594,442,240 bytes. Lab data still measured
13,781,303,296 bytes, including 7,086,950,168 under guest /dev/shm.

The private original-title build now arms one cleanup before guest exec.
Apply tests/stage-cold-shm.py to disposable Lab inputs. Place
tests/LabColdShm.inc next to ToolInstall.c and rebuild that member.
The first successful SDK installation checks the directory through
fakefs. Restrict removal to the observed 26,214,416-byte u0-Shm_ class
with 6 to 8 lowercase hex digits, single link, regular, uid 0 and
matching guest inode on two checks. Refuse incomplete scans or changes.
Never sweep live waves, game data, saves or login state. Test with
clang -fsanitize=address,undefined -Iapp tests/cold-shm-control.c from
experiments/linux-steam and run the control outside the repository.
The disarmed case and eleven scenarios passed on the host.

Both signatures and signed code hashes checked. The old 238 terminal
receipt and Home were confirmed. After the in-place upgrade a different
238 idle receipt remained on disk. Rechecked Home, zero live owners
and the unchanged game manifest before one 239 activation. The fresh
receipt matched the sole process. The cold scan reported status 0,
311 scanned, 270 eligible and 270 removed (7,077,892,320 logical bytes).
Independent readback found 39 remaining entries totaling 9,057,848
regular-file bytes and zero matching names of that size. The Lab now
measured 533,565,440 static and 6,698,381,312 dynamic bytes at that
sample. Free space reached 11,658,485,760 bytes. Disk recovery alone
does not establish Wine virtual address availability.

239 reached a black Lab screen with an X cursor after the client update.
The connection log reported Logged Off at 05:34:32 UTC, successful
connectivity tests at 05:34:34 and no subsequent Logged On through
health 66. Frame calls stayed at 10 and no Play was sent. A PID-only
five-second Instruments request could not find the process. Subsequent
receipts still matched. An earlier working launch also had the same
futex operation failure, so its presence does not distinguish the stall.

On 239 the Steam main thread stayed at ARM64 syscall 203 (connect)
and 160974216 guest cycles for 42 consecutive samples. This identifies
a stalled call. It does not identify the socket domain or prove which
part of connect stalled. The linked LinuxRunner fs_sock.c.o matched the
archived TCP build byte for byte. The AF_LOCAL accept path notifies
under peer_lock after publishing the peer. A fast close can then clear
the pointer before connect reacquires that lock. Its original loop can
wait again even though accept completed. The bounded control extracts
the actual accept, close and wait statements. It reproduced both orders
of close before wait or before reacquisition. The new condition admits
a cleared pointer only on a tracked stream or sequenced packet with
both shutdown bits set. The host connect result and normal accept
protocol remain required. No timeout is turned into success.

Run tests/check-local-ack.py with the pinned private generated fs_sock.c
in a scratch directory. Thirteen original and thirteen changed cases
passed under ASan and UBSan, including spurious wakeups, missing
accept and wrong type. Current SDK stock arm64 text matched the old
object. Both compiles produced 20 warnings, including preexisting
syscall function casts. Build 240 changes only this member of 81 in
libish.a, adding at most eight closed-after-accept messages. The loader
split remains off and the post-join release remains enabled.

Rechecked the black screen and no new input or login before the upgrade.
The 239 log contained 104 samples of the same blocked main thread.
The first precheck halted on a host script name collision before any
device change. Fixed that check, repeated the observations, ended the
verified idle Lab and upgraded in place. A residual 239 idle receipt
was still on disk. Verified no owner before starting 240. The new
startup matched its sole owner and the manifest was unchanged. At
health 3 the cold scan ran again, found zero eligible files and removed
none. No user data was selected for cleanup.

At 06:00:13 UTC Steam logged on without a new prompt. No close marker
through health 74. This run passed the previous startup stall but did
not demonstrate that the modified wait caused recovery. Two card inputs
during and after artwork loading led to Ratatan details. The Lab's
separate prefix preparation and Enable JIT are still diagnostic steps.
One new attempt beyond 55 matched the preparation, submit and terminal
records. One Play at (114,385) led to Launching executable. The Cloud
indicator said out of sync. No choice of saves was shown in the sampled
frames. No manual overwrite. Only LastPlayed changed in the manifest.

App 2949320, SDK stage 9 result 0, one submission, game.exe and the
system allocator. The diagnostic banner is stale in this path. Wine
attempted the game but did not produce a frame or game-side native
call. Both 0x245a000-byte scans failed (163434 and 228969 tries,
first errno 12). NtMapViewOfSection and UnityPlayer.dll reported
c0000017 before c0000135. This differs from 238 which failed later
on imports. Both joins completed. unused_span_release was zero
and the gap measured 1342177280 bytes. Reserve refusals remained
zero at health 74. The same wave 2 showed Play again at health 76,
then responded to the Game Info tap with the actual tab contents
at 84. Recovery from failed launch only. Still zero full cycles.
The Lab measured 7,273,107,456 bytes after this attempt with two new
matching shared files. Leave them alone until the next cold scan.

241 enabled only IDECK_LAB_LOADER_GAP to validate and release a
64 MiB tail before the original title loader, keeping a checked 1216
MiB hold. A screen mismatch stopped the first upgrade check. The Lab
was showing rotating Steam screensaver artwork. Rechecked the matching
terminal and unchanged input count before upgrading in place. Home
and two identical idle health receipts confirmed a prewarmed instance
with no guest, input or submit. Ended that idle instance, then launched
with the same seven arguments and game.exe small-stack setting. The
manifest stayed unchanged. At health 3 the cold scan removed exactly
two matching entries (52,428,832 bytes), consistent with the preceding
inventory. This handles the observed file class on cold starts. It
does not delete active allocations or impose a live-session limit.

At 06:21:44 UTC Linux Steam logged on again without account input.
One Ratatan card tap opened details. One preparation and JIT action,
one new attempt beyond 56 and one green Play. AppID 2949320, SDK
stage 9 result 0, sequence 1, unchanged wave 2. Only LastPlayed
changed in the manifest. No save conflict choice observed. No local
accept-close marker through health 64. The 64 MiB tail release and
1216 MiB arm succeeded. Wine verified 1819 executable copy pages of
UnityPlayer.dll and logged its load. First reserve release succeeded,
followed by two successful 0x1ffff000 reserves. GameAssembly.dll loaded.

A later read-only section of 0x7aa8000 bytes failed with c0000017.
The native 0x7ab8000 placement search reported a largest gap of 22 MiB.
A null read followed at GameAssembly.dll+0x3ac7ecc and both joins
completed with title error c0000005. No unused hold remained to release.
No native game calls or presents. This resembles the 231 failure.
The timing alone does not prove the failed section caused the null read.
A metadata-only check of 18 entries in the game root, data directory
and the IL2CPP metadata path found no 4 KiB rounded length matching
0x7aa8000. Later failures match the rounded lengths of UnityPlayer.dll
and GameAssembly.dll. Length is insufficient to identify a handle.
The original login stayed usable after the error. A Game Info tap
changed the visible Activity tab and pointer jobs from four to six
at health 72. The directory had two new candidate files again. Leave
them for cold cleanup. No full cycles, no success marker.

Next isolate one larger contiguous hold with the same 64 MiB tail
and unchanged launch checks. Measure startup cost and RX/RW admission
as well as the later section. A 22 MiB gap cannot service that call.
Collect nonidentifying section extent and offset if the failure persists.
See run83.dec27_b239_air for all three runs.

## Air 4, December 26 — 238 post-error display and unconsumed title hold

No second Play or relaunch. On the same 94645 owner, health 152 to 156,
CoreDevice failed to allocate its RSD device (0xE8000003). Rejected the
stale refresh for PID 38596. The first USB precheck found changing JPEG
bytes and stopped before sending. Rechecked two matching blank client
areas excluding the clock and the stale receipt. Sent one display-only
notification via the already paired USB service with autopair disabled.
At health 168 to 171 the current wave 2 refresh sequence 1 completed.
The paired analyzer matched the startup, health and 12 ms X11 snapshot.
RFB decoded 188 to 189. X11 and RFB before and after sampled 64/64
near-black center pixels. All nine root children were unmapped and
focus was None at the X11 sample. The physical screen remained black
with cursor and Lab controls at health 176. No new login or logoff
line in the latest sample. No recovery or gameplay qualification.

Re-examined the native log bound to the same submission. Health 71
showed zero shared reserve attempts. The same observation directory
contains the joined error receipt. The following native memory sample
before the first host file mapping failure was at 4478409632 ms.
65 host_file_mmap failures of 262144 bytes, errno 12. The fallback
reached 16777216 bytes, 64 mapped and one capacity refusal. Serial
46773 on tid 297, tgid 290 ended with file_backend -12 just before
the Compositor signal 5 in libcef.so at file offset 0x6351060. Later
steamwebhelper 408 signalled 11 at offset 0x5e55cf0. WebHelper logged
11 renderer launch commands between 22:24:24 and 22:40:50 UTC. These
are not 11 proven crashes. At the USB refresh the reserve counters
were 96 attempts, 85 mapped and released, 11 capacity refusals.
This locates a second failure after the Wine import failure. The
sample argues against a display-only failure. It cannot establish
whether more available virtual space would have prevented either one.

238 has no release for an armed Lab span if Wine exits before the
deferred request. No release marker or measured gap was observed.
The new original-title exit path shares the same one-shot release as
the reserve hook. It runs after a bound, verified initial and server
join with live ownership, before Steam input resumes. The whole
remaining hold must still match. A failed check consumes the attempt.
wine_join.unused_span_release records the status, with -1 for no armed
span. No retry on changed mappings. No release of game or guest views.

Host only. Ten ASan/UBSan cases including mixed concurrent callers,
changed owners and early join on both layouts passed. Both iOS Swift
fragments typechecked and the arm64 C object compiled. Four Swift
gate combinations with a counting stub called cleanup only when both
predicates held. No change to the running executable. On the next
private build keep the loader gap disabled to isolate cleanup first.
Compare actual join status, unused release, shared reserve counters
and paired X11/physical return before testing the loader gap separately.
No claim of a game launch fix. See run83.dec26_b238_display.

## Air 4, December 26 — private rebuild and in-place upgrade to 238

The user chose to retain local login, game and saves. No uninstall,
cache eviction, offload or account operations. On the paired iPad13,1
Installation Proxy reported 533549056 static and 17541414912 dynamic
bytes for the Lab on 237, total 18074963968 bytes. This is the system
estimate before upgrade. Ratatan's existing manifest declared SizeOnDisk
1859772183. Separate USB samples found 685571181 bytes in Steam/package,
51802584 in Steam/logs and 47992123 in NativeDiagnostics. The four
Steam runtime directories steamrtarm64, ubuntu12_64, ubuntu12_32 and
steamrt64 contained 535610870, 365643804, 303462804 and 253062661
bytes respectively at top level. CoreDevice failed a container listing
(0xE8000003). A whole-tree AFC stat also failed. Bounded follow-ups
skipped one and five inaccessible listings or entries. These partial
logical sums do not account for every byte or predict reclaimed space.
Rechecked the private 2013920423-byte Linux image against the installed
configuration pin. Its redundant installer was already removed in 189.

Rebuilt in a new private output directory from the verified 237 staged
source and the pinned frontend. Normalizing nine new absolute paths
restores the original project byte for byte. Kept the optional channel
selector disabled. Both profiles matched the exact Air, identities,
certificate and entitlements. Local codesign completed. The outer
600-second wrapper timed out on repeat verification. After verifying
that the child exited, used readback mode, strict validation and signed
versus unsigned arm64 text comparisons. Verified all 1036 ZIP entries,
modes and contents. No working binary was replaced during a test.

237's idle owner changed from 88481 to 94143 during packaging. Stopped
before install and rechecked Settings foreground, identical old health
35 for 88298, no new guest or Play, matching owner and game manifest.
Upgraded com.kuschqin.ideck.freshtest only. Available 772141056 before,
387227648 immediately after then 901070848. A second observer in the
same directory refused to overwrite session.private. A fresh read
confirmed 238, unchanged game manifest, no running Lab and old receipts.
No inference of storage savings from these samples.

Started 94233 on 238 with the same seven arguments and existing
MADEIRA_SMALL_STACK_EXES=game.exe option. At 21:53:14 UTC the updater
again reported installed version 0. Completed at 21:56:45, verified
21:56:58, automatic Logged On 21:57:52. Genuine Big Picture displayed
the Ratatan card, then its green Play and Cloud Out of Sync on selection.
No new authentication, terms or save choice. Two intermittent USB
health read errors and an initial changed homepage blocked inputs
before dispatch. One Prepare Ratatan succeeded. Screensaver artwork
changed under the alert and whole-frame comparison refused Enable JIT.
The one-shot native prompt expired after 90 seconds. A later text
comparison correctly refused the now absent prompt. One fresh directory
against 53, prefix preparation 0, jit_action_timed_out, no armed
receipt, no Play, no Wine. The Swift control removes its button on
attempt, so a second preparation was unavailable in this process.

Matched terminal, idle screensaver, unchanged input (two pointer jobs),
health 105 and 106 and zero SDK requests before ending only that Lab.
This is not a normal game exit. A prewarm 94595 blocked a cold launch.
Rechecked Home, owner and old health, ended the idle prewarm and
restarted with the same arguments and stack option as PID 94645.
The new bounded controller checks the title, message and both buttons
of the specific native prompt twice on the same connection as Prepare.
Host comparison accepted the same dialog over different artwork and
rejected two Steam screens without it. Play remains a separate action.

The second start on 238 repeated extraction at 22:12:08 UTC, update
completion at 22:15:45 and verification at 22:15:58. After transient
failures Steam logged on automatically at 22:16:56. Selected the Ratatan
card once. The changing page stopped two stale actions before dispatch.
Observed the detail screen, one preparation (54 old attempts, 55 after)
and Enable JIT in time. One Play via iphone-control. No second sign-in,
save conflict choice, consent automation or manual Steam exit. The game
log recorded waitforexitandrun for 2949320 at 22:23:19 and the last
corresponding line at 22:23:34. Steam showed Launching executable.
The generic diagnostic-only footer and file policy did not describe
the separate title submission. Only LastPlayed changed in the manifest.

On PID 94645, sequence 1 reached SDK stage 9 init 0. Same attempt
prefix bind 0, three clone results 0, Wine submission and join. The
game.exe thread floor changed from 8 MiB to 2 MiB as requested. The
first d3d11.dll image search for 0x477000 failed across both windows
(164423 and 229958 tries, first errno 12). NtMapViewOfSection returned
0xc0000017 on d3d11.dll, CRYPT32.dll and dwmapi.dll imports by
UnityPlayer.dll. Its downstream load failure ended game.exe with
0xc0000135. This does not establish missing files. No GameAssembly.dll
load or late thread creation comparable to 237. No attribution to the
stack setting, disk space or account. No game presents, game input,
normal exit or usable Steam return. No subsequent logout in the sampled
connection log. Wave 2 persisted with input_resumed true, yet physical
captures showed black at 17:24 and 17:27 EST, white at 17:28 and 17:29,
then black at 17:32. No blind tap or second Play. Health 124 still had
one submitted request and four pointer jobs. Free disk 781787136 bytes.

The 4992 MiB window initially reported 111 MiB free against 245 on
237. The late sample reported 12 MiB. Both 238 samples still showed
the tagged 1280 MiB inaccessible hold. No first-reserve release line,
terminal gap -1. The existing hook only fires on the local unhinted
0x1ffff000 no-access reserve. It came too late for this failure.
The sampled window is a subset of address space. Its free total does
not measure a contiguous allocation or prove the cause of the mismatch.

Host-only next control after 238. Keep the early hold unchanged, add
IDECK_LAB_LOADER_GAP to the Swift conditions for one isolated build.
At arm, after live client and server checks, validate the entire hold,
return the last 64 MiB for ordinary allocation and validate the 1216 MiB
remainder again. Only the remainder is eligible for deferred release
and gap measurement. The new loader_bytes records the tail independently
of the deferred release. The default path retains the old receipt.
Eight macOS ASan/UBSan cases passed including concurrent release, tail
reuse and changed ownership. The first stand-alone iOS compile rejected
an unused static function. Calling preparation from a harness fixed
the test. The arm64 iOS object compiled and both Swift receipt variants
typechecked with the staged header. No on-device split result yet.
Compare loader imports, both later Unity reserves and the actual
post-error screen. A smaller remainder could move failure later.
Zero qualifying cycles. See run83.dec26_b238_rebuild.


## Air 4, December 26 — stable channel selector control, host only

Read back 237 on iPad13,1, same inactive 88298 receipt at health 35 and
same newer owner 88481 with Home in front. No new launch or Play. Free
space samples ranged from 227250176 to 246333440 bytes. Kept all 38
files in Steam/package. The 35 archives (684007006 bytes) all have
names in the ARM64 stable manifest, plus metrics, installed inventory
and manifest. This checks membership, not all archive contents.
Two USB inventories agreed on both manifest hashes. The device manifest
matches the private official 1792618285 reference. The 1551136-byte
installed inventory contains the client path but a plain version string
was not found. Do not infer a missing or invalid installation from that.

The overlay initially seeds package/beta. It was absent at both reads.
Steam recorded an empty selection overridden to steamdeck_stable in
both the 07:20 and 07:43 UTC launches. Each fetched 1792618285, reported
installed version 0 and extracted packages again. The [DroidDeck ARM64
channel notes](https://github.com/Droid-Deck/DroidDeck/blob/main/docs/development/arm64-steam-client.md)
suggest comparing this with a matching selector. No evidence yet of
when it went missing or that restoring it changes updater behavior.

The default-off --stable-channel-control build option on the Play SDK
path tests that single difference in guest fakefs before starting Steam.
A missing selector requires the exact pinned manifest, a nonempty regular
installed inventory and valid directories. Publish the original overlay
value by exclusive stage and non-replacing link. Keep an existing stable
choice intact and refuse conflicts. Steam's ordinary updater and checks
remain enabled. No live channel, package, game or account edits.

Host ASan/UBSan against pinned LinuxRunner fakefs passed 13 cases each
with branch and local inputs. An earlier wrapper changed unoptimized
code even when off. Moved the control inside the guarded code path and
rechecked the private 237 installer source. The original and disabled
arm64 iOS objects were byte-identical without debug info. Enabled object
compiled, missing retained frontend was refused. A private test path
collision stopped the first revised harness before compiling. Corrected
the output directory and reran both suites. No combined app build,
signing, device validation or success claim for this option.

Next get adequate device space outside the Lab. Recheck owner and
manifest before the pending 237 game.exe stack test. Keep that test
separate from the optional channel control. Compare cold-start version,
extraction and channel presence after sign-in with unchanged normal
update policy before attributing a storage benefit. Neither test
replaces real game input and normal return to the same Linux login.

See run83.dec26_b237_channel.


## Air 4, December 26 — 237 measured headroom after RX placement

In the isolated title path only, increased the cap on the inaccessible early placeholder by one 16 MiB search step. Measured the adjacent gap once after RX placement and deferred the diagnostic log until after RW placement. No change to 256 MiB pool size, admission, debugger, protection or placement policy. Host allocator model passed 32,832 cases and refused both altered inputs. Same existing app and helper profiles verified. Retired idle 236 after checking changed screensaver artwork. A mistyped private cache script digest stopped a dry gate before changes. Restored the pin from the verified 236 script. Rechecked a Home prewarm and stale health 281 before upgrading. All 13 temporarily offloaded caches returned with the same hashes and mtimes. Manifest matched.

Cold PID 87430 at 06:59:21 UTC reported 528 MiB early. Steam logged the 250 MB free space requirement twice and the Lab stayed black with one frame, two guest entries, zero input and no Play. One full-frame check stopped on a changed clock. Verified the client area, owner, manifest and old health receipts. Backed up 15 older native diagnostic logs twice, checked unchanged mtimes, regular single links, hashes and both backups before removal and verified absence. Kept health receipts, current log, packages, account and game data. 46,227,835 logical bytes, free space 243,417,088 to 289,296,384. With unchanged bootstrap and connection logs and no activity, retired only this stalled updater, not counted as a clean guest exit. Same build, cold PID 87529 at 07:05:45 UTC reached extraction with the same 528 MiB hold.

This second cold launch completed update 07:09:15, verified 07:09:28, logged on 07:10:22 and displayed Big Picture with a Ratatan label while artwork was loading. No touch was dispatched. Foreground changed mid-observation. The last saved health for PID 87529 had 0 inputs and submissions. Its log ended on a Compositor SIGTRAP at guest PC 0xe84ae060, libcef.so file offset 0x6351060. The recent 262144-byte mmap succeeded. No MMAP_FAILURE or shared fallback attempt in the captured evidence. The native_ENOMEM_only configuration string is not an allocation error. No matching Lab or Jetsam report found on the scoped USB query. No attribution of process loss to that guest fault or to storage. A new PID 87692 appeared with retained_argument=0, no guest, unchanged health 1 and SpringBoard foreground.

For eight retired attempts with matching preparation and terminal hashes (225, 228, 229, 231, 232, 234, 235, 236), confirmed all 20 single-link staged DLL copies against original sources and two private backups. Verified absence after removal, originals and unchanged Ratatan manifest. 128,007,968 logical bytes, free 255,287,296 to 299,556,864. No executable, save or login changes. Rechecked the idle prewarm and stopped only that PID. Cold PID 87813 at 07:20:40 UTC had 290,082,816 bytes available at launch and held 528 MiB. Free bytes at launch were similar to PID 87529, so this is a repeat with fewer obsolete files, not a controlled test of higher available space.

Logged on automatically at 07:25:15 UTC. Big Picture responded to card selection. Against 52 old attempts one preparation and Enable JIT were confirmed before one Steam Play. At 07:33:05 gameprocess_log recorded waitforexitandrun for AppID 2949320. Only LastPlayed changed in the manifest. Sequence 1, SDK stage 9 init 0, prefix bind 0, game.exe submitted. The early 528 MiB hold yielded RX at 0x148000000 with 285212672 adjacent bytes before RW. RW succeeded 16384 bytes above the hint at 0x158004000, kr=0. The previous 512 MiB pre-RX observation did not measure the actual gap or prove causality. Deferred release returned 0. Both 0x1ffff000 reserves succeeded at 0x7080100000 and 0x70a11b0000. Wine loaded game.exe and GameAssembly.dll.

The first twelve stack floor messages increased 1 MiB to 8 MiB. Twenty-two 0x810000 gap failures and 22 thread creation failures at stack with status 0xc0000017. The first walk saw 70678 regions with largest gap 7 MiB. A subsequent 0x1020000 search found at most 10 MiB and a 0x1010000 allocation failed. The Wine log ended with guest SIGTRAP tid 295 leader 288 PC 0xe84ae060, same PC as before Play on PID 87529. The old health remained at 78 with four pointer jobs and one submission, SpringBoard foreground and a new Lab PID 88146. No terminal readback or game input. No matching OS crash or Jetsam report returned in a scoped USB check. This establishes Wine address exhaustion at thread creation, not the cause of process death. No evidence of normal return. Free storage as low as 115126272 bytes during observation.

Verified signed candidate and checked Home, unchanged manifest, stale receipts and unchanged log before removing the retired 56311808-byte diagnostic dump only, after two matching private backups. Free bytes 214302720 to 269672448. Rechecked manifest. The first host policy harness missed a Python import. After correction, nine ASan/UBSan checks of the pinned Wine floor code with a synthetic caller passed, including default, non-target and larger explicit sizes. Selected the existing MADEIRA_SMALL_STACK_EXES=game.exe option for this launch only. No persistent setting or change to FEX, Steam, guard pages, client or game. Rechecked the same idle Home process and signed app, then retired only PID 88146. Started 88298 on 237 with identical arguments and this environment option. At startup 269778944 free bytes. Steam began extraction at 07:43:25 UTC. Early placeholder was 352 MiB plus a successful 256 MiB spare, so changes in outcome cannot be attributed solely to stack policy.

Steam completed update at 07:46:50, verified at 07:47:04, logged on automatically at 07:47:59. Against 53 prior attempts, observed black, Steam loading animation, then SpringBoard. Last health 35, no input, no preparation or Play. Owner changed to PID 88481. Last message in the PID 88298 native log was sqlite error: 13 0xd database or disk is full. In the pinned LinuxRunner fs/fake-db.c, db_check_error passes that string to die on SQLITE_FULL. kernel/log.c calls abort after the handler. A sampled 133472256 bytes free before the foreground change is not proof of free space at the failed write. Exact SQLite operation and filesystem limit unknown. This launch failed before Wine, so it cannot test whether game.exe received the 2 MiB floor. No basis for attributing earlier losses to this SQLite error.

The four remaining staged module folders had no terminal receipt. Verified their former owners 30342, 45960, 82248 and 87813 had been superseded, with a different current owner, SpringBoard foreground and unchanged last health. Compared on-device prefix preparation receipts against the four archived runs and title submissions where present. Matched all 13 regular single-link copies to their sources and two existing independent backup sets. Removed only those redundant copies, verified absence, original manifest digest and unchanged owner. 91927384 logical bytes, free 201891840 to 231669760. Across the scoped cleanups 102 files totaled 985831611 logical bytes. Shared extents and unrelated device writes preclude treating this as physical space gained. No account, game, save, package or original module removal. No conflict choice, credential handling or remote game interruption observed.

Current cached update packages are required again at startup as seen on 225. Do not remove them for sustained space. Stop the repeat under low storage. Obtain additional available space outside the Lab before another launch. An extra 2 GB is a suggested operational margin, not a measured Steam requirement. Recheck the exact app and helper, Home and owners, previous manifest and disk first. Repeat only the pending per-title stack option with the original arguments. Bind a fresh SDK and prefix sequence to one Play. Require the Wine stack-floor log for the named title before attributing any effect to that option. Compare alias placement, thread failures and actual game rendering, normal exit and same login response. Zero qualifying cycles.

See run83.dec26_b237_air237.


## Air 4, December 26 — 236 tested support-relative module reads

After the 235 failure and successful Game Info interaction, Steam later went blank at idle. Webhelper recorded a crash marker at 05:56:42 UTC. The 16 MiB shared fallback had two capacity refusals by health 135. No causal attribution to either the display change or the earlier open error. The first screen comparison stopped retirement. Two later checks confirmed the same blank frame, terminal 126, unchanged input, app ownership and no new launch. Only 235 PID 86051 was retired. A Home prewarm caused a second stop before two consistent Home checks and upgrade.

Reused publication's support-relative traversal for both SHA-256 passes. The first synthetic host test encountered ESTALE when it also asked the publisher to accept a noncanonical destination. Kept that refusal, isolated publication to canonical paths and tested reading through the alias above support separately. The old absolute read reproduced ELOOP on this fixture. Relative reads passed while nested links and paths outside support failed. Real APFS publication, five exclusive fallbacks and five refusals passed. The signed app and helper used unchanged Air profiles. All 13 temporary cache files were restored with identical bytes and mtimes. The game manifest survived upgrade. PID 86683 started Linux at 06:07:01 UTC with the same 2048, 512 and 1280 MiB reservations.

Logged on 06:11:42 UTC without new credentials. 51 prior attempts. Ratatan selected in Big Picture, native Prepare and JIT, one armed directory, exactly one Play. Steam recorded AppID 2949320 at 06:20:32. Cloud out of sync shown without a save choice or remote interrupt observed. Only LastPlayed changed in the manifest readback. Linux SDK stage 9 init 0. Prefix bind 0, module step 60, clones [0,0,0], error 0. All three published DLLs independently read back with their pins. The support-relative fix passed where 235 had ELOOP.

Preflight saw only one gap at least 64 MiB, 512 MiB at 0x148000000. Executable window held, 256 MiB requested and RX at 0x148000000. RW retries at 0x158000000 and kernel placement both returned 3. No spare. Terminal runtime_preflight_refused, retirement 126, zero presents, no title submit. No Windows game or normal exit. One AFC health pull failed with UnknownError and the next succeeded. Input resumed on the same wave. Game Info responded with pointer jobs 4 to 6, no failed jobs, no new logoff through health 111.

The pre-RX census alone cannot establish usable space after RX. Next measure the adjacent gap immediately before RW placement and compare one extra 16 MiB placeholder increment with the exact 512 MiB cap. Keep the 256 MiB request, admission and all non-overwrite checks.

See run83.dec26_b236_air236.


## Air 4, December 26 — 235 isolated ELOOP before the first module read

Tested bounded 64 KiB SHA-256 streaming with distinct open, stat, read and digest steps. The host passed 26,547,864-byte synthetic publication, five chunk edges, bad sizes/digests, exclusive clone and fallback, and link refusals. The first private admission script pinned an old main revision. Verified main at 7ebe6bec74221fa124f0835e4106f3073ca4e156 and rechecked the same signed app, helper and Air profiles. Only terminal 234 was retired. Rotating Steam artwork and an intervening Home prewarm each stopped a check before a fresh observation. All 13 temporarily moved caches returned with verified bytes and timestamps.

Air PID 86051 stayed on wave 2 with its existing login. After a guarded screensaver wake, the Ratatan card, native prepare and JIT were followed by exactly one Play at 05:49 UTC. Steam showed Starting launch and Cloud out of sync. AppID 2949320 reached Linux SDK stage 9 init 0 and prefix bind 0. The absolute O_NOFOLLOW_ANY open returned 62 (ELOOP) at step 100, before fstat, streaming or clone. Independent device readback still matched the pinned first DLL. This excludes a streaming digest failure in 235. The failing path component remains unproven. It does not resolve 234's generic error by itself.

Input resumed and Game Info responded in the same process. There was no title submit, game frame, gameplay or normal game return. Next test the same support-relative directory walk already used for clonefileat for both the initial and final hash opens. Reject symlinks below support and retain all pins.

See run83.dec26_b235_air235.


## Air 4, December 26 — 234 reached Play, stopped during first module validation

For the retained original title with the executable window held,
cap the early no-access search at 512 MiB (two 256 MiB mappings).
Unchanged Wine, FEX, Valve modules and runtime guards. Add a numeric
startup receipt so a pre-Play failure no longer hides the layout.
The fixed-gap HOST control passed 32832 cases under ASan/UBSan and
refused both changed inputs. Run test-title-pool-hold.py against the
pinned 233 staged JITAllocator.c. title_pool_hold.py transforms only
that private staged source and its matching HybridLinuxMain.m. The
prior project hash matched after normalizing exactly nine absolute
build paths back to 227. The new manifest hashes the actual project.

Deep strict Lab and Helper signatures, existing Air profiles and
1036 IPA entries verified. At 233 health 204 the fallback counter
had reached 42 capacity refusals. Rechecked white frames, idle
PID 84507, two pointer jobs, no Play and unchanged game manifest.
Retired only that Lab. Two SpringBoard checks matched a prewarm
and stale health 242. Temporary offload and restore of the same 13
verified cache files, 595773471 bytes, no timestamp delta. Free
418238464 then 1035186176 for installation and 418672640 on restore.
The Ratatan manifest matched. No uninstall or credential handling.

Cold PID 85444, two holds 2147483648 and 1342177280 bytes. Early
536870912, spare status -1, zero spare bytes. Steam verified 05:09:41
UTC, logged on at 05:10:35, wave 2. 49 prior attempt directories.
Unrelated advances of main to 1f4ef9b and 7ebe6be stopped two inputs
before dispatch. Revalidated each against origin/main without editing
main. Changing screen saver frames also blocked one tap. A confirmed
screen saver wake, one Ratatan selection and grey then green Play.
Prepared the title, verified JIT and exactly one armed directory.
Sent one Play. Out of Sync shown, no save choice or remote interruption
observed. Steam recorded AppID 2949320 at 05:21:06. Only LastPlayed
changed in the first manifest readback.

Sequence 1, SDK stage 9 result 0, prefix bind 0. The matched terminal
reported steam_compat_module_unconfirmed, module step 10, error 256,
no clones and retirement 126. This is the first module metadata/read
block, before JIT pool admission. The code captures no error domain or
underlying errno there. The on-Air steamclient64.dll read back at
26547864 bytes with the expected digest. No evidence of a changed
binary. Health 98 had zero fallback attempts and the native snapshot
had zero MMAP_FAILURE or GUEST_FAULT records. These results do not
prove the cap alone prevented the earlier failure.

No Wine title submission, zero presents. Same wave accepted Game Info
with pointer jobs 6 to 8, zero failed. A responsive failed-launch
return is not a game exit. Next separate metadata from open, fstat,
read and digest verification, streaming the pinned modules in bounded
chunks to avoid needing a contiguous whole-file buffer.

See run83.dec26_b234_air234.


## Air 4, December 25 — 233 installed, CEF failed before Play

One new condition after 232. For a 256 through 511 MiB early pool,
hold another 256 MiB at an OS-selected address without access. Check
identity, extent, tag and protections before releasing it once at
pool admission. No changes to the 1280 MiB hold or executable checks.
Eight HOST sizes, two changed mapping controls and twelve concurrent
trials passed. Not evidence of alias placement on Air.

Lab and Helper signed and verified. All 1036 IPA entries checked.
The first owner comparison encountered different /var spellings and
the helper. Fresh screen saver and terminal checks identified the
obsolete 232 owner. Only the Lab was ended, its helper exited.
Checked the background prewarm twice on Home with stale 232 receipts.
Backed up 13 verified caches (595773471 bytes), checked live hashes,
temporarily removed them for in-place install and restored every
digest and timestamp. Available bytes 439037952 before, 1085886464
at install and 460095488 after restore. No uninstall. Manifest matched.

Cold PID 84507. 2 GiB and 1280 MiB holds succeeded. Steam updated
and verified at 04:23:34 UTC December 26, logged on at 04:24:30,
retained wave 2. Big Picture Recent Games responded to one Ratatan
card tap after an artwork change stopped an earlier input. Two
pointer jobs, no failures. Detail page showed grey Play, Out of Sync,
then black and white frames with repeated WebHelper restarts. No
remote interruption or cloud choice. No credentials entered.

The first 2 MiB native file mmap ENOMEM preceded the first fault by
about two seconds of sampler time. Guest 291 in WebHelper 286 saw
clone3 return -11 before a libcef SIGTRAP. Pinned LinuxRunner
d1419782da2e299fe22f1ddb85c70ae3d1e276b1 can propagate thread start
failure here. This trace does not identify which allocation failed.
Subsequent renderer processes 387 and 420 each faulted reading a
different unmapped address at PC 0xe7fb2cf0, also seen on 78. Do not
infer an identical cause. At health 100, 87 fallback attempts after
ENOMEM, 63 mapped, 24 refused for capacity. At 126 the 16 MiB
reserve had mapped and released 87 of 119, with 32 refusals. Native
log counts plateaued earlier. Do not count backend lines as extra
syscalls. Manifest unchanged, 391782400 free bytes at this sample.

There was no preparation or Play on 233 through this observation.
The 22:37:58 JIT entry predates this launch. Early pool size and
spare placement are unconfirmed. No title, game exit or return.
Next discriminate pre-Play VA pressure by bounding the original
title's early placeholder to the two requested mappings and recording
actual early and supplemental sizes at startup. Retain the Wine arena,
title hold, JIT policy and all admission checks. Compare CEF and
fallback counters before attempting a single Play.

See run83.dec25_b233_air233.


## Air 4, December 25 — 232 stopped at the writable JIT pool mapping

PID 83666 wave 2. Linux Steam verified 03:25:07 UTC December 26
and logged on at 03:26:02. Retained Big Picture accepted one Ratatan
card selection after a changed frame blocked an earlier tap. Waited for
the green Play button and confirmed preparation, JIT and one new armed
attempt against 48 previous. The screen changed before the first Play
tap could be sent. Observed the Steam screen saver, woke it with one
neutral pointer tap, then issued exactly one Play on the restored page.
Out of Sync shown. No cloud choice or remote interruption observed.

AppID 2949320, sequence 1, SDK stage 9 result 0. Only LastPlayed changed
in the manifest. Prefix bind 0, all three clones returned 0. The signed
helper enabled JIT. The early placeholder was 352 MiB, already bounded
at image load by a tag 2 mapping at 0x15e000000. Largest eligible hole
352 MiB, admission request 256 MiB. RX placed at 0x148000000.
The RW alias at the hint above RX and then kernel placement both failed
with KERN_NO_SPACE (3). The earlier 231 placeholder was 624 MiB and both
mappings succeeded there. The initial layout varies. A single pool fit
does not guarantee its alias. No evidence connects this refusal to disk
space or shows the 1280 MiB hold can solve the later section failure.

The matching terminal recorded runtime_preflight_refused, no title
submission, zero presents, retirement 126 and input resumed. A Game
Info tap changed the screen on wave 2, pointer jobs 6 to 8, zero failed.
No game input or normal exit. The Lab remained on this login.

233 tests an additional 256 MiB no-access placeholder only when the
initial window accommodates one pool but not two. Check the entire
tagged mapping before releasing it for the allocator. No fixed placement,
no executable allocation by the hold, no smaller pool and no change to
Madeira checks. Eight host size boundaries, changed ownership for both
holds and twelve eight-thread single-release tests passed. Next bind the
release result to the actual alias outcome. A large early window is a
control, not evidence that the spare helped.

See run83.dec25_b232_play232.


## Air 4, December 25 — 232 increased the one-shot span, signed and installed in place

Follow-up for 231. The Linux game process log recorded the end of
tracking at 02:42:34 UTC with a zero wrapper status. The matched native
Wine join reported 0xc0000005. Zero wrapper status cannot establish a
successful game exit. The shared observation still named sequence 1.
After Game Info responded, Steam's webhelper logged Screensaver at
02:49:12. Later black frames showed a loading indicator and the same
cursor, with six pointer events and no additional Play. Long-term
responsiveness remains unverified. The installed global-metadata.dat
was 20685484 bytes, inconsistent with the failed full section length.
The bounded size survey did not identify the file.

232 changes the uncommitted, tagged hold and its receipt from 1120 to
1280 MiB. Host altered-owner refusal and twelve eight-thread single
release trials passed. Matching Lab and Helper profiles, strict signing,
package and link checks passed. 1036 IPA entries verified. Rechecked
the idle 231 screen, completed Wine join, manifest and owner before
ending only PID 82810. A subsequent prewarm had no new receipt.
An initial idle check refused the extra owner. A script namespace
collision stopped the first backup before deletion. Verified two
independent reads and backups, then rechecked live bytes before
removing the old 268435456-byte JIT diagnostic dump. Free bytes
235020288 to 497565696. No user content selected.

At 799604736 free bytes the first installer failed setting the install
UUID attribute with ENOSPC. The Air returned 231. Restored the four
temporarily moved caches. A separate size-only survey timed out.
Rechecked eight installer archives (502474042 bytes) against both
backups and rechecked the stale boot and health receipts before each
removal. With 1017520128 free bytes USB upgrade succeeded, version
232. Restored all eight with matching digests and timestamps. Manifest
unchanged and 499838976 available. No uninstall or authentication step.

The first launch check found a background owner and stopped. Two
Home checks identified the same prewarm. Foregrounding retained
PID 83532 and did not start the requested guest. One iphone-control
status timeout prevented any retirement until the next bounded
check. Both fresh frames then exactly matched the known missing
argument screen, with wave 0 and no input or guest. Rechecked the
signed target, ended only this idle instance and cold launched PID
83666. The first progress receipt had wave 1 with package extraction
at 03:21:26 UTC on December 26. No new Play in this record. Next
verify the retained session and measure admission and section mapping
during one new authorized Play.

See run83.dec25_b232_install232.


## Air 4, December 25 — 231 recovered Steam input following a Ratatan access violation

Verified the Lab and Helper profiles and 1036 IPA members. Two Home
observations with the inactive 230 prewarm, matching receipts and
manifest preceded an in-place upgrade. Restored four temporary verified
caches (306759037 bytes) with hashes and timestamps unchanged. Available
835866624 at upgrade, 501567488 after restore. The prewarmed 231 process
82753 showed the missing retained argument screen, wave 0 and no guest or
input. Ended only that inactive process after rechecks. The cold launch
on the selected Air gave PID 82810. Steam verified at 02:36:19 UTC on Dec
26 and logged on at 02:37:15. No second login. The first card comparison
refused a changed screen before tapping. One card tap reached Ratatan.
Out of Sync shown, no confirmed cloud overwrite or remote interruption.
One preparation, Enable JIT, one new armed directory against 47 prior,
and one Play. No manual Steam exit. Only LastPlayed changed in manifest.

Sequence 1, wave 2, AppID 2949320, SDK stage 9 result 0. Module step 60
with all three clone results zero. The fixed window held, 268435456
bytes fit in 654311424. The 1120 MiB hold released at first reserve.
Two 0x1ffff000 allocations at 0x7080000000 and 0x70a0e30000 succeeded.
The read-only section of size 0x7aa8000 failed with 0xc0000017. The
host reported ENOMEM for 0x7ab8000 and a largest gap of 43 MiB. The next
exception was a null read in GameAssembly.dll at 0x71775a7ecc. This
precedes the later 0x566c000 failures. Section identity unconfirmed.
Wine joined with 0xc0000005. No repeat of 230's host abort in this run.
Input resumed in the same wave after an error, retirement 126. Actual
Game Info tap changed the Steam page and pointer count from 4 to 6
with zero failed jobs. The static diagnostic banner did not report this
native outcome. No game presents, no game input or normal exit.

Next compare a 1280 MiB hold with identical release and launch checks.
The extra 160 MiB may preserve one contiguous section after the two
Unity reserves or move pressure earlier. Verify both Linux and Wine.

See run83.dec25_b231_air231.


## Air 4, December 25 — 230 reached GameAssembly, abort in host log parsing

The retained client verified at 02:09:34 UTC on December 26 and logged
on at 02:10:29. Big Picture accepted one Ratatan card tap. Observed the
detail view, Out of Sync, one native preparation, one native Enable JIT
and one Steam Play. No confirmed cloud overwrite or remote interruption.
One fresh armed attempt, sequence 1, wave 2, SDK stage 9 with result 0.
Only LastPlayed changed. All three target DLLs on the Air matched their
pinned source hashes. The 229 publication failure is cleared for this run.
No terminal clone_results are available to distinguish clone from fallback.

Window held, 268435456 JIT bytes fit in 587169792. The deferred span
armed 1174405120 bytes. A matching title submission recorded game.exe
with the system allocator control. The JIT log shows GameAssembly.dll
copied and loaded, then baselib.dll at 0xb502000 used of 0x10000000.
The captured Lab frame was black. A subsequent frame failed. Health 64
had footprint 2244465936. At about +27.44 seconds Wine logging ended
with a Swift 192-byte allocation failure and NSMallocException. No live
Lab owner remained and readback.json was absent. No game frame, usable
input, normal exit or return verified. The static diagnostic hint does
not identify the native result.

The Air report matched PID 82248, build 230, image UUID
c00e28a0-edac-3823-a0de-be76a71b09e4 at 0x104898000. EXC_CRASH,
SIGABRT, faulting thread 186 in Swift allocation, string replacement,
LogPattern.canonicalize and LogStore.handleRawLine via LogTail. The
independent Foundation exception stack in the Wine log symbolicated
to LogPattern.swift 66 and LogStore.swift 213/126 via wine_log_write
and ios_xprobe_main. No matching Jetsam report in the minute searched.
These identify two active parsers, not the cause of general allocation
pressure. The 211 exclusion required IDECK_LAB_WINE_LOOKUP which the
actual 230 Swift build did not define. The viewer never shows the list.

231 covers the current original-title SDK build under the same bundle
and retained argument guard. Fifteen host routing controls passed
including file capture. Compare a new Play beyond the prior abort,
watching for a different failing allocator or actual game frames.
Never repeat the 230 Play or count its black frame as a return.

See run83.dec25_b230_play230.


## Air 4, December 25 — 230 descriptor-relative publisher installed

230 preserved 229's module pins and launch checks. The synthetic alias
control on APFS returned ELOOP on absolute clone, success under the
trusted directory, and rejection for an internal symlink. Three pinned
client modules, thirteen negative cases, ten window and eleven return
checks passed on the host. The signed app and Helper matched the selected
Air and both 229 profiles. All 1036 package entries matched.

The old 229 failure returned visibly to the Ratatan page with the Play
button. It subsequently entered the Steam screen saver. The changed image
blocked the first retirement before any action. After checking two fresh
idle frames and the exact terminal, input, owner and manifest, ended only
81739. A change in background process list before installation blocked the
first upgrade. All four temporary caches were restored with hashes and
timestamps. Two fresh SpringBoard checks found the same background PID
82107 with unchanged health 103. In-place upgrade to 230 returned success,
four caches restored again with no mtime delta. The manifest matched.
One launch with no active owner produced a new matching PID 82248.
Steam began updating. Check the existing login, one Play, the new module
outcome and Wine entry before attributing any failure to a later stage.

See run83.dec25_b230_install230.


## Air 4, December 25 — 229 matched single Play and first clone error

The same boot verified Steam at 01:47:55 UTC on December 26 and logged
on at 01:48:53 without another sign-in. Big Picture accepted the Ratatan
card. A redundant navigation attempt failed the frame guard before any
tap. The detail page showed Out of Sync. The private preparation tap
succeeded even though its immediate screenshot failed. A fresh view
confirmed the native JIT prompt. One Enable JIT, early window held,
one new armed directory and one green Play. No explicit cloud overwrite
or Remote Crab Game confirmation was observed. LastPlayed alone changed.

The same PID, wave 2 and attempt recorded one 2949320 submission,
SDK stage 9 result 0, prefix bind 0, module_step 30, clone_results [62]
and module_error 62. This identifies the absolute clonefile call for
vstdlib_s64.dll. The SDK defines 62 as ELOOP. All three inputs matched
their pinned digests and all three destination reads returned AFC
ObjectNotFound. The ELOOP rejection prevented fallback. No pool, span
or Wine submit receipt. Terminal steam_compat_module_unconfirmed, zero
presents, input resumed. No game or game exit established.

A synthetic APFS host alias reproduced errno 62. The exact offending
component on the Air remains unknown. 230 walks directory descriptors
relative to the app's support directory with O_NOFOLLOW, clones via
clonefileat with both original flags, and keeps ELOOP fatal. The trusted
relative control returned zero. An internal alias was rejected. Full
host publication passed with three pins and thirteen rejection cases.
Test one fresh 230 Play for module progress, title submission and input.

See run83.dec25_b229_firstclone.


## Air 4, December 25 — 229 signed and activated

The private package passed profile, helper, code and 1036 archive entry
checks. On the host, the three pinned inputs including the Air readback
passed the full publication method and thirteen rejection cases. Window
and input return controls passed ten and eleven cases respectively.

An attempted screen saver dismissal failed the image match before tapping.
After a process check stopped the first retirement, both exact 228 owners,
two idle frames and unchanged 228 terminal, manifest and input were checked.
Only 81131 was ended. Two home screen inspections found background PID
81634, unchanged health 169 and no new startup. The four temporarily
offloaded package files matched two private backups. At install 867246080
bytes were available. The USB in-place upgrade returned 229, all four
hashes matched on restoration and all mtime deltas were zero. The manifest
matched before launch. With no Lab owner, one launch returned 81739 and a
matching new startup. Steam began installing an update again. Verify login
and first publication on this build.

See run83.dec25_b229_install229.


## Air 4, December 25 — 228 single Play stopped at client publication

The same Linux client updated and logged on without additional credentials.
Big Picture accepted Ratatan selection. After Lab preparation and JIT,
one green Play produced one AppID 2949320 submission, SDK stage 9 result 0,
and a LastPlayed-only manifest change. The launcher overlay is not a game
frame. The executable window was held before prefix preparation. This run
did not exercise the new reservation recovery branch.

The original Play ended with steam_compat_module_unconfirmed, binding 0,
retirement 126, wave 2 retained, input resumed and zero presents. There is
no pool, span or title submission receipt. Both Lab files in this attempt
match the signed package. All three original client modules match the pins.
All three targets returned AFC ObjectNotFound. This narrows the failure
to validation or first publication, before Wine. It does not identify
clonefile errno. No cloud decision, other computer interruption, normal
game exit or in-game input was established.

229 records validation, publication and readback steps plus clone outcomes.
Try the checked exclusive byte write for unsupported clone operations,
then recheck the pinned digest and prefix owner. A synthetic negative test
found a stale-source case in the first draft. Source bytes are now checked
again before exclusive creation. The APFS control and ten injected cases
passed. Verify the exact failure or fallback and all three target hashes
on the Air before interpreting any later Wine results.
See run83.dec25_b228_airplay.


## Air 4 in-place Lab 228, December 25 EST

No new input or submission since the 225 refusal. Checked multiple
saver frames, matched the terminal receipt again and stopped only
the retired Lab. All thirteen installer caches matched their two
private backup copies. On the first attempt the final process check
stopped the upgrade. Restored three temporarily offloaded caches
with hash checks and zero time delta. Two idle checks found the
same different background PID 80896 on SpringBoard, identical 225
startup, health and manifest, consistent with prewarming.

Rechecked unchanged owner and receipts before the USB in-place
upgrade. Four temporary installer caches totaling 306759037 bytes,
889405440 available at installation, installed 228, 931291136
available before restore. Matched all four hashes, zero mtime
deltas, same game manifest and 591749120 available after restore.
An initial script imported an old output directory and exclusive
marker creation stopped before launch. Corrected the private path.
No owner at activation. PID 81131 matched 228 at startup.
The updater began extracting at 01:12:50 UTC December 26.
No Play in this sample. See run83.dec25_b228_install.


## Lab 228 preparatory reservation, December 25 EST

Retain 227's ordered retirement, staged file clones and 225's 256 MiB
original-title request. In the signed diagnostic title control only,
check the window on the main thread before consuming the attempt,
preparing the prefix or asking for JIT. When both early fields are
empty, try Madeira's same exact 128 MiB range with no overwrite.
Publish ownership only after exact success and no-access protection.
On failure leave the existing occupant alone and stop before Play.
The normal pool census, placement, ownership and launch checks still
apply. This can recover a transient collision at image load. It cannot
move a persistent mapping. Record the preparation outcome separately
from the later pool claim. Correct the generated helper log's timing.

Ten modeled allocation cases and eleven return controls passed. The
first log edit matched three strings and was narrowed to the single
message. The iOS build and package validation passed. The initial
linkage check lacked its local reference PE. Restored the pinned
comparison input in the private verifier and repeated the checks.
The original Lab and helper profiles, leaf, selected Air, strict
signature, ARM64 text and package contents were checked. This
build alone does not establish physical admission or gameplay.
See run83.dec25_b225_prepare228.


## Air 4 original Play refused at the executable window, December 25 EST

The same 225 process continued extracting while SpringBoard showed
an iPad storage alert over the Lab. Dismissed only Not Now after a
two-frame check. Steam completed its update at 00:36:09 UTC December
26, verification at 00:36:22 and logged on at 00:37:17 without user
credentials. The splash progressed to Big Picture, then Ratatan.
Two changed card samples and a changed preparation alert stopped
input before dispatch. One confirmed card selection opened details.
Out of Sync appeared without a conflict choice or remote interruption.

The embedded helper enabled JIT. One new preparation among 43 prior
directories matched the process and wave, prefix status 0 and armed.
A single green Play tap took the pointer count from two to four.
The appmanifest changed only LastPlayed in the observed interval.
The guest registered one subscription check for 2949320, stage 9
and init result 0. The same token matched preparation, pool check
and readback, sequence one. Steam displayed Launching executable.

At 19:44:41 EST the helper reported attached. The largest eligible
gap and released pool placeholder both measured 560 MiB for a
256 MiB request. The separate 128 MiB window at 0x140000000 was
not held. Fixed reservation returned 3 and the region lookup showed
0x13e000000 plus 37 MiB, protection 1/3, tag 0 and no named dyld
image at the queried address. This identifies overlap at Play.
It does not identify the owner or prove the same region was present
at image load. The generic holes log text saying the window is held
contradicts the actual Boolean and the failed allocation.

Runtime preflight refused before Wine submission. No span or title
submission receipt, no presents. The game did not start. This does
not test IL2CPP capacity. The same Steam process restored its detail
page. One Game Info tap changed the view to game information and
the input count reached six with zero failures. This demonstrates
response after refusal only. No normal game exit or qualifying cycle.
See run83.dec25_b225_window for private evidence hashes.


## Air 4 verified duplicate cleanup, December 25 EST

Build 225 remained on SpringBoard with PID 47678, guest wait 65024,
zero guest entries, zero submissions and the same startup receipt.
The Lab and helper on 225 and the private 227 candidate passed the
device, identity, profile and signature checks. 227 was not installed.

After approval, matched the prefix token to both preparation and
readback digests, build, sequence and former process for each attempt.
The first 11 historical diagnostics accounted for 30 staged files
(216520520 bytes). Six additional replaced Lab processes accounted
for 22 files (178400640 bytes). Some former processes had unconfirmed
Wine shutdown. They were no longer present and were never counted
as clean exits. The two directories lacking a matching final receipt
were left alone.

Compared each single-link regular copy to the live pinned sources or
the signed 225 adapter. Wrote content-addressed private backups and
inventories, verified the backups and compared again before each
unlink. Read back 52 absences, checked originals again and matched the
game manifest. No installer, prefix directory, executable, account
file, game file or save was removed. 394921160 bytes is the logical
total. Device free bytes varied during measurement. Do not equate
those two quantities. See run83.dec25_b225_verified_stage_cleanup.

The final check before launch reported 354852864 free bytes, up
from 111538176 before the first removal. With the matching manifest
and a second terminal sample, stopped only 47678 and activated the
installed 225 control with its existing diagnostic allocator option.
The startup matched new PID 80159. Steam logged pending update,
installing at 00:32:43 UTC December 26 and extracting at 00:32:46.
This clears the prior 250 MB gate. No Play in this sample. Check
the completed installation, login, interactive controls and title
receipts for this PID before attributing game progress.


## Air 4 update space recheck, December 23 EST

PID 47678 on 225 still reported zero submitted requests and no live
guest. Two matching Lab frames showed the previous exit. The latest
Steam bootstrap log still required 250 MB at 09:50:44 UTC. The game
manifest matched before and after the size survey. No new Play or
input. The private 227 IPA still matches the signed candidate.

At 208289792 available bytes even the logical sizes of all earlier
native kernel logs and the previous Madeira text log would bring
the total to just 215784195 bytes. No additional trace or dump bytes
in the 43 original attempt folders or the checked crash locations.
This is a scoped size survey. No log, module, package or user data
was removed. Keep the verified installer packages since Steam restored
missing ones. Recheck free bytes after more storage is available,
then inspect the live owner and candidate before any upgrade.
See `run83.dec23_b225_space_recheck` for receipt and observer hashes.


## Reconnect Steam input recovery to the original Play, December 23 EST

Two fresh Air 4 checks found the same signed Lab installation 225,
PID 47678, wave 1 phase 4, wait 65024, no guest or submitted Play.
The Ratatan manifest matched. Free bytes went from 214388736 to
208531456 and 207327232. The two final Lab frames matched and displayed
the unexpected Steam exit notice. No new input, restart, installer
removal, dependency removal, game or remote interruption.

The guard from def413f was absent in the current title Swift path and
the installed wrapper. The retained game surface could detach and
resume input immediately after ideck_air_finish. That call asks the
guest to finish. It cannot prove SDK shutdown or waiter retirement.
This is independent of the updater fault and the earlier IL2CPP error.

Rebuilt the disabled ARM64 Linux wrapper byte-for-byte (11392 bytes)
and twice reproduced the ordered variant (11760 bytes). The latter
includes the pipe and module release error propagation. Recheck all
four generator inputs and allow the exact old to new wrapper transition
without modifying the working tree's other installer edits. Run
tools/stage-play-retirement.py's stage on the pinned installer,
verifier and previous and candidate ELF bytes in the private build.
The generated verifier requires the new digest. All four altered input
controls were rejected. Compile the bridge, Swift owner and bridging
header with IDECK_LAB_PLAY_RETIREMENT and compile the wrapper with
that and IDECK_COMPAT_ORDERED_SDK_CLOSE. Only LabBridge.o and
ToolInstall.o changed in the 226 frontend archive.

The Swift finish reads presents before the wait, requests closure
once, then samples retirement for at most five seconds and 101 polls.
Require a safe Wine join on the submitted path, live wave and held
input. A clean consumed response (125) or clean aborted query (126)
can release input. Neither proves a normal game exit. Unconfirmed
close, failed detach, stale wave and timeout cannot resume input.
The readback retains the Wine join, presents, status and release code.

The old host input test no longer compiled with the title surface and
counter references. Added controlled values and checked the actual
finish body including changed wave, revoked input and failed detach.
The first fixture used instance functions for two globals. Matching
the global declarations fixed compilation. All 11 input cases passed.
Two partial test trees were missing LaunchProtocol.c and pipe-control.c
respectively. With both existing sources included, 16 descriptor,
12 pipe and 4 early EOF cases passed with sanitizers. These controls
use synthetic SDK outcomes. The cross build checks real linkage only.

Both suites passed again from the experiment worktree. The Swift
evidence matched. The only difference in descriptor evidence was the
pre-existing PlayPipe.h with additional optional views. Two builds
using that header reproduced the same ARM64 candidate hash with
the selected flags. That working change stays outside this checkpoint.

The iOS build passed. The first private verifier invocation could not
locate app/Info.plist. Restored its relative directory layout with a
byte-identical copy of the original plist and reran all package checks.
Both original profiles matched. The signed candidate and helper passed
verification and all 1036 IPA entries matched. Candidate 227 remains
private and uninstalled. No title launch or same-session return claimed.

After additional space, recheck the exact Air, screen and Lab owner.
Use the verified in-place upgrade path only when storage permits.
Keep the three current Steam packages. Check successful update, same
login and real interactive UI before the one Play. Verify original SDK
activity, JIT pool, game input and rendering, joined exit, matched
release and responsive Steam in order. No qualified cycles yet.


## Independent per-attempt files for the Air Lab, December 23 EST

After package restoration the 225 Lab PID 47678 still reported wave 1
phase 4, exit status 65024 and no guest, input or submission. The
Ratatan manifest matched. The device reported 215588864 free bytes.
Preserve the verified client packages. Do not relaunch into the same
pending update below its observed storage requirement.

The staged client and imports previously used three new Data writes
per admitted attempt, 27923400 bytes in all. The 226 candidate changes
only the publication of those three files. Use clonefile with no
symlink traversal and independent file identities. Keep the exclusive
prefix, live owner, all three source hashes, destination hashes and
the original order. Compare each destination to the checked input.
Use the earlier exclusive byte write only for EXDEV or ENOTSUP.
Any other clone error stops staging. No earlier file is reused or
overwritten. No module in an existing attempt was removed.

The installed iOS SDK exposes clonefile in sys/clonefile.h.
Apple describes the shared storage model in
[About Apple File System](https://developer.apple.com/documentation/foundation/about-apple-file-system).
A synthetic 26547864-byte host sample produced separate inodes. After
an eight-byte edit the original matched and the modified copy had
16384 private bytes. A matching unmodified clone shared its clone ID
with the source. Collision, symlink source, linked destination, linked
parent and changed reference checks refused publication. Seven injected
error cases admitted only the two fallback codes and both fallback
collisions preserved the original contents. Host and iOS type checks
passed. No measured reduction on iPad yet.

The isolated iOS build, package checks and signed linkage passed.
The Lab and JIT helper profiles matched 225. All 1036 IPA entries
matched the signed tree. Keep this candidate private and uninstalled
until there is space for a verified upgrade. First check fresh free
bytes, ownership, foreground and receipts. After update and login
verify Play, prefix publication, actual pool allocation and Unity
initialization on Air. No new Play, game or qualified return.


## Explicit game JIT pool on Air 4, December 23 EST

The 224 Wine log still had the same fatal IL2CPP load. The dialog
remained visible after input. A later manifest changed only LastPlayed.
Before retiring 224 the foreground changed to SpringBoard. No kill
was sent. Two idle snapshots showed the original PID gone, identical
last health and startup receipts and one different background owner.
No normal exit or return was established.

ContentView.swift accepts explicit sizes from 256 through 1152 MiB
and passes the requested bytes to StikJITHelper.allocatePool.
For the original title with pool admission enabled, request exactly
256 MiB and require the exact returned size. Leave the control request
at 128 MiB. Preserve the current live, exclusive storage, held-window
and largest-eligible-gap checks. Against 224's 195.65625 MiB observed
requirement, the nominal margin is 60.34375 MiB. Other allocations
and placement remain to be tested. The extracted predicate passed 140
host cases. Lab and helper verified and all 1036 signed IPA entries
matched. Unchanged Wine archive and title release control.

The first package check stopped on a missing unsuffixed manifest.
A fresh read found 38 files of unchanged sizes. Both .installed and
.manifest remained byte-identical to the earlier verified copies.
The .manifest hash equals the previous unsuffixed catalog hash.
Use that identical catalog for comparison without rewriting metadata.

Thirteen verified archives, 595773471 bytes, temporarily moved.
USB in-place upgrade at 827478016 bytes available returned 225.
All 13 hashes and mtimes restored. Manifest matched. PID 47368
matched launch but Steam explicitly required 250 MB for updates
at 09:34:07 UTC. Free space sampled at 217899008 bytes. Guest
reaped, wait status 65024, zero input, no Play, 43 prior attempts.
Screen showed the unexpected exit notification. After verifying
the same terminal receipts, screen and signed identity, closed only
the failed Lab. A different background PID 47411 showed no new
startup or activity. Verified the same last receipt and home screen
twice. Removed only three confirmed backed-up installer caches
(243171399 bytes) per cleanup authorization. Private copies, hashes
and timestamps retained. Available 441438208 bytes. Game matched.

A normal launch brought PID 47411 forward without the required
argument. The Lab reported no Linux session. Phase zero, no guest
entries, no submission. Verified the idle screen and signed package
before ending only that instance. A cold launch using the same
arguments returned PID 47479. Steam verified at 09:40:11 UTC, 452112384
bytes free, no extraction observed. Existing account logged on
09:41:08 on wave one. Still 43 previous attempts.

At 09:42:18 UTC the background updater reported catalog 1792618285,
installed version 0, then explicitly requested the three absent packages.
The last progress line was 131015 of 237472 KB. Guest 34 returned
wait status 256 before the viewer and shell, Lab phase 4, no guest
entries remaining, 51 frame pool calls, no input and no submission.
No recorded native allocation failure in the sampled log. The missing
files explain the re-download. The exit itself lacks a definitive
cause. No complete package among those three was retained.
At 421429248 available bytes a full restore would leave 178257849.
After comparing two private backups and a third device read, removed
only seven prior native diagnostics totaling 28837656 bytes.

Recovered space reached 448892928 bytes. Restored the two largest
missing archives (89726452 and 79627716 bytes), with matching digests
and zero mtime deltas. At 279031808 free bytes the same manifest,
terminal frame, no guest or submission and PID 47479 all matched.
After rechecking Lab and helper, retired that terminal Lab only.
PID 47678 matched its cold activation and new launch receipt.
Steam downloaded the remaining 72087 KB. At 09:50:44 UTC the updater
reported download complete, found a pending update, rejected installation
because it needs 250 MB free and shut down after checksum verification
started. Sample 148336640 bytes free, two guests reaped, wait 65024,
phase 4, zero input and no Play. All three packages now match the
original hashes and the game manifest is unchanged. Free bytes fluctuated
from 158314496 to 223064064 during readback. Removing these current
Steam archives cannot provide lasting space in this configuration.

Independent size check at 225771520 free bytes found 427115752 bytes
under the Lab attempt directories. Of these, 371670096 bytes are 14
staged steamclient64.dll files. The two supporting DLLs occupy a
further 16506432 bytes. File names and sizes alone do not prove
reclaimability. Preserve the originals and all game files.

The first read-only audit compared directory names and matched zero.
The diagnostic root uses a different UUID from the prefix folder.
For eleven completed diagnostic runs before 216, matched the recorded
root to the actual preparation and readback digests, then matched
their attempt field to the independent prefix directory. Confirmed
30 staged modules totaling 216520520 bytes against pinned live
originals or the signed Lab adapter. No module removed. Free bytes
216752128. Do not treat this as physical space recoverable without
measurement. No need for a Dock sign-in or for another Play.

225 has no game attempt yet. Preserve the pending update and recheck
storage before cold activation. Wait for actual Steam verification
and login, check the prepared prefix and confirm exactly one Play,
the accepted pool, GameAssembly load, presents and response to input.
The test still uses explicit setup and a diagnostic allocator. A
successful compatibility submission alone cannot establish normal
gameplay or a return to the same signed-in Library.


## Deferred title reserve on Air 4, December 23 EST

223 still lacked a terminal report on a third listing. At 03:56 the
same PID and unchanged manifest still matched the failed Play.
The pre-upgrade check subsequently saw a new PID 46548, so no kill
was sent. The reason the original owner disappeared is unknown.
Two independent samples showed SpringBoard foreground, identical
phase zero receipts, no Linux entries, zero inputs and no submission.
After checking two backups and comparing live bytes, reclaimed only
the 121044992 byte diagnostic dump and 1361756 byte previous log.

224 retains the 1120 MiB hold until the first local unhinted
0x1ffff000 MEM_RESERVE PAGE_NOACCESS in the title run. Recheck
ownership of the entire tagged span at arm and release. Wine still
chooses placement, applies its checks and reports its own result.
Temporary source generation initially rejected an ambiguous anchor.
The final insertion follows local process dispatch and occurs once.
Only virtual.o changed in the Wine archive. The isolated generator
reproduced the exact staged translation unit with the pre-existing
private SDK selector. Apply stage_title_reserve after client_loader
in the private title build, with ideck_title_span_arm declared in the
bridging header. Ordinary builds keep the existing loader.

Host tests rejected an altered mapping and twelve runs with eight
callers each released exactly once. The iOS build, Lab and helper
signatures and all 1036 IPA entries verified. No Valve or FEX edits.

The extra 64 shape controls built directly from the inserted C block
triggered one exact match, preserving arguments and a sentinel return.
Eight archive hashes matched the Steam catalog and two reads, totaling
502474042 bytes. Temporarily moved these caches only, with 776339456
bytes free at install. The USB in-place upgrade returned 224.
All eight restored bytes and mtimes verified and the game manifest
matched. No live Lab at activation. New PID 46774 matched startup.
Both 2147483648 and 1174405120 byte holds succeeded. The 42 existing
attempts precede this run. Updater extraction began 09:05 UTC.

Update complete 09:08:35 UTC, verification complete 09:08:48,
automatic logon 09:09:43. The persisted previous gameprocess log
also confirms 223 called ideck-madeira waitforexitandrun for
AppID 2949320 game.exe at 08:45:47 UTC and logged exit code 0
at 08:46:02. That code cannot establish normal Wine exit given
the independent exception and termination records.

Opened the real Ratatan card, prepared JIT and verified one new
armed attempt, then tapped Play once. Pointer jobs 2 to 4. Cloud
out of sync was a label. No observed save selection or Crab Game
prompt. Stage 9 result 0 and one submission, only LastPlayed changed.
This attempt held 1174405120 bytes at title submit, released once
at the exact Wine request (code 0) and both 0x1ffff000 reserves
completed at 0x7080000000 and 0x70a0e30000. No earlier AV observed.

Instead, Wine explicitly reported JIT pool exhaustion copying the
il2cpp section of GameAssembly.dll. The 128 MiB RX pool had a
0x5a6c000 bump and 0x1004000 tail, leaving 21.5625 MiB. The request
was 0x5938000 (89.21875 MiB), making 195.65625 MiB in total.
Status c0000017 and a visible Windows Fatal error dialog saying
Failed to load il2cpp. A tap on OK reached Wine as (640,392) down
and up on the dialog. It remained visible. No game input evidence.
The bound terminal report was wine_terminal_unconfirmed with zero
presents, zero native SDK calls and no input resume. The original
owner stayed on wave two. No game or normal return.

Next use the existing explicit helper pool size with the original
title only, retaining held-window and exact request checks. The
measured eligible 544 MiB does not guarantee final RX/RW placement.

## Two Unity reservations and Wine result provenance, December 23 EST

Keep the same 222 argument and launch guards. Change the single
placeholder to 1120 MiB. Two aligned requests require 1024.125 MiB.
The 222 pre-submit sample lost 35.390625 MiB within its hold, so
this leaves about 60 MiB beyond that observed loss. This arithmetic
does not establish a viable layout. Also distinguish a missing body
result from a reported zero in readback. Record binding, initial
thread, body source and server join fields separately. This leaves
the longjmp and verified server return requirements in place.
The extracted Swift predicate passed 20 host cases with the Wine
header, including missing, invalid, nonzero and exception outcomes.

Rechecked the failed 222 terminal, same owner, black screen,
unchanged pointer count, Wine termination and manifest. Verified
the signed candidate for the exact Air before retiring the old
Lab. A stable home-screen background owner had the prior terminal
receipts. Backed up 3 recoverable diagnostics twice and verified
device bytes before reclaiming 140770284 bytes. Matched 6 installer
archives (429836018 bytes) against Steam catalog and prior copies.
The USB upgrade took place at 870309888 bytes available. All six
archive hashes and original mtimes matched after restoration. The
manifest stayed unchanged. No Lab owner at launch. Activated 223
once on the selected Air, PID 45960. The early 2147483648 and
1174405120 byte holds both returned 0. Baseline 41 attempts.

Update 08:34:03 UTC, verification 08:34:16, automatic logon
08:35:11. Steam saver dismissed, opened Ratatan, prepared JIT in the
Lab and verified one new armed attempt. One real green Play via
iphone-control on the selected Air. Cloud was marked out of sync.
No observed conflict prompt, remote interruption or save selection.
Same receipt, pointer jobs 4 to 6, AppID 2949320 stage 9 result 0,
one submission, only LastPlayed changed in the manifest. The 128 MiB
pool check passed. Original game.exe and UnityPlayer.dll loaded with
the allocator diagnostic. No rendered game or usable game input seen.

Release succeeded, with 1173831680 contiguous bytes sampled inside
the former span before submission. During JIT pool init a separate
Wine walk logged a 1024 MiB opening. The usual 2 GiB FEX arena
fallback succeeded. First 0x1ffff000 reserve landed at 0x7080580000.
Two further reserves (0x190000 and 0x410000) and two 8 MiB thread
stacks followed directly, through 0x70a1b20000. To the earlier
gap end 0x70c02c0000 this would leave 487.625 MiB. Wine's actual
last-resort walk of 55905 regions to the 454 GiB ceiling found
a largest gap of 495 MiB. Thread 0028 received c0000017 on its
0x1ffff000 reserve, aligned fallback size 0x20010000. Worker
002c faulted reading 0x10000f at UnityPlayer+0x12b87d2, followed by
NtTerminateProcess c0000005, violent termination of 0024 and 0028
and process_exit_wrapper(-1073741819). Allocation failure precedes
the exception. The trace alone cannot establish the data dependency.

Black Lab surface, still no readback.json on two direct directory
listings through 03:50 EST, beyond the observer deadline. No join
or present count can be inferred. Do not force input back. Last
storage sample 181608448 bytes. Preserve the session and user data.
The arithmetic of two nominal reservations did not predict success.
Next isolate timing by retaining the same total until the matching
Wine reserve. Keep all actual Wine allocations, return statuses
and existing preflight checks intact. No qualifying return.

## Air 4 released interval, December 23 EST

After the 221 Wine error, the Game Info page actually finished rendering
in the same Lab PID 44636. The stale banner comes from the generic
completed-sequence hint. It does not read the title result.

Build 222 keeps the 221 diagnostic option and changes the original
title placeholder from 544 to 640 MiB. The monitor observes only that
interval, without allocation, immediately before starting the Wine
thread. The bounded map walk returns the largest raw gap or -1 if
inconclusive. It cannot prove availability, alignment or actual use.
The staged bridge adds `long long ideck_title_span_gap(void);` beside
the existing release declaration. A host control checked release,
duplicate refusal, a shifted interval, a middle mapping splitting
the gap in half, and restoration after removing that test mapping.

The first retirement check stopped on a changed screen. Two rotating
Steam screensaver frames, a latest visible Screensaver_uid event,
unchanged six pointer jobs, the same terminal record and signed
candidate checks preceded retiring only the old idle Lab. A new
background owner stopped the first backup. Rechecked the same old
startup, health, main screen and background owner twice. Backed up
three diagnostics twice before reclaiming 142821931 bytes. Four
catalog-verified installer archives totaling 304815825 bytes were
temporarily offloaded from the idle Lab after matching three copies.
At 811675648 bytes available, USB upgrade succeeded. Device reads
matched every restored archive and mtime. Game manifest unchanged.
First launch check saw a preparing device service and issued no
launch. A fresh ready home screen with no owners preceded a single
activation. Signed Build 222 PID 45343 confirmed 2147483648 and
671088640 bytes held before client startup. Baseline 40 attempts.

Update complete 08:08:21 UTC. Verification 08:08:34, automatic login
08:09:30. Two foreground reads returned unknown with a peer-closed
HTTP/2 connection. No tap. Bounded retry required the original Lab
in foreground before capture. A changed home banner prevented one
tap. A single successful Ratatan selection led to the green Play
detail page, Out of Sync label, 173/173 guarded stacks, no sampled
file backend failures. No other-computer conflict or save prompt
observed. Lab preparation and Enable JIT remained separate actions.
One fresh armed directory, status 0. One green Play tap took pointer
jobs from two to four. Manifest changed only in LastPlayed. Matched
wave 2, PID 45343, attempt token, AppID 2949320, subscription stage 9,
init result 0, one submission, prefix bind 0. JIT early and largest
608 MiB, request 128 MiB. Release 0 at 671088640 bytes. Raw gap
633978880 bytes before launch, 37109760 below the placeholder size.
This does not identify the intervening mappings.

Wine argv confirmed the same diagnostics argument and game.exe.
Thread 0024 got the first 0x1ffff000 reservation. Thread 0028 failed
the second with 0xc0000017 and no 0x20010000 gap in 53164 regions,
largest 464 MiB. Thread 002c subsequently faulted reading 0x10000f
at UnityPlayer+0x12b87d2. NtTerminateProcess reported 0xc0000005,
the server killed 0024, and process_exit_wrapper reported -1073741819.
No normal __wine_main return, caught longjmp or server stop marker
in the bounded Wine read. The title_join_unverified receipt has
status 0 from the body field. It does not establish a reported exit.
The receipt lacks individual join conditions. No input resume, zero
game presents and native calls, black screen. No successful cycles.
Next make absent result evidence explicit and test whether holding
room for two aligned requests still permits interactive guest startup.

## Build 220 reached the original title before the first frame, December 23 EST

Air 4, PID 44013. Steam extracted the pending update at 07:05:53 UTC,
verified at 07:06:06, logged on at 07:07:01 and rendered interactive
Big Picture in wave 2. The stack sample reserved 170 of 170, with
no sampled file backend failures. Selected Ratatan and opened the
detail page. Steam showed Out of Sync. Prepared once, enabled JIT
from the Lab alert, and pressed Play once. The Lab pointer count
went from four to six. No conflict or other-computer prompt was
observed. The new attempt matched PID, wave, sequence, AppID and
token across arm, title and terminal receipts. Prefix bind 0, guest
subscription stage 9, init result 0, one submission, title surface
attached. JIT requested 134217728 bytes and reported 654311424 max.
The tagged 570425344-byte span released successfully before launch.

Wine loaded the installed game.exe and UnityPlayer.dll. Two
0x1ffff000-byte reservations completed. The next 0x20010000 request
failed with 0xc0000017 and a largest reported gap of 484 MiB.
A null write at UnityPlayer+0x12b8986 followed, then repeated access
violations. The same Wine log grew from five exceptions to 455 and
then 1146. The black screen persisted. The terminal receipt reported
wine_terminal_unconfirmed, zero presents, zero native calls and no
input resume. This disproves sufficiency of the single span for this
launch. The first observed blocking allocation precedes evidence
of a Windows Steamworks connection. That connection remains unproven.

For 221, keep the original Linux Play request and checks. Test only
Unity's fixed -systemallocator diagnostic on the pinned 6000.3.27f2
player, with a separate Lab opt-in. Unity documents this argument
for debugging at https://docs.unity3d.com/6000.3/Documentation/Manual/PlayerCommandLineArguments.html .
The 64 host controls exercise the extracted Swift function with
controlled liveness and hash results. They do not measure allocation
behavior. Verify actual Wine argv, allocation order, renderer and
exit on the selected Air. This diagnostic cannot qualify the default
configuration.

The old Wine log reached 1199 Windows exceptions. Two new matching
black frames, stable terminal receipt, six pointer jobs and unchanged
owners preceded retirement of the failed 220 process only. A first
idle check still expected the pre-Play manifest. Checked its digest
against the actual post-Play manifest and used that pin thereafter.
Two home-screen checks showed a new background owner of the same
binary and the same terminal health and startup records.

Backed up seven recoverable diagnostics twice, matched each byte on
device and reclaimed 143178017 bytes. Temporarily moved three Steam
package archives (243171399 bytes) matching the catalog, both earlier
copies and a new read. Strict signed package verification and identity
checks passed for this Air and both components. Installed 221 in place
at 820666368 available bytes. Restored all three caches with readback
hashes and zero mtime difference before launch. Post-Play manifest
unchanged. With no Lab owner present, launched once. Startup matched
PID 44636. Steam began installing an update at 07:33:29 UTC.

Update completed at 07:37:08 UTC, verification at 07:37:21.
Linux Steam logged on at 07:38:22 with no credential action.
Wave 2, 170 of 170 stack reservations. Big Picture showed Ratatan.
One card tap opened details after a delay. A screen change inhibited
a second card tap. Steam showed Out of Sync and green Play. No save
choice or remote conflict appeared. No other device was operated.
Lab preparation and JIT remained manual diagnostic actions. One new
armed attempt, zero submitted before Play, prefix status 0. One
Play tap increased pointer jobs from two to four. Steam tracked
2949320 at 07:43:18 and 07:43:35. Only LastPlayed changed in the
game manifest. Matched wave, PID, token, sequence, prefix bind 0,
subscription stage 9, one submission, pool 128 MiB, early gap
624 MiB and 544 MiB release code 0. The title receipt and Wine
argv[2] both confirmed the allocator diagnostic.

The first 0x1ffff000 reservation failed. Wine reported no gap for
the aligned 0x20010000 mapping, largest gap 510 MiB, 55597 regions,
0xc0000017. UnityPlayer+0x12b722a faulted writing address 8.
1156 Windows exceptions, title_joined_error status 1, zero presents,
zero native calls and input resumed. The switch did not eliminate
the launch failure. Placement varied between runs, so this comparison
cannot attribute the changed reservation order to that switch.
Wine never proved game-side SDK initialization. The Steam details
page returned with an obsolete generic diagnostic banner. A single
Game Info tap raised pointer jobs to six and the page scrolled and
highlighted Game Info. No intervening LogOff in the sampled log.
This is error recovery only. No usable gameplay, normal game exit or
verified complete cycles. Next isolate space lost between release
and the actual allocation, with an independently measured guarded
span. Keep the same authenticated client and all launch guards.

## Build 219 observed launch order and 220 client binding, December 23 EST

The Air ran interactive Steam in waves one and three with the updater
in wave two. Only wave two could prepare a title in 219. Bind original
Ratatan preparation to a live matching generation with no prior Play.
See `run83.dec23_b220_live`.

The first 219 startup logged on at 06:34:48 UTC, then Web Helper
reported a binary change at 06:35:00. Client LogOff followed at
06:35:01, shutdown at 06:35:04, guest wait zero, no Play or input.
190 of 190 guarded stacks reserved. No recursive retry. The ARM64
helper and steamclient.so sampled after shutdown matched prior 186
hashes. The log alone cannot prove a file replacement or its cause.

Checked the idle end screen and launched the same signed 219 once.
PID 43365 started directly in wave one after file verification.
Ratatan loaded on the real Big Picture home screen. The Air accepted
Steam menu, Power, Exit Steam and Confirm with eight guest pointer jobs
and zero failures, before any title attempt. Guest status was zero.
Restart Steam in the same Lab led to pending update extraction on
wave two. Steam finished at 06:49:05 UTC. Its exit 42 and completed
drain allowed one automatic restart. Wave three logged on at 06:50:15
and rendered the Ratatan card. No second credentials or Play. This
operator-driven lifecycle check cannot qualify as a game return.
At sequence 79, 326 reservations succeeded, no stack hole, metadata
or file backend failures. The old ordinal check would reject both
interactive waves before the title setup. No game attempted on 219.

220 preserves the original diagnostic restriction and checks the live
generation twice for original Ratatan preparation. Require the same
observed generation in 1 through 3, an owned file policy and no prior
submission, completion, pending shared capture or SDK sequence. Check
again at JIT admission. This does not infer a license from a wave,
frame or library entry. The original bound Play, subscription, title,
prefix, layout and Wine checks remain. The extracted Swift predicate
passed 576 host cases covering zero, stale, out of range and previously
used inputs. On the Air also require a visible responsive title page.

After repeated no-input checks and an active Steam screensaver,
only the idle 219 Lab was retired. 684171264 bytes remained. Verified
two compressed installer cache files against the local Steam catalog,
two independent backups and a fresh pull. Offloaded 169354168 bytes
only during the in-place install. Both files restored before launch
and hashes verified from the device. Ratatan manifest unchanged.
The signed 220 upgrade succeeded at 852369408 available bytes. A
single launch matched PID 44013 and Steam started extracting a
pending update. Next verify the active generation, title page,
preparation, a single real Play, Wine reservation and first game input.

## Build 218 CEF stack failure and 219 control, December 23 EST

The 218 file reserve worked for partial pages. Two webhelper threads
still received ENOMEM on 8 MiB stacks with a 64 KiB guard. Test that
exact shape with the existing lazy mapping policy. See
`run83.dec23_b219_stack`.

The selected Air logged on at 06:14:22 UTC. An incomplete Current Game
screen turned black. Two later captures more than two minutes apart
were blank, with zero guest input and zero Play. The first 18 counted
file fallbacks all mapped and released, with no backend failure at the
three 217 sizes. The 19th also succeeded. Later a separate 64 MiB
shared memfd mapping failed. This is larger than the 16 MiB reserve.

The native fault histories for two distinct steamwebhelper threads
showed syscall 222 with null hint, length 0x810000, prot 0, flags
0x20022, fd -1, offset zero and -12. Both trapped with signal 5.
The stack counters were zero. The exact mmap object in the linked
archive matched the private builder output. That code recognizes only
0x410000. This explains why the other stack size used eager backing.
The sample cannot assign every CEF failure to those two syscalls.

219 changes only kernel_mmap.c.o in the Linux archive and keeps the
same front end members, both native holds and the same launch guards.
It selects both exact sizes, still requiring all other predicates.
The prior code failed the added 8 MiB reservation assertion. Two
ASan and UBSan host runs with the changed unit passed both sizes,
including protection, demand zero, fork CoW, partial and full unmap
and exclusion controls. These runs do not measure iPad VA capacity.

The terminal 218 session had no input, Play or game at retirement.
A new background PID with the same executable appeared with SpringBoard
in front and identical terminal receipts. No second kill. Verified
profiles, signature and all 1036 package entries before the standard
in-place upgrade with 786669568 free bytes. No cache removal. The prior
receipt and Ratatan manifest matched after upgrade. The new 219 launch
had no prior owner and matched PID 43210. Both holds succeeded. At
sequence 3, 9 of 9 stack requests reserved, no holes or metadata errors.
Next compare steady-state CEF, the 64 MiB map, title VA and Metal input.

## Build 217 CEF failure and 218 partial-page fix, December 23 EST

The Air logged on but showed repeated blank screens. A CEF video
mapping of 9523200 bytes was excluded from reserved storage by a
native-page divisibility check. The corrected code passes host
tests. Build 218 installed and started. No Play at this checkpoint.
See `run83.dec23_b218_cef`.

In 217 the front end updated and connected normally. The Air showed
the Big Picture animation, white and black frames. Two distinct
steamwebhelper groups trapped in libcef after shared writable mappings
returned ENOMEM. Before the first trap, a 9523200 byte offset-zero file
request failed despite an idle 16 MiB reserve. It is 581 native pages
plus 4096 bytes on the Air. The old allocator excluded such lengths
before incrementing attempts. The last read had five backend failures
each at 9523200, 4198400 and 2097152 bytes. 44 of 49 counted requests
succeeded and were released. Five hit capacity. This is an additional
pressure limit. No Play, no user input and no game on 217. The prior
216 game process log also tied the second LastPlayed write to the end
of Steam tracking, while Wine was still failing.

218 changes only SharedFileReserve.o in the front end archive. Keep the
same admission checks for file size, native ENOMEM, file type, offset
and protection. Accept Linux-page lengths, charge whole Darwin pages
and restore the full owned span. The exact guest length still governs
file mapping and release identity. The pre-change Darwin fixture failed
to map the observed CEF length. The patched fixture checked the last
byte, true EOF, adjacency, rejection of a wrong release and reuse.
14 sanitizer modes including 800 concurrent allocations passed, as did
14 host Linux mapping and lifetime modes with injected failures.
The tests do not simulate the Air address budget.

The terminal 217 client had zero input, repeated CEF failures and
fresh blank frames. Rechecked identity before retirement. At 811798528
free bytes the in-place upgrade succeeded. The Ratatan manifest and
previous startup receipt matched. PID 42756 matched the new startup
and both holds succeeded before wave 1. Next compare real guest
failures at all three sizes, client interaction, Play and Wine admission.

## Build 217 Air 4 title address reservation, December 23 EST

The Air held both the existing 2 GiB arena and a new 544 MiB
non-executable span before Linux. The client entered update extraction.
Release and in-game allocation remain unverified at this checkpoint.
See `run83.dec23_b217_span`.

After the 216 observer expired, Steam advanced only LastPlayed again
by 91 seconds. The same frozen Lab still had six pointer events and
zero failed input jobs. Two fresh black frames, 1199 Windows exceptions,
the same terminal record and process ownership were checked before
ending just the failed Lab. This was not a game exit. The inactive
background launch had no guest or input. Backed up 26 old diagnostic
files twice and checked a third read before each removal, recovering
178051441 bytes. The Ratatan manifest stayed unchanged from this point.

The 217 experiment tests reservation timing. The Lab requests a single
no-access, non-inherited range at an OS-selected address after the
existing Wine arena hold and before Linux. With the title flag enabled
it checks the range, tag, size, protections and inheritance, and releases
it once after the server is ready before submitting the original game.
The Swift path requires IDECK_LAB_TITLE_SPAN and the declaration
`int ideck_title_span_release(void);` in the staged bridge header.
Use stage-title-span.py with the private Lab entry point after the
shared hold stage. No change to FEX, Wine, Valve, the wrapper, or guards.

The host rejected duplicate, missing and shifted ranges. The first
cross build rejected the macOS-only Mach header. The public vm_map
version passed the host test and iOS build. Signed Lab and helper
verified with the same profiles. The in-place USB upgrade at 878981120
free bytes returned 217. The PID 42374 startup matched the Air owner
and recorded successful holds of 2147483648 and 570425344 bytes.
Next check whether the extra hold leaves enough space for a responsive
client, then the release receipt, game reservation and first Metal frame.

## Ratatan on Air 4 Build 216, December 23 EST

One genuine Linux Play reached game.exe and UnityPlayer.dll in embedded
Wine. The first two 512 MiB reservations failed before a Unity null
write and repeated exceptions. Zero Metal presents. No normal return.
See `run83.dec23_b216_unity`.

The updater completed and the existing Linux client logged on with
no account prompt. Big Picture showed Ratatan. Two card taps selected
and opened it. The first Enable JIT comparison rejected a changed
background without tapping. Two new matching frames allowed the native
preparation tap. The single new armed directory, PID 41786, wave 2 and
attempt matched the preflight, submission and terminal samples. One
green Play tap advanced the pointer counter from 4 to 6 without input
failures. No cloud choice or competing-game dialog was acted on. Only
LastPlayed changed in the manifest within this attempt.

The live Linux SDK got stage 9, init 0. The prefix binding returned
zero and the held 128 MiB pool passed with 620756992 eligible bytes.
The game path and UnityPlayer load were observed in the corresponding
Wine interval. The log has no attempt field, so correlate it with the
exclusive owner, target, time and matching native receipts. A native
walk found 219 MiB as the largest gap for a 0x20010000 mapping. Two
0x1ffff000 reservations failed with STATUS_NO_MEMORY. Unity then wrote
to null at module offset 0x12b8986. Repeated exceptions followed at
0x12c7aa9. The two bounded reads recorded 137 and 545 Windows exceptions.
No Steam API load marker was observed. This does not independently prove
which Unity subsystem requested the space or solve Windows SDK discovery.

The Metal surface was attached and remained black. The Wine observer
expired without a verified join. Input remained held. There was no
gameplay, normal exit or return. Next test a single 544 MiB non-executable
placeholder through Linux startup and release it before game creation.
Check Steam startup first, then the actual Wine allocation and first frame.
Keep the existing 2 GiB runtime arena and all launch guards.

## Air 4 Build 216 original Ratatan launch path, December 23 EST

The same signed IPA succeeded in place with more free space after
an entitlement promise failure. A new Lab receipt matched the live Air
process. Steam displayed its updater. No game result at this checkpoint.
See `run83.dec23_b216_original_launch`.

Build 216 adds an opt-in attempt to run the exact installed game in the
Lab. The 215 SDK control targeted a client probe. It could not tell us
how the unmodified game itself handles discovery. The new path uses the
existing embedded Wine launch interface, the title directory as cwd and
the original executable without extra arguments. It requires the live
Linux Play, subscription, prefix lock and file checks. No Dock, second
Steam, transferred login or replacement game API. The client diagnostic
module stays outside the title. The supported program launch mechanism
alone cannot demonstrate Windows Steamworks connectivity. The guest
observer is still bounded and its diagnostic exit code cannot certify
a normal game exit.

The host sanitizer fixture passed reopening, exclusion, no overwrite
and rejection of an additional argument. The private iOS build and
strict signature check passed. The app and helper each retained the
previous profile and entitlement values. Their Info.plist differences
were limited to CFBundleVersion. The physical Air 4 was idle on the
Steam saver before retirement of 215. A later 215 background receipt
had zero guest entries, frames and inputs. The first USB upgrade at
782712832 free bytes failed with IXErrorDomain 2 creating the entitlement
promise and read back 215. After a third byte-identical diagnostic dump
read and a fresh idle check, only that backed-up 134217728-byte dump was
removed in this step. Six older kernel logs had been backed up and
removed before the first install. The same IPA was retried with 918867968
free bytes. Ratatan's manifest was unchanged at each preflight.

The retry returned success with Build 216 installed, manifest unchanged,
prior startup receipt intact and no Lab owner. Launching with
`IDECK_LAB_ORIGINAL_TITLE` compiled in and `linux-steam-original-ratatan`
selected produced PID 41786 and a new matching startup receipt. The Air
showed Extracting package in Steam. This rules out a deterministic
signature mismatch for the identical archive, without proving storage
was the sole cause. Next verify the existing client and one licensed
Play, check exact-title submission and correlate visible frames, game
input, exit and Linux responsiveness. Neither preparation nor a Wine
thread counts. The Windows SDK discovery issue remains open.

## Ratatan on the selected Air 4 and a bounded callback test, Dec 22 to 23 EST

Build 215, PID 40624, wave 2. Same startup, Steam connection and game
log hashes through samples 192, 267, 271, 274 and 277. After matching
the owner, two screen samples and an empty target, iphone-control tapped
the saver at (595,789). It remained visible at seven seconds and in the
next read. With the same checks, (860,786) restored Ratatan Game Info
within seven seconds. Samples 271 to 273 and 277 to 278 had 1275 to
1288 and 1316 to 1323 frame calls. Pointer jobs 10 to 12 to 14,
two key jobs, zero failed. The change of position and extra elapsed
time are confounded. Game Info still showed the diagnostic Steam Play
tool and cloud out of sync. No conflict dialog, interruption of another
computer, save choice, new Play, game start or return.

The installed Swift launcher sets MADEIRA_EXE to the attempt's
client.exe at line 333. The last matched 213 record still shows
Windows InitFlat failure at stage 4, status 42, IPC category 3 with
zero native calls. The [Wine loading step](https://github.com/ValveSoftware/wine/blob/957ac7cfa4f533fe995b3cccdddf9646b25f16f0/dlls/ntdll/loader.c#L2187-L2196)
is separate from Unix table selection. Require an original SDK
request reaching the verified adapter from this Play without changing
Valve images or weakening checks. The current diagnostic cannot run
the title. Repeating it would not test the new callback code.

Independent host test. Can the dedicated Linux pipe deliver a fieldless
callback and release SDK memory before a potentially interrupted reply?
IDECK_LAB_PIPE_EVENTS requires typed views, a distinct protocol, the
existing owner and a fresh factory check. Linux polls only the dedicated
pipe, releases each borrowed callback there once and rechecks ownership.
Only an empty result or the allowlisted fieldless ID crosses. Unknown
events fail the attempt. Windows receives local zero padding and must
revalidate the User view before freeing its copy. Slots 6, 7 and 8 keep
the 4096-entry bound, 14 wire messages and existing call ceiling.

Compared [Valve's callback lifetime](https://partner.steamgames.com/doc/sdk/api#manual_dispatch),
[ISteamUtils events](https://partner.steamgames.com/doc/api/ISteamUtils)
and [pinned Windows calls](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/steamclient_main.c#L482-L554).
Only SteamShutdown, AppResumingFromSuspend and FloatingGamepadTextInputDismissed
are covered. The PE ignores the second receive status. A boolean alone
does not prove delivery. Tests require receive and release. Controlled
heap and SDK methods, simulated mappings, no pending hooks, async results,
overlay handling or general callback pump. A real application would
also need a supported way to service later calls beyond this short test.

Host ASan/UBSan with the pinned Windows call sites and Unix adapter
passed 144 cases and 48 wrapper lifetime checks in the isolated branch
snapshot, plus 99 legacy cases. The working SDK-first x64 and ARM64EC
configurations each passed 144, two additional binding refusals and 48
wrapper checks. Previous format passed 119 plus two and 39. Earlier
142-case controls preceded two output overlap refusals. Tested empty,
repeated delivery, stale cookies, wrong pipe, user, ID and size, owner
loss, missing exports, early close, replay, failed release and short I/O.
The earlier separate Linux borrow exceeded the 12288-byte ceiling at
12480. Compiler variants and additional acknowledgments did not fit.
Immediate release and local copy validation produced two identical
12272-byte ARM64 wrappers with nine unchanged program headers each after
section removal. Baseline 11888 reproduced. iOS arm64 bridge and client
objects compiled. No new device build or installation. Zero qualifying
cycles. See `run83.dec23_b215_pipe_events` for hashes.

## One Linux client and the retained Air 4 display

Build 214 negotiated hextile at 03:20:12 and logged image cleanup
after XIO at 03:45:39 UTC on Dec 23. Build 215 negotiated at 04:16:23.
The later check began at 04:41:54, past that interval. The selected
Air 4 still showed the Steam saver at sample 177, 758 frame calls.
After matching the Lab, blank target and bands in two frames, one
iphone-control tap at (595,789) restored Ratatan Game Info within
the seven-second observation. Samples 179 to 181, 786 to 800 frame
calls, 8 to 10 pointer writes, zero failed jobs. Same PID, startup,
Steam connection and game process log hashes. No XIO through the
04:42:41 log read. The sessions had different idle periods. This
does not establish recovery from a disconnect. No Play, save choice
or interruption of any other machine. Zero qualifying runs.

The original SDK needs a working Windows client connection to that
Linux Play. The [Valve Wine loader](https://github.com/ValveSoftware/wine/blob/957ac7cfa4f533fe995b3cccdddf9646b25f16f0/dlls/ntdll/loader.c#L2187-L2196)
loads the adapter and invokes a separate platform service. The
private WineClientSelector only admits an already verified mapping.
Typed interface lookup therefore cannot make the client discoverable
on its own. Slots 5 through 9 for async results, callback delivery
and cleanup remain outside the enabled set. The pinned generated
BLoggedOn and GetAppID indices 6277 and 6524 exceed 4095. These
are independent coverage gaps, not a trace of the failing SDK.

Compared upstream project documentation on December 22 EST.
[Kaon](https://github.com/natbro/kaon) uses another Steam client.
[NotProton](https://github.com/NotProtonNot/NotProton) targets CrossOver.
[Neutron](https://github.com/mont127/Neutron) describes a native macOS
Steam bridge backed by an x86_64 slice of steamclient.dylib.
[MetalSharp](https://github.com/metalsharp/MetalSharp-Wine/blob/main/docs/PROVENANCE.md)
attributes the native Steam bridge to its x86_64 build. None of
these documents establishes an unchanged-image iOS Madeira binding
to the active Linux ARM64 client. No packages imported. Require
support for that exact boundary before a new title launch attempt.

## Air 4 Ratatan compatibility label and typed Play pipe lookups

The selected Air 4 retained the same Build 215 PID 40624, launch
receipt and second wave. At samples 79 and 81, 247 frame calls.
Ratatan Activity, Play and Out of Sync. The Steam saver was visible
at 121. A changed image at 124 refused a tap. For the moving saver
only, checked the Lab control, top and bottom bands and blank target
against the saver on two frames. The Activity reference failed this
test offline. One iphone-control tap at (595,789) restored Activity
after seven seconds. Samples 129 to 131 advanced from 600 to 613
frames. One matched tap at (735,489) targeted Game Info. At seven
seconds Activity still showed during scrolling. At 135, frame 627,
Game Info showed iDeck Madeira (Lab, diagnostic only) selected via
Steam Play. Pointer writes 4 to 6 to 8, two key writes, zero failed
jobs. Same connection and game log hashes. No new Play, observed
conflict, interruption, save selection or XIO through this sample.

Re-read the 213 bound SDK record. Prefix status 0, Windows InitFlat
stage 4, status 42, category 3 (IPC pipe), zero admitted or denied
native calls. Both revisions share the same title staging code, bridge,
Unix adapter source and Linux wrapper. The private TitleClient checks
game.exe at line 24 and stages client.exe at 88. The 215 bridge prepares
125 at line 551. The actual wrapper exit status is unknown. On main
c969c9a the launcher selects SteamUIExperiment and the control helper
calls return_to_steam after game exit. This trial never reached an exit.

Independent host work. IDECK_LAB_PIPE_VIEWS is opt-in. Checked Valve's
[ISteamClient](https://partner.steamgames.com/doc/api/ISteamClient)
GetISteamUser and GetISteamUtils signatures and generated Windows
[entry points](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/winISteamClient.c#L8005-L8075).
Verified vtable positions 5 and 9, Unix slots 3462 and 3466, packed
sizes 32 and 28. Each lookup, even a Windows cache hit, requires a
fresh confirmation on the dedicated Linux pipe. The SDK resolves
User023 and Utils011 and checks original identity, subscription and
bound pointers before a local view key can be returned. No login data,
SDK handle, pointer or caller string on the wire. Distinct OPEN,
unchanged 14 message limit, 4096 table bound and method 10 close.

On the Mac with simulated mappings and controlled SDK methods,
test-client-unix.py --current --apps-session --version-views --pipe-views
passed 119 ASan/UBSan cases plus 39 wait-loop checks in the isolated
branch snapshot. Legacy 99 passed. The working sources with --sdk-first
passed the same 119 plus two window checks and 39 wrapper checks per
x64 and ARM64EC image. Prior version path passed 102 plus two and 31.
Rejected wrong versions, pipe, user, owner change, subscription loss,
unmap, stale sequence and pending-pair mixups. An early fixture wrongly
expected a view response to RECHECK. Corrected the assertion for the
successful first half and required the unrelated second half to fail.
Initial disabled code generation differed. After removing a disabled
helper from the expression, the baseline matched exactly. Two ARM64
Linux builds matched at 11888 bytes after section removal, within
12288. iOS arm64 client and descriptor objects compiled.

The typed lookups require a working SDK connection. No new device build
installed. Next verify supported Wine discovery from the original SDK
during InitFlat on the same authorized Play. Distinguish adapter load
from pipe success and retain callbacks through title exit. No suitable
binding verified in the current loader. Keep dispatch bounds and
client images intact. Zero qualifying runs.
See `run83.dec22_b215_pipe_views` for hashes.

## Build 215 reopens a lost local X display once

One change to the Air 4 command after the 214 display service reported
XIO and cleaned up its polling images. A controlled Xvfb reset on a
private unauthenticated LinuxRunner clone reproduced the error, dead
x11vnc and rejected refresh despite a live Xvfb. The actual trigger
on 214 remains unknown. No reset was sent to the iPad.

With IDECK_LAB_X11_REOPEN, x11vnc tries its existing display once
with X11VNC_REOPEN_SLEEP_MAX=3. The listener, authentication, input
and guest processes retain their policies. In both isolated host
comparisons the original rejected the full request. The candidate
logged one successful reopen. The same viewer progressed from three
frames to four, four decodes, with zero pool exhaustion. The two
final runs used test-real-x11-refresh.py --xio-reset original and
--xio-reset reopen, separately. This tests the display only. The
upstream 0.9.17 handler warns that reopened state can be unstable.
See https://github.com/LibVNC/x11vnc/blob/0.9.17/src/cleanup.c#L320-L369.

A compile-time source path initially changed a string. With matched
paths the disabled objects reproduced the old non-debug sections.
Only LinuxLabRuntime.o and RetainedFrontend.o changed in the private
frontend archive. Verified the exact X11 line, both original profiles
and certificate, deep strict signatures and all 1036 IPA entries.
The earlier host-only version queries and SDK retirement were not
enabled. The SDK-first diagnostic, wrapper and Wine modules remain
as on 214.

First reserve check stopped at 648445952 free bytes. Verified the
same idle PID 39894, XIO, two matching foreground saver frames and
frame 790 through sample 315 before closing 214. The subsequent
background PID 40506 stopped cleanup. Two inspections and the final
check saw SpringBoard, the same Lab path, unchanged old receipts and
Steam logs. The next space check gave 794439680 bytes, above the
531409354 expanded bytes, 113867701 compressed and 128 MiB margin.
No files removed. One USB in-place Upgrade returned zero. Ratatan
manifest hash unchanged before, after and at startup. No active Lab
before one launch. Build 215 PID 40624, original Air, first wave
sample 3, four frames during Steam package update.

Bounded update observations at 8, 10, 13, 16, 19 and 22 stayed on the
first wave. Steam logged update complete at 04:16:17 UTC on Dec 23 and
verification complete at 04:16:31. The new X11 connection negotiated
hextile at 04:16:23. The early foreground showed a black root and cursor.

The connection log showed Logged Off at 04:16:36 and connection
errors on December 23 UTC before Logged On at 04:17:28. No login
input, QR, separate client, credential transfer or Dock action.

On Air the Steam animation at 35 gave way to Big Picture. A changed
cover reference refused F1 before dispatch. After matching two
new frames, one menu action at 41 produced two key writes at 44.
At 45 the sidebar was visible. One matched iphone-control tap at
(82,286) opened Library. Installed showed one Ratatan tile at 50.
One matched tap at (118,235) selected it. At 56 the real details
page showed Play, Activity and Cloud out of sync. Four pointer
writes, zero failed jobs, 243 frame calls. Connection and game logs
matched the animation sample. No XIO in the current sample. No
claim that a physical disconnect or its recovery was exercised.

TitleClient.inc checks game.exe but stages only client.exe. The
identical LabBridge handler replies 125. A repeated diagnostic Play
cannot launch Ratatan. No Play, save selection or remote game
interruption. Recheck actual display recovery if an XIO recurs.
The title path needs an original SDK-initiated Wine client connection
with retained Linux ownership and callback lifetime before testing
the game and normal return. Neither version recognition nor desktop
recovery meets this requirement. Zero qualifying cycles.
See `run83.dec22_b215_xio` for exact hashes.

## Air 4 idle XIO failure and bounded Linux Play version checks

Build 214 on the selected Air 4 retained PID 39894 and wave 2.
Samples 135 and 198 shared the Ratatan details startup and Steam connection
and game log hashes. The foreground had changed to the Steam saver.
One Lab F1 after two matching regions at sample 204 moved the navigation
sequence from 1 to 2 by sample 207. Samples 198 through 221 stayed at
790 frame calls, two key and four pointer writes, zero failed writes.
At 209 the screen still showed the saver. Steam console bytes continued
to append. The client connection and game logs did not change.
One full refresh notification at 217 yielded only the old 213 receipt
at 218 and 221. Reject it. The private guest x11vnc log records a caught
XIO error followed by image cleanup on Dec 23 at 03:45:39 UTC before
the F1. This explains the dead display path. The native reader clears
ready on termination and enqueue silently rejects input in that state.
The viewer retains the last frame. The Xvfb log only shows listener
warnings. It cannot establish why XIO occurred or whether Xvfb exited.
Next distinguish server exit from viewer loss with a bounded
connection-end receipt. Do not replay keys or restart an active guest.

Separate host control of the original waitforexitandrun transport.
The Apps session now has an opt-in VERSION_VIEWS family. Only paired
rechecks and fixed version IDs are accepted. Slot 10 routes Apps009,
SteamUtils011 and SteamUser023 to Steam_IsKnownInterface on the
retained Linux factory. No version string crosses the descriptor.
Keep close at 10, limit at 14 and the Unix table at 4096. A version
reply grants neither login nor launch. The upstream Unix entry calls
the existing client, see ValveSoftware/Proton e78e12322b45bb31e95420a98d41e9aa13c2c07f
lsteamclient/unixlib.cpp lines 852 to 856. The fixture uses a simulated
Wine mapping and controlled Linux responses. No title SDK ran here.

Working x64 and ARM64EC controls each passed 102 two-thread cases,
two SDK-first lifetime refusals and 31 wrapper checks under ASan and
UBSan. Included invalid names, unknown versions, owner and subscription
loss and old wire opening. The disabled Apps path passed 88 plus two
and 26 wrapper cases. The nested control passed 113. The scoped branch
initially lacked the paired fixture for repeated operations. Including
that dependency gave 102 and 31, with 99 legacy cases. Early private
builds changed the disabled baseline. Keeping its original comparison
restored the exact 11392-byte installed ELF. Two enabled ARM64 runs
produced identical 11760-byte runtime files. Compiled iOS objects only.

No deployment, Play, remote interruption, save decision or new login.
The 213 SDK IPC failure predates adapter entry. The installed diagnostic
still stages client.exe and cannot launch the game. Require a supported
SDK-initiated Wine integration with the original Linux client before a
real title run. No game, return, stability or distribution claim.
See `run83.dec22_b214_version_views` for exact hashes.

## Hold Steam input when a Play pipe or factory fails to close

Read-only Air 4 check, Build 214, PID 39894, wave 2, sample 87.
The startup, Steam connection and game process logs matched the Ratatan
details check. Two key writes and four pointer writes. No new input,
Play, install or remote game action. See dec22_b214_menu for the device
binary and screen hashes.

Found a separate return-path defect in the opt-in retirement code.
On early query EOF the wrapper could acknowledge an aborted attempt
after a failed BReleaseSteamPipe or client module dlclose. The cleanup
attribute discarded these errors before checking the final SDK unload.
Host controls with the real wrapper and controlled SDK and syscalls
produced a 126 release report in all four cases, including pipe failure,
factory failure and both. Carry child release failure on the original
SDK scope until shutdown. Always attempt the remaining cleanup once.
Now only clean EOF after pipe creation emits 126. No report on any
of the three failures. Twelve scope cases rejected seven injected
failures and retained five clean releases. All 16 previous descriptor
cases passed. The initial private fixture needed a signed count fix.

Checked both the scoped branch and working tree under ASan and UBSan.
The additional local reentry source propagates the same failure field
to its borrowed factory. Its pre-existing untracked implementation
stays outside this checkpoint. Additional lifetime suites passed 16,
29 and 35 cases including the extra release error. The legacy pipe
suite passed with the opt-in off. Two 11760-byte ARM64 ELF builds
matched. The disabled build reproduced the installed wrapper exactly.
No deployment or real SDK teardown claim.

The original Windows SDK still failed before any admitted adapter call
on Build 213. The observed pipe failure there is a distinct startup
problem. Test an SDK-initiated connection only with a verified supported
Wine client integration preserving the live Linux Play authority.
No title execution, normal game exit, Steam return or qualifying cycle.
See `run83.dec22_b214_child_release` for exact hashes.

## Air 4 Build 214 opens Big Picture and Installed Ratatan with the existing login

One change to the Build 213 frontend archive, LinuxSteamViewController.o.
The signed 213 main image had zero steam-menu strings and 214 has one.
Neither includes open-madeira-setup. The guarded F1 action rejects
disabled input. Menu dispatch alone cannot establish guest interaction.
The isolated host harness initially omitted RFBProtocol.h. After restoring
that dependency both the scoped and working navigation suites passed
under ASan and UBSan, including a refusal during input hold. The private
build needed staging quote and native script provenance corrections.
The separate ordered SDK close control from def413fd was not enabled.

Verified the original matched Lab and helper profiles and signatures,
then rechecked the terminal white 213 and inactive background owner.
The two-archive space estimate failed. With a single 113867679-byte IPA
and 531409338-byte expanded bundle plus 128 MiB reserve, 843382784
free bytes sufficed. One USB in-place upgrade, no uninstall or cleanup.
Ratatan manifest matched before, after and at startup. No owner before
the one activation. The installed wrapper and Linux SDK matched.

Air 4, iPadOS 27.2, PID 39894. December 23 UTC startup 03:16:28,
Steam update complete 03:20:11, verification 03:20:20 and Logged On
03:21:15 without manual credentials. Initial black frame and cursor
gave way to Steam animation and Big Picture. On wave 2 after matching
the home screen, one trusted USB Lab F1 event moved action 11 to
sequence 1 with two key writes. The sidebar first appeared empty,
then populated at sample 49. Two separately matched iphone-control
taps opened Library and then the Installed Ratatan tile. Sample 61
showed four pointer writes and zero failed jobs. Ratatan showed Play
and Cloud out of sync. No save choice or remote-game prompt operated.
Connection and game process logs matched from splash through details.

No Play submitted on 214. The PE, wrapper, adapter, title staging,
bridge and both ntdll images match 213. TitleClient.inc stages client.exe
and LabBridge.c still prepares diagnostic 125. Repeating that path cannot
launch game.exe. The previous real Play failed Windows InitFlat IPC
before an adapter call. Require a supported SDK-initiated Wine binding
to the live Linux client and prove user, subscription and callback
lifetime before connecting the title runner to the original Play and
normal exit. The new menu test establishes no saver recovery, game,
return or stability. No distribution.
See `run83.dec22_b214_menu` for exact hashes.

## Air 4 Build 213 idle display loss and retained viewer command mismatch

Rechecked the signed 213 Lab and same startup, PID 38596, wave 2.
At health 240 the Steam screen saver was visible. One iphone-control
tap after two identical reference matches advanced pointer writes
from 12 to 14. On December 23 at 02:47:59 UTC WebHelper hid and closed
the saver. The screen went black with a cursor. Health progressed but
frame calls stalled at 931. CoreDevice failed to allocate an RSD device
(0xE8000003), leaving a stale 188 refresh. Exclude that receipt.

Using the existing trusted USB connection with automatic pairing off,
a single Lab refresh succeeded. Sample 281, matched sequence 1, RFB
decoded 926 to 927. Both sides of that refresh and the 13 ms X11
snapshot sampled 64 of 64 center pixels near black. One 1280x800
root child and its full-screen focused descendant were viewable. No
sampled evidence of a hidden focus window or Metal-only blackout.
A center sample cannot identify the failed renderer. The saver had
been marked visible again at 02:53:03 without a visible recovery.

One F1 menu notification had no dispatch, no key writes and no new
frame at 298. The signed executable and its archived viewer lack the
steam-menu name. The archived viewer matches the older head-sources
object byte for byte. The 213 preparation reused the frontend and
did not replace this object. The current source has the additional
action. Recompiled the historical viewer with matching text and global
symbols, then built a private candidate with the current navigation
block excluding setup. It contains steam-menu with no global symbol
changes. Native logging already admits action 11. No installation.
One Back dispatch (action 7) wrote two key jobs with zero failures,
but the same black frame remained at 305. No activation or Play sent.

At 02:59:52 UTC WebHelper applied its browser shutdown workaround.
A new Big Picture browser appeared at 03:00:32. Samples 318, 324
and 329 showed white with a cursor. At 336 refresh sequence 2
decoded 934 to 935 with 64/64 near white before and after. X11
request -6 supplied no directory. The reader initially expected that
field and stopped. The guest observer takes one sample then exits.
No second X11 sample inferred. Connection and game process logs
remained identical to the previous post-Play observation. No remote
conflict prompt, no cloud action, no new title attempt. No proof of
a renderer crash or that Back caused the replacement. Recheck the
actual screen, and pair the next observer with a specific browser
transition. Require the rebuilt viewer in the next package before F1.
See `run83.dec22_b213_retained_black` for exact hashes.

## Bound Linux SDK shutdown and Steam input recovery on one Play

Build 213 was still the sole Lab owner, PID 38596 on wave 2.
Sample 175 and the same terminal receipt showed one diagnostic and
no game. The Steam connection and game process logs matched the
post-Play samples. The Windows SDK had failed to create a client pipe
before any adapter calls. No second login, app switch or Play.

The diagnostic used to restore input immediately after requesting
the wrapper stop. This could precede SDK shutdown. Opt in to
IDECK_LAB_PLAY_RETIREMENT on both sides, including Swift and its
bridging header, with IDECK_COMPAT_ORDERED_SDK_CLOSE in the Air wrapper.
The original owner reports after SDK shutdown and successful dlclose.
The native side checks the descriptor, sequence, EOF after DONE and
terminal byte count. It publishes only after waiter retirement on close.
The viewer waits asynchronously for at most 100 retries within five
seconds, then checks the same wave and input owner. A consumed 125
and aborted 126 can each release input. Neither represents a game.
Missing confirmation keeps input held and cannot authorize a launch.

Host controls cover 16 descriptor cases with controlled syscalls and
SDK, nine Swift completion cases, both ten-case lifetime suites, 26
Apps session cases, 88 two-thread cases and late binding refusals.
The scoped subset was separately tested against the branch base.
The first private driver reused a compiler path variable incorrectly.
The initial Swift control used instance methods in place of globals.
Corrected both fixtures. The original ARM64 ELF reproduced exactly.
Two candidate builds matched at 11632 bytes. The iOS bridge compiled
and 72 Swift sources type-checked. The candidate uses the private 213
dependency set recorded below. No new device binary installed.
The next launch prerequisite remains a supported SDK-initiated client
binding to the existing Linux Play, followed by real title exit evidence.
See `run83.dec22_sdk_retirement` for exact hashes.

## Ask the retained Linux client about the Windows Apps009 interface

The signed 199 lsteamclient PE exports Steam_IsKnownInterface.
The pinned [Windows entry](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/steamclient_main.c#L613-L620)
calls load_steamclient before the Unix query. The companion
[Unix entry](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/unixlib.cpp#L852-L856)
returns the native client's answer. The previous table had no slot
10 handler. The presence of an export cannot establish connectivity.

Base 02f58d4809e82b3871ce52732dc4b7606edad1de. The optional
IDECK_LAB_KNOWN_INTERFACE control requires the repeat factory
and asks only about the already-bound Apps009 interface. A new
wire version requires fresh validation of the same live Linux
owner and pipe. Linux calls the retained module on the Play
thread and rechecks the subscription and owner before replying.
Reject a negative result, stale view, absent symbol, changed
account, wrong version, early close and old nine-message frames.
No arbitrary string travels across the wire. The interface check
does not establish a license or perform Windows SDK discovery.

The initial AArch64 result of 12,336 bytes exceeded the 12,288
limit. Sharing the revalidation and response logic yielded two
matching 12,256-byte builds. The two x64 probes matched at 6,144
bytes. Both legacy controls reproduced the 199 inputs. Private
iPhoneOS Wine, owner and bridge objects compiled. Host ASan and
UBSan runs of test-client-unix.py --current --repeat-factory
--known-interface passed 99 cases before and after sharing.
Both positives completed eleven messages and released one pipe.
The thirteenth dispatch was refused after close. The eleven
new negatives each released once. The old 88 results matched
with this option off. The PE call site is pinned upstream code.
SDK, mapping and OS state used fixtures. No new app installation.

On the selected iPad13,1 Build 199 PID 26277 remained at phase 2
sample 191 with the same startup and game manifest, eight pointer
jobs and zero failures. The latest connection event was Logged On
at 12:26:51 UTC. No Play, SDK attempt, JIT activation, save choice
or restart here. Preserve the other game. After confirmed normal
remote exit, test the installed 199 mapping and original InitFlat
on a single request. Version recognition still requires its own
physical evidence. Windows client discovery, callbacks, gameplay
and return remain open. Zero qualifying cycles.
See `run83.dec22_known_interface` for exact hashes.

## Single Play client factory re-entry and Air 199 screensaver recovery

The prior Windows probe obtained SteamClient023 once. The pinned
[PE implementation](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/steamclient_main.c#L278-L326)
can cache by interface name and handle. Its
[factory](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/steamclient_main.c#L359-L396)
calls load_steamclient on each lookup. The previous Wine table
only admitted init at step zero. A second request after subscription
would be denied. This is a separate limitation from the Windows
SDK installation discovery failure on Air 191.

Base 9875af6f0ab945ef850ed7baa63ef9dc9cd0381e. The opt-in
IDECK_LAB_REPEAT_FACTORY path accepts a single repeated init and
factory pair after the live subscription result. Each goes through
the original descriptor and owner. Linux repeats the real factory
and SDK view checks, retains the same pipe and checks the account
and subscription. Windows requires the cached object before SDK
observation. Refuse drift, early release, third lookup and any
six or seven message protocol. Nine bounded messages and ten
admitted calls, using the same eight Unix slots. No change to
the 4096 slot limit, private PE pin, timeouts or login handling.

The initial 84 host cases used a cache fixture. Replaced that fixture
with the pinned upstream create_win_interface body and exercised its
non-caching branch. That 85th case returned 91 before SDK observation
when the second Windows object changed. Added three stale local
view cases. Both final ASan/UBSan runs of test-client-unix.py
--current --repeat-factory passed all 88 cases. Both positive paths
created and released one pipe and initialized the SDK fixture once.
The eleventh call was refused after close. All 16 new negatives
released one pipe. The disabled configuration reproduced all 56
legacy results byte for byte. Mapped image, OS, constructors and
Linux SDK were fixtures. No title or live client in these controls.

The prior ARM64 and x64 controls matched Build 199. Two private
AArch64 LTO builds with current views and repeat lookup matched at
12,128 bytes. Repeated x64 probes matched at 6,144 bytes. The
iPhoneOS Wine selector, Lab bridge and owner objects compiled.
This control is uninstalled. No new app was signed in this run.

The selected iPad13,1 still ran Build 199 PID 26277 at sample 111.
Startup and Ratatan manifest matched. Steam logged on at 12:26:51
UTC. At samples 150 and 153 the Lab had a black Steam area and
pointer. The screensaver became visible at 12:37:50. Two fresh
frames matched before one guarded tap on blank space at sample
155. Artwork appeared first. Sample 158 still showed Crab Game
Away. Steam hid the screensaver at 12:48:36. Sample 161 showed
Ratatan details, green Play and Cloud out of sync. Pointer jobs
rose from six to eight with zero failures. No Play, save action,
JIT activation or restart. This verifies recovery from the idle
screen only. No game input, normal exit or return. Zero cycles.

Preserve the other computer's game until normal exit is confirmed.
On one fresh Play on 199, correlate module admission, factory,
subscription, original Windows InitFlat and release. The separate
[Wine prefix setup](https://github.com/ValveSoftware/wine/blob/957ac7cfa4f533fe995b3cccdddf9646b25f16f0/loader/wine.inf.in#L1333-L1346)
and [Wine loader](https://github.com/ValveSoftware/wine/blob/957ac7cfa4f533fe995b3cccdddf9646b25f16f0/dlls/ntdll/unix/loader.c#L1175-L1277)
are outside the private PE probe. Re-entry alone cannot supply
SDK discovery or callbacks. Keep the original client and all
checks intact. The diagnostic still returns 125.
See `run83.dec22_repeat_factory` for exact hashes.

## Air 4 Build 199 and Linux current client view checks

The selected iPad13,1 on 27.2 had an idle Build 198 with the
screensaver visible, six pointer jobs and no Play. Samples 154/155
and 159/161 agreed with the foreground and owner checks. Revalidated
the signed app, extension and matching development profiles. The
in-place installation of Build 199 returned zero. The Ratatan
manifest matched before, after and at sample 87. No data cleanup,
credential transfer, cloud choice or second client in this run.

The first post-install check had no owner. A new PID appeared
before activation and the launch guard stopped. Foregrounding
the prewarmed 26161 with five arguments left retained_argument=0.
The screen reported no session. Two matching frames and samples
5 to 7 confirmed an empty shell with no guest, input or Play.
Only that shell was ended. A cold launch with the same arguments
gave 26277 with retained_argument=1 and the 2 GiB hold. Both the
installed 11,712-byte guest tool and SDK matched the signed app.
Bootstrap completed the update at 12:25:45 UTC and verification
at 12:25:55. A fresh Logged On appeared at 12:26:51 with no
login input. Extraction, a dark frame and the Steam animation
preceded the populated Big Picture home at sample 49.

The first menu comparison refused changed artwork before input.
Three guarded iphone-control taps opened the menu, Library and
the installed Ratatan tile. Samples 56, 62 and 77 showed the
menu, Installed tab and green Play with Cloud out of sync.
Intermediate frames still showed the previous page. Sample 87
confirmed the same PID, six pointer jobs, zero failures and zero
Play requests. Preserve the other computer's game after the prior
Steam disconnect warning. No JIT activation or new Wine attempt.

Independent host control based on 84a9ffec4d1059cfa249b782872848c2afb24614.
Can the existing subscription round check current Linux client views
without broadening the Wine dispatcher? IDECK_LAB_CURRENT_VIEWS
adds five pinned Linux-side calls under the existing owner. Check
Utils011, AppID, User023, logged-on status and Apps009 subscription.
Bind both returned pointers to the original pipe and recheck between
calls. The Windows wire, address admission and dispatch limits stay
unchanged. Inputs use ValveSoftware/Proton lsteamclient revision
e78e12322b45bb31e95420a98d41e9aa13c2c07f. Keep generated files private.
Use test-client017.py --paired --current to emit the fixtures, then
test-client-unix.py --current to exercise them.

Early header generation lacked CGameID, SteamIPAddress_t and a
pointer declaration for SteamNetworkingIdentity_144. Added the pinned
types and forward declaration. The first extended host test stopped
at case 160 because the old fixture expected success. Corrected the
test expectation. The legacy suite passed 56 cases. The final worktree
passed 25 paired lifecycle and 72 two-thread ASan/UBSan cases with
fixture SDK and mapping. All 16 new negative controls stopped at
step seven and released one pipe, including owner and pointer drift.
Both positive controls closed seven rounds. The ninth dispatch is a
refused post-close call. The disabled feature reproduced the Air
tool exactly. Two enabled AArch64 LTO builds matched at 12,032 bytes
under the unchanged 12,288-byte bound. This option is absent on 199.

The previous Air 191 Play obtained Linux build 27224151 but original
Windows InitFlat stopped at install-directory discovery, stage 4,
status 41. The Lab diagnostic explicitly returns 125 with no title.
Confirm remote game exit before one Play on 199. Correlate the Wine
mapping, factory, build, subscription, original Windows SDK result
and release on that request. Even a good reply leaves supported SDK
discovery and callback lifetime to verify before title execution.
No game rendering, game input, normal exit or return. Zero cycles.
See `run83.dec22_air199_current_views` for exact hashes.

## Build 199 Windows Apps009 subscription query on the Linux Play pipe

The private Windows caller now asks the Linux Play thread for
ISteamApps009 BIsSubscribed after GetAppBuildId. The pinned Windows
vtable uses slot 0, Unix ordinal 151 and a packed nine-byte block.
The original Wine wrapper, factory and dedicated Linux pipe remain
bound to the same SDK owner. The Linux SDK result travels only after
the title, view, login, owner and pipe checks. An invalid view or
lost subscription ends the diagnostic. The new wire kinds reject
all old six-step messages, including the old CLOSE. There are now
seven messages and eight Wine calls. The file-based control keeps
its old protocol. See [Valve's method notes](https://partner.steamgames.com/doc/api/ISteamApps#BIsSubscribed).
This method alone cannot authorize Play or prove SDK discovery.

Two-thread ASan and UBSan tests used pinned upstream entry sites,
the transport implementation, and fixtures for the SDK and mapped
Windows views. All 56 cases passed, including the final worktree
rerun. Changes of owner, subscription denial, unmapping, a wrong
interface, early close and a second read were rejected. Successful
fixtures finished seven messages and released one pipe. The reported
ninth dispatch is a deliberately refused post-close call. Eight
upgrade predicate checks passed. The only new upgrade edge accepts
the pinned paired probe to subscription probe with SDK mode enabled.

The legacy ARM64 control reproduced the 12,192-byte installed tool.
The first new ELF was 12,400 bytes. Sharing the checked Apps009
read reduced it to 12,336. Both exceed the 12,288-byte limit.
Full LTO produced matching 11,712-byte AArch64 files with the same
five imported symbols and libc dependency. Two Windows builds
matched at 6,144 bytes. The signed and unsigned iPhoneOS binaries
both link the same eight entry sites. Package checks verified
the app and helper identities, original device profiles, bundled
hash pins, unchanged SDK, FEX and template. Build 199 is signed
and uninstalled. No upstream binaries were changed.

On the selected Air the live owner remained Build 198 PID 25649.
The startup and game manifest hashes matched across samples 81 and
132. The Ratatan details page with a cloud sync warning gave way to
idle artwork showing Crab Game Away. Six pointer jobs from prior
navigation, zero failures, zero Play submissions. No new input or
installation here. Preserve both sessions. Confirm normal remote
game exit before the next Play. Recheck signed pins, owner and screen
before any in-place change. On one original request compare module
admission, factory, app build, subscription, original Windows InitFlat
and release. Client discovery, callbacks and title launch still
need independent evidence. Status 125 remains diagnostic. No game
render, in-game input, normal exit or return. Zero qualifying cycles.
See `run83.dec22_b199_subscription` for exact hashes.

## Build 198 pinned Wine mapping and Windows factory caller

One question for Build 198. Can a private Windows test caller reach the
paired Wine table through the actual mapped upstream module? This
revision adds the mapping and caller. The Air has yet to run that probe.

The opt-in loader stages the pinned Wine source in a private build.
It checks a 2,039,296-byte file by descriptor before the Wine lock,
checks the mapping after server registration and verifies the mapped
929,046-byte code section. Allow successful registration and Wine's
relocation notice. Reject a machine type mismatch. Revoke the live
binding at view deletion. The seven linked entry sites only support
this control. The Windows caller requests SteamClient023 and Apps009
through the upstream factory, observes the original SDK separately
and releases the pipe. It stages the two verified PE files in a fresh
owned directory under the exclusive prefix. Nothing registers a second
client or moves login data. No FEX or Valve binary changes.

The initial offline suite had 49 cases. The final sanitizer run had
50, with real input bytes and host fixtures for image mapping, thread
state, Windows dispatch and SDK observation. The repeated x64 builds
matched. Signed linkage checks accounted for 13 controller imports,
63 DLL imports and 74 exports including 61 stubs. These checks cannot
establish a live client connection. The linked pin audit found that
the uninstalled 197 candidate kept the 196 probe hash and would reject
its own updated payload. Historical 191 through 196 matched. Build 198
matches across signing. That packaging defect cannot explain a prior
on-device result.

On the selected Air, 196 still showed a black guest with a cursor.
The refresh failed with RSD 0xE8000003. Exclude the stale 188 receipt
from PID 9936. Repeated owner, image and health checks confirmed idle
196 PID 24745 at samples 364 and 365. Verified both identities and
installed 198 in place. The Ratatan manifest matched before and after.
A local exclusive filename collision interrupted the post-install
check. A fresh read confirmed 198 without reinstalling. The old
startup receipt survived the upgrade. Activating the prelaunched
shell PID 25587 left the retained argument absent and no guest.
After matching the shell twice, cold launch with the complete
arguments produced a fresh retained startup in PID 25649. Steam
extracted its update through sample 20 and finished validation at
11:56:18 UTC. Sample 27 showed a cursor on black.
The pointer changed at sample 30. Steam's loading animation appeared
at 33 and 35.
At samples 39 and 40 the Big Picture home screen had visible news and
empty Current Game artwork.
Samples 39, 40 and 43 reported the same frame count of 108. It advanced
to 112 at 46 with Ratatan visible. Both installed guest files matched
the signed package. Changing artwork prevented two early menu taps.
A single guarded tap at (112,802) opened the menu. The first delayed
image was incomplete. At 55 Library was visible and two pointer jobs
had arrived. The next tap selected Library at (86,288).
At 60 the Installed tab showed Ratatan as the only installed game
among 40 library entries. One cover tap at (127,182) still showed the
grid after seven seconds. At 64 the Ratatan page showed Play and a
cloud sync warning. Six pointer jobs, zero failures. No new sign-in
prompt observed. This demonstrates Library interaction only.

No Play submitted through sample 64. Preserve the other computer's
game until normal exit is confirmed. Then compare one fresh Play
with the previous direct Wine control. Check mapping, init and
factory, the typed method replies, unmodified SDK discovery and
release in the same attempt. The direct factory path alone cannot
establish SDK discovery, callback coverage or ownership. The Lab
still deliberately returns diagnostic status 125 and never starts
the game. No render, gameplay input, normal game exit or return.
Zero of two qualifying cycles.
See `run83.dec22_b198_mapping` for exact hashes.

## Retained Air USB listener and the private Wine client table

Air 4 stayed on 196, PID 24745. The startup hash, installed
Ratatan manifest, compatibility executable and Linux SDK matched.
At sample 152 Steam showed idle art and Crab Game Away. At 224
the guest surface was black with a pointer. Neither screen proves
the other computer has quit. Preserve the session. No Play sent.

Two attempts on a blank area returned attachment unavailable and
input unsent. Neither increased the six local pointer writes. Eleven
filtered enumerations saw one selected Air and no detach was observed.
The old harness recorded a tap file even for an error. Inspect its
contents. A matching read-only comparison showed three destroyed
pending scope tasks, four Listen subscriptions and six reconnects
with the same USB connection id. The pinned iphone-control
[watcher](https://github.com/Derrors/iphone-control/blob/d4c72219e7d0aae7b886983ad5c34e9d4fddb757/crates/ictl-daemon/src/watch.rs)
advances the mux generation on listener loss and reconnection.
Retaining a strong reference to each existing scoped handler until
completion and cancelling outstanding tasks at shutdown reduced
that to one subscription and zero reconnects. The filter, real
disconnects and device policy stay unchanged. The host test holds
a waiting task over five collection passes and verifies cleanup.

The retained harness delivered two separate blank-area taps. The
pointer moved to (143,164) then (851,144). Local pointer writes
went from 6 to 8 to 10 with no failures. No reconnect on either
attempt. The Steam webhelper log recorded Screensaver WasHidden 1
at 11:31:13 and browser shutdown workaround at 11:31:28 UTC.
The subsequent display was still black. A separate CoreDevice
Back command timed out at 16 seconds. Sample 265 had no navigation
or key writes, frame count 652 and no Play. The render log was
unavailable. This establishes a relay lifetime problem and a separate
unresolved repaint problem. It does not establish an unplug or crash.

The Play handler still reports 125 before title launch. The last
original Windows SDK failure was installation discovery, stage 4,
status 41. The 197 diagnostic uses its own PE entry sites. Neither
build provides the Windows client to the game. The opt-in
IDECK_LAB_CLIENT_UNIX path stages a separate x64 Wine table for
one retained Linux owner. Seven pinned entries cover initialization,
factory, pipe, user connection, Apps009 view, build read and release.
The Linux side retains its existing owner and subscription checks.
The native side waits at most 500 polls with a five-second deadline
per exchange and disables file exchange in this mode. Local view
indices have no authorization value. No Steam credentials or client
objects are serialized. The default build stays unchanged.

Two private full module builds matched. A truncated byte sequence
failed the offline pin. The host compiled the selected upstream
call bodies and actual Wine fallback branch with fixture image
identity, Win32 calls, thread state, pointer checks and SDK.
An initial compile lacked fixture declarations. The first selector
test rejected normal binder stderr. Scope the test log suppression
to the binder. All 46 ASan and UBSan cases passed. An unadmitted
or different same-name module was denied, wow64 refused and Metal
preserved. The positive case selected the table, completed six
Linux exchanges in seven calls, released the pipe once and denied
an eighth call after close. Owner loss, wrong argument versions,
stale replies and timeout failed closed. Three iOS ARM64 objects
compiled. No live image was admitted and no new app was installed.

Next verify a trusted Wine loader binding from the exact file to the
mapped module before using these slots. Verify the original Windows
SDK can discover and initialize the client in the same Play. Resolve
remaining typed methods and callback lifetime without widening the
4096-slot guard. Keep the diagnostic unavailable to titles in the
meantime. For the display compare a full RFB request and current
Steam window visibility in the same process. Only resume Play after
ordinary remote game exit. Zero of two qualifying cycles.
See `run83.dec22_client_unix` for exact hashes.

## Build 197 private Windows entry sites and the retained Linux owner

Question for the private diagnostic caller. Can the original
Windows entry sites drive the bounded Play exchanges without public
Steam exports, a second login or a change to the Linux owner?

The 196 caller assembled the init and factory argument blocks itself.
The optional 197 caller compiles pinned get_env_win, load_steamclient,
CreateInterface and the Windows Apps009 build getter from
[Valve lsteamclient](https://github.com/ValveSoftware/Proton/tree/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient).
Upstream texts, generated include, notice, source snapshot and PE
remain private. This selects call sites only. The call macro, transport
and local reference consumer belong to the diagnostic. No client
vtable is created or supplied to the title. Only the original thread
can open the one-shot reference. The Linux side verifies the interface
and owns pipe creation, user connection and release. The PE checks
the original wide AppID, rejects an unexpected child-process option,
uses the generated packed build getter and checks the unmodified
title SDK separately. It never handles credentials.

The first candidate was 9216 bytes, over the existing 8192-byte
limit. Keep the guard. Omit the unused manual method entry and use
fixed ASCII basenames for the six private exchanges, retaining wide
installation and SDK path checks. The default PE reproduced 196.
Two final x64 cross builds matched at 8192 bytes. The first host
test used an incomplete fixture directory. With the generated test
headers the initial 34 comparisons passed. The final ASan and UBSan
run matched every frame and exit status in the 34 baseline cases.
Six more covered a different or missing AppID, an oversized or
changed child-process option and socket startup and cleanup failures.
All entry runs refused reuse. The host fixture explicitly retires
an interrupted attempt. This does not prove device recovery.

Build 197 was signed privately with the existing Air Lab and helper
profiles. Strict verification and both profile checks passed. Static
inspection resolved all 23 named PE imports plus two ntdll lookups
in the signed Wine package. The only export was ideck_lab_abi.
The six Wine rounds, exact guest tool, Valve Linux SDK, prefix
template and FEX module stayed unchanged. The diagnostic 125
response remains. No game execution or client discovery is implied.

The selected Air still ran Build 196 PID 24745. At 72 Ratatan
details showed Play and cloud out of sync. At 134 and 137 two
different idle illustrations appeared. The full process check
matched one Lab, the original startup hash and the Ratatan manifest.
All three samples had six pointer jobs, zero failures, no submission
and zero SDK sequence. No input or save decision this round. Rotating
art cannot establish whether a remote game has exited. Preserve
the live session until the next Play can test the changed caller.

After confirming normal remote exit and rechecking the idle Air,
signatures and manifest, install 197 in place. Use a fresh bounded
Play and check the first failed step, socket startup, the build
reply, the original SDK result and release under that same owner.
The private call sites do not register a Steam client. A supported
Wine binding must still supply the Windows versioned interfaces and
callback lifetime to the actual SDK under the living Linux owner.
Keep all checks and require successful title InitFlat before game
launch. Zero of two qualifying runs.
See `run83.dec22_b197_entry` for exact hashes.

## Air 4 Build 196 and six generated Linux Steam methods under the Play owner

The question was whether the Wine-compatible method bodies can
run where the retained Linux objects live without forwarding raw PE
method indices to the private Madeira table. The pinned x64 compilation
gave codes 3266, 6452, 3272, 118, 141 and 174 and packed sizes
28, 12, 32, 9, 12 and 12 bytes. All six return fields start at byte 8.
6452 cannot index a 4096-entry table. That observation rules out direct
index reuse. It does not explain the earlier InitFlat error, which
occurred during client discovery before these calls.

The optional guest build uses six exact generated Unix bodies from
ValveSoftware/Proton e78e12322b45bb31e95420a98d41e9aa13c2c07f,
lsteamclient tree 60ba7a0b9eca21d160607cd9f5a0c8ae5c0ffb25.
The source selection verifies blob identities and pins each input.
Client017 resolves Utils009 and Apps008 on the dedicated pipe. AppID,
subscription and both Apps008 and Apps009 build IDs must agree with
the original Linux checks. Owner and interface identity are checked
between calls and before accepting the result. Keep objects, handles
and SDK callbacks inside the original guest. The generated material,
upstream notices and binaries remain private. Only the existing six
bounded rounds are linked to native Wine. No client registration,
new account, approval, native table expansion or guard change.

Host sanitizer tests passed 25 paired cases and 34 joined controls,
including changed owner, stale Apps009 object, replacement factory,
bad results and single cleanup. The original 12 and 10 controls passed.
The first host link included the six definitions twice. Only the
implementation unit emits them now. The x64 assertion compile passed
with four upstream packing warnings. The first ARM64 build lacked the
relative launch header. Restoring the pinned header reproduced 195.
Two new builds matched at 12192 bytes with the same five dynamic
imports. Eight upgrade checks permit the newly pinned tool from
195 with its SDK and reject altered or truncated inputs. Repeating
the paired tests from the experiment tree reproduced the wire hashes.

Full process inspection found Build 195 PID 24117. A transient capture
failed on connection change. The bounded retry showed Ratatan, Play
and cloud out of sync. Later screens showed idle art and Crab Game
Away. No remote exit was established. An illustration change stopped
the first upgrade before install. At health 184 and 187 the same
owner had six pointer jobs, no new input and zero submissions. Two
reviewed frames and two fresh captures matched. The existing Air Lab
and helper profiles and signing certificate matched the new signed
candidate. The in-place upgrade preserved the game manifest and
previous startup record byte for byte.

After installation the full process list showed PID 24678 while
SpringBoard was foreground and the latest receipt still belonged
to 195. Activation with five arguments kept that PID. A new 196
receipt showed retained_argument=0. The foreground explicitly said
no Linux session started. Samples 11 and 13 confirmed no guest,
worker, frame, input or Play. A second two-frame comparison and
exact PID check allowed one cold start of that empty Lab only.
PID 24745 matched the new startup, retained_argument=1 and the 2 GiB
hold. At sample 3 the screen showed Steam extracting its package.
The installed guest tool and SDK both matched the signed bundle.
Do not infer a crash or an interactive session from the PID alone.
In future, match the actual startup argument before interpreting
an activation and never restart a live Linux test.

The 196 archive member matched the staged virtual.o. Neither loose
app files nor the 138-entry prefix template contained steamclient.dll,
steamclient64.dll, lsteamclient.dll, lsteamclient.so or steamclient.so
by basename. This check excludes nested packages and writable data.
Tested whether placing the PE alone could work on the current Wine
fallback. The host control compiled the pinned load_steamclient and
CreateInterface bodies against the staged iOS fallback with fixtures
for OS calls and dispatch. The first compile lacked the unused
WSADATA declaration. With a placeholder for that unreachable local,
ASan and UBSan passed 16 negative cases across four module name and
path combinations, both Lab caller states and AppID present or absent.
Slot 0 returned STATUS_NOT_SUPPORTED (0xc00000bb) on the first call,
the factory returned NULL, and slot 4 never ran. The Metal control
remained positive. This is a conditional host result. It does not
mean the original title SDK on the Air reached the adapter.

The missing service is a paired Wine Unix library for the Windows
factory backed by the running Linux Play owner. Merely supplying a
path or copying a DLL cannot implement it. Test supported discovery
and the paired init call together, then versioned factory, callbacks
and release. Require the original SDK to confirm an active user and
subscription on that Play before starting the game. Keep the failure
response until a real launcher owns normal termination. Changing
diagnostic 125 to success would hide the absence of a game.

At samples 19 and 22 the updater frame matched. The second wave
appeared at 24. Sample 31 showed a pointer on black and sample 38
had an incomplete Big Picture home screen.

Ratatan appeared on Recent Games at 41. On this same Air owner
iPhone Control reported a menu tap at (112,802) after two frame
comparisons. The alert check failed after delivery. The next frame
showed a white sidebar. The tap was not repeated.
Sample 46 had two pointer jobs and a dark sidebar. Sample 48
showed the full menu. A single Library tap at (86,288) had the
same post-delivery alert warning. The pointer reached Library
and the menu text disappeared.
At 52 the library showed Installed and the Ratatan cover with
four pointer jobs. The first cover tap reported input was not sent.
The next screen matched and the count remained four. After two
fresh frame checks the tool reported one cover tap at (127,182),
again with an inconclusive post-tap alert check.
At 61 Ratatan details showed the green Play control and Steam Cloud
out of sync. The same PID and startup had six pointer jobs, zero
failures, no launch submissions and zero SDK sequence. No extra
login appeared during navigation. No save selection was made.

Preserve this session. Remote exit is unconfirmed. After the other
game ends normally, verify the Air owner and screen and test one
fresh Play. Compare the six replies and final release on that same
attempt. Keep client discovery and the full callback lifetime as
separate gates. No game rendering, game input or return observed.
Zero of two full cycles qualify.
See `run83.dec22_b196_paired` for exact hashes.

## Air 4 Build 195 reaches Ratatan details and the earlier SDK result is distinct from a Play timeout

Same Air and Build 195 startup at PID 24117. The genuine Steam
loading animation progressed through an incomplete home view to
Recent Games with Ratatan. One menu touch had an inconclusive alert
readback. Steam drew a delayed overlay and returned home after the
next touch. A changed banner stopped one planned tap before input.
The next attempt reported input was not sent. The pointer count
remained four and a new screen matched. After two frame checks,
iPhone Control tapped the loaded Ratatan cover once. The home view
was still visible 22.9 s after the tap receipt. A details view with
Play was visible at 37.4 s, and identifiable Ratatan art with Steam
Cloud out of sync at 108.3 s. These are sample times from private
file timestamps. They bound visual observations, not input latency.
Health 45 through 78 shows zero to six local pointer jobs, zero
failures, no Play submission and no SDK sequence. No new login
was required to navigate there. No save decision or remote action.

The direct cause of a return from the diagnostic is explicit.
LabBridge.c lines 550–551 set the response to 125. The compatibility
wrapper returns the validated response at compatibility.c line 247.
No title runs on that path. Separately, the reread of the Build 191
V3 record shows Linux build 27224151, Windows stage 4, status 41
and category 1. WindowsWineDispatch.inc lines 88–93 map that to
InitFlat returning 1 at Steam client install directory discovery.
No steamclient64 module was present in the subsequent observation.
All three metadata checks returned 2. This cannot identify the
private lookup order. The earlier 193 terminal shows zero native
rounds and play_wait_expired before handoff. Cloud status alone
cannot explain the Windows result.

Preserve the session and the other computer. After remote play ends,
verify the dedicated 017 comparison on one new Play. A passing check
still requires a supported Wine client binding that routes the original
SDK to the live Linux owner, including callback and release lifetime.
Require real InitFlat success, owner and subscription checks before
connecting the launcher to game.exe and awaiting its normal exit.
Retain failure handling until those prerequisites pass. No game or
verified return in this observation.
See `run83.dec22_b195_ui` for exact hashes.

## Air 4 Build 195 in place and a retained SteamClient017 interface check

Build 195 supersedes the uninstalled 194. The Air ran the newly
signed Lab in place. The Linux control tests a narrow hypothesis.
Can the original SteamClient017 view return the expected AppID,
subscription flag and matching build through Utils009 and Apps008
on the dedicated pipe already owned by the Play wrapper? It verifies
the current owner and versioned object again before use. No handles
or credentials are exported. This is a diagnostic. The existing
Windows SDK still needs a supported client discovery and ABI path.

Build 191 reached the Linux Apps009 build read but the original
Windows InitFlat stopped at installation directory discovery.
The reference path uses a pre-game Steam helper and lsteamclient.
See ValveSoftware/Proton e78e12322b45bb31e95420a98d41e9aa13c2c07f,
steam_helper/steam.c lines 206–220, blob b81622dd61ffa17784413fa1d6918558516d9700,
and lsteamclient/unixlib.cpp lines 491–543 and 705–726. The Wine
submodule 957ac7cfa4f533fe995b3cccdddf9646b25f16f0 supplies prefix and
loader integration in loader/wine.inf.in lines 1396–1409 and
dlls/ntdll/loader.c lines 2378–2386. The embedded Madeira path has
no verified equivalent connecting this game's original Windows SDK
to the live Linux client. A factory pointer alone cannot establish it.
Keep the client alive. Do not manufacture registry state or start a
second client. Cross-version use of this dedicated pipe remains
experimental. Keep all derived headers and combined binaries private.

Host controls passed 12 lifecycle, 20 joined Wine and PE and 10
upgrade checks. Restoring the missing relative header fixed a host
fixture error. A changed owner now fails earlier at 24, replacing the
old fixture's expectation of 19. Default linking exceeded the
12,288-byte ceiling at 12,560. Two -Oz links yielded identical
11,744-byte tools. The added memset import resolved against the
pinned ARM64 libc. Six private calls are registered with 4090 unused
entries. These checks provide no physical Steamworks result.

A fresh foreground read identified the idle 193 shell at PID 23656,
wave and phase zero. The previous timed-out attempt stayed terminal.
A signing check timed out and a 2x capture comparator rejected 1x input
before deployment. The iPhone Control installation tool declined
while disabled. A partial foreground read also stopped safely. After
checking two matching frames, startup, health, signed identities and
development profiles, the wired go-ios installation upgraded the same
Lab from 193 to 195. The Ratatan manifest for build 27224151 and the
prior terminal matched byte for byte across the upgrade. No uninstall,
session transfer, save inspection or security change occurred.

One launch through a temporary device-scoped userspace tunnel matched
the Build 195 startup at PID 24117. Filtered ps --apps omitted this
process even while running. Full ps showed Madeira with IsApplication
false. Use the full list and match the startup PID. The kernel reported
the retained argument and successful 2 GiB hold. The updater showed
package extraction. One capture reported a changed connection. A
new read showed phase 2, wave 2 and a black X11 surface with a cursor.
The retained frontend had submitted zero requests by sample 28.

Two later frames showed Steam's loading animation. At sample 40
the Linux compatibility tool and API library read back from the
installed guest matched the signed package. No Play or title launch
has occurred. Preserve the live owner and check the actual Library
and Ratatan screen. The previous concurrent game warning is unresolved.
Do not interrupt the other computer. Once remote exit is confirmed,
observe a fresh bounded Play and check the first failed stage, including
017 identity and AppID, subscription and build comparison. A successful
comparison would still leave original Windows SDK discovery, game
rendering, input and both return cycles open.
See `run83.dec22_b195_017` for exact hashes.

## Air 193 USB manifest matches while CoreDevice returns partial details as success

A longer read on the selected wired Air returned exit zero and JSON
success after 20.2 seconds. The accompanying warning said the device
information was incomplete. The route to the listed tunnel address
remained present across a registration change. Local peer listings
before, during and after the read showed only an NCM entry for
iPad13,1. No CoreDevice peer for that model was visible in these
samples. This narrows the failed operation to the developer service
path. It does not explain why the peer was missing or establish
a faulty cable, trust failure, device lock, Linux crash or SDK result.

Both private CLI helpers now reject the partial information warning
on either stream even for a successful JSON response. The AXe helper
also checks for wired transport. Ten offline assertions covered a
prior complete result, the captured warning, stderr, nonzero exit and
partial fallback text in each helper. A fresh guarded 32-second read
timed out before capture. No touch, restart, pairing change or install.

USB independently verified the Lab 193 bundle. The last startup and
expired terminal match the earlier hashes. The Ratatan manifest is
byte-identical to the one after the 193 upgrade. No save or login data
was read to make this comparison. Recheck on a fresh wired connection
with a live developer service, matching foreground and process evidence.
Preserve the current installation and any live test until then.
Build 194 remains staged. The remote game warning must clear normally
before a new attempt. Zero qualifying cycles.
See `run83.dec22_air193_partial_details` for exact hashes.

## Build 194 signed with six bounded Wine calls, Air 193 owner mismatch and RSD failure

The earlier Ratatan SDK failure and the latest Play stopped at
different points. On Air 191 the x64 probe read a real Linux Apps009
build ID, then the original Windows SDK failed at install-directory
discovery. On Air 193 Steam showed a concurrent game prompt before
submission. That request expired with no call to Wine. Leave the other
computer and its game alone. There was no new input or cloud decision.

After expiry the Air showed SpringBoard. Two process reads at the
installed Lab path found PID 23656. The last startup and health still
belonged to PID 23280. A later USB read matched both hashes, sample 123,
four pointer jobs and zero submissions. The limited crash list had no
matching report. Neither a crash nor an idle replacement is established.
USB again matched the selected iPad13,1 and installed Lab 193. CoreDevice
listed a wired, paired, connected tunnel but process lookup failed to
allocate the RSD device with 0xE8000003. Direct AXe also failed inside
devicectl device info details, before capture. Using the same Air's
CoreDevice identifier timed out as well. The underlying cause of the
RSD failure is unresolved. No new Lab install or launch.

The new opt-in diagnostic tests whether separate PE inputs can reach
the retained Linux owner in order. The reference is lsteamclient tree
60ba7a0b9eca21d160607cd9f5a0c8ae5c0ffb25. The owned x64 probe checks
packed inputs for codes 0, 4 and 3457 against its own buffers at sizes
26, 24 and 12. The six private calls cover initialization, factory
resolution, dedicated pipe creation, connection and Apps009 lookup,
GetAppBuildId and release. Only bounded records cross. Steam client
objects, pipe handles and login data stay with the Linux owner.
The Windows SDK still needs a supported discoverable client and
a real PE to Unix service binding. This probe supplies neither to the
game. Its acknowledgments cannot authorize a launch.

The first two x64 outputs exceeded the 8192-byte cap at 13824 and
9216 bytes. Corrected buffer widths, zero initialization and inlining
kept the existing guards. Two cross builds matched at 8192 bytes for
the PE and 11960 for the ARM64 wrapper. Disabling the switch reproduced
both previous pins. Seven upgrade predicate cases passed. Offline
fixtures rejected 62 byte and 23 string mutations, 19665 other method
codes and stale requests. Ten joined controls passed with identical
results from the private and worktree sources. The ABI, pipe, SDK
lifetime and earlier round suites passed. These tests used local fixtures.
The signed Mach-O table resolves to the six expected functions followed
by 4090 null entries. Query, temporary and reply names match all six
steps. Lab and Helper passed strict signature and device checks using
the same profiles as 193. This private package uses the retained app
source and frontend archive with scoped replacements. The experiment
branch base and preparation inputs are recorded separately.

Next verify a fresh matching screen, installation, owner and receipts
after RSD recovers. Preserve any live session. Once the other game
has exited normally and an idle Lab is established, recheck the signed
candidate and upgrade in place. Use a new bounded attempt and one Play.
Distinguish six real matched replies and pipe release from the original
Windows SDK discovery result. No title rendering, input, exit or return
was observed in this run.
See `run83.dec22_b194_factory_wire` for exact hashes.

## Air 193 wait expires before submission and separate Linux client calls pass offline

The single Play in dec22_air193_factory is terminal. The same
Air, signed package, PID 23280, startup hash and attempt matched.
AXe showed the concurrent game warning and later Crab Game Away.
No follow-up tap, save selection, account change or disconnect.
At sample 101 the wait was still open. Steam had submitted nothing.
The attempt armed at 09:15:24 UTC, then recorded
play_wait_expired at 09:27:24 UTC after 720 seconds.
At sample 119 there were still four pointer writes, no
submission, SDK sequence zero and zero native rounds. Preserve both
sessions. After confirmed remote exit, read the screen and receipts.
Cancel a stale prompt only on a fresh match and start a new bounded
attempt before another Play. Never reuse the expired request.

Independent offline work on 472b5704085005c520413160327330df8e8bc393 used the pinned
upstream lsteamclient tree 60ba7a0b9eca21d160607cd9f5a0c8ae5c0ffb25.
The PE calls load_steamclient before CreateInterface and again for
callback polling and release. Separate initialization, SteamClient023
resolution and dedicated pipe allocation on the original SDK thread.
After binding, repeat initialization can only recheck the same scope,
client, login and subscription. The initial control asserted when a
changed client was used for a view lookup. Check the retained identity
before invoking any accessor, including a change between lookups.
A first refactor changed the pinned ARM64 wrapper to 10392 bytes.
An explicit retained argument isolated the new check. Two final builds
reproduced the exact 10376-byte wrapper and 8192-byte x64 probe.
No new deployment.

ASan and UBSan passed 29 separate lifecycle and 15 dedicated callback
controls using local fixtures, plus the existing pipe, PE, SDK and
file suites. Both older view suites passed with nine and sixteen
failure categories. The callback control polls only the new connected pipe,
never dereferences payloads, and pairs every successful acquisition
with one release before pipe teardown even on owner loss. The x64
header check covers packed initialization, factory, pipe and callback
offsets. The ARM64 object is compile evidence only. No real callback
was polled. The upstream helper's return type alone does not establish
runtime release semantics on the device.

Matched the virtual.o archive member to the staged iOS selector
and the archive to the signed build inputs. Two offline selector runs
each covered both caller states. All four missing Unix library cases
for x64 Steam modules reached unsupported entries, including init
slot zero. Only the owned probe can get the private table. No loose
steamclient PE DLL was found in the app bundle. This cannot establish
what Windows loaded from a live prefix or explain the concurrent
Steam prompt that prevented dispatch.

Next validate typed copies of the pinned Wine input blocks into the
Linux-only operations, including refused stale calls. No paired Wine
Unix service, Windows client discovery or callback payload conversion
was installed. The original SDK discovery failure remains open.
No qualifying gameplay or return.
See `run83.dec22_air193_split` for exact hashes.

## Build 193 retains the Linux factory and reaches the concurrent play warning on Air 4

On Build 191 a Wine probe could read a Linux build ID, yet the title
SDK failed install-directory discovery. This run tests a narrower
prerequisite. Previously the guest released its RTLD_NOLOAD reference
immediately after checking CreateInterface and fetched another client
from the SDK for the dedicated pipe. Retain the already loaded module,
bind SteamClient023 to the exact SDK object and check SteamClient017
and the required exports. Use that same client from the subscribed
original Play thread through connect, Apps009 and release. Recheck
the SDK and factory views and fail closed on mismatch. Release only the
dedicated pipe before dropping the module reference. No client object,
credentials or login data cross the diagnostic wire. OPEN 0x47515149
rejects the older request. This change does not supply a Windows
Steamworks client service or start the title.

Host controls passed 36 lifecycle cases, seven bad frames, nine
subscription cases, six joined cases, 18 early exits, seven PE paths,
nine SDK cases and the prior file and exit controls. The method test
covered 16 ABI pairs, 11 method failures and two close failures. The
joined file harness checked the eight 24-byte frames and seven injected
failures. A post-release identity mismatch returned 19 with the module
still valid. The expected value 11 in the early fixture was corrected.
Two cross-builds reproduced the same ARM64 wrapper and x64 probe.

Build 192 timed out without submission on a concurrent play warning.
A changed frame stopped the initial AXe action. A fresh screen check
and Cancel on the expired request restored the Ratatan detail page.
No other game was disconnected. After repeated idle checks, matched
profiles, certificate and signature verification, the selected Air
received Build 193 in place. The Ratatan manifest was byte-identical.

The first guard found a new owner after installation and refused to
replace it. Activation of that existing process exposed a blank Lab
with a missing linux-steam-retained-frontend argument, no Linux
session and no audit field. This also explained the observer's missing
key. After confirming the empty shell twice, a single cold launch with
the argument produced PID 23280, a 2 GiB hold and the expected deployed
wrapper and SDK hashes. Steam finished updating at 09:11:30 UTC,
verified files and logged on at 09:12:39 without another user login.

On Big Picture, one AXe touch from Recent Games reached Ratatan.
The Play button turned green with Out of sync visible. Preparation
and the in-app JIT request produced a matching stage 1 prefix check
and armed receipt. One Play led from Starting launch to Steam's
warning about Crab Game running elsewhere. At sample 54 the pointer
write count went from two to four with zero failures. No submission,
SDK sequence, launch capture or Wine initial marker. The block is
upstream of the compatibility invocation. No save choice was made.
Leave the prompt alone until the other game exits normally. Recheck
the owner and terminal before any further action. An expired attempt
cannot be resumed or counted as an invocation.

A paired Wine Unix service for the upstream PE is still missing.
Test initialization and versioned factory binding separately before
pipe allocation, then check the lifetime of callbacks and release.
Only a fresh admitted attempt can test the retained factory on Air.
The owned control ends before gameplay. Zero qualifying cycles.
See `run83.dec22_air193_factory` for exact hashes.

## Build 192 Wine selection and upstream Windows client interface link

Starting at 23b5daf72313a1dd9e12dc9fd19c6244ceed1484, tested
whether the unmodified upstream Windows side can link against the
Madeira Wine headers and reach a paired implementation in the Lab.

Verified the [upstream source tree](https://github.com/ValveSoftware/Proton/tree/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient)
60ba7a0b9eca21d160607cd9f5a0c8ae5c0ffb25. Pinned all 44 C units,
headers, specification, Makefile and license. The offline control
rejects an extra header. A .def alone left Wine spec symbols unresolved.
Winebuild --dll required winecrt0/stub.c for the normal unimplemented
exceptions. Three builds then produced the same x64 PE, 2039296 bytes.
The upstream headers produced pack and PATH_MAX warnings. Of 74 named
exports, 61 are specified as stubs. Static inspection resolved 63 named
imports through the package API set schema and ARM64EC export tables,
including six kernel32 forwards to ntdll first missed by direct lookup.
No PE loading or runtime behavior follows from this check.

Verified the staged selector against the exact virtual.o archive
member used by Build 192. ASan and UBSan selector controls passed for
both caller states. Only the owned probe selects its private table.
With no paired Unix library, all four Steam module cases select the
4096-entry unsupported table, including slot 0. The upstream PE calls
steamclient_init before CreateInterface. The upstream Unix implementation
loads a platform-specific native client. On this device the Linux ELF
and its lifetime belong to the guest. The existing guest checks the
seven required exports. Copying the PE or changing an install path
alone cannot provide that guest service. Never expose the diagnostic
table as a client. No module registration, credentials, prefix change,
binary distribution or guard change.

USB and AXe retained Build 192 PID 22622. Health 160 through 215
still had four pointer jobs and no submission. The matching expired
terminal remained. The idle art changed and the Steam overlay still
showed Crab Game Away. Two frame comparisons refused a tap and one
bounded series had no reviewed match. No new tap or Play. Preserve
both sessions until remote exit is confirmed.

Next isolate the init and factory calls against the live guest
owner using a typed, bounded interface. Verify real callback and
release lifetimes separately before trying client discovery in a
title. Keep out-of-range Unix calls refused. A fresh Play will need
a new attempt. No qualifying gameplay or return.
See `run83.dec22_client_pe_link` for exact hashes.

## Air 4 Build 192 wait expired before submission and PE close regression

Rechecked the prior single Play on the same Air and signed 192
package as dec22_b192_apps_view. CoreDevice could list the attempt
but file copies timed out. The app-scoped USB read recovered the
matching startup digest, owner 22622 and terminal with the original
attempt identifier. At 08:22:29 UTC the diagnostic armed. At 08:34:29
it finished with play_wait_expired. Both files remain on disk.
Sequence 124 still shows four pointer jobs, no failed input jobs,
zero submissions, SDK sequence zero and zero native rounds. Steam
had warned about another active computer. AXe later showed idle
art with Crab Game marked Away. That does not confirm remote exit.
No additional input, disconnection, save choice or installation.
The 192 binding has no physical result. Never replay the old request.

Separate host finding on 0b0bf9a23c94679a7eca5b4cddf42347d0d960a0.
After a failed third round the Linux owner already released its
pipe. The prior PE entry path sent CLOSE anyway in modes 51, 52 and
48. Rejecting that fourth send produced 71 and hid method failure.
The local view now permits CLOSE only after a validated result and
revokes itself before releasing. The entry path stops at 72 after
method failure. It still closes on observation write failure.
This cannot explain the 192 timeout or the earlier SDK discovery
failure. Re-decoding the 191 title sample confirmed build 27224151
and stage 4 status 41, installation directory unavailable.

The first host entry harness collided with a fixture symbol. A
rename also changed a field in the test source. Corrected both
before collecting results. Seven entry cases passed with ASan and
UBSan, including three method failures with three sends each, true
close failure, and failed observation storage. Six joined cases,
29 scoped cases, five malformed frames, nine ownership cases,
18 early exits, nine SDK cases and the offline packed method checks
passed. Two clean cross builds agreed on the 8192-byte PE and
unchanged 10184-byte Linux executable. No iOS upgrade from this fix.

After the other game exits normally, re-read Steam and Lab state.
Use a fresh armed attempt and one new Play. Verify original pipe,
Apps009 binding and release on the same request. The owned call
still cannot supply the Windows SDK with a discoverable supported
client backed by the live Linux owner. Keep login and checks intact.
No game frame, input, normal exit or interactive return qualifies.
See `run83.dec22_b192_expired_apps_close` for exact hashes.

## Air 4 Build 192 reaches the Steam concurrent play prompt before Wine

Starting at 83ffc259f211d6c8c1ee8dc68e5395629c91b7f1, test whether
the same dedicated Linux pipe can retain the actual borrowed
Apps009 interface across exchanges. CONNECT now requires an exact
version, a live global user, matching title and subscription.
The Linux owner invalidates the borrowed reference before releasing
the dedicated pipe. Before GetAppBuildId it checks that another
lookup yields that same interface. The original Play owns both
the account and license checks throughout. The new CONNECT opcode
0x46515149 rejects a prior pipe-only reply.

Only the owned x64 caller binds a local view after confirmation.
It uses a packed 12-byte call (174), original thread and one-shot
exchange. Only the fixed frames cross Wine. No client object or
user handle leaves Linux. No client is registered in the prefix.
An earlier size-optimized PE was 8704 bytes. Kept the existing
8192-byte limit and compiled the PE with -Oz. Two independent
builds agreed (8192-byte PE and 10184-byte ELF). Rebuilding 191
reproduced both prior hashes. The first installer test accidentally
selected a historical pin. Corrected the test inputs and verified
seven upgrade checks against the actual 191 and 192 payloads.

Sanitizer controls passed 29 pipe lifecycles including a lost or
changed Apps view, five malformed or obsolete frames, nine owner
cases, 18 early exits and nine SDK lifetime cases. The method
control also rejected stale copies, wrong versions, wrong thread,
reentry and duplicate close. Checked 16 ABI rows offline. The
host comparison of the previous third exchange is a test input only.

Verified terminal 191 with no new input and AXe showing the
diagnostic message. Rechecked the candidate and matching Lab and
JIT Helper profiles, signing identities and ARM64 text. Installed
192 in place on iPad13,1. The Ratatan manifest, prior terminal and
ten prior payloads matched across the upgrade. Launched once from
SpringBoard. PID 22622 held 2 GiB. The observer reached wave 2
phase 2 at 260 seconds. Steam completed its update at 08:18:12 UTC
and reported Logged On at 08:19:17 with zero local input. The
installed Linux wrapper and SDK matched the signed package.

AXe showed Big Picture, then the real Ratatan detail page after
one title tap. The cloud indicator showed out of sync. No save
choice was made. Enabled the Lab Wine check and JIT. Confirmed
prefix status 0, armed, zero launch requests and no terminal yet.
One AXe Play tap produced Starting launch, then Steam warned that
proceeding would disconnect an active session on another computer.
Left both choices untouched. The user has been asked to exit the
other game normally. Repeat readings at sequences 57 and 66 showed
four pointer jobs, no local failures, zero SDK sequence, zero
submissions and no native launch capture. This prompt precedes the
compatibility tool. It cannot diagnose 192 interface or Wine failure.

During that wait six joined host fixture cases passed, exercising
the PE binding and Linux dispatcher together, including lost and
changed views, account change, stale calls and failed release.
The [upstream helper](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/steam_helper/steam.c)
(blob b81622dd61ffa17784413fa1d6918558516d9700) and
[Wine loader](https://github.com/ValveSoftware/wine/blob/proton_11.0/dlls/ntdll/loader.c)
(blob 52b6e70585c2a01b957f5328db6b833121739878) have separate
initialization and client loading responsibilities. Also checked
wine.inf.in blob 33896d13ff9d7bc3525ccb6ef9aee376f4bbb2a8 and
lsteamclient/unixlib.cpp blob 229c96bea75f952488fdf844b1114120bb0ea01c.
No client metadata was created and no login was transferred.

Re-read screen, owner, arming and counts first. Preserve the pending
Play and other session. Never force a remote disconnect. Once Steam
admits this request, check all four exchanges including 0x46 in
round two, result and title manifest, Windows SDK status and release
on this same attempt. The live binding remains untested on Air.
This is still an owned caller. Title SDK discovery and the actual
game lifecycle remain open. No game frame, game input or return.
See `run83.dec22_b192_apps_view` for exact hashes.

## Wine x64 Apps009 method boundary and the Build 191 diagnostic exit

Source 31f9f76b68e96eb724535c42639a50341af8b999 plus the scoped
method and control changes below. Rechecked the same Air 4 owner
22118, launch receipt and installed SDK and wrapper hashes. Sequence
82 still showed wave 2 phase 2, 205 frames and eight pointer jobs
with no local failure. AXe showed Ratatan achievements. No new Play,
installation, client login or device input in this check.

The prior 191 Play had prefix status and bind 0. Linux SDK stage 9
succeeded and all four rounds completed. The x64 diagnostic loaded
the title SDK. Its InitFlat returned 1 with install-directory error
category 1 (local stage 4, status 41). The post-call client module
was absent and three read-only metadata probes returned 2. These
probes do not identify which keys the SDK read. The owned PE observes
the failure and closes its pipe. LabBridge.c records game_started=0
and a diagnostic result of 125. The original wrapper exited 125
(wait status 32000). This explains the return to Steam. There is no
evidence of a game process crashing. Making discovery succeed alone
would still leave a diagnostic caller, with no title launch.

Compared the [upstream PE side](https://github.com/ValveSoftware/Proton/tree/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient)
with Madeira's build/ntdll-unix/signal_arm64_ios.c. Compiled six
unmodified compatibility C units privately against Wine headers
after enabling Wine source declarations. The full Apps unit alone
also needs Wine and interface helpers to link. No upstream object
is linked into the Lab. A separate x64 COFF section verified 16
method numbers and packed argument sizes. The upstream call family
has 6556 entries. BLoggedOn 6277 and GetAppID 6524 exceed the current
4096-slot guard. This is a prospective direct-port issue. The 191
SDK stopped earlier. Never mask indices or widen the dispatcher.

The opt-in IDECK_LAB_APPS_METHOD entry only translates the verified
12-byte Apps009 GetAppBuildId call 174 to the existing third exchange.
The binding is local to the original PE thread, consumed before I/O.
No client factory, raw pointer transfer, registry changes, login or
new authority. A first transport refactor changed the default PE
and was dropped. Reusing exchange preserved the signed run's caller
bytes. Explicit compiler copies resolved the freestanding memcpy
dependency. Retained the new function in a separate private PE link
check and verified calls to GetCurrentThreadId and exchange. No
execution of that PE on the Air.

ASan and UBSan passed with a fixture and the two original 24-byte
frames offline, reproducing 27224151. All 6555 other ordinals and
11 failure cases were rejected, plus wrong thread, size, view,
reentry and reuse. Pipe regressions passed 26 lifecycle, 3 malformed
reply, 9 subscription and 18 early-exit cases. The file harness
passed 8 cases and 12 exit checks.

Next validate that the same live Linux Play can supply an Apps009
binding through the versioned client factory, release it on close,
and reject stale calls. Then establish supported client discovery
with callback ownership and keep the original wrapper waiting for
real game exit. Never advertise a partial client to the title. The
opt-in method has no live factory yet. No new game or return evidence.
See `run83.dec22_apps009_pe_codec` for exact hashes.

## Air 4 returns the installed Ratatan build through the Wine caller

On iPad13,1 the signed 190 diagnostic had previously completed
four calls scoped to the Linux subscription owner. Its Windows
InitFlat failure occurred at installation discovery. This test asks
whether the Wine caller can receive a live result from the actual
Apps009 view on that same Linux pipe. The third call has a distinct
opcode for [GetAppBuildId](https://partner.steamgames.com/doc/api/ISteamApps#GetAppBuildId).
Require the existing title, login, subscription and owner checks.
Compare the result in the Linux reply with the value received by
the x64 caller and the separate on-device installation manifest.
A build number has no role in authorization. This code neither
registers a client nor implements a Windows Steam client factory.

Based on eea6dd45b63cfdec918adef89779a8010a669c6a and the private
190 recipe. The 190 ELF and PE rebuilt byte-identically. Two 191
compilations matched and the Linux SDK exposed all 20 required
symbols checked. Host sanitizer tests passed 26 lifecycle cases,
three malformed replies, nine subscription cases and 18 early
wrapper exits. Nine SDK lifetime checks and seven installer checks
passed. The V3 reader accepted three controls and rejected 17
malformed samples. Source staging stopped at a build-number match
inside a digest. Preserved the entire digest when updating Swift.
The iOS build and exact-profile signing passed, including matching
ARM64 text before and after signing the Lab and JIT Helper.

The live 190 PID had changed since the last Play. Fresh readings
found PID 20048 at wave 0 without input, frame delivery or Play.
AXe showed SpringBoard. Only LastPlayed changed in the game
manifest since the previous installation. Rechecked the idle
process, manifest, prior ten payloads and terminal before and
after the in-place upgrade as applicable. The signed 191 started
once as PID 22118 with the 2 GiB hold and a matching installed
wrapper and SDK. The bounded observer reached wave 2 phase 2 at
225 seconds. Steam reported an update at 07:39:39 UTC and a fresh
Logged On at 07:40:41 UTC without further login input.

AXe selected Ratatan in Big Picture. The first cover comparison
changed as images arrived and stopped before input. A fresh frame
passed. Armed the in-app check, enabled JIT and pressed Play once.
Steam Cloud showed out of sync with no observed conflict selection.
The original Play on guest PID 391 passed the Linux subscription
checks. Four exchanges completed with nine native calls and no
denials. The Linux method returned 27224151, matching both the
Windows V3 sample and the Air manifest, distinct from AppID 2949320.

The early reservation was rejected by Wine layout. Eight larger
reservations failed and normal 2 GiB placement succeeded. The
early-adoption verifier correctly stopped. A separate verifier for
this layout used the launch directory after fixing a local variable
name and checked 16 copy routes, the wrapper exit, SDK, prefix and
attempt. No admission thresholds changed. The Windows SDK still
failed InitFlat at install-directory (stage 4, status 41). No loaded
steamclient64.dll was observed after the call. The three metadata
checks returned 2. The diagnostic exited 125 with no game launch.
Wave 2 persisted. Two tab taps produced delayed navigation to
achievements. Eight pointer jobs, zero local failures.

A working method transport does not make the Windows SDK discover
a client. Next test the PE to Linux versioned interface boundary,
including dispatch on the original SDK thread, callback lifetime
and refusal of unknown versions. Preserve client checks and keep
the signed 191 session until a materially different test is ready.
No game rendering, input, normal exit or verified game return.
See `run83.dec22_b191_apps_build` for exact hashes.

## Build 188 developer trust and first Air launch

On the selected wired Air 4 running iPadOS 27.2 the user explicitly
requested developer trust via AXe. Matched the developer in the system
alert to the signing leaf, the installed provisioning UUID to the package,
and the developer page to iDeck Linux Lab. The first Allow returned
Unable to Trust. Reopening the detail page and confirming the same
developer again produced the system trusted state with Lab verified.
The first refusal remains unexplained. No reinstall or network change.

With no previous Lab owner and the same Ratatan manifest, launched 188
once. New PID 9936 and matching launch and health receipts replaced
the stale 186 observation. The 2 GiB hold succeeded. The installed
compatibility wrapper and Linux SDK matched signed bytes. Retained
frontend last reported wave 2 phase 2 (error 0). Build and dependency pins match
run83.dec20_b188_trust. The later host-only account comparison at
d591df933c259b066ae252b50c4a5c978e67e92b is outside this binary.

AXe showed the Lab with a controller animation and the native Wine
pipe control. No Play input in this observation. The last screenshot
attempt failed (AXe commandFailed and Apple capture timeout). Wired
identity still matched but app inventory exited 2. Last matched health
sequence 27. Current owner unknown after that. Recheck before any
action. Preserve the live session, inspect
the actual Steam screen and check responsiveness before a separate
bounded Play diagnostic. No Windows SDK success or game cycle inferred.
See `run83.dec20_b188_start` for exact hashes.

## Host comparison of both Linux Play users

Base 8858fed6ec0a13ac0c405c641742f30f276d6325. A read-only Air
check still found installed 188 with no owner. The last native
receipt belongs to 186. No launch or input while awaiting user trust.

The 188 wrapper checks login, app, entitlement and stable handles.
Those observations alone cannot exclude a different account on a
second pipe. The next wrapper also compares the full 64-bit local
account of both user views to the original Play owner on the Linux
thread. Recheck at connection, view access and release. Reject a
missing or zero original ID, a mismatched second user, or a changed
owner. Only the existing fixed failure stages cross Wine. ID values
stay in the wrapper's in-memory scope and confer no authority.
The underlying [Valve getter](https://partner.steamgames.com/doc/api/ISteamUser#GetSteamID)
and [flat signature](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_165/steam_api_flat.h#L57)
match the ABI used. Verified all 14 symbol names required directly
by PlayPipe.inc as defined global functions in the signed ARM64 SDK.

22 host lifecycle cases including eight new negative cases and 18
early wrapper exits passed with ASan and UBSan. One fixture differs
only above bit 31. Previous ELF rebuilt byte-identically. Two clean
builds matched for the new 9416-byte ELF. Compiled installer and
native bridge objects. Only the prior pinned pipe tool can advance
directly from that pipe version to this one. No new build installed.
The account check is a host-tested prerequisite. It does not supply
a Windows client factory or establish a successful InitFlat call.
Next verify the already installed 188 after manual trust. Keep its
observations separate from this later source change.
See `run83.dec20_pipe_owner` for exact hashes.

## Build 188 Air installation and developer trust gate

Same source base as dec20_b187_package. Omit only the i386-windows
folder reference A1000210 from the disposable Lab target's Resources
phase before building 188. WineProcessBridge.m checks for the optional
set. Lab PE, Ratatan and original SDK are x64. No 32-bit child support
in this control. Full 187 retained. Signed file total 529281915 bytes
versus 723463371. Same wrapper, SDK, PE, ARM64EC and ARM64 ntdll,
FEX module and prefix template hashes. Same total bytes for notices,
licenses, Steam64Compatibility, d3d12 and both retained Wine sets.
Renewed profiles verified for this Air with matching identity and
entitlements. Deep strict and linked code checks passed.

No Lab owner, old health unchanged, SpringBoard foreground, 925704192
then 940998656 free bytes. CoreDevice installed 188 in place. Ratatan
manifest and ten old diagnostic files retained byte for byte. One
launch refused by SpringBoard Security via CoreDevice 10002. Read-only
Air screen recognition explicitly found Untrusted Developer and Cancel.
No trust action automated. Recheck showed installed 188, no owner,
last startup and health still 186 PID 81984 with zero Play. Title
and SDK unchanged. No new Linux execution, Wine result or return.

Wait for the user to trust the developer listed for iDeck Linux Lab.
Then check existing owners before launching this installation once
with the retained frontend, private file backing, owned title, exit
audit and shared hold arguments. Bind observers to its new startup.
Verify real UI, second wave, JIT and a single original Play. Distinguish
Linux pipe and Windows discovery outcomes. Wrapper remains diagnostic
125. Neither its exit nor a repainted Steam page qualifies as gameplay.
See `run83.dec20_b188_trust` for exact hashes.

## Build 187 Air installation stopped by storage

Two CoreDevice 3002 failures with underlying IXRemoteErrorDomain 7
and IXUserPresentableErrorDomain 11. At installation, 723463371 bytes
required and 564129792 then 568053760 available. Shortfalls were
159333579 and 155409611 bytes. The second attempt followed an
independent space measurement of 861077504. Pre-install readings
783101952 and 801964032 did not predict installer availability.
The difference cannot be attributed to any one cause yet.

The idle white 186 viewer had no Play. After the first refusal
the old bundle remained installed with no running owner. Startup
and last health matched before the second attempt. Ratatan manifest
and ten previous diagnostic files still matched. After the second
refusal CoreDevice still listed 186 with no owner. Neither attempt
launched 187. No signing or guest failure inferred. All data kept.

WineProcessBridge.m supports a 64-bit launch without the optional
i386-windows resource set. Game, SDK and control are AMD64. Test a
separate 64-bit-only package and retain full 187. This will not
support 32-bit children. No change to the Wine launch checks.
See `run83.dec20_b187_storage` for exact hashes.

## Build 187 Windows installation metadata control

Base 3cf0d2072c4a9e0893a85e82d1289f2c23a597c2 and the 186 pipe.
Lab and Helper rebuilt and signed with renewed profiles matched to
the same signing leaf, Air, identifiers, team and entitlements.
Deep strict verification and matching pre/post-sign ARM64 text.
FEX, Valve binaries, Wine gate, prefix binding and Linux wrapper
unchanged. Reproducing from the experiment sources matched both
the 185 callback PE and 187 pipe PE. Different linker output names
change the export directory. Used the same leaf name in distinct
directories. Five host ASan/UBSan cases checked the observer
including missing loader/export, absent values and unload failure.

The Windows probe records its original InitFlat outcome while the
dedicated Linux pipe is live. After the call, inspect module presence
and only status codes for three string metadata queries. They follow
[Valve Wine's path entries](https://github.com/ValveSoftware/wine/blob/proton_11.0/loader/wine.inf.in#L1334-L1345).
No value buffer, registry changes, credentials or PID emulation.
Version 2 uses 13 little-endian words. The final five mean loaded
steamclient64, reader status, SteamPath, ActiveProcess SteamPath
and ActiveProcess SteamClientDll64. Interpret the last three only
if reader status is zero. These observations do not reveal which
keys the SDK queried. A loaded module alone cannot prove connection.
Next test the original Play and dedicated pipe on the selected Air.
Build and signing do not establish runtime behavior.
See `run83.dec20_b187_package` for exact hashes.

## Build 186 direct startup and December 20 Air recheck

Same inputs as dec18_b186_package. The second launch reached a
logged-on Linux Steam client on wave 1, phase 1. Helper and client
module hashes matched the samples from the closed first launch.
Wired wake and title selection showed Ratatan. Arm did not present
a prompt. Source requires wave 2 even when Steam runs directly.
The December 18 restart check was interrupted before any relaunch.
December 20 Air 4 foreground showed a white viewer with the native
Arm control. Both days show PID 81984 and the same startup digest,
four pointer jobs, zero Play, zero Wine and no ELF exit audit entries.
No conclusion on the white screen cause. Steam reported a pending
1792618285 client manifest and subsequent HTTP 304 responses.
Ratatan manifest, original title SDK and executable were unchanged.

The installed Lab and helper profiles expired December 20 at
05:09 UTC. No relaunch with those profiles. Use the existing renewed
profiles for the same Air, team, signing leaf and entitlements.
Next sample Windows module presence and availability of install
metadata after the original InitFlat call under the dedicated pipe.
No Windows client authorized or game executed.
See `run83.dec18_b186_direct` for exact hashes.

## Build 186 Air first launch closed before Play

Same package and dependencies as dec18_b186_package. Idle 185 had
one completed diagnostic, ten unchanged pointer jobs, Steam Away and
no live game. Air 4 in-place install retained the manifest and all ten
prior attempt files. Build 186 PID 81890 reserved 2 GiB. Installed
wrapper and Linux SDK matched. Wave 2 at observer second 222.
The guest logged an update completion at 07:16:11 and verification
at 07:16:20. At 07:17:37 the Web Helper reported a changed binary
between launches and browser host exit. Steam shutdown at 07:17:42.
The screen offered Restart Steam. Phase 4, guest wait status 0,
no Play, zero guest input and empty exit audit. This observation
precedes any test of the new client connection.

The prior working 185 launch and this one fetched the same manifest
version 1792618285. No proof of an actual binary difference or of
why Steam closed. Sampled the ARM64 helper and client module after
shutdown. A separate linuxarm64/steam lookup returned CoreDevice 7000.
After two checks the idle terminal Lab was cold-started for a file
identity comparison. The Wine control requires the second wave.
Do not restart the active owner. Additional host tests covered 18
early exits of the actual wrapper loop with one release each and
8 file cases plus 12 prior callback exit cases.
See `run83.dec18_b186_boot` for exact hashes.

## Build 186 dedicated Linux pipe control

Base 3cf0d2072c4a9e0893a85e82d1289f2c23a597c2 plus listed inputs.
IDECK_LAB_GLOBAL_PIPE selects a separate four-operation contract in
the owned PE, native verifier and ARM64 Linux wrapper. Use only on
the original initialized SDK thread after Steam Play. Windows requests
a fresh pipe, connection to the current global user, live AppID, online
and subscription checks, then release. SDK handles remain in Linux.
The [Valve API](https://partner.steamgames.com/doc/api/ISteamClient#ConnectToGlobalUser)
requires serialized access and an existing global user. The original
pipe cannot be released through this path. The wrapper drops only its
additional pipe, as in [Valve's client initialization](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L705-L727).
The first request consumes the original one-shot SDK query. Cleanup
also covers malformed messages, EOF and timeout. The original Windows
SDK check runs before the fourth request, while the new pipe is still
held. No client registration, credentials or Windows client substitution.

Fourteen host-only lifecycle cases passed with ASan and UBSan. The
signed ARM64 wrapper and x64 PE have new exact pins. Retained Wine,
FEX, SDK and prefix template checked. Host success and package checks
cannot establish connection or discovery. Verify the current Air owner
and terminal, then test one Play under a fresh startup.
See `run83.dec18_b186_package` for exact hashes.

## Build 185 client discovery boundaries

Read-only checks on the same protected Air PID before Play, and
the prefix inventory after the attempt. The 26,547,864-byte root
steamclient64.dll matched the earlier inventory. Of 21 direct imports,
tier0_s64.dll and vstdlib_s64.dll were outside the checked Wine system
directory. Both root lookups returned CoreDevice 7000. Neither name
appeared in the six legacycompat entries or six bin entries. No global
absence claim. The protected prefix listing lacked those DLLs, the
client and lsteamclient.dll. The Windows SDK failed during directory
discovery before any demonstrated attempt to load that client.

[Valve's loader](https://github.com/ValveSoftware/wine/blob/proton_11.0/dlls/ntdll/loader.c)
uses lsteamclient in addition to the compatibility files. The checked
Madeira Wine loader.c and wine.inf.in sources have no steamclient
reference. Valve's [build](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/Makefile.in)
pairs a PE with a Unix module (blob a3239f5237a858591cb2ca914962d5ae6bd742ee).
Its [PE factory](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L388-L396)
wraps a native result (blob 07c4120c05634379e7c0b155e0d6cd9b693083d9).
The [Unix side](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L749-L780)
expects a dylib on Apple and an ELF inside Linux. The signed Lab's
Wine table has neither a Windows client factory nor the corresponding
versioned objects. A path alone cannot establish this pairing. No
registry mutation, DLL staging, Valve modification or second login.
Next validate the client-facing method boundary with the real Linux
owner. Keep login, callbacks and all client handles on that side.
See `run83.dec18_b185_discovery` for exact hashes.

## Build 185 Air Wine dispatch passed and Windows discovery failed

Same signed 185 and source inputs as dec18_b185_admission. The protected
Air 4 PID 81445 reached wave 2 by observer second 220. Wired native
touches opened Big Picture Menu, Library, Installed (1 of 40), Ratatan,
Arm Wine interface check and the Lab JIT action. Six guest pointer jobs,
prefix preparation 0, armed, zero Play before one touch at (110,386).
Guest 382, sequence 1, AppID 2949320, one capture. Linux SDK stage 9,
init result 0. Exclusive prefix bind 0 and no guest write refusal.
The private 2 GiB reservation was adopted. The x64 PE called the native
table 31 times including polls. Four rounds completed, zero denied.
All eight 24-byte files match this attempt, including callback 1107
and its single result (34). The first successful dedicated Wine table
on this Air still does not supply a Windows client interface.

The original unmodified Windows steam_api64.dll loaded at its expected
path. InitFlat returned 1 at stage 4, status 41, category 1 (cannot
determine Steam client install directory). Unload succeeded. This is
before connecting a Windows user. No fake PID or sign-in transfer.
Wine returned zero, both recorded termination codes were zero and the
provider reported five frees. The Linux wrapper returned diagnostic
125. No game launched. The title page reappeared. One Back tap repainted
Installed under the same startup, wave 2, ten pointer jobs and no
failed job. No account prompt or cloud conflict chooser. Only LastPlayed
changed in the manifest. The game and SDK still match. This is a return
after diagnostics only. Next distinguish runtime adapter discovery
from the native table and from the legacy Windows module on disk.
See `run83.dec18_b185_play` for exact hashes.

## Build 185 Steam completed the Ratatan update on Air

Same signed package and dependencies as dec18_b185_admission. Wave 2
at observer second 188. Wired native touches on the Ratatan tile and
Resume changed Update Paused to Updating. The client downloaded
426,514,224 bytes and staged 641,512,439. Steam verified, committed
and reported No Error, Fully Installed, build 27224151, StateFlags 4
at 06:39:24 in the guest log. Play returned to green. The manifest
changed as expected. game.exe and steam_api64.dll matched their
pre-update pins byte for byte. This resolves the observed write failure
with a separate cold maintenance mode. Out of Sync was a badge. No
save chooser, cloud overwrite, second sign-in or Play in maintenance.

After two idle checks the switch returned CoreDevice 10004. The next
Lab owner PID 81420 lacked retained arguments and had zero guest
entries, workers or Play. Activating it from SpringBoard confirmed
the missing argument screen. Only that idle shell was relaunched after
rechecking input and manifest. New PID 81445 reserved 2 GiB and the
wrapper and Linux SDK hashes matched the signed package. No attribution
of the launch error to Linux. Next use one genuine Play in protected
mode to measure the dedicated Wine table then the original SDK.
The prior update and cold switch are outside the Play cycle.
See `run83.dec18_b185_update` for exact hashes.

## Build 185 cold update admission on Air

Source 0f579d2fde113cb87989adc89e8c75c300980843 plus hashed inputs.
The disposable HybridLinuxMain.m includes TitleUpdateMode.inc immediately
after the arguments local in connectWindowScene. Before mounting, select
linux-steam-ratatan-update-only with retained frontend and private file
backing. No owned title control, reservation or optional thread exit trace
in this maintenance process. Normal Wine runs retain all three controls.
Both disposable host tests ran ARM64 probes with TEST_UPDATE_MODE set to
0 or 1 under ASan and UBSan. Both rejected prefix writes and a late mode
change. Only maintenance could create a game file. Moving it into the
prefix failed. Neither host check qualifies as an Air game run.

Wired Air 4 showed idle Steam Away. Lab 184 input was unchanged at six
pointer jobs and no Play. In-place install preserved the paused manifest
and nine prior files. PID 81225 failed before Linux. The screen was black,
health was absent and the log recorded native_log_refusal. LabFakeFSExitAudit
requires owned-title control when its optional trace is selected. The
first invocation requested that trace in the incompatible maintenance
mode. After rechecking the terminal owner and unchanged logs, the same
signed binary started with the three maintenance options only. PID 81242
reported the expected update-only marker and wave 1. On-device Linux
wrapper and SDK matched. No Play, Wine or save decision. Next verify
Steam's own update result and rehash the title before a separate
protected launch.
See `run83.dec18_b185_admission` for exact hashes.

## Build 184 Air stopped before Play at a Steam update

On the configured wired Air 4 the first upgrade stopped before install.
Idle Lab 183 PID 76144 exited after the normal termination signal, but
a new Lab owner appeared. Rechecked PID 80891 and its own startup and
health. No Linux workers, guest entries or input. Both screens showed
the missing retained-frontend argument. The system installed 184 in
place over the verified idle shell. The exact Ratatan manifest and nine
previous diagnostic files survived. The matched 184 startup identified
PID 80935. Wave 2 at 185 s, private 2 GiB hold, matching ELF and SDK.
Wired touches on Menu and Library reached Installed (1 of 40) and
the Ratatan page without new authentication.

The Ratatan page showed Update Failed and Resume, an announcement for
1.3.2 and separately Out of Sync. The Steam content log dated 06:15:46
reported the Ratatan install directory was not writable and the next
second reported staging not writable. The old manifest build 27015170
was still installed. StateFlags changed from 4 to 518, no download or
staging progress. TitleStorage.inc denies writes to the game tree even
before Play. This is consistent with the update failure, independent of
the cloud label. There was no Play submission, no Wine entry, no new
Windows SDK result and no game. Do not claim a native dispatcher result.

Next isolate Steam maintenance in a cold mode before mounting. Allow
official updates there while retaining the protected prefix. Refuse
Wine throughout that process. Recheck the installed manifest and file
hashes before returning to the protected Play process.
See `run83.dec18_b184_device` for exact hashes.

## Build 184 dedicated Wine dispatcher and original SDK check

Source 0f579d2fde113cb87989adc89e8c75c300980843 plus working inputs.
The old PID 74980 startup no longer matched the Lab owner. Its retained
health sequence 711 had one diagnostic Play and no game. The foreground
was SpringBoard. Ordinary activation left the same new owner 76144,
an idle 183 shell with no Linux workers, guest entries, input or Play.
The previous session's end has no determined cause.

The disposable Wine source reproduced the prior virtual.o ARM64 text
SHA-256 40b11bdc0e909d164a98b5bbb5001602f5b7794a41ac01d0845305df80ccacaf.
Only that archive member changed. The Lab PE uses the
[Wine module lookup](https://github.com/wine-mirror/wine/blob/master/libs/winecrt0/unix_lib.c)
with its own export name. The dedicated 64-bit branch requires an
active matching initial Wine pthread, generation, attempt token,
retained launch and title storage. Calls carry no pointers. Only four
ordinals can pump the fixed 24-byte records in the attempt directory.
The former independent Swift pump is absent. This isolates whether
the PE can drive all four rounds through the native Wine dispatcher.
The original game SDK initialization is a separate, classified follow-up
on that same Play. No Steam client module, registry changes or Windows
Steam installation. The control never starts game.exe.

Sanitizer checks against the actual Wine initial owner tested wrong
tokens and threads, premature or repeated calls, argument refusal,
removed storage or Play and changed directory permissions. The pinned
staging tool reproduced the two source copies. Eight existing file
controls and twelve waiter exits passed. The original ARM64 wrapper,
Linux SDK, PE ntdll, FEX module and prefix template are unchanged.
Build, pinned package, signature, original device profiles, certificate
and linked ARM64 text checks passed. No physical conclusion from signing.
See `run83.dec18_b184_package` for exact hashes.

## Air inventory of Linux Steam compatibility modules

The wired Air 4 running the 183 shell had two small files in the
Linux Steam legacycompat directory, 20 and 18 bytes. Their literal
relative targets were present in the same Steam installation. The
64-bit Windows PE had 26547864 bytes, the x86 PE 21554840. Both
exported CreateInterface, Steam_BGetCallback, Steam_FreeLastCallback
and Steam_GetAPICallResult. Files were checked privately, never loaded,
modified, or copied to a prefix by this inventory. This narrows the
prior absence finding to the Windows prefix and top-level bundled PE
directories. The original Linux package does contain the matching
architecture. No working Steam connection follows from the exports.

[Valve's staging code](https://github.com/ValveSoftware/Proton/blob/proton_11.0/proton#L1114-L1133)
considers legacycompat files and a runtime-specific client. The
[Wine initialization](https://github.com/ValveSoftware/wine/blob/proton_11.0/loader/wine.inf.in#L1396-L1409)
configures client paths. The [Steam helper](https://github.com/ValveSoftware/Proton/blob/proton_11.0/steam_helper/steam.c#L206-L220)
also invokes the adapter. The [native bridge](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L706-L726)
creates a pipe and connects to the running user. Source blob IDs,
respectively, 268d6e0039278633fc4aaee3c230643743203fcb,
33896d13ff9d7bc3525ccb6ef9aee376f4bbb2a8,
b81622dd61ffa17784413fa1d6918558516d9700 and
229c96bea75f952488fdf844b1114120bb0ea01c. Test discovery and actual
connection separately. Never advertise a fake running Windows client,
copy login state or treat an installation path as authorization.
See `run83.dec18_b184_modules` for exact hashes.

## Build 183 host comparison of an owned Wine module table

After the physical 183 check, the paired host control compiled the
same Madeira iOS fallback with a Lab-only branch disabled and enabled.
It used a synthetic module descriptor, native test buffers and injected
SDK fixtures with the actual Air transaction and guest round handlers.
No patch to the shipped selector, Wine module, Valve DLL or iPad app.
The untouched selector returned the generic table for the owned name.
An exact x64 Lab name in the test-only branch selected two typed
operations. The other 4094 slots were empty. The positive Metal case
and all previous Steam-name fallback cases stayed unchanged. A near
name, wrong Unix name and wow64 caller could not select the Lab table.

The submit and collect entries passed all four typed frames with
one borrowed completion. A missing or different owner, wrong AppID,
duplicate request, early read, replay and late call were distinguished
without exposing SDK pointers. Both sanitizer variants passed twice.
The test does not exercise a PE, guest addresses, real callback
delivery or Steam client discovery. The test supplies its own trusted
thread-to-transaction association. Next prove that association in
the actual Wine initial thread and a checked guest memory copy before
enabling any device module. A filename cannot confer ownership.
Keep the Linux session and original game files unchanged.
See `run83.dec17_b183_binder` for exact hashes.

## Build 183 Air Windows directed callback lifetime

Build 183 on the configured wired iPad13,1, iPadOS 27.2. Sources
and dependencies are in run83.dec17_b183_package. The previous Lab
showed the idle Steam screensaver. SIGTERM was accepted but 182 PID
74195 remained present with health sequence 366. After a fresh screen,
matching terminal, unchanged input, inactive Steam logs and another
owner check, SIGKILL stopped only that idle Lab. Installation in place
preserved the Ratatan manifest and the previous seven exchange files.
The first startup copy still named 182 PID 74934. Its origin is unclear.
It was rejected. The next read matched 183 PID 74980 and its live owner.
All readings below match that startup hash.

The second frontend wave was observed at 221 s. The installed ARM64
ELF and SDK hashes matched the package. The early reservation recorded
2147483648 bytes, status 0. The iPad showed the X cursor, Steam logo,
Big Picture, side menu, Library with 40 games and Installed with Ratatan.
Menu and title transitions took tens of seconds. Wired iphone-control
checked Lab foreground before each tap. No new login. The Lab JIT
control armed at six pointer jobs and zero Play. There was no terminal
file yet. One tap at (110,386) displayed Starting launch. Steam Cloud
showed Out of Sync without a chooser. No save choice was made.

The first read combined health sequence 74 (zero submissions) with an
already completed terminal. The checker rejected the inconsistent pair.
Without new input, health 77 recorded one Play for 2949320, stage 9,
init result 0 and the exact same terminal SHA-256. Prefix binding was 0,
guest write refusals 0. The single private attempt directory contained
the exact owned client and eight 24-byte messages. In order, Windows
opened the session, received event type 1107, requested the aggregate
result (46) and requested release plus a fresh original-client check.
Both endpoints returned AppID 2949320 at the session boundaries. The
release evidence is the matched fourth reply and pinned code path.
There was no independent SDK release counter on the device. All SDK
pointers and handles remained local to the original Linux Play thread.

Wine adopted the early hold once. Four provider frees, two zero
termination codes, no recorded stack overflow or access violation.
Terminal phase 7, status 0 and input resumed. Guest 399 reported wait
status 32000 (diagnostic 125). Ratatan details reappeared. Back at
(1128,797) returned to the Installed list. Health sequences 89 and 90
still showed the same frontend with one Play and ten pointer jobs,
no failed jobs. The prefix inventory contained 1831 entries and five
directories with at least the opening pair. The original game and
Windows SDK hashes remained unchanged. Only LastPlayed differed in the
reference manifest.

This controlled callback protocol does not supply a Windows Steam client
object to the original DLL. The SDK discovery failure and missing native
Wine table remain separate blockers. No game.exe ran. No game frames,
game input or game exit. Zero qualifying cycles. Preserve the live Lab.
Do not repeat the same aggregate test. Next test the boundary between
a real Windows PE caller and a dedicated native Wine call table under
a Lab-only module name. Require a typed response and clean refusal
without a matching owner before considering game-facing integration.
[Valve's adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L362-L369)
requires translated interfaces. No second login or replacement client.
See `run83.dec17_b183_device` for exact hashes.

## Build 183 Windows requests event consumption and release

Source 0f579d2fde113cb87989adc89e8c75c300980843 plus the hashed working
inputs below. Build 182 still owned the selected Air at sequence 282.
The same guest, ten pointer jobs and one Play remained. The previous
Linux SDK loop obtained the aggregate payload and freed the callback
before Windows read a single reply. That did not exercise a Windows
request for a payload or release.

The Build 183 owned x64 caller now opens the original scope, requests
one aggregate completion, consumes its typed result separately and
asks for release on close. The Linux owner borrows only the matched
703 completion for 1107 with the expected size and full call ID.
It releases unrelated events immediately and keeps the matched
event until close or early termination. The wrapper cleans up on EOF,
timeout, failed write and malformed input before SDK shutdown. No
handles, account data or native pointers cross the boundary. This is
a narrow test of [manual dispatch](https://partner.steamgames.com/doc/sdk/api).
It does not implement the game's [Windows factory and callbacks](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L452-L539).

Six sanitizer executables covered earlier checks and the four-message
control. All seven disposable fakefs upgrade checks passed. Eight
POSIX end-to-end cases and twelve exits from the extracted wait loop
passed again with the repository inputs. The latter forced EOF,
deadline, short frame, failed read, replay and failed reply at two
points. All released the one matching event exactly once, plus the
unrelated event. These used test inputs on the host. Package, original
profiles, certificate, linked ARM64 text, unchanged Wine and SDK
resources and deep signature checks passed. The first verification
attempt looked for Info.plist relative to the private verifier copy.
The identical script in the repository resolved its scene manifest
and passed the original checks before signing. No game qualification.
See `run83.dec17_b183_package` for exact hashes.

## Build 182 retained frontend after the callback check

The Air remained on the original Build 182 launch after the callback
test. Two reads about 400 seconds apart saw health sequence 105 to 145
and frame calls 207 to 298. Both reported one submission, ten pointer
jobs with no failures and the same wave 2 frontend. No further input.
The later owner audit was empty. This extends the observation window
after diagnostic exit only. No game has run in this attempt.

[Valve's PE factory](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L362-L369)
wraps the native result as a Windows interface. Its
[native component](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L680-L729)
uses an Apple dylib or a Linux ELF depending on the build platform.
All seven relevant exports were checked on the Linux side in this
control. The original SDK thread alone handled callbacks. No Windows
factory or Windows callback queue is bound to it. The host selector
test in dec17_b182_unixlib also rules out relying on the generic
64-bit fallback. The next useful test needs a paired Wine adapter
with typed Windows method dispatch and a callback consumed and freed
by a Windows caller, keeping SDK handles and ownership inside Linux.
Keep the idle Steam frontend available. Do not repeat this Play for
the same aggregate result.
See `run83.dec17_b182_retained` for exact hashes.

## Build 182 host check of the Wine client adapter boundary

Build 182 remains live. No device input or new Play for this check.
The earlier Build 176 Windows SDK control returned category 1 during
InitFlat, unable to determine the Steam client install directory.
The current 1796-entry title prefix inventory and top-level bundled
PE directories contain no steamclient-named file. No client dispatch
table named for Steam appeared among the Unix call symbols in the
signed app or linked ntdll archive. Both contain the generic fallback
and DXMT's named winemetal table. These are inventory observations.

A separate host test compiled Madeira's current by-module iOS
selection branch, table initializer and binder with ASan and UBSan.
It supplies module names and distinct addresses for unrelated libraries
after a hypothetical STATUS_DLL_NOT_FOUND from Unix loading. The
winemetal positive control selected the dedicated table. With
steamclient64.dll, steamclient.dll, lsteamclient.dll or an explicit
lsteamclient.so lookup name, 64-bit table selection returned success.
Every one of 4096 slots in each selected table returned
STATUS_NOT_SUPPORTED and left the output sentinel intact. The wow64
control refused the binding. No on-device SDK load was attempted here.

This distinguishes two failures. Client discovery already failed
on 176. Even if a PE adapter were found, a successful table bind
alone could not supply its native calls in the tested fallback.
[Valve's Windows adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L51-L83)
initializes this Wine interface and dispatches through it.
A PE-only copy would leave the native side unresolved. Next check
a supported paired adapter's actual method and callback interfaces
against the guest-owned Linux SDK lifetime. Keep the game disabled
until both discovery and native dispatch are demonstrated. No substitute
Steam client, login transfer or change to Wine selection was made.
See `run83.dec17_b182_unixlib` for exact hashes.

## Build 182 Air one Play and three matched Windows exchanges

The CLI upgraded the idle 181 shell in place on the configured wired
Air 4, iPadOS 27.2. The manifest matched byte for byte across install.
PID 74195 retained the startup hash throughout. Before Linux the shared
hold recorded 2147483648 bytes and status 0. The 198 s sample reached
wave 2. The installed ARM64 wrapper and Linux SDK matched the signed
package. See run83.dec17_b182_package for sources and dependencies.

Foreground-checked iphone-control input reached Big Picture, Menu,
Library (40), Installed (1) and Ratatan. Transitions sometimes took
tens of seconds. Enabled the opt-in JIT diagnostic and read the armed
state with six pointer jobs, prefix status 0 and no Play. One Play
at (110,386) showed Starting launch, then the diagnostic notice.
There was no second login, Steam exit or save selection. Steam showed
Out of Sync without a conflict chooser.

The first USB pull of the terminal receipt exceeded 14 s. Switched to
a bounded CoreDevice read of the same attempt without launching again.
One launch capture, SDK stage 9 with init 0, prefix binding 0, zero
guest write refusals and one matched terminal. The exact x64 control
and six 24-byte messages were present in the same private attempt
directory. Generation 1 carried three ordered requests. Open and close
both returned 2949320, with a Linux Steamworks asynchronous player count
of 73 between them. See [the aggregate call](https://partner.steamgames.com/doc/api/ISteamUserStats#GetNumberOfCurrentPlayers).
The checked SDK library, user and pipe stayed local to the original
Linux Play. The same exchange worked after dispatch, which rules out
a first-message lifetime limit in this control. It does not test delivery
of a callback through the Windows SDK.

Wine adopted the early hold once, released four provider allocations,
and logged two zero termination codes without an access violation or
stack overflow. The terminal reported phase 7, status 0 and resumed
input. Guest 399 returned wait status 32000, diagnostic exit 125.
The title page reappeared. Back at (1128,795) restored the Installed
list. At health sequences 105 and 106 the same frontend was live on
wave 2, one Play, ten pointer jobs, zero failed jobs. Prefix listing
had 1796 entries with four directories containing the opening pair.
Only LastPlayed differed from the reference manifest. Game and Windows
SDK hashes were unchanged.

The executable was the owned x64 test. No game.exe, game rendering,
game input or game exit. Zero qualifying cycles. Preserve this live
session. Next establish the game-facing boundary from the unmodified
Windows SDK to a supported Wine-side client adapter, including native
factory dispatch, callback delivery and release. The existing transport
returns three typed results and exposes no Windows SteamClient objects.
See `run83.dec17_b182_device` for exact hashes.

## Build 182 keeps one Linux Play across three Windows requests

Build 182 starts at 0f579d2fde113cb87989adc89e8c75c300980843
plus working inputs. At session resumption the last 181 receipt (PID
70280, sequence 776) was stale. CoreDevice identified another owner.
Activating the same isolated shell produced PID 71509, no startup
arguments, zero guest workers and no Play. The white page explicitly
reported the missing retained-frontend argument. This is separate
from the earlier successful diagnostic. The reason for the PID change
is undetermined.

The original SDK query used a single message and consumed the AppID.
The opt-in IDECK_LAB_PLAY_ROUNDS test retains that single SDK admission
and uses the same descriptor for exactly three ordered exchanges.
The owned x64 caller requests the versioned client views, an aggregate
[Steamworks call](https://partner.steamgames.com/doc/api/ISteamUserStats#GetNumberOfCurrentPlayers)
and revalidation before close. The original Linux Play thread pumps
[manual dispatch](https://partner.steamgames.com/doc/sdk/api), matches
the full call ID, event type 1107 and payload length and frees each
borrowed event. It compares its local user and pipe across the call.
Only a checked app ID, aggregate count or failure code can cross.
No handles or account data are serialized. The last reply releases
the local tracking state. The wrapper still owns SDK shutdown when
the original transaction ends. There is no additional Steam client.

Six sanitizer builds covered the legacy controls and the new guest
and native transports. Checks included wrong AppID, stale generation,
changed user, callback timeout, mismatched type, failed result, early
close, a foreign descriptor and stale and duplicate replies. An
unrelated callback sharing only the low call-ID bits was consumed
and released before the matching completion. The 9624-byte new
wrapper exceeds the old 8192-byte inspection limit. The new bound
is 12288 with hash checks unchanged. All seven disposable fakefs
checks passed including upgrade from 181 and downgrade refusal.
A separate POSIX harness exercised the actual owned Windows control
source with host-only file calls and injected callback fixtures.
Eight scenarios included a successful exchange, bad callback type,
timeout, changed user, lost descriptor, changed subscription, existing
temporary file and truncated reply. Re-running the standalone test
produced identical statuses and file hashes. This did not run the PE
or any real Steam client. The Lab retains the same private backing
and tagged Wine reservation.
The signing tool completed a local deep verification, then the
separate receipt collector exceeded its 30 s read deadline. Used
the same app bytes with longer verification deadlines. Both certificate
checks, entitlements, device profiles, whole-app deep strict verification
and ARM64 linked text comparison passed without signing again.
The original game DLL is outside this control. Success does not
establish Windows client discovery, rendering or a game exit.
See `run83.dec17_b182_package` for exact hashes.

## Run83 follow-up — Ready signed Build 141 and confirm fresh Air display

Build 141's sealed disk copy passed full strict signing verification
using a 120-second budget. Use the exact Air after its USB connection
is refreshed. A paired roster and AXe doctor did not imply usable
display access. Apple direct capture exposed RSD 0xE8000003. Read the
fresh screen, game receipt, and exact Lab owner before acting on the
authorized obsolete Lab. The signed watch payload was independently
validated through successive colored and white root samples.
No full qualification cycle was added. See
`run83.dec14_air141_strict_admission_and_rsd_boundary`.

## Run83 follow-up — Compare Xvfb root pixels and the native Steam display

The same Air 4 Build 139 is white even with live Steam JavaScript log
activity. One F1 attempt produced the two local RFB writes with no
new displayed frame. Keep the original Ratatan capture. The new v3
optional X11 observer passed the real ARM64 host colored/white
controls. Its candidate and signing status are in the evidence.
When a fresh Air observation and a verified exact profile permit an
idle Lab upgrade, correlate the X11 center count with AXe captures
and native viewer counts as the white screen occurs. If root pixels
are already white, pursue the focused guest window and CEF
presentation. If Xvfb is colored while the native input is white,
check the RFB capture/decoding path using the matched frames.
A new playable Linux Steam scene alone does not resolve the genuine
Steamworks handoff to embedded Wine. See
`run83.dec13_air139_white_live_client_and_x11_root_center`.

## Run83 follow-up — AXe reads and taps again while Steam remains white

Use the verified official AXe 2.3.0 for the exact Air, starting with its
read-only doctor and a fresh physical screen. An AXe host service recovery
restored screenshot, native accessibility and reversible native taps.
Avoid interrupting unrelated device clients and do not treat doctor alone
as proof that the display is usable. The same Build 139 Lab produced a
new decoded frame and completed presentation after one full refresh, but
the byte-identical white screenshots kept Ratatan Play unreachable.
Preserve the original capture. Recheck the live guest UI and runtime
admission before any fresh single-Play cycle. See
`run83.dec13_air139_axe23_recovery_and_full_frame_white`.

## Run83 follow-up — Read a single real Play through the durable SDK receipt

Host validation of the sealed Build 140 ARM64 compatibility wrapper now
distinguishes SDK load failure from SDK loaded/client absent in health
after the append log is full. Build 139's original Ratatan attempt was
still present on the selected Air and AXe delivered no fresh frame. Keep
that active Lab. After a fresh screen and receipt confirm an idle or
terminal Lab and signing/profile are reverified, the next device test
is one original Steam Play on Build 140 and its sequence-matched SDK
and file-policy readback. Qualification still requires the live
authorized Linux Steamworks route into embedded Wine, real game stability
and return. See `run83.dec13_air140_capped_sdk_path_host_and_live_air139`.

## Run83 follow-up — Preserve the captured original Play and expose diagnostic refusal

Build 139's observed Ratatan Play reached the iDeck tool on Air from
the original Linux Steam Play flow. The shared game check passed
and the diagnostic bridge returned 125. The game was never executed.
The newer candidate surfaces that outcome in the Lab and keeps the
attempt-bound Linux SDK observation in native health even after log
saturation. Use the ordinary USB app file channel for scoped receipts
when CoreDevice's container service fails.

The remaining blocker is the Windows Steamworks client/session dispatcher
that binds embedded Madeira Wine to the same live authorized Linux Steam
client. Read the preserved Lab before any new test. After a candidate
upgrade with an idle Lab and a fresh screen, correlate a single Play and its
SDK result by sequence. A captured request is insufficient for game start
or stability. See
`run83.dec13_air139_manual_ratatan_play_diagnostic_return`.

## Run83 follow-up — Recover the AXe connection to the running Build 139

The user's developer trust action cleared the launch gate. Build 139
started via CoreDevice, Steam updated and restarted within that same Lab,
and AXe showed the Steam startup animation. CoreDevice readback then hit
an RSD allocation failure and AXe details stopped returning a frame.
Recheck the paired Air over USB and inspect an actual current screenshot
and exact Build 139 process. Keep any running Lab session.

Navigate a current real Library frame with AXe, observe Ratatan's page,
then issue one Play and inspect its matching native policy and output.
Full physical qualification remains zero. See
`run83.dec13_air139_post_trust_ratatan_axe`.

## Run83 follow-up — Resume the installed Build 139 after iPad developer trust

Build 139 is signed and installed on Air with the original team. Both
renewed development profiles cover the exact Air and expire December 20.
The Ratatan installation manifest is unchanged. AXe observed Untrusted
Developer after CoreDevice refused launch. The user must complete the
developer trust or verification prompt on Air before runtime testing.

After the user's confirmation, read the fresh screen and exact Lab
process list. If idle, launch the existing Build 139 into the retained
Linux frontend and correlate its startup and health receipts with the
process. Then use AXe on a current Steam frame to test one Ratatan Play
and inspect its matching game policy and output. See
`run83.dec13_air139_xcode_apple_events_renewal_install_trust`.

## Run83 follow-up — Restore the original Personal Team's Xcode authorization

The same-team command-line renewal targeting the exact Air 4 reported
No Accounts and missing development profiles for both Build 139 targets.
Use the original Personal Team in Xcode's Apple Accounts settings to
restore signing access. When refreshed profiles are present, verify
both against the existing team, certificate and exact Air 4 before
signing the staged Build 139. The Air was on its Home Screen, with
Build 138 installed and the Ratatan manifest unchanged. Refresh these
device observations before upgrading. See
`run83.dec12_air139_provisioning_exact_destination_retry`.

## Run83 follow-up — Restore signing for the rebuilt Air candidate

Build 139 is compiled and private. Renew the development profiles for
`com.kuschqin.ideck.freshtest` and
`com.kuschqin.ideck.freshtest.JITHelper` on the existing team. Use fresh
profiles that cover this Air and the same development certificate. The
terminal's automatic refresh reported No Accounts, and both prior
profiles are expired. Sign the existing verified unsigned candidate
when the renewed profiles are available.

Recheck live device ownership and the screen via AXe, then upgrade
the idle Lab in place and compare the Ratatan manifest. Launch the
retained Linux frontend and pair a fresh screenshot and health reading
before a single Play. Check whether the real client presents a cloud
prompt or invokes the compatibility tool. If Steam presents an explicit
Ratatan save conflict, the user's authorization covers choosing the
local save. The earlier Play owner's live-sampled health had no policy
submission, and its text log was capped. See
`run83.dec12_air139_current_rebuild_and_axe`.

## Run83 follow-up — Check Air readback after the wired connection changed

The wired Air connection timestamp advanced. AXe details and the
same-device Lab receipt and lock-state reads still failed. Preserve the
session and use a current physical screen observation to determine
whether Play advanced. If an explicit Ratatan cloud conflict is present,
use the local save per the user's authorization. See `run83.dec11_air_new_wired_epoch_readback_timeout`.

## Run83 follow-up — Verify the wrapper migration and real Big Picture input on Air

Build 138 replaced the positively identified terminal Build 137 in place.
The Ratatan installation manifest hash agreed before and after. The
device-read wrapper and public SDK matched the signed package. The old
startup refusal did not recur. Steam's updater verified its files, exited
with 42 and opened a second retained Linux wave in the same Lab process.
The second wave rendered genuine Big Picture and reused the existing
Steam session. Lab menu input visibly opened the Steam sidebar, then
Down and Enter opened Library with Ratatan under Installed. A first
desktop-library shortcut had moved the pointer without opening Library.

The Ratatan detail page showed Play and Steam Cloud Out of Sync. AXe
rejected simulator-specific process options before dispatching a tap.
The single subsequent bounded Play notification timed out after 25
seconds. AXe's post-attempt screen read failed at CoreDevice details,
and a later native-log read through the wired tunnel also exited 2.
Delivery of Play and any subsequent Steam prompt remain unverified.
The session was left available. Recover its current screen and matching
logs before considering another Play. Treat an actual cloud save choice
as user-controlled. Game execution and return qualification remain 0 of 2.
See `run83.dec07_air138_legacy_tool_retest`.

## Run83 follow-up — Upgrade Air to Build 137 and reproduce the legacy installer refusal

Build 137 is installed on Air 4. Both the screen and matched native receipt
show startup error `-17`; Ratatan's manifest is intact. The Air still has
a known 3,152-byte diagnostic wrapper. Its guarded migration passed 31
host checks after adding its exact pin. The next iPad test is retained
startup in the updated Lab against the same root. Original Play, licensed
game execution and return remain unverified. See `run83.dec07_air137_legacy_tool_startup_and_host_fix`.

## Run83 follow-up — Read the selected Air with Xcode 27.2

The paired Air 4 is readable under Xcode 27.2. The inventory, live PID,
dependency receipt and AXe screen agree on terminal Build 130. Recheck
the signed Build 137 profile, current owner and manifest before upgrading
in place. Validate the retained Linux Steam UI before attempting the
original-Play diagnostic. Full physical qualification remains 0 of 2.
See `run83.dec07_air_xcode_27_2_receipt_owner_and_screen`.

## Run83 follow-up — Isolate the native Steam library format and Air owner gates

The Mac loader refused both exact Steam ARM64 ELF inputs as invalid
Mach-O slices, and the system library control passed. The native
Windows Steamworks link to the already-authorized Linux client
remains unverified. CoreDevice timed out reading the exact Lab after
acquiring the tunnel on the new wired epoch. Build 137 is still
uninstalled. Obtain the official alternate Xcode locally for the
existing per-command comparison. Continue to require current owner,
terminal receipt and screen before mutation. See
`run83.dec05_air137_darwin_elf_format_and_physical_owner_gate`.

## Run83 follow-up — Verify pre-Wine server cleanup before reopening input

The owned fixture can now recover its Linux Steam input after the
matching pre-Wine server has joined with zero main return. The original
wave must be live and the result timely. Six host controls and both
iOS typechecks passed. Build 137 is unchanged and uninstalled. The
game-facing Steamworks path and full physical return remain pending.
See `run83.dec05_retained_unclaimed_wineserver_join_bound_to_attempt`.

## Run83 follow-up — Keep Steam input held while an unclaimed wineserver stops

The startup-failure route now holds the original Steam input lease when
unclaimed wineserver cleanup is pending or the original Linux wave is
gone. Twelve host comparisons reproduced the old premature release and
verified the new guard and ordinary release cases. The iOS source set
typechecked. A separate attempt-bound cleanup receipt is still needed
for automatic resumption after that failure. Signed Build 137 and the Air
were untouched. See `run83.dec05_retained_wine_unclaimed_server_preserves_input_owner`.

## Run83 follow-up — Exercise the signed Play probe on the real shared-library route

The exact signed Build 137 probe reported on the same capture sequence
through the host's real physical-library route. The Windows path and
argument boundaries matched. A symlink was refused and produced no
matching SDK observation. Neither fixture executed a game. The exact
Air gained a new wired epoch but its process service failed RSD
allocation again. Build 137 is still uninstalled. See
`run83.dec05_air137_signed_probe_on_host_shared_library`.

## Run83 follow-up — Build and sign the capture-aware Play observer

Build 137 is privately built, linked with native capture, and signed
with both existing Air profiles. The checked package includes the
original-Play receipt and ordinary Linux Steam runtime. AXe still
failed at CoreDevice details before returning a screen. Build 137 is
uninstalled. Require the active owner, terminal receipt and foreground
before an upgrade. No game or return was verified. See
`run83.dec05_air137_signed_capture_aware_play_observer`.

## Run83 follow-up — Require a capture-enabled runtime for Play observations

The revised probe is pinned in the installer and package builder. The
Build 136 runtime reference has native capture disabled. The next
private iOS candidate needs the capture-enabled retained frontend and
matching LabBridge. Twenty-nine installer and four resource controls
passed. No new app was built, signed, installed or run.
See `run83.dec05_play_observation_resource_pin_and_capture_requirement`.

## Run83 follow-up — Keep the Play SDK observation with the original request

The opt-in ARM64 probe now records its observation through the same
Play descriptor and private native log. Seven host cases passed,
including rejected misbound and late frames. Ordinary ELF and exit
125 are unchanged. Exact revised package/installer pins and physical
original Play are pending. Build 136 is unchanged. AXe still returned
no screen from the selected Air. See
`run83.dec05_play_sdk_observation_bound_to_original_descriptor`.

## Run83 follow-up — Wake the waiting wrapper when the native terminal changes

The host bridge now wakes the original awaiting descriptor with `ppoll`.
Five real host controls passed and a separate ARM64 guest task finished
while the wrapper waited. The ordinary executable stayed byte-identical
and the iOS host-only guard remains intact. Signed Build 136 is unchanged.
Air readback and the actual licensed game remain pending. See `run83.dec05_host_terminal_ppoll_preserves_guest_progress`.

## Run83 follow-up — Separate the scoped Air file failure from an alternate Xcode test

The direct Lab terminal-file copy also failed allocating RSD with
`0xE8000003`. The anonymous Apple download listing requires account sign-in
and no alternate copy was found locally. A private comparator is prepared
for verified Xcode 27.2 with per-command selection. It has only rejected
the existing 27.0 build as the alternate. Keep Build 136 uninstalled until
the owner, terminal receipt and screen agree. See `run83.dec05_air136_scoped_file_rsd_and_alternate_xcode_boundary`.

## Run83 follow-up — Release a known failed terminal without waiting for a timeout

The host-only terminal bridge returns EIO once the matching native join
is known to have no Linux-representable result. Pending waits, claim
ownership and the ordinary exit code are preserved. The five real
LinuxRunner/pthread host controls passed. The iOS SDK candidate is
unchanged, and physical licensed Play remains unverified. See `run83.dec05_terminal_failure_distinct_from_pending`.

## Run83 follow-up — Check the Air process service independently of app inventory

The wired Air acquired a tunnel, then its independent process request
failed RSD allocation with `0xE8000003`. No Lab owner was recovered. The
signed Build 136 hash and both existing Air profile authorizations still
match. Keep the installed session intact until process and foreground
readback recover. See `run83.dec05_air136_independent_process_service_rsd_refusal`.

## Run83 follow-up — Compare the Steamworks.NET initializer with the flat SDK probe

The exact public SDK exposes the flat and versioned initializer paths.
The companion Steamworks.NET reference sends 23 versions before its
managed context and callbacks. In one signed-out host wave both paths
reported the missing AppID with the client live and returned code 2 after
shutdown. One pre-start presence flag reported running even though
initialization failed. The licensed Windows context and on-Air Play remain open.
Build 136 is unchanged. See `run83.dec05_managed_steamworks_versioned_initializer_vs_flat`.

## Run83 follow-up — Isolate the Air device service failure before deploying Build 136

The exact Air is still visible by USB with a compatible, usable DDI.
CoreDevice obtained the tunnel and then timed out reading lock state.
One direct details query returned metadata, but app inventory still
failed, and AXe's independent details query failed before capture.
Keep the signed Build 136 uninstalled until current Lab and screen can
be read together. See `run83.dec05_air136_usable_ddi_and_intermittent_coredevice_reads`.

## Run83 follow-up — Build and sign the exact original-Play SDK candidate

Private Build 136 is signed and deep-strict verified for the selected Air.
The exact tool and SDK and the existing `sdkarm64` alias are in its final
resources and adapters. It remains uninstalled because fresh CoreDevice
inventory failed before establishing the current Lab owner. Confirm the
current session and screen before one authenticated Play test. See `run83.dec05_air136_signed_original_play_sdk_candidate`.

## Run83 follow-up — Stage the Play probe through the existing managed tool installer

The ordinary Lab startup now accepts the opt-in tool and SDK as an exact
private pair. The real VFS suite passed 31 cases, including restoration of
the ordinary executable. The iOS sources typechecked and the resource
verifier admitted only the expected ordinary and opt-in layouts. Rebuild
the runtime adapters and envelope before signing an Air candidate. The
original authenticated Play and Windows game/return remain open. See `run83.dec05_guarded_play_probe_install_and_ios_wiring`.

## Run83 follow-up — Load Ratatan’s exact public SDK from the Play tool

The exact public SDK loads from the opt-in wrapper in a cold host root
and reports no client. The no-file control fails at load. Both retain
one submission and exit 125. Build 135's existing managed-tool digest
guard needs a specific supported staging path for this diagnostic. A
fresh wired epoch still did not restore Air app inventory. See `run83.dec05_exact_public_sdk_cold_load_in_play_wrapper`.

## Run83 follow-up — Observe the Steam SDK context at the original Play boundary

The opt-in observer is attached to the compatibility tool's original
launch environment. The normal ELF is byte-identical and the two variants
passed 14 host bridge cases with the same request counts and status codes.
The observer has not run on Air or with a genuine Play. Confirm Lab owner
and screen before staging it. Verify the licensed Windows SDK boundary
against the same retained Linux session. See `run83.dec05_observe_inherited_steam_sdk_in_play_wrapper`.

## Run83 follow-up — Test Ratatan’s matching public ARM64 Steamworks SDK

Steamworks.NET provides the ARM64 Linux game SDK paired with the exact
Ratatan Windows SDK. The existing Lab alias moved the public API from
client-library discovery to the expected missing-AppID refusal in the same
signed-out Linux Steam lifetime. No AppID or accessor was used. The
Air service still refuses RSD allocation; Build 135 remains signed and
uninstalled. Use the genuine Play to validate the game context and a
supported embedded Wine SDK route. See `run83.dec05_matching_steamworks_arm64_sdk_init_and_alias`.

## Run83 follow-up — Distinguish a known Networking Messages version from a live lookup

The exact ARM64 Steam library recognizes `SteamNetworkingMessages002`
offline, despite the absent generic object on the separate signed-out live
pipe. Verify the official game-context accessor under the original Play.
See `run83.dec05_networking_messages002_registered_without_client_pipe`.

## Run83 follow-up — Resolve Ratatan’s Steamworks interface candidates on one live pipe

The matched signed-out ARM64 Steam factory returned 19 of 20 generic
interface objects selected from actual Ratatan literals. All 17 typed
lookups returned objects. `SteamNetworkingMessages002` still needs a
lookup-path and session discriminator. The Windows initialization and
original licensed Play remain unverified. Air returned read-only DDI
metadata, then rejected app inventory while allocating RSD. Confirm
current Lab ownership, terminal receipt and foreground before changing
device state. See `run83.dec05_ratatan_typed_and_generic_interfaces_live_arm64`.

## Run83 follow-up — Sign the tested callback resource for the selected Air

The exact host-verified callback ELF is in signed Build 135, a resource-only
copy of Build 134. Main and helper code and signing rights matched. The
selected Air remained visible via USB, but its existing RFB port refused
the banner-only probe after CoreDevice inventory failed. Confirm the current
Lab owner, terminal receipt and screen before an in-place upgrade. The
Windows SDK's flat initializer was confirmed as an export. The game-side
versioned Steamworks path into the original licensed Linux Play is open.
See `run83.dec05_air135_utils011_signed_resource_and_init_contract`.

## Run83 follow-up — Use the versioned Steamworks result method in the Lab callback probe

The genuine Linux client returned an owned async result through
`SteamUtils011`. The updated opt-in probe passed the real Lab descriptor,
current Swift staging and Windows-layout host checks. Build 134 remains
the previously signed candidate. Air owner, fresh terminal receipt and
AXe screen are still unavailable. The original Play still needs supported
Windows Steamworks initialization in the legitimate Linux session.
See `run83.dec05_steam_utils011_live_lab_owned_callback`.

## Run83 follow-up — Check the game’s newer Steam Apps factory against the live ARM64 client

In the matched signed-out ARM64 host probe, the Linux client returned an Apps009 object alongside Apps008. The original Play,
embedded Wine game-side authorization and game/return evidence remain open.
See `run83.dec05_steam_apps009_factory_with_legacy_control`.

## Run83 follow-up — Check Air service recovery

Air re-enumerated on USB. AXe still stopped at CoreDevice device details
and the read-only Lab container copy failed allocating RSD. Build 134
passed deep-strict re-verification. Build 130 is the last verified install.
Confirm the current owner, terminal receipt and screen before upgrading.
See `run83.dec05_air_reconnect_coredevice_rsd`.

## Run83 follow-up — Upgrade the exact app-owned Steam tool before guest startup

The new Lab package now upgrades only the exact existing tool
binary, preserving the managed Steam tool identity and VDF files.
All 21 host fakefs checks passed. Build 134 packages the tested
AppID check and wineserver exit gate. It passed CLI deep-strict signing with the existing Air profile pair and preserved the main and helper text and package resources.
Recover the selected Air's current owner, terminal receipt and
screen before any in-place upgrade. See `run83.dec05_managed_compat_tool_upgrade_build134`.

## Run83 follow-up — Keep the Steam launch AppID consistent

The host ran both wrappers through the real ARM64 interpreter and
native bridge. Conflicting AppID aliases now exit 126 before the
bridge receives any request. Normal single-field and matching aliases
still produce the diagnostic 125. Build 133 remains the earlier signed
candidate. Verify the real environment during an authorized physical
Play and prove the supported Steamworks session binding before native
game execution. See `run83.dec05_compat_appid_pair_consistency`.

## Run83 follow-up — Observe Steam Apps on the original live Linux client

The genuine Linux client supplied Apps 008 to the ARM64 control while
signed out. Ratatan subscription returned false. The before and fresh
post-shutdown controls had no pipe. Authenticate only through the real
Linux Steam GUI when a physical test is admitted. A supported game-side
Steamworks session under that exact original Play remains the launch
discriminator. Air's wired epoch was unchanged. See `run83.dec05_steam_apps_signed_out_session_boundary`.

## Run83 follow-up — Require wineserver exit before returning Steam input

The retained fixture now waits for the matched native child/initial join
and successful zero-result wineserver join before releasing Steam input.
The real host pthread adapters and iOS Swift typecheck passed. Air’s
connection epoch did not change and its current owner remains unread.
The signed Build 133 is the earlier baseline. Real renderer teardown,
licensed Play and interactive return remain open. See `run83.dec05_retained_input_requires_server_join`.

## Run83 follow-up — Verify the Air signing for Build 133

Build 133 is now CLI-signed and strictly verified using the same
matching Air profiles as Build 132. The current device app inventory
failed again. Recover the on-Air Build 130 state and inspect the fresh
screen before admitting 133 in place. No new physical run was observed.
See `run83.dec05_retained_input_owner_signed133`.

## Run83 follow-up — Hold Linux Steam input across the owned Wine fixture

The Mac loopback peer saw pointer release in FIFO order, frame
delivery during the hold and restored input on the original socket.
Wrong and stale owners were refused. The owned Wine diagnostic
restores it only after a matching join or a pre-launch refusal.
The private Build 133 passed iOS packaging and remains unsigned and uninstalled.
Air still enumerated as wired and paired; app inventory failed.
First recover Build 130's receipts, then validate the live guest wave,
actual joined fixture and restored Linux input on the selected Air.
Licensed Play and real renderer return remain open. See `run83.dec05_retained_steam_input_owner`.

## Run83 follow-up — Hold the native claim after the guest closes

The host bridge now holds a claimed request until its exact native
generation is terminal, even if the original Linux wrapper closes.
Two real ARM64 wrapper runs blocked a duplicate while the first
native fixture was live and then delivered only the later owner's
own result. The iOS default stays diagnostic. CoreDevice inventory
still timed out on the paired Air. Read the Build 130 terminal
receipt before considering the signed Build 132 candidate.
See `run83.dec05_claimed_native_terminal_lifetime`.

## Run83 follow-up — Verify and stage the exact Debian dependency for offline use

The normal Build 130 dependency command passed from the pinned
image on Mac. A separate fresh guest verified the fixed Debian
archive, installed it with downloads disabled and passed the real
Steam SDK ldd check. Tampering was refused and a repeated use
succeeded. Build 132 passed iOS packaging. Its disposable copy passed strict CLI signing.
Air's last verified installation is Build 130. CoreDevice and AXe
readback still need the physical USB link to recover. Read the
existing terminal receipt before any upgrade. If admitted, use
`linux-steam-owned-http-offline-dependency` with the existing owned
prepare arguments and verify the preparation pin before starting
live Steam and the embedded Wine control. See
`run83.dec05_offline_owned_libnm_host_and_candidate`.

## Run83 follow-up — Package the native dependency-log diagnostic

Unsigned Build 131 passed iOS packaging with the same pinned root
and owned ELF and PE fixtures. It links the verified native VFS
dependency-log adapter. Build 130 is still installed on Air with
the terminal dependency exit. The next device attempt depends on
readable CoreDevice receipts and a fresh match on that terminal
owner. Packaging evidence is in `run83.dec05_ios_dependency_log_build131`.

The paired wired connection reported a fresh epoch. The import and
dependency-log reads then returned a CoreDevice RSD allocation
refusal with mobiledevice code 0xE8000003. A physical USB reconnection
is the next bounded transport recovery action. Keep the terminal
Build 130 session until the exact device and its receipts are readable.

## Run83 follow-up — Seal the root archive with an APFS clone

Build 130 passed iOS packaging. The disposable candidate passed strict CLI
signing. CoreDevice verified the in-place Air upgrade and unchanged Ratatan
manifest, and launched private dependency preparation. The Linux dependency
lifetime reached guest exit status 512 (exit code 2). CoreDevice then timed
out on lock-state and file reads, including a previously readable manifest
and the alternate pinned hardware identifier. The root import detail and
guest shell output are still unread.
The clone remains hash-verified and preserves the original input
archive. Verify the resulting isolated root before exercising the
live Linux and embedded Wine control. Licensed game execution and
return still require physical proof. See `run83.dec05_rootfs_clone_seal`.

## Run83 follow-up — Air Build 129 signed, upgraded in place and entered the isolated diagnostic path

CoreDevice installed Build 129 over the verified terminal Lab and the
Ratatan manifest hash matched. The isolated Debian dependency preparation was admitted by CoreDevice. The same foreground process then reported archive import error 28 (ENOSPC), before starting the guest. The pinned input archive was still present. An independent attempt to copy the import receipt found no file.
Keep one observer on the current test lifetime and bind the Linux wave,
Windows child exit and native join before drawing a coexistence
conclusion. Licensed Play and return still require physical proof.
See `run83.dec05_air129_signed_in_place_owned_wine`.

## Run83 follow-up — Wire the retained Linux probe to the embedded owned Wine fixture

Build 129 passed iOS packaging. CLI signing was running at this checkpoint. Readback before signing still showed the terminal Build 123 on Air.
The explicit Lab control uses original-wave admission, exact owned PE
bytes, ordinary JIT and the embedded Wine thread, then binds an actual
child exit to the native join if both are observed. Recheck the receipts
on Air and complete the isolated dependency lifetime before the live
coexistence test. Licensed Steam Play and return remain unverified.
See `run83.dec05_owned_http_to_embedded_wine`.

## Run83 follow-up — Keep shared SIGPIPE ignored across Linux waves

The coexisting Lab leaves the shared ignored SIGPIPE policy in place
and restores only its Linux wake action. The eight native tests
passed. Real Valve ARM64 Steam completed and shut down normally
while the host exercised both Wine SIGPIPE forms. Unsigned Build
128 passed iOS packaging and the Air remains on Build 123. Next
bind genuine embedded Wine task exception and exit evidence to the
owned fixture with Linux still live. Licensed Play remains
unverified. See `run83.dec05_keep_shared_sigpipe_across_linux_waves`.

## Run83 follow-up — Isolate native Linux wakeups from Wine suspension

An explicit private build assigns only LinuxRunner's host wakeups to
Darwin SIGURG. Real ARM64 guest delivery, interrupted native poll and
a real signed-out Valve Steam callback all passed with the Wine-shaped
SIGUSR1 handler still installed. Unsigned Build 127 passed iOS packaging.
The Air remains on Build 123. First coordinate the shared SIGPIPE
metadata and verify the real Wine task-level exception boundary, then
admit the owned Windows fixture with the Linux guest live. Licensed
Play and return remain unverified. See
`run83.dec05_isolate_linux_host_signal_from_wine`.

## Run83 follow-up — Start the owned Steamworks control from the Lab

The explicit diagnostic now stages and starts one signed guest probe with
a native loopback origin. The pinned image's libnm0 preparation has its own
isolated root and process lifetime. The actual Swift entry, fakefs
installation, callback while the Valve client was live, and matched Windows
staging passed on host. Unsigned Build 126 passed iOS packaging. The Air remains on
Build 123. Next feed the fixture to normal embedded Wine admission without
draining the Linux guest, then match the actual Windows child and native
terminal receipts. Licensed game dispatch remains unresolved. See
`run83.dec05_owned_http_native_app_start`.

## Run83 follow-up — Serve the owned Steamworks callback from inside the Lab process

The isolated native loopback origin, genuine signed-out ARM64 Steam,
Lab mailbox and Swift staging now ran in the same host process. One
response was served and the matched Windows-layout host consumer
exited 7. The iOS origin compiled. Air remains on the original Build
123 and no embedded Wine ran in this callback test. Next connect the
private app entry and a single guest probe to the origin, then test
whether the normal Wine admission can coexist with a retained Linux
guest using the full terminal receipt. The licensed Steamworks
dispatch remains unresolved. See `run83.dec05_same_process_owned_http_origin`.

## Run83 follow-up — Stage the Windows fixture while Linux Steam stays live

Real Linux Steam and the Swift receiver ran in the same host process. Swift
staged the exact owned Windows files before the guest client's liveness check.
The Windows-layout host checker accepted them. iOS ARM64 compilation and
private package resource checks passed. Air still runs the original Build 123.
Next pass the ready fixture to the existing embedded Wine admission and match
its exit while the genuine Linux guest remains live. The owned HTTP test
provides no game authorization. Full qualifying Air runs remain zero. See
`run83.dec05_same_process_live_swift_owned_fixture`.

## Run83 follow-up — Receive a live Steam callback through the Linux Lab device

An isolated live Valve ARM64 client delivered a fresh owned HTTP submission
and completion through the actual Lab descriptor. Native receipt preceded the
same client's liveness check and ordinary exit. The captured data passed Swift
staging and the Windows-layout host twin after the run. The producer is now
available as an opt-in hybrid app resource. Wire it and the owned Wine child
into a same-process Air test without changing the current Build 123 until the
new candidate is verified. This control provides no evidence of licensed
Windows Play or game return. See `run83.dec05_live_linux_steam_owned_mailbox`.

## Run83 follow-up — Deliver owned Linux callback records through the Lab device

The optional Lab mailbox transported two replayed genuine Steamworks records
from real ARM64 LinuxRunner guests into the native reader. Its same-descriptor
and per-attempt checks rejected stale or abandoned delivery. The native records
then passed the Swift staging checks and Windows-layout host consumer. The
current Air remains on Build 123. Next have an owned probe drive that same
mailbox directly from a running Linux Steam client, then validate runtime
overlap with embedded Wine. This path does not establish licensed Play or
return. See `run83.dec05_owned_http_guest_device_to_swift`.

## Run83 follow-up — Stage the matched Steam HTTP callback using native Lab code

The existing Swift fixture now stages the owned submission ahead of the
callback and makes the Windows launch descriptor available only when the
matching result has been written. Host validation used both recorded genuine
Steamworks callbacks. Eighteen native checks and two independent byte-layout
and consumer comparisons passed. The source compiled for iOS ARM64. The Air
still runs Build 123 with its prior synthetic probe; this code has not been
deployed. The next discriminator is to deliver the live guest records to this
API and observe their consumption under embedded Wine while Linux Steam stays
live. Licensed Play authorization and full return remain unverified. See
`run83.dec05_native_owned_http_submission_result_stage`.

## Run83 follow-up — Reuse one Windows ABI probe across live Steam requests

A single Windows ABI host twin checked two genuine Linux Steamworks results
with distinct live call handles. Its split records bind submission and result
to the full fixture UUID. The new x64 PE keeps the existing owned parent
success code 7 and is compiled only. Build 123 still has the prior standalone
synthetic result. Next wire the split records into the exact Lab's owned
fixture while the real Linux guest and Wine lifetimes overlap. This diagnostic
provides no licensed game authorization. Full Air cycles remain zero. See
`run83.dec05_reusable_windows_http_abi_consumer`.

## Run83 follow-up — Convert a genuine Linux Steam callback for the Windows ABI consumer

One real Valve ARM64 Linux Steam HTTP result from an owned localhost request
passed the bounded converter and same-source Windows ABI checker on the host.
The linked x64 PE is an offline, per-attempt build. Air still has the original
Build 123 owned synthetic fixture result. The next device candidate must
join a live result and its own submitted call in the same retained Linux and
Wine process lifetimes before it can demonstrate runtime dispatch. Keep that
owned control separate from the unresolved Windows Steamworks authorization
path for original licensed Play. Full qualifying Air runs remain zero. The
old X11 display and updater-only failures have distinct receipts. See
`run83.dec05_live_http_callback_to_windows_layout_host`.

## Run83 follow-up — Air Build 123 executes and joins the owned Windows ABI fixture

After AXe confirmed LocalDevVPN Connected, CoreDevice activated the same
Build 123 Lab process and one AXe Enable JIT tap succeeded. The default
CoreDevice apps listing excludes App Store apps, so use all-apps inventory for
LocalDevVPN. Wine generation 1, initial thread join and the owned Windows ABI
child 7 and parent 44 were matched by the Build 123 verifier. This clears the
standalone physical Windows ABI prerequisite. Preserve this receipt and
require a supported Windows Steamworks dispatch into the retained genuine
Linux session before licensed Play. The next independent runtime control is
live Valve callback data through the owned ABI consumer. Full qualifying runs
remain zero. See `run83.dec05_air123_connected_jit_owned_abi`.

## Run83 follow-up — Verify the exact Build 123 Windows ABI exit pair

The Build 123 offline reader now verifies the real fixture contract using the
matched native Wine receipt. A successful Windows ABI child exits 7 and the
parent exits 44. Mismatched or incomplete receipts do not establish completion.
The 18 host cases passed and the original Air Build 123 still has Wine
generation zero, no ABI receipt and no LocalDevVPN install. Retry Enable JIT
once after the user connects LocalDevVPN and returns to the same Lab, then
collect both receipts. This remains an owned diagnostic. Licensed Steam Play
and return still require real authorization and runtime evidence. See
`run83.dec05_build123_owned_abi_terminal_readback`.

## Run83 follow-up — Separate Steam Play, game completion and return focus

Valve's `waitforexitandrun` wait drains the prior wineserver before launch.
The Windows helper separately waits on the running game's lifecycle and reads
the child exit code. Local `main` guards Steam focus with the tracked game
process and its focus control passed under ASan/UBSan. For the Air path,
require the original Play to stay bound to real game termination before
handing rendering and input back to the same Linux Steam session. A wrapper
receipt, initial Wine thread join, or successful focus request alone does not
establish that cycle. This reference yields no supported Madeira-to-live-Linux
Steamworks authorization interface.

The same Build 123 Lab remains live with App Store foreground and no
LocalDevVPN install in CoreDevice inventory. After the owner connects
LocalDevVPN and returns to that Lab, retry the ordinary JIT control once and
read the same-launch Wine and owned ABI receipts. The full qualification is
still zero. See `run83.dec05_play_terminal_reference_and_store_navigation`.

## Run83 follow-up — Build 123 waits for LocalDevVPN connectivity

One approved AXe tap reached Enable JIT and started the Helper. The
Helper returned a failure and the physical screen requested a
LocalDevVPN connection. CoreDevice found no matching installed app.
Provide the standard connection with user-controlled VPN consent,
return to the existing Build 123 process and retest the ordinary JIT
control. Wine generation is zero and the diagnostic has no new ABI
receipt. See `run83.dec05_air123_axe_enable_jit_connectivity_gate`.

## Run83 follow-up — Build 123 is running on the Air

A normal CoreDevice launch now succeeded on the selected Air. A native
startup receipt matched the Lab PID, with Wine generation zero and no
owned ABI result. The same app was left at its native Settings page, with its ordinary
Use the ordinary in-app Enable JIT action and correlate the existing
launch with later Wine and ABI receipts. See `run83.dec05_air123_launch_after_trust_refusal`.

## Run83 follow-up — Fresh Build 123 development profiles

Both exact development profiles were recovered after Xcode opened the
isolated workspace. Signing and physical device observations are in
`run83.dec03_build123_native_xcode_profile_recovery`. Build 123 is installed in place. The owner must confirm
developer trust on the Air before the next standalone control. A real
licensed Play under the existing Linux Steam session and interactive
return remain unverified.

## Run83 follow-up — Keep Steamworks completion tied to its call handle

Overlapping callback results remain unverified. The second failure occurred during client startup, before HTTP dispatch.
See `run83.dec03_linux_http_overlapped_callback_pair` for the signed-out host
control and the fresh Air readback. Its current host fixture carries a
pending ARM64 update. Resume callback testing on a clean pinned fixture
that first passes the existing single-request control. Retest the owned Windows fixture on
the selected Air once matching development provisioning is available.
A supported Steamworks dispatch path under the original Linux Play
remains required for real game adoption. Air Build 121 still has Wine
generation zero and no Windows fixture receipt.

## Run83 follow-up — Build 123 CLI signing prerequisite

Manual Xcode profile acquisition is blocked for both Lab identifiers.
The old profiles are expired and Xcode-managed. An expanded local scan
found zero current exact matches. The next signing test requires current
development profiles for `com.kuschqin.ideck.freshtest` and
`com.kuschqin.ideck.freshtest.JITHelper` that list the selected Air and
share a local development certificate. Sign the existing Build 123
candidate on a disposable copy and verify app and helper before device
admission. CoreDevice observed installed Build 121. AXe foreground
readback failed, so collect fresh owner and screen evidence again before
any replacement. See `run83.dec03_build123_manual_signing_profile_discovery`.

## Run83 follow-up — Verify the typed result's Linux and Windows layouts

Valve's published SDK declarations were pinned to revision `df2baabf574a738ef1ea90a7e89339107fc0a279`.
The Linux ARM64 ELF object and Windows x64 COFF object were compiled
from those declarations. Both report a 16-byte
`SteamAPICallCompleted_t` (703), with the nested result size at offset
12. The same public HTTP result (2101) is 24 bytes on Linux and
32 on Windows. The result's 64-bit context is at offset 4 on Linux
and offset 8 on Windows. This confirms that the actual result shape
observed in the previous Linux control cannot be copied as a block
into a Windows SDK buffer.
[Valve SDK callback definitions](https://github.com/rlabrecque/SteamworksSDK/blob/df2baabf574a738ef1ea90a7e89339107fc0a279/public/steam/isteamhttp.h).
[Valve SDK platform packing](https://github.com/rlabrecque/SteamworksSDK/blob/df2baabf574a738ef1ea90a7e89339107fc0a279/public/steam/steamclientpublic.h).

A private host-only conversion control used synthetic callback data
with the compiled offsets. It preserved the 64-bit context, request,
boolean, status and body length, then emitted a nested size of 32.
It zeroed alignment padding and refused nine malformed or mismatched
inputs, including stale call, unknown type, short or trailing data,
and invalid boolean. The host control never tried to decode unknown
callback schemas or reuse SDK pointers or account data. Valve's
published adapter also converts the nested completion length and the
result bytes as two operations.
[Valve Unix callback conversion](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

This verifies the Windows ABI and a bounded conversion model. The
Windows object was compiled only. It did not run in Madeira or
consume a live callback. The next discriminator is a Windows
consumer on the verified embedded runtime, with live Steamworks
dispatch still tied to the original authorized Play. This control
adds no Windows Steam login or game authorization path.

The selected Air 4 read-only receipt again matched Build 121 and
Wine generation zero. No installation, touch or account change was
performed. Its own Windows fixture still needs the user-controlled
Enable JIT step. Zero of two full physical runs qualify. Exact SDK
source, tools, output objects and device receipt hashes are under
`run83.dec02_steamworks_http_cross_abi_layout`.

## Run83 follow-up — Correlate a typed async result from genuine Linux Steam

The host control reused the stopped, signed-out LinuxRunner fixture
and pinned Valve ARM64 ELF under a new diagnostic path. Its owned
HTTP endpoint bound only to loopback and accepted a single request
for a freshly generated path with neither cookies nor authorization
headers. It returned fixed fixture bytes. The prerequisite control
before starting the genuine client again had no Steam pipe.

After the original client reported its launch service, the owned
AArch64 probe opened a pipe, confirmed signed-out status and invoked
`ISteamHTTP` version 003. The live client accepted the request and
returned a nonzero async call handle. The probe read Valve's 16-byte
completion header (703), bound it to that exact call, checked the
24-byte Linux `HTTPRequestCompleted_t` result (2101), and called
`Steam_GetAPICallResult` before freeing its callback. The result
matched the owned request and context, reported HTTP 200, and
returned the expected response bytes. The host listener independently
recorded the one matching request.
[Steamworks HTTP](https://partner.steamgames.com/doc/api/ISteamHTTP#SendHTTPRequest).
[Steamworks completion structure](https://partner.steamgames.com/doc/api/ISteamUtils#SteamAPICallCompleted_t).

The HTTP request, callback and Steam pipe were released. The SDK
closed and the probe returned zero while the same Steam client
remained live. A separate normal shutdown of the disposable host
client came afterward. The pinned Valve binaries matched before
and after the test. Only validated booleans and lengths are in
the evidence. Live SDK pointers, handles, the generated path
and account data are absent from the record.

This demonstrates one documented, typed asynchronous result through
the genuine Linux client. It gives a concrete input for a future
cross-runtime control with defined callback layout and lifetime.
Valve's adapter treats conversion of the nested completion size
and result as separate operations. Windows SDK consumption and
licensing of a specific Play remain unverified. No game or game
ownership query was used in this test.
[Valve Unix callback conversion](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

The selected Air 4 still reported the same Build 121 owner, zero
Wine generation and no fixture exchange. The normal Enable JIT
action in the existing Air Lab remains user-controlled. No device
input, install or account changes were made. Zero of two complete
physical runs qualify. Exact source, dependency, artifact and
receipt hashes are under `run83.dec01_typed_linux_steamworks_call_result`.

## Run83 follow-up — Separate callback release from its return register

In the exact cached Valve ARM64 Linux SDK ELF, the internal routine
reached by `Steam_FreeLastCallback` updates its queue and tail-branches
to `pthread_mutex_unlock`. Both cleanup exits share that return
mechanism. The reported zero from the previous probe is compatible
with the mutex operation and supplies no callback success flag.
Valve's public manual-dispatch release API returns void. Its Unix
adapter's internal result declaration did not establish the semantics
of the exact loaded ARM64 ELF.
[Steamworks API header](https://raw.githubusercontent.com/rlabrecque/SteamworksSDK/master/public/steam/steam_api.h).
[Valve Unix adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

A smaller owned AArch64 probe reused the stopped, signed-out host
fixture. It received 3 real callback headers from the
running Steam client and recorded 3 completed release calls.
More than one distinct header was observed while the original
client stayed live. The probe released its pipe, recorded
`dlclose=0` and exited normally. The subsequent Valve shutdown
request and client also exited normally. No payload, user handle,
account identifier or credential crossed a process boundary. The
earlier long run's precise cause of timeout remains unknown.
The cached Valve binaries matched before and after this test.

This proves Linux-side fetch then release with queue progress in the
signed-out fixture. The numeric IDs have no verified public game
callback schema in this test. The Windows SDK's actual callback consumption,
authorization under a genuine Linux Play, embedded runtime execution
and responsive return still need proof. The latest Air 4 receipt
matched Build 121 with Wine generation zero and no fixture exchange.
No Air input or install was performed. The existing Lab's normal
Enable JIT confirmation is still user-controlled.

Zero of two full runs qualify. Exact source, dependency, disassembly,
fixture and readback hashes are under `run83.dec01_live_linux_callback_release_stages`.
Raw logs and Valve files remain private.

## Run83 follow-up — Observe real Linux Steam callback queue lifetime

The recursive copy and the APFS directory clone reached their 90- and
240-second bounds before starting LinuxRunner. After both terminated,
the stopped, unauthenticated private host fixture was reused under a
new probe path and receipt prefix. The first compile rejected missing
static-assert messages under its default C++ mode. The corrected build
used the same ABI offsets. The pre- and post-run Valve binary and
dependency hashes matched. The host fakefs database changed as expected
for the new diagnostic and this host session.

The owned ARM64 probe called Valve's real SteamClient023 factory and
the callback queue functions used by Valve's Unix adapter. Before
launching the client, no pipe was available. Once the genuine client
reported its launch service, the probe acquired a pipe and a
SteamUser023 interface with logged-on state false. Only header
metadata was checked, with no payload or user value read out or
forwarded.
[Valve callback conversion and free operations](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

In the first run, the fixture requested normal shutdown before the
probe finished. There were six fetched callbacks, zero nonzero free
returns, and a transport disconnect and broken pipe in the Valve log.
The initial collector refused the mixed stdout. The exact markers
were recovered from the terminal logs. The second run wrote probe
receipts to fd 3, separate from Valve stdout, and waited for the
probe to return before asking Steam to shut down. While the client
remained live, this sample reported 3 callbacks, 0
nonzero callback free returns, 0 SteamShutdown events and
0 invalid callback headers. The final pipe release reported
1. The wrapper returned 124 after the receipt was printed, so the
sample does not establish a normal probe exit. The client still ran
when the wrapper returned. Both the later shutdown request and the
original Steam client exited normally. This distinguishes callback
fetch from verified release and shows the zero result also occurs
while the client is alive. It does not establish the meaning of the
zero result or the cause of the probe timeout. A smaller pass with
separate poll, free and library-close receipts can distinguish them.

This is a native Linux observer in a signed-out
host fixture. It exercised no Windows manual dispatch, callback payload
conversion or authorized game, and it adds no runtime route to iPad.
The next interface discriminator remains delivery to a Windows
consumer under the original Linux Play in embedded Madeira, including
game-side initialization and release under the same authorized client.
[Steamworks shutdown event](https://partner.steamgames.com/doc/api/ISteamUtils#SteamShutdown_t).

The read-only Air receipt still matched Build 121 with Wine generation
zero and no fixture exchange. The ordinary Enable JIT action in the
existing Air Lab remains user-controlled. Zero of two full runs
qualify. Exact source, dependency, fixture, and receipt hashes are
recorded under `run83.dec01_live_linux_callback_queue`; raw logs remain private.

## Run83 follow-up — Check the Air's current Ratatan Steamworks ABI

Read-only CoreDevice copies from the selected Air's existing Ratatan
installation gave a different x86-64 `steam_api64.dll` from the one
saved when the Lab ran Build 118. The fresh DLL contains
`SteamClient023`, `SteamUser023`, `STEAMAPPS_INTERFACE_VERSION009`
and `SteamUtils011`. The older copy contained SteamClient021, Apps008
and Utils010. Both contain SteamClient017. Use the current copy for
the next diagnostic. The Lab build numbers identify the readbacks,
and do not identify Ratatan depot versions.

The Unity assembly list includes Steamworks.NET. Bounded literal
checks in the shipped metadata matched the SDK's client init,
relaunch check, shutdown and all five manual-dispatch names. The
Unity startup list had no Steam-named entries. None of those static
observations identifies the taken game code path, what rights are
checked, or any callback actually delivered to the game.
[Steamworks.NET dispatcher](https://raw.githubusercontent.com/rlabrecque/Steamworks.NET/master/com.rlabrecque.steamworks.net/Runtime/CallbackDispatcher.cs).

A fresh sparse macOS LinuxRunner fakefs ran an owned AArch64 ELF
against the unmodified Valve ARM64 SDK library previously read from
Air. The library's `CreateInterface` returned success for
SteamClient017, 021 and 023 and refused 999. Its separate
`Steam_IsKnownInterface` query reported false for all four client
factory names. That query recognized User023, Apps008/009 and
Utils010/011 and refused the three 999 versions. The three callback
backend symbols resolved. The missing-library and glibc cases returned
the expected load and missing-export statuses. This test opened no
Steam pipe or client GUI and made no ownership, callback or account
call. These results rule out missing version recognition as the
entire explanation in this cached library. They also rule out using
the known-interface predicate to gate the client factory names.

A working cross-runtime path still needs a real Windows factory call,
plus versioned object lifetimes and callback buffer conversion tied
to the original Play and the live authorized Linux client. Valve's
published Unix adapter illustrates the in-process conversion and
separate Darwin and Linux library loads. The documented subscription
queries do not supply this transport or a launch grant. No Windows
game runtime path changed in this checkpoint.
[Valve Unix adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).
[Steamworks initialization](https://partner.steamgames.com/doc/api/steam_api).
[Steamworks subscription queries](https://partner.steamgames.com/doc/api/ISteamApps).

The latest Air readback matched the same Build 121 process, zero
Wine generation and no fixture exchange. The user-controlled Enable
JIT action in the existing Lab remains the next physical control.
No package, app or live session was changed. Zero of two full runs
qualify. The private raw bytes were preserved outside Git; exact
source, dependency and receipt hashes are under
`run83.dec01_air_ratatan_updated_steamworks_abi`.

## Run83 follow-up — Keep the pending terminal slot tied to the native shared library

The deferred macOS-only terminal control could inspect a valid owned PE
in the default Linux library and leave its capture in the global slot.
The wrapper returned diagnostic 125, while later shared-library Plays
were still refused as busy. The default-library wrapper had never
owned a deferred terminal, so closing its descriptor could not retire
that capture. The absence of a native shared descriptor also allowed a
fakefs path with the shared prefix to enter the deferred wait.

With the host terminal option enabled, a valid inspection can now
retain the slot only when it used the native shared-library descriptor.
The exact sequence and executable-identity checks still apply to
shared captures. The inspected file alone grants no play authority.
The normal diagnostic behavior is unchanged.

Five host runs used the actual ARM64 compatibility wrapper and
LinuxRunner, with owned PE copies under both test roots and the same
synthetic AppID. With the original bridge, default, shared and shared
returned 125, and the default capture remained pending. With the host
option and this change, the same calls returned 125, 44 and 45 and the
slot was empty at the end. The two injected terminal results went to
their exact separate descriptors; a result for the earlier default
request was refused as stale. Without the native shared descriptor,
the original bridge timed out with 126, and the changed bridge
returned 125 immediately without binding a terminal. The changed
bridge with the terminal option off reproduced the original diagnostic
behavior. The host sources ran with ASan and UBSan. The standard iOS
path passed syntax checking and the iOS build still rejects the
host-only switch. No PE was executed.

A new read-only CoreDevice receipt matched the same Air 4 Build 121 Lab
owner with Wine generation zero and no fixture exchange. The existing
Build 121 own-PE loopback still awaits the user-controlled Enable JIT
action and any system confirmation on the Air. A newer private variant
still needs a valid matching provisioning pair. The supported interface
from Windows Steamworks in Madeira to the existing Linux Steam client,
actual game rendering and input, and same-session return all remain
unverified. Zero of two complete runs qualify.

The same five cases also passed against the exact scoped source
change on the committed baseline. The first snapshot harness used
a compositor stub present only in the working-tree interface.
Removing that stub for the committed interface resolved the compile
error. Snapshot source and artifact hashes are in the same entry.

Exact source, dependency, runner, device receipt and log digests are in
`run83.dec01_shared_terminal_slot`.

## Run83 follow-up — Verify collected Windows handle diagnostics together

The offline CLI checks a Build 122 fixture receipt against the native
Wine receipt and a process owner independently verified by CoreDevice.
It requires agreement on build, owner PID, generation, capture sequence,
UUID, and the UUID-specific filename. Matching observed child status
requires the native initial thread's actual join and explicit result.
A wide Windows failure result retains all 32 bits. Timeout or an
explicit evidence refusal stays inconclusive. The output carries
receipt digests and diagnostic status, with gameplay qualification false.

Twenty-one CLI controls passed. The two synthetic terminal pairs
distinguished child exit 7 from full-width failure. Timeout and
refusal remained inconclusive. Invalid ownership, join, outcome,
schema data, filename, or file type was refused. Pairing the
positive fixture sample with the exact real Build 121 native receipt
read during this continuation was also refused. No Build 122 receipt
was collected from Air. Raw files and inputs remain private.

The current Air 4 Build 121 process is the same owner, with zero Wine
generation and no loopback exchange. Build 122 remains unsigned and
uninstalled. The saved profile check has no current matching app and
helper pair. The existing loopback after user-controlled JIT still
precedes the Windows process-handle diagnostic. Neither advances
gameplay qualification without an actual Steam-authorized game
and responsive return.

Exact source, input, and readback hashes and the controls are in
`run83.compat_windows_handle_readback`.

## Run83 follow-up — Package the isolated owned Windows handle control

An unsigned ARM64 Build 122 was built in a new private copy of the
verified Build 121 source. Existing Lab compatibility assets retained
their hashes. The two added Windows files match the pinned parent and
child PE artifacts. The existing Build 121 process remains installed
and running on Air 4, with Wine generation zero and no loopback exchange.

The new mode requires the exact isolated bundle, cold native Lab setup
and one explicit diagnostic argument. It is mutually exclusive with
the standalone loopback and Linux guest modes. It uses the ordinary
Madeira JIT, pool, and idle guards, stages the pinned pair, and takes
the existing Wine startup path. The additional launch uses the native
report entry point with the fixture UUID and expects generation 1 from
a verified generation-zero start. The observer waits for no more than
90 seconds and writes the matched parent and child status to one
attempt-specific private receipt. The control starts only the owned
diagnostic. No separate Steam client, Dock login, license check
substitution, or Linux Steam handoff is involved.

This package check proves ARM64 compilation and exact contents.
It did not exercise the PE, Wine or game rendering and did not change
the Air installation. The prior profile read found no current matching
app/helper pair for signing another candidate. The existing Build 121
loopback remains the next useful physical discriminator after the
ordinary user-controlled JIT confirmation. A later handle control
requires a valid matching provisioning pair and fresh device evidence.

Sources, dependencies, app binary, PE resources and device receipt
hashes are recorded under `run83.air122_unsigned_windows_handle_control`.

## Run83 follow-up — Join the child process receipt to its native Wine attempt

The Swift observer reads Madeira's process-local C initial-thread
snapshot before reading a fixture's descriptor-bound child report.
It requires the expected capture sequence, generation and report UUID.
An active initial thread leaves the result pending. A completed snapshot
must show a joined initial thread and the owned parent's explicit exit
result. Parent exit 44 must agree with child exit 7. Parent exit 107
preserves the child's nonmatching full-width result as failure.

Each of the committed and current working-tree Wine observer sources
passed ten macOS cases. The cases used the actual C observer and joined
fixture pthreads, plus simulated Windows child file writes. Checks
covered pending join, mismatched capture, generation or UUID, a prior
generation after reuse, missing report, disagreement between the
parent and child results, an exact `0xc0000005` child status, and unknown
initial-body status. The same Swift code type checked for iOS ARM64
with both C headers. Neither Wine nor the Windows files executed.

The same Build 121 on Air 4 again produced no fixture exchange or Wine
generation. The existing process and scheduler were preserved. The
ordinary user-controlled Enable JIT step remains before the already
installed PE can run. The preceding checked profile cache had no
valid matching provisioning pair for another signed deployment.
A future fixture run must collect the real matched child and parent
observations in the same process. Steam authorization and interactive
in-app return remain independent requirements for an actual game.

Exact sources, dependencies, linked controls and raw receipt hashes
are recorded under `run83.compat_windows_fixture_joined_owner`.

## Run83 follow-up — Stage pinned PE files and bind child reports to an attempt

The new Swift control stages the two exact previously compiled owned
PE files under a fresh report UUID inside an explicitly supplied Lab
drive_c. It retains that launch directory descriptor and reads only
its final 20-byte child report. It preserves the full unsigned Windows
exit status and leaves native generation, join, and foreground
correlation to the launch owner. The fixture remains uninstalled.

The macOS test performed 20 real staging and file-read checks using
simulated Windows file writes. It accepted exit 7 and preserved
`0xc0000005`. A temporary unpublished result, an unrelated attempt,
malformed frames, already used UUID, altered PE, links and a FIFO
were refused or remained pending as applicable. Swift also passed
iOS ARM64 type checking. The first run's harness expected 19 checks
while the log showed 20. Correcting the expected count and rerunning
in a new directory passed. No Wine, Windows gameplay, or Steam
authorization was exercised in these controls.

Current readback matched the same Air 4 Build 121 owner, Wine
generation zero, and no loopback exchange. The exact cached embedded
app and helper profiles expired on 2026-11-29 at 06:20:56 UTC. Five
profiles were inspected, including those embedded in the signed copy.
No current matching app/helper profile was found in the local
provisioning directories. This is a constraint on another signed
deployment; the current live process was observed and was preserved.

Valve documents Steamworks initialization under the running client,
its OS user context, and the license of the active account. The
upstream Windows adapter initializes the Wine Unix-call interface.
Its Unix adapter loads `steamclient.dylib` on Apple and
`steamclient.so` in the Linux guest. The sources do not document a
supported call path from a Windows Steamworks process in Madeira to
the existing Linux Steam client's factory and callbacks. Steam Play's
observed tool invocation still provides the original launch boundary.
[Steamworks API](https://partner.steamgames.com/doc/sdk/api),
[Valve Windows adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/steamclient_main.c),
[Valve Unix adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

The next physical discriminator is the already installed Build 121
owned-PE loopback after the ordinary user-controlled Enable JIT
confirmation. Another installation requires a current matching
provisioning pair. Exact input, source, artifact, and receipt hashes
are recorded under `run83.compat_windows_exit_staging`.

## Run83 follow-up — Prepare a Windows process-handle exit control

The existing Wine initial-thread receipt describes the bootstrap
process. The Windows fixture now gives the future in-process test a
separate child terminal source. The parent starts only its pinned,
fixed-name sibling PE by full path with `CreateProcessW`. It retains
the returned process handle, checks its PID, waits on that handle for
at most 10 seconds and calls `GetExitCodeProcess` after a signaled wait.
It writes a fixed 20-byte record containing magic, version, parent PID,
child PID and the full unsigned 32-bit result. The record is published
from a new temporary file after write, flush and close. A pending or
failed wait, process mismatch, failed query or unsuccessful publication
cannot create a qualifying final receipt.

Both x86-64 PE files compiled with the pinned MinGW toolchain. The
child is the existing controlled `windows-exit-probe.c` and exits 7.
Import-table inspection showed only Kernel32, with the parent using
the documented handle, wait, query and file primitives. A live process
can report STILL_ACTIVE, so the query follows the signaled wait.
[CreateProcessW](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw),
[WaitForSingleObject](https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject),
[GetExitCodeProcess](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getexitcodeprocess).

Fifteen sanitizer-backed macOS cases exercised the same parent source
through substituted Win32 calls. The normal fixture produced child
status 7 and parent status 44; the exception case retained the exact
`0xc0000005` value and returned the parent's separate failure result.
Bad path, failed launch, wrong PID, timeout, failed wait, missing
result, STILL_ACTIVE, temporary-file conflict, short write, flush
failure, final-file conflict and handle-close failure all withheld the
final receipt. These are source-level controls. Neither PE ran and no
license, Windows process, Wine return or Air gameplay was qualified.

The exact Air 4 and Build 121 process still matched. Its Wine
generation was zero and the existing standalone loopback probe had
no exchange. The existing user-controlled JIT confirmation remains
the next physical gate. The parent/child PE pair stays private and
uninstalled. After the existing loopback produces a valid physical
result, the next candidate can stage the two pinned files into one
fresh launch directory and match the binary child receipt to the
same native launch before considering any owned game's exit.

Source, dependency, import, artifact and result evidence is recorded
under `run83.compat_windows_process_handle_fixture`.

## Run83 follow-up — Connect the initial-thread observer to the host terminal control

The macOS-only terminal control now obtains an exit candidate from
the existing Madeira initial-thread observer. The requested capture
sequence, report UUID and Wine generation must match its process-local
snapshot. Delivery also requires creation and join of that initial
thread, a known body result source, and a status representable by the
guest wrapper. No native completion API was enabled on iOS.

Four successive invocations used the real ARM64 compatibility wrapper,
the same controlled AppID, separate descriptors, and real
`WineInitialJoin.c` observers joining owned host fixture pthreads. The
unmodified bridge reported 125 four times. With the host option, the
first wrapper timed out before its initial thread finished, and the
actual late join could not deliver to sequence 2. The second matching
join delivered 44. A wrong token, wrong generation, duplicate delivery
and foreign-thread attempt to report the body result were each refused.
A joined body with an unknown result and the full-width exception value
`0xc0000005` left their wrappers uncompleted. Their own deadlines returned
126, and close released each capture. Both committed and current
working-tree observer snapshots produced wrapper results 126, 44, 126,
126. The unchanged iOS option passed syntax checking and the fixture
option was refused by the iOS build.

This uses real pthread provenance and a real ARM64 guest descriptor.
The fixture bodies supplied the exit values; Wine and the PE were not
executed in these host controls. A known initial Wine body exit still
does not prove a launched game's process-handle exit or all-worker
teardown. The main branch waits on an actual Windows process handle
before returning focus to Steam. The next physical discriminator is
the existing Build 121 owned-PE match plus its actual initial body
receipt, then a same-attempt game process-handle result on a supported
authorization path.

A fresh read matched Build 121 to the same Air 4 Lab owner. Wine
generation remained zero and no loopback exchange was recorded. The
ordinary Madeira JIT confirmation remains user-controlled. All source,
archive, fixture and result digests are in
`run83.compat_initial_wine_observer_terminal`.

## Run83 follow-up — Bind terminal delivery to the original descriptor

The real ARM64 wrapper ran twice through the same LinuxRunner instance.
Both invocations submitted the same controlled AppID 480 and the same
owned PE path through separate `/dev/ideck-madeira` descriptors. The
legacy build returned diagnostic 125 for both, leaving the first file
capture on record.

In the macOS-only deferred control the first wrapper timed out and
closed its descriptor, and that close retired capture sequence 1.
The next wrapper owned sequence 2. A delayed completion for sequence 1
returned stale, an out-of-range exit status was refused, and sequence 2
received the injected test exit 44. A second completion was refused.
The final close left no pending sequence and another late completion
was refused. The working and committed-source file-policy variants both
passed, observing the first retirement after 413 and 417 ms respectively.
These timings describe the 400 ms test deadline and host scheduling.
Address and undefined-behavior sanitizers covered the host bridge and
control sources. The linked LinuxRunner archives were unchanged.

The control binds the terminal by the exact file-capture sequence owned
by the original descriptor. The normal iOS bridge passed syntax checking,
with its original diagnostic result. The iOS compiler refused the
host-only terminal option. The test status was injected by the host
control; these tests did not execute the PE, start Wine or consult any
Steam session. A real native process-exit source, supported authorization,
rendering, focus and account continuity are still unverified.

The same Air 4 Build 121 owner again reported Wine generation zero and
no loopback exchange. The normal user-controlled Madeira JIT step remains
before physical PE execution. The next experiment should correlate the
owned PE's real Wine process exit with the retained launch attempt before
considering licensed Play. The local main process path waits for a real
game handle before requesting focus on the same Steam client.

Exact sources, dependencies, artifacts and raw log digests are recorded
under `run83.compat_same_appid_terminal_delivery`. Raw evidence remains private.

## Run83 follow-up — Keep concurrent Play inspection receipts tied to their requests

Two actual ARM64 compatibility wrappers ran in independent LinuxRunner
guest processes, each opening its own `/dev/ideck-madeira` descriptor
and writing the same controlled AppID and owned PE path. The host control
allowed the first inspection to capture its request, then let the second
finish before the first logged its result. In the baseline both native
events incorrectly reported the second sequence and its busy result.
The underlying capture still belonged to the first sequence. Both guest
wrappers returned diagnostic 125.

The bridge now takes its receipt directly from the inspection that
processed its frame. With the same ordering, the first event reported
sequence 1, status 0 and an x86-64 PE in the shared library. The second
reported sequence 2 and busy, with no captured shared sequence. Its
sequence could not discard the first capture. Both candidate snapshots
passed, with and without the pre-existing file identity edits. The
capture-disabled native suite passed 48 checks for each snapshot.
The first host build stopped before execution because the linker was
invoked by its resolved generic driver name. The successful rerun
invoked the same linker by its required `ld.lld` name.

This establishes request-to-inspection attribution under overlap.
It leaves both wrapper results at diagnostic 125 and does not route a
Wine exit back to the original descriptor. The next lifecycle control
must join the native launch and exit to this same request even if a
new attempt with the same AppID arrives. Only a supported Steam
authorization path can admit a licensed launch. These controls did
not execute the PE, start Steam or Wine, or use the iPad renderer.

A fresh read from the same Air 4 Build 121 owner again showed Wine
generation zero and no probe exchange. The device remains on the
ordinary user-controlled Madeira JIT path before standalone PE
validation. The exact source and artifact hashes and observations are
under `run83.compat_same_appid_attempt_receipts`. Raw artifacts are private.

## Run83 follow-up — Wait for the compatibility device terminal on host

The actual ARM64 compatibility wrapper submitted one
`waitforexitandrun` frame through LinuxRunner's `/dev/ideck-madeira`.
Its ordinary build returned the diagnostic 125 immediately when the
device had a complete frame, and returned 126 on the first EAGAIN.
The host-only diagnostic build waited in guest userspace with a
400 ms monotonic deadline. A private interposer withheld the existing
bridge's 125 reply for at least 80 ms and fragmented it. The wrapper
assembled all 16 bytes and returned 125. It also completed after an
interrupted read. Wrong AppID, early EOF after three bytes, and a
missing terminal each returned 126. The missing-terminal control
returned after 412.6 ms, measured from the host's accepted write.

In the second run a distinct ARM64 guest child waited for a marker
written only after the bridge accepted the request. The child created
its own progress marker before the interposer released the response.
The parent received the full 125 reply after 89.1 ms and reaped the
child. This rejects the hypothesis that a guest-side wait necessarily
prevents another guest process from running. The interposer and the
waiting build were used only in private host controls. The installed
build policy still rejects unavailable responses and the actual native
bridge still reports 125. These controls did not run Steam, Wine, an
iPad renderer, or a game, and do not cover delayed real game completion,
same-AppID attempt identity, cancellation, or focus.

The same Air 4 Build 121 owner again showed Wine generation zero,
no initial Wine thread and no fixture exchange. The last observed
diagnostic UI was Settings at the normal Enable JIT control. This
physical gate still must complete before measuring the embedded PE
loopback. Once admitted, collect the matched Wine exit and Linux-facing
response. A separate supported Steamworks boundary to the existing
Linux Steam session remains required for licensed Play. No new Air
session was launched during these host controls.

Exact source, dependency, artifact and receipt hashes are in
`run83.compat_device_bounded_terminal_host_control`. The fixture
sources and raw logs remain on private easystore.

## Run83 follow-up — Prepare the embedded Wine loopback control

Build 121 is an isolated Build 120 source and payload copy with an
explicit cold Lab-only diagnostic. It stages a hash-pinned owned x86-64
PE into a fresh directory inside the Lab's dedicated Wine prefix and
uses the existing Madeira Wine launch sequence. It requires the
ordinary Madeira JIT readiness and idle Wine checks. The listener binds
only to IPv4 loopback, accepts one fixed matching fixture request, and
records its socket outcome independently of Wine process exit. It
contains no Steam SDK dispatch or credential handling.

Six Darwin host controls passed for complete and fragmented matching
requests, a mismatched request, a truncated request, an idle peer and
no peer. The listener source passed an iOS ARM64 type check. The first
Swift compile refused a mismatched closure return type and no listener
ran in that attempt.

The unsigned iOS ARM64 app built successfully and packaged the exact
owned x86-64 PE. All previous LabCompatibility resource hashes matched. A disposable copy also passed deep-strict signing
with the existing matching Air 4 development profiles.

A fresh physical screensaver view and same-owner receipt established an
idle Build 120 with Wine generation zero and no Play submitted or
pending. Only that Lab was stopped. The exact Air accepted the in-place
Build 121 upgrade, the Ratatan install manifest matched before and
after, and the same Lab launched its cold standalone diagnostic.
The first same-owner read showed Wine generation zero and no fixture
exchange. No Windows execution or licensing conclusion follows.
The cold iDeck setup showed Install Steam64 and the Windows Steam
check reported 7415 MiB free. This check belongs to that installer
path and does not measure admitted standalone Wine execution.
The normal diagnostic UI exposed an enabled Enable JIT button. This
record stops at the user-controlled action; no approval was automated.
The standalone fixture does not exercise game execution or
game-authorized Play. Candidate compile, signing and launch status
remain separate from the Wine endpoint and game qualification.

The next discriminator is one matched loopback and exit from the
actual embedded Windows process on the exact Air, subject to fresh
owner/profile checks and the normal Madeira JIT flow. A later real Windows Steamworks
call must still reach the existing authorized Linux Steam using a
supported boundary. Valve documents `BIsSubscribedApp` as a query
about another related app. It provides no general launch authorization
or reusable Windows session and was not called in this control.
[Steamworks ISteamApps](https://partner.steamgames.com/doc/api/ISteamApps#BIsSubscribedApp).

Exact source, dependency and artifact hashes are
in `run83.air121_owned_wine_loopback_deployed_control`.

## Run83 follow-up — Call Valve's Linux SDK while the retained request is open

An ARM64 LinuxRunner process accepted a fixed callback from a local
Darwin listener and invoked the unchanged Steamworks observer in that
guest process. The guest used the pinned ARM64 SDK ELF from the Air.
Only boolean status left the Valve-facing diagnostic. No account
identifier, ticket, login data, or SDK pointer crossed the connection.

The first callback, before starting Steam, returned no pipe and no
user interface. The second, after the original Valve client reached
its launch-service marker, created a real pipe, acquired its user
interface, reported `BLoggedOn=0`, and released the pipe. In both cases
the calling ARM64 process received its terminal frame only after
the SDK result was observable. The fixture completed the ordinary
Valve shutdown and its original client exited 0. The runner, actual
Steam executable, both SDK binaries and guest probe hashes matched
before and after the run.

The first attempt expired before the launch-service marker, after its
successful pre-client callback. The retry preserved the exact probe
bytes, used fresh private receipt paths and allowed a longer startup.

In the longer attempt the official updater completed and the original
client exited with its restart status 42 before the service marker.
The guest supervisor exited 21. The outer listener's final packet
receipt is unavailable, so the result is supported by matched host
and Steam logs. The final attempt checked the resulting installed
manifest and used the same exact guest probe and Air SDK bytes.

A separate x86-64 Windows loopback fixture was cross-compiled. Its
PE imports the Winsock calls used by the test and was inspected without
execution. It is available for the next eligible embedded Madeira
control. This is an artifact check, not a Wine runtime result.

The terminal status 44 is a fixture result. This test never invoked
embedded Wine or Ratatan, and verified no account ownership or game
license. The user's existing Air Build 120 stayed live. The actual
Windows compatibility adapter, original authorized Play, game and
return remain on the acceptance path.
[Valve Steamworks ISteamClient](https://partner.steamgames.com/doc/api/ISteamClient).

Exact source, dependency and receipt hashes are recorded in
`run83.linuxrunner_retained_callback_with_real_steam_client`.

## Run83 follow-up — Keep a LinuxRunner request open for a native callback and terminal result

The main path starts the real Windows Steam client from `startIDeck`
via `startSteamUIExperiment`. Its Windows control helper waits on the
game process before focusing Steam. The hybrid Lab captures the bounded
Linux Steam request through `/dev/ideck-madeira` and currently returns
diagnostic 125. Neither the user's login nor Valve's ownership decision
has moved across the Madeira boundary.

In a private host control, an actual ARM64 Linux ELF made a loopback TCP
connection from LinuxRunner to a native Darwin listener. The request
remained pending until the complete matching terminal frame. Truncation
and a mismatched correlation value returned 125. A second ELF handled
a native-initiated callback on the same stream before accepting a
separate terminal message. Receiving a valid callback without a
terminal frame, a callback for a different request, or a terminal
frame before the callback each returned 125. The successful synthetic
terminal status was 44. Both controls used a standalone fixture with
no Steam or Wine process. Their transaction IDs and values are test data.

This verifies the LinuxRunner side can hold the original process open
while serving a bidirectional request on the host. It does not prove
that Madeira's embedded Wine can use the same transport, that Windows
Steamworks calls reach Valve's running Linux client, or that a game was
licensed or ran. Next bind a real Linux SDK call to a pending test
request and test the embedded Wine endpoint independently. Keep all
public launch and authorization checks intact. The Air remained on the
same Build 120; CoreDevice and AXe were read-only this round.

Source, exact ELF, runner, and per-case receipt hashes are in
`run83.linuxrunner_retained_loopback_call_and_terminal_control`. Test source and raw logs remain in the private
artifact folders.

## Run83 follow-up — Versioned focus probe and the Windows Steamworks boundary

Build 120 still showed Valve's Big Picture idle artwork on the selected
Air on the following day, with the same Lab owner. The follow-up was
read-only. The new focus probe is built privately and has no device run.

The v2 tool and receipt use distinct paths, preserving the old guest
probe and logs. Six command compile cases and nine real fakefs installer
cases passed on host. Existing v1 executable and staging bytes survived
a v2 installation. The v2 installer still rejects conflicting content
or a symlink at its own reserved path.

Valve's Windows adapter initializes Wine's Unix-call bridge and uses it
for Steam client calls. Its Unix side opens the native library and
resolves the interface factory and callback operations. Under Linux
ARM64 it uses the Linux SDK ELF; its Darwin conditional instead selects
the native Mac Steam client library. The official Steamworks API also
requires the active Steam client, matching OS user context and the
license for the launch App ID. We have no verified interface that makes
Madeira's Darwin Wine call into the separate LinuxRunner guest while
retaining that context. A working Linux-side online probe does not
provide the Windows interface factory or its callback/lifetime contract.
The existing compatibility wrapper still replies 125 to the original
Play. [Steamworks API](https://partner.steamgames.com/doc/api/steam_api#SteamAPI_Init),
[Valve Windows dispatch](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/steamclient_main.c),
[Valve Unix adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp).

Exact device and host test hashes are in `run83.air120_v2_focus_install_and_steamworks_support_boundary`.

## Run83 follow-up — Identify the X11 focus hierarchy before changing input

Read back 26 samples from the existing focused-window observer in
the same signed Build 120 process. Its final six samples showed a
mapped 1280 × 800 keyboard-focus window absent from the direct root
child list. Two mapped 1280 × 800 root children remained visible to
the query. A focused descendant can legitimately differ from the
top-level window ID. The observer did not capture ancestry and cannot
identify the focused Steam surface or establish an X11 focus fault.

Extended the opt-in, read-only observer to walk at most eight
`QueryTree` parent links under its existing sampling deadline. It
reports the root child that contains the focused window, with explicit
outcomes for disappearance or a depth limit. The 24 ASan/UBSan host
controls passed with nested focus, disappearance, wrong-root replies,
cycles and the existing read-only request whitelist. The actual ARM64
ELF also passed four controlled focus/window transitions in the isolated
host LinuxRunner Xvfb fixture. It resolved the expected root child in
all four. These host results do not establish the Air's focus hierarchy.

Earlier host attempts stopped on a copied test-fixture sentinel, a
preexisting probe, and preexisting one-shot output files. The successful
run used the isolated copy with those files preserved and fresh outputs.

The new observer is source and host ELF only. The Air remained on the
same Build 120. No Steam/game files, user session or launch controls
changed. Record hashes are in `run83.air120_focus_tree_readback_and_host_validated_probe`.

## Run83 follow-up — Build 120 shows Big Picture Home and later enters idle artwork

Build 120 retained the same Air Lab owner that had reported the existing
Linux Steam user online. An initial matched screenshot showed the loading
spinner. After one full display request, the AXe physical screenshot at
23:52 UTC showed genuine Valve Big Picture Home with a selected Ratatan
tile and the Steam menu hint. The second retained runtime wave appears
in the later matched native record. The Home screenshot alone establishes
neither a responsive menu nor a completed game cycle.

The next capture showed black guest pixels. A second full display request
was followed by the Split Fiction idle artwork. Later captures showed
Tomb Raider and Phasmophobia idle artwork in the same app process. This
rules out a persistent black display or a Lab process exit over the
observed interval. The refresh receipt recorded two new decoded updates
on the first request and one on the second. The causal role of either
refresh remains unproven.

One Lab wake and one Escape were each recorded as dispatched. AXe rejected
the selected-display and expected-process options for its physical touch
command before sending an event. After rechecking foreground ownership,
the supported AXe physical touch command returned success for one center
tap. The captures after each bounded input still showed idle artwork.
Delivery to the focused Steam window remains unverified. No new Play,
game execution, or return action occurred.

Keep this session live. Correlate the focused mapped X11 window, bounded
input receipt and subsequent frames before another navigation attempt.
The authorized Windows Steamworks boundary is still needed for actual
Ratatan execution from this Linux login. Exact hashes and visual labels
are recorded in `run83.air120_physical_big_picture_pixels_and_idle_input`.

## Run83 follow-up — Build 120 reached Steamworks on the selected Air

The signed candidate was installed in place after a fresh SpringBoard
foreground check, matching old Lab PID and unchanged zero-generation
Wine receipts. The Ratatan app-manifest hash matched before and after
the upgrade. The new Lab entered its retained Linux Steam frontend.
CoreDevice identified Build 120 and matched the same owner at each
observation boundary.

The first observation saw a new receipt directory while the guest was
starting. In the follow-up the actual AArch64 guest probe created a
pipe in that Steam client, acquired the global user interface,
reported `BLoggedOn=0`, then released the pipe. Later samples also reported SteamUser023 online in the same Lab process.
This establishes physical guest ELF execution and real Steamworks IPC.
It does not establish license ownership, interactive Library or Big
Picture in this attempt, a Windows game or a same-session return.

A static, allowlisted scan of Ratatan's existing unmodified Windows
`steam_api64.dll` found `SteamClient017`, `SteamClient021`,
`SteamUser023`, `STEAMAPPS_INTERFACE_VERSION008`, and the Windows
Steam client DLL names. Valve upstream includes version-specific
017 and 021 dispatch adapters. A binary string alone does not prove
which interface Ratatan requests. The next game-side discriminator is
an actual Windows Steamworks call forwarded to the live Linux client,
without a second sign-in or a generated license result.
[Valve's SteamClient017 adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/cppISteamClient_SteamClient017.cpp)
and [SteamClient021 adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/cppISteamClient_SteamClient021.cpp).

Exact signed artifact links by hash, physical operation receipts,
observer samples and private diagnostic hashes are recorded in
`run83.air120_physical_steamworks_session_probe`.

## Run83 follow-up — Single-login Steamworks boundary on Air

The active acceptance target is one sign-in and one Steam Play in iDeck,
and a normally exited Madeira game returning to the same usable Linux Steam
login. The earlier request to sign in separately to Dock applies only to the
diagnostic route. Build 119's Dock path is not the acceptance route.

CoreDevice identified Build 118 and its known Lab PID on the selected Air.
AXe identified a different foreground process, so no device input, upgrade
or app restart was performed. The host inspected bounded copies of Ratatan's
actual x86-64 game.exe and game_Data/Plugins/x86_64/steam_api64.dll. The game
exe's direct imports did not list Steam. The separately installed Steamworks
DLL exports initialization, normal shutdown and subscription interfaces.
This establishes packaging, not runtime use of a particular API.

Valve's [compatibility registration](https://github.com/ValveSoftware/Proton#install-proton-locally)
describes discoverability. The [Linux client adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp)
separately loads the genuine Linux Steam client and forwards Steamworks
interfaces and callbacks. It has an ARM64 ELF path. That is an upstream
reference for the interface boundary, not a proposal to run Linux Proton.
The current iDeck v1 bridge records the Play metadata and returns diagnostic
125. It does not carry game-to-Steam interfaces or the game lifetime.

All seven required loader exports were present in the Air's actual
AArch64 ELF steamclient.so. A fresh, unauthenticated LinuxRunner host
fakefs with matching glibc loaded the exact bytes with RTLD_NOW and
resolved seven of seven names. The full fixture copy timed out before
execution. The sparse realfs needed its copied loader's execute mode and
then reached Valve's ordinary missing-random-device check. The final
fakefs supplied LinuxRunner's normal device nodes.
The nonexistent-file control returned 3. The unrelated glibc control
loaded and resolved zero expected names, returning 4. The probe never
called the resolved exports, never opened the Steam GUI, did not handle
account data, and preserved the stopped fixture's source metadata hash.

The next interface test needs a bounded guest consumer and genuine Linux
Steam results, plus a way for Madeira to exchange fixed data with that
consumer. It must preserve the authorized Linux session and real Steam
results, with Steam receiving the actual game lifecycle. No licensed
Windows gameplay or return was demonstrated in this run.
The source, binary and receipt hashes are in `run83.air118_single_session_steamworks_binary_and_loader_control`.

### Host control — the real ARM64 client creates SteamClient023

A separate unauthenticated LinuxRunner host fakefs loaded the same
Air library. The genuine CreateInterface factory returned a
SteamClient023 object and result 0. A deliberately unknown interface
returned no object and result 1. The consumer never called methods on
the object or moved guest pointers into native Wine. No Steam GUI,
Steam pipe, active login, license decision or game was used.
The next gate is the genuine Linux client connection through a
bounded guest consumer under the retained Steam session.
Exact fixture and receipt hashes are in `run83.host_single_session_steam_client_023_factory`.

### Host control — a SteamClient023 factory object is insufficient for IPC

On the selected Air, CoreDevice still reported Build 118 and the Lab
owner. AXe showed another process in the foreground. There was no
device input, install or restart.

In a fresh sparse host LinuxRunner fakefs, the exact Air ARM64 library
again returned factory code 0 for SteamClient023. The probe then called
the API's [CreateSteamPipe](https://partner.steamgames.com/doc/api/ISteamClient#CreateSteamPipe)
with no Steam client running. It returned zero, so there was no pipe
to release. The missing-library control returned 3 and the unrelated
glibc control returned 4. The tested interface declaration and the
LinuxRunner, client, probe, glibc and result hashes are recorded in
`run83.host_single_session_steam_client_023_pipe_without_client`.

This separates a loadable Valve interface from an actual connection.
The next comparison uses a matching running Valve client in an
isolated host guest before testing the Air's retained Linux session.
This test made no global-user or license query and did not exercise
Madeira gameplay or return.

## Run83 follow-up — put the same Play attempt identity in the Wine receipt

The private captured Dock path now passes its current capture sequence
and report token to the initial Wine pthread entry. The token uses the
same lowercase UUID text as the Dock receipt and goes through the C
call, with no environment transfer. The Wine monitor copies it into
the new generation before thread creation. Creation failure retains
the identity and errno. A later ordinary generation clears the tag.
The Wine receipt's schema 3 carries the two fields alongside actual
initial and server joins. Native systems, directories, credentials
and Valve launch checks stay on their existing paths.

The host tests exercise the real C initializer and pthread observer.
They reject malformed tokens, confirm ownership after mutating the
input record, preserve identity through failure or a real fixture
join and clear it on the next ordinary generation. The Swift parser
test verifies that the active sequence's token agrees with the
report filename and receipt, including refusal for another sequence.
One test fixture still called the older C signature with four
arguments on the first compile. The corrected fixture passed in a
fresh directory. The controls contain no genuine game execution.

Reproduce with `test-wine-initial-join.py` and `test-dock-selection.py`
under `experiments/linux-steam/tools` in fresh private directories.
Build99 uses the Build98 private app recipe with Runtime96's exact
archives and `--build-number 99`. The finished ARM64 link confirms
the Swift path, C validation and entry, actual thread creation and
session receipt calls. The bundled Dock PE remains byte-identical
to Build98. Build99 is unsigned and uninstalled. Hashes and private
artifacts are at `run83.bind_dock_attempt_to_wine_generation`.

The new Air read found Build93 PID 31278 at health 4199, the same 632
frames and Ori crop, and zero Play. No input or lifecycle action.
When the real game path is available, compare both receipts by process,
capture and token before interpreting their results. Valve's game-ended
observation and a Wine generation join still leave process resources
and same-app Steam return unqualified. Build94 remains the signed
candidate for the pending Air refresh test.

## Run83 follow-up — correlate the captured Play with Dock's real child-game report

The pinned Madeira Dock already emits `launch-game-running` and
`launch-game-ended` from Valve's game-running query. Its end event
requires that Valve previously reported a running game. The iOS
allowlist previously dropped both names. The private Lab now retains
them and assigns a new report filename to each claimed Play attempt.
The original Windows host writes this file using its existing
`MADEIRA_STEAM_HOST_LOG` destination. The normal Dock report path stays
in use for launches without a Lab capture.

The private reader accepts reports for the current filename and
launch claim. On changed observations it writes a numeric JSON
receipt with the captured sequence, attempt token, Valve result,
running/ended observations, client shutdown and Dock exit status.
It excludes credentials, paths and raw report text. A disk receipt is
only useful with its matching attempt token and a fresh sample. These
signals are separate from actual gameplay, native Wine teardown and
authorization to resume Linux.

The host test uses the actual adapted report parser with fixture lines.
It rejects the canonical report and an older attempt, separates partial
lines and a result-only report from a running game, suppresses duplicate
observations and gives retries on the same capture a new filename.
Run `python3 experiments/linux-steam/tools/test-dock-selection.py "$NEW_PRIVATE_OUT"`
on the Mac. The first added fixture failed to compile due to Swift
operator whitespace. The fresh corrected run passed, including prior
C mapping, selection and concurrency regressions.

Build98 uses Runtime96 and the Build97 private recipe with
`--build-number 98`. Full Xcode build, packaging and the final ARM64
calls from native submission and report polling pass. The packaged
x86-64 Dock executable is byte-identical to Build97 and contains all
four observed field names. No signed device install or Valve binary
change. Evidence at `run83.correlate_play_with_actual_dock_report`.

Air Build93 PID 31278 still reports 632 frames and zero Play at health
4152 with the same Ori crop. No input, restart or upgrade. Keep signed
Build94 as the next refresh candidate once authorized. A real Play, game
interaction and observed cleanup are still required before adding the
same-process Linux return.

## Run83 follow-up — serialize the captured request into native startup

The captured Play now holds its Dock slot before the private app awaits
Steam launch configuration. A second attempt exits before it can touch
the first attempt's preparation or cleanup. The exact sequence is
checked again before closing the native library connection. The original
authentication, configuration, executable recheck and launch path stay
in effect.

A synchronous validation failure or asynchronous preflight failure
releases the preparation and leaves the captured request available.
The two known failures before Wine or wineserver starts also release it:
JIT missing at entry and JIT pool allocation failure. The private hook
cleans Dock state before releasing it. Once native startup is submitted,
there is no release based on a timer or the initial Wine body exit.
Keeping the slot until proven native teardown is still necessary.
Ordinary Dock launch selection retains its original behavior.

Run `experiments/linux-steam/tools/test-dock-selection.py "$NEW_PRIVATE_OUT"`
for the host controls. One of eight concurrent attempts acquires a
captured request. Stale releases and discard during a claimed attempt
are refused. A pre-Wine release permits retry with the same sequence.
The actual C request mapping, Dock metadata matching, launch-option
selection and previous checks also pass. Generated source checks put
both safe runtime releases before wineserver startup.

Build97 uses the Build96 private recipe and exact Runtime96 archives
with `--build-number 97`. The full iOS build succeeds. Final ARM64
disassembly links the private Dock preflight claim, native submission
and both pre-Wine failure releases. The build is unsigned and uninstalled.
No post-game claim retirement or return was added. That boundary
still requires a real licensed game and observed native cleanup.

Air Build93 PID 31278 at health 4100 still has 632 frames, zero Play
and the same Ori crop. No device lifecycle or input operation occurred.
Build94 remains the signed isolated refresh candidate. Once the Air
accepts genuine Play, observe whether the correct capture reaches the
native Dock path and collect the real game/exit receipts before retiring
the request. Evidence at `run83.exclusive_captured_dock_preparation`.

## Run83 follow-up — show the accepted shared-library Play request

The Lab now shows an Exit Steam hint while an accepted Play request from
its physical shared library is pending and the Steam viewer is active.
The native receipt includes the pending sequence separately from the
latest inspection. A later busy inspection can update the latest status
without overwriting the first request. Capture disabled, discard and the
default library leave the hint absent. The hint clears as the viewer
drains. The genuine Steam menu still controls exit. Native game setup
still requires actual Linux exit, display and backend drain, file
revalidation and the existing Madeira launch and license checks.

ASan/UBSan controls ran an ARM64 fixture through the actual LinuxRunner
bridge on the host and exercised capture on and off, default storage, duplicate
and concurrent requests, and discard. The Windows fixture is inspected
without execution. The extracted Objective-C method passes eight refusal
cases plus display and clearance on a simulated native UI. The original
native setup and restart controls and the real numeric health writer
also pass. The first fixture compile hit conflicting linkage declarations
on two stubs after importing the real policy header. The corrected fixture
passed in a fresh directory.

Reproduce with `test-native-setup-entry.py`, `test-navigation-health.py`
and `test-capture-launch.py --dock-storage` (also with `--capture-off`) from
`experiments/linux-steam/tools` in fresh private output directories.
For iOS, replay Runtime94's ARM64 compile commands for GameFilePolicy,
LabBridge, NativeKernelLog and the RFB-updated LinuxSteamViewController,
refreshing every consumer of the policy observation struct in a fresh
archive. Build the private app with the Build95 recipe using
`--build-number 96` and that archive. Build96 passes final ARM64 audits
for the policy, viewer and receipt call sites and includes the Build95
thread observation. The reversible reserve remains a separate unlinked
component. Build96 is unsigned and uninstalled.

A fresh Air read at sequence 4035 found the same Build93 PID 31278, 632
frames, zero Play and the unchanged Ori crop. No device action. Build94
remains the isolated signed refresh candidate. Once a genuine Steam Play
request is observable, use Steam's own exit menu and compare the live
pending sequence with the staged request after actual resource drain.
No licensed game or return cycle is verified. Evidence and private hashes at
`run83.shared_play_capture_manual_exit_hint`.

## Run83 follow-up — exercise Steam’s own graceful close command

Air Build93 PID 31278 health 2049 still shows 632 frames, zero Play
and a byte-identical Ori crop. No input, app stop or deployment.

The programmatic close candidate uses the genuine compiled ARM64 Linux
client under the same guest session. The test uses separate clones of the
stopped unauthenticated fakefs, an owned Xvfb and numeric X11 samples.
In the first control the 400×129 updater window was enough to trigger
the request. Steam forwarded the command, and the requester returned 0,
but the original client returned 1. An initial result parser mistakenly
looked under `windows`. The saved numeric sample confirms the one mapped
window and its size. The second control waited for a larger mapped window.
The original client still returned 1 before any request. Both logs
record the known `controllerxinput_linux.cpp:31` pipe assertion. This
discriminates the startup failure from a confirmed clean shutdown.

Compared with the second, the third control changes only the LinuxRunner packet-pipe archive,
using the existing Run28 patched archive and the same host CLI main
object, libraries, cutoff and cloned guest inputs. It reached a mapped 700×350 window without the earlier controller assertion. The second client forwarded the shutdown command and returned 0. The original client had no observed exit when the 340-second host limit stopped its own test. This does not qualify a clean programmatic shutdown.
All three use the same official Steam executable bytes. The mapped
window does not establish interactive login or Library.

To reproduce, link the existing `host/ish.p/main.c.o` with
`run28/host-no-profile/packet/libish.a`, `host/libish_emu.a` and
`host/libfakefs.a` using `xcrun clang ... -lm -ldl -lsqlite3`.
On a fresh offline clone of `run52/x11-state-clean-root`, run the
private `v3-guest.sh` recipe with the linked CLI as
`ish -f "$NEW_FAKEFS" /bin/sh -c "$(cat "$PRIVATE_GUEST_SCRIPT")"`.
The script waits for a mapped window of at least 500×300, invokes
`./steamrtarm64/steam -shutdown` in the same guest, and waits for the
original client. The output distinguishes forwarding, original exit
and startup before the request. No Valve binaries, roots or raw logs
in Git. Evidence and hashes at `run83.genuine_steam_graceful_quit_command_host`.

The Air still needs a visible wake or authorization to upgrade to
signed Build94. Preserve the existing user-driven exit path. For a
programmatic close, the next discriminator is using the complete
known-good Run28 host frontend composition and comparing a forwarded
request with its previously observed manual close, after genuine UI
readiness. Continue to require natural exit and the release boundaries.

## Run83 follow-up — retain the empty file reserve across sequential runtimes

The latest read-only Air sample was still Build93 PID 31278 at health
2022. The guest crop matches the previous Ori screensaver byte for byte.
Frame callbacks remain at 632 and Play at zero. No input or lifecycle
action. The signed Build94 remains the next refresh candidate.

The Lab's shared-file reserve now supports an isolated reversible
transition once its last Linux backing is released. While suspended it
retains its existing 16 MiB PROT_NONE address range and admits no shared
file allocations. Only the matching suspension token restores
allocation. An older token fails, and an unexpected release into the
suspended range makes the reserve non-resumable. Suspension performs no
map or unmap operation. The current native setup still uses terminal
drain. These APIs require the caller to prove runtime quiescence on both
sides. This preserves the mapping prerequisite for a future return and
supplies no evidence about Wine address headroom while holding the range.

Thirteen ASan/UBSan Darwin modes passed, including stale tokens, refusal
with a live span, late-release poisoning and 800 concurrent allocations.
Fourteen controls using the pinned LinuxRunner mmap, realfs, PTE and
fd paths passed. A live fork alias blocks suspension until its final
PTE is released. During suspension an injected native ENOMEM stays
ENOMEM, with no new PTE or retained fd reference. After resume a real
shared mapping sees the byte written via a native alias and writes back
to it. ASan/UBSan cover the changes and control path, with the prepared
unchanged dependencies reused. No iOS memory pressure was simulated on
the Air.

Reproduce with fresh private output directories on easystore:

```sh
lab=experiments/linux-steam/tools
python3 "$lab/test-shared-file-reserve.py" "$NEW_DARWIN_OUT"
python3 "$lab/test-shared-file-reserve-integration.py" \
  "$LINUX_LAB_ARTIFACTS" \
  "$LINUX_LAB_ARTIFACTS/run82/shared-reserve-real-hooks-host-v3/libish.a" "$NEW_LINUX_OUT"
```

The implementation compiles as an ARM64 iOS object. No app was linked,
signed or deployed with the new reserve operations. Evidence and hashes
at `run83.shared_reserve_suspend_resume_host`. Once genuine Play is
observable, check the qualified Linux shutdown and actual Madeira
launch, then use the Wine receipt to identify session-owned resources
that survive game exit before wiring the reversible reserve into the
return path. Reliable return still requires device evidence.

## Run83 follow-up — measure threads that outlive the initial Wine join

Air Build93 PID 31278 reported health 1936, 632 frame callbacks and zero
Play requests. Its latest guest crop matches the earlier Ori screensaver
byte for byte. No device input, termination or installation. Build94
remains the signed candidate for the later-viewer refresh experiment.

The private native Lab now snapshots process-local Darwin thread IDs
immediately before the initial Wine pthread starts and compares them
after its observed join. It excludes the observer itself and records
only counts and sample status in the bounded Wine receipt. Sampling
failure, an incomplete join, and a stale generation give no counts.
The sample can contain unrelated app threads and cannot see ownership
by Wine, persistent state on baseline threads, mappings, GPU work or
storage. The native setup's current return gate is unchanged.

The current Wine startup calls `winios_freeze_watch_start` after opening
its log. That function starts an app-lifetime watchdog and supervisor.
Their existing stop policy is one concrete reason to distinguish the
sample from a count of remaining guest Wine workers.

The real pthread control holds a second thread alive after the initial
thread's join. It reports one post-baseline thread, then zero after
that worker is joined. Both the normal and initial-create-retry paths
produce that result under ASan/UBSan. The previous TLS destructor,
server outcomes and observer failure controls still pass. Reproduce with
`python3 experiments/linux-steam/tools/test-wine-initial-join.py "$NEW_PRIVATE_OUT"`
on the active Mac. The changed C also compiles to an ARM64 iOS object.

Unsigned Build95 reuses Build94's exact Linux runtime archives and adds
the private Wine receipt sampling. Reproduce the Build94 private app
recipe with its prior prepared source as the read-only payload source,
the same dependency root, `--build-number 95 --madeira-setup
--observe-wine-initial-join --build`, and a fresh output directory.
The final ARM64 Mach-O links the sample before pthread creation and from
the post-join receipt, and uses the self-process Darwin APIs. No sign,
installation or on-device census. RFB recovery, genuine Play, licensed
game and same-app return are still open. Audit and private evidence
hashes at `run83.build95_post_join_process_thread_census`.

## Run83 follow-up — signed Play path and late Air93 activity

Read-only Air4 observation found the same Build93 PID 31278. Over
310.001 seconds between health 1866 and 1897 the guest crop and 632
frame callbacks remained unchanged, with dispatch sequence 4 and zero
Play requests. Meanwhile the shared-file reserve completed 20 additional
maps and 23 releases, bringing its live span count from three to zero.
Guest file-memory activity continued during the visible stall. These
counters do not identify the active guest process or the stuck display
layer. No Air input, termination or installation occurred.

Audited direct ARM64 calls in the exact signed Build94 binary. The
retained frontend installs the bundled compatibility tool, then checks
the captured request, maps its Windows path, binds the shared library
to the isolated prefix and calls the Dock staging entry. The setup
button revalidates the staged ID and drains the reserve before opening
Madeira. Wine startup is wired to the initial-thread observer. This
qualifies the linked paths. Their interactions require a genuine Steam
Play request on the Air.

The host interpreter ran the actual signed package's ARM64
`ideck-madeira` executable and both matching VDF files in a fresh clone
of the offline fakefs. ASan/UBSan instrument the Lab control. The pinned
LinuxRunner archives are uninstrumented. The executable installed
through the actual VFS, made exactly one native bridge request and
received the expected diagnostic status 125. The outer control exited
zero. Reproduce with the Run8 installed-helper recipe and Build94's
`LabCompatibility` folder, using a fresh clone of
`run52/x11-state-clean-root` and a short temporary socket path. No
Steam account or Windows execution was involved in this control.
Private evidence and hashes at
`run83.build94_signed_play_chain_and_late_air93_activity`.

Preserve the old Lab pending a visible wake or authorization to upgrade.
Build94's next Air discriminator is the second bounded refresh after a
reproduced stall. Then choose an owned Windows title in the isolated
shared library and observe genuine Steam Play, licensing, launch, exit
and return. No repeated game cycle has been verified.

## Run83 follow-up — Build94 signed, active Air93 preserved

Signed a separate, private copy of the exact audited Build94 app using
`tools/resign-app.py` and the user-renewed Build93 development profiles.
Both profiles still match the original team and certificate, exact Air
and exact main/helper bundle IDs. Deep-strict signature verification,
embedded profile equality, and unchanged Mach-O `__TEXT,__text` passed.
Both profiles expire November 29 UTC. No new profile request or account
change. The unsigned Build94 original is intact.

Build93 PID 31278 remained observable. Health advanced to 1866 while
the guest crop and 632 frames remained unchanged from the post-wake
Ori screensaver. Play remains zero. No additional input or restart.
Preserve the old Lab while awaiting an observed wake or specific
permission to end it and install Build94 in place. On Build94, wait for
real Steam content, then test the second refresh on the reproduced idle
stall. Steam Play, Windows execution and return are unverified. Private
binary, profile and screen artifacts remain outside Git. Hashes at
`run83.build94_signed_candidate_live_air93_preserved`.

## Run83 follow-up — allow one later refresh in the same viewer

At 15:30 EST Air Build93 PID 31278 still had 632 frames and zero Play
requests. The guest crop matches the previous post-wake Ori screensaver
byte for byte. A later sample advanced health from 1785 to 1835 with
the same frame count and crop. No further Air input, relaunch or
installation.

Build93 uses its only full-frame refresh during initial Steam startup.
The late stalled view cannot request another one in that connection.
The Lab-only change admits a second explicit refresh after the first
write succeeds, a three-second quiet interval passes and decode progress
is observed. It refuses bursts, writes while another refresh is pending,
and a third request. No automatic request. Main-queue receipts carry a
sequence so an older sample or replaced viewer cannot overwrite a newer
one. RFB supplies no request ID, so decoder progress is an admission
condition rather than proof of a specific reply.

Run the existing Build93 RFB loopback recipe in a fresh directory. All
ten sanitizer cases passed with the new adapter. The same test fixture
linked with the Build93 generated adapter fails on the second request.
The first private fakefs clone timed out before any guest launched.
In a second clone x11vnc startup exceeded the 12-second socket list
window. With a fresh clone and a longer copy and listener window,
the isolated fakefs/Xvfb/x11vnc repeat control on the pooled
generated source receives three identical frames on one connection:
initial, first manual refresh and second manual refresh. No pool
exhaustion. Private outputs and exact hashes are indexed in
`run83.build94_bounded_second_display_refresh`.

Replay the Build93 two-object archive replacement and private Xcode
build with fresh paths and build number 94. Final ARM64 package and
linked call-site checks passed. Build94 is unsigned and uninstalled.
Keep Air93 live. A physical tap on the actual idle artwork is still
the next discriminator for this session. If a later deployment of a
new Lab is authorized, test the bounded refresh on a reproduced stall.
Steam Play, game execution and reliable return are still unverified.

## Run83 follow-up — Air Build93 Big Picture, selection and idle recovery

The delayed result of the earlier Big Picture click is genuine on
Air Build93 PID 31278. At 10:45 EST the active session showed a full-screen
Steam loading animation, then rendered Big Picture's recent-game row and
news. Game covers filled in. The single fixed Right action advanced the
native sequence 2 to 3 and the screen shows Ratatan replacing Tomb Raider
as the focused game. This proves a real directional response. It does
not establish a complete Library or licensed game launch.

At 15:27 EST the same Lab was still alive but displaying Steam's Ori
screensaver. One fixed wake changed the native input acknowledgement
from 3 to 4. Frame count remained at 632 through health 1775 and the
pre/post 2010x1200 guest crops are byte-identical. This demonstrates no
visible wake in the observed interval. Native acknowledgement cannot
establish a socket write or guest delivery. The periodic X11 watcher
had exhausted its 120 rows before this attempt. The unchanged bounded
native log does not verify later guest fault state. No Play request.

The next discriminator is one physical tap in the idle artwork and the
actual response. Preserve the active Lab, avoid another scripted wake or
a second full refresh, and hold game selection until an interactive
surface is visible. Any game terms remain user-only.

Exact samples and artifact hashes are recorded under
`run83.build93_genuine_bpm_and_idle_transition`. No app upgrade or
restart. Only the existing Air Lab session was observed or navigated.

## Run83 follow-up — Air Build93 starts after user trust

The user's photo showed the Lab listed as Verified while the device
reported Unable to Trust. The user subsequently confirmed it was ready.
Rechecked the installed Build93, found no existing Lab process, then
started the isolated Lab once using `linux-steam-retained-frontend`,
`ISH_JIT=0`, `ISH_JIT_BLOCK_LIMIT=200000`, and `TERM=dumb`. Actual Air
PID 31278 emitted fresh Build93 diagnostics. No reinstallation,
restart, or automation of trust or credentials.

The real Steam extractor was visible. Valve's bootstrap log records
update completion at 15:36:51 UTC and then installation verification.
During the post-update black interval, actual X11 state rows changed
focus and mapped surfaces. The first two bounded native log snapshots
reported no guest faults or mmap failures. This observation is limited
to those snapshots.

Actual signed-in Steam desktop chrome appeared before the main content
was ready. One fixed Library click later reported input sequence 1,
with a black viewport and moved cursor. Two samples had 213 frames.
One full refresh wrote successfully. Its same-viewer receipt counted
235 to 236 started and completed updates over 2121 ms. The physical
guest crop changed and the controller frame count reached 243. The
Library flyout became visible again, with black main content. This
rules out an entirely stalled decoder during the captured interval.
RFB updates do not identify their request or prove the refresh caused
Steam to paint. A later click on the visible Big Picture control
advanced input sequence to 2, while the screenshot still showed the
desktop and not Big Picture. No Play request or game execution.

Preserve the live Air93 session. If the Library menu is present, ask
for one direct physical tap on Library > Home and use the actual game
list or continued black screen as the next discriminator. Do not
repeat the one-shot refresh or relaunch this active Lab. The Air
trust gate is resolved for this observed execution.

Exact build, LinuxRunner pin, signed and normalized text hashes, before
and after screens, and diagnostic receipt hashes are indexed at
`run83.build93_launch_after_user_trust`. Raw screenshots and logs remain private.

## Run83 follow-up — Build93 installed on Air, developer trust pending

The user ran the `ExistingProfiles` project. Both new development
profiles match their exact Lab bundle IDs, the selected Air, original
team and existing Apple Development certificate. They expire November
29 UTC. The disposable Build93 copy passed deep-strict verification,
embedded profile checks and byte-identical Mach-O `__TEXT,__text`.

After the user's explicit approval to end Build86 and upgrade, matched
its installed bundle, installation UUID, PID and live health receipt.
It still counted 17022 frames and zero Play requests. CoreDevice sent
one normal termination to that exact process and confirmed the old
bundle had no running process. One same-ID in-place install succeeded
and device readback reports Build93. Copying the old numeric diagnostic
receipt after installation returned identical bytes. No uninstall.

The first launch command failed locally because options followed the
bundle positional argument. Corrected the ordering and used the same
retained-frontend interpreter mode as Build86 (`ISH_JIT=0`). CoreDevice
returned 10002. The Air screenshot explicitly shows Untrusted Developer
and the process list confirms no Build93 process. The user must finish
the device's trust prompt. Do not reinstall. Once trust is confirmed,
check for an already running Lab, otherwise launch the installed Build93
once, then verify physical screen, Linux startup and input. No Linux
crash or Steam/Play/game/return evidence from this attempted launch.
Hashes and private artifact references are in
`run83.build93_approved_air_upgrade_trust_gate`.

## Run83 follow-up — replay the prior CLI signing preflight

Run2 used an already issued Air development profile for the isolated
Lab bundle. Run50 signed a disposable app and helper copy with a still
valid exact pair. The successful steps were `tools/resign-app.py`,
deep-strict `codesign` verification, then CoreDevice on an idle Lab.
Those records do not show CLI issuance when authorization was absent.

For Build93, check local provisioning stores, Xcode archives and
iDeck/Madeira DerivedData, prepared private Lab packages and named
local IPAs. Inspect only profile metadata with `security cms -D` and
match both bundle IDs, the established App ID prefix/team, exact Air,
development permission, and certificates held by the existing signing
keychain. The scoped scan decoded 119 profile entries, including
archive duplicates. It found zero unexpired matches for either role.
The newest exact main and helper expiry times are recorded in
`run83.build93_cli_reuse_history_profile_search` as UTC values. No new signing or
installation was attempted with expired assets.

The CLI was already running in the user's Aqua bootstrap. `xcodebuild`
documents provisioning access via an authorized Xcode account or, where
supported by the team, an App Store Connect key. The previous managed
CLI retry returned `No Accounts`. No account state was inferred from that
error. CoreDevice still found the prior Lab process on the exact Air with
no passcode required. The live Lab and working app were left in place.
Resume standard CLI re-signing when an exact valid pair is issued. Genuine
Play, Windows execution, and repeated return remain open.

## Run83 follow-up — recheck Air and provisioning after the user unlocked

At 23:46 EST the selected Air's CoreDevice lock-state command succeeded
with `passcodeRequired=false` and `unlockedSinceBoot=true`. The same
Build86 PID 29952 showed the same white guest crop, 17022 frames and zero
Play. Health had advanced to 25679. No input, termination, or install.

Retried only the official `xcodebuild -allowProvisioningUpdates`
automatic managed profile mode with `Apple Development`, the existing
team, the two original Lab identifiers, and the selected Air. The CLI
returned 65 with `No Accounts` and no matching profiles. The local
development identity remained available and none of the four scanned
profiles was a valid exact main/helper match. The CLI result does not
establish the status of an Xcode GUI account. No device registration
flag or authentication automation was used. The preserved Build93
binary SHA-256 matches its prior ARM64 audit.

The Air can be observed now. Deploying Build93 still requires the two
valid development profiles covering the Air and existing certificate.
When they are available, sign a copy and check whether the existing Lab
is safe to replace. The next physical test remains one full refresh on
a reproduced white screen, with a before/after crop and viewer counters.
No new Steam interaction, game execution, or return proof. Exact hashes
and the redacted provisioning result are in `run83.build93_after_air_unlock`.

## Run83 follow-up — full refresh of a quiet real X11 desktop

At 21:15 EST the selected Air still returned Build86 PID 29952. Health
reached 24774, the frame count stayed at 17022, Play remained zero, and
the white guest crop matched the earlier observation. The read-only
profile inventory again found no exact valid main/helper pair among four
entries. No device input or lifecycle action.

Test the narrower hypothesis that an idle x11vnc cannot deliver a static
frame on a full refresh after the first incremental request. A real
1280x800 Xvfb/x11vnc pair ran twice under LinuxRunner, in separate private
fakefs copies, with the Lab viewer and framebuffer pool. The generated
RFB implementation matches Build93's source byte for byte. Each run
observed one initial frame, one incremental write with no additional
frame during the idle observation, then one accepted full refresh and
a second decoded frame byte-identical to the first. Both finished with
two decoded updates, two published frames, and zero pool exhaustion.
This rejects the hypothesis on this host fixture. It demonstrates that a
freshly decoded frame can be visually identical, including during a
successful refresh. The Air white-screen cause remains open.

Run the following from the experiment root after verifying the stopped
host source root and idle port 5993. The first run passed. Its initial
replay was refused before starting a guest when a historical test's
temporary filename existed in the source root. The final runner uses a
dedicated name and cleans it up within its own cloned guest. The second
run passed with the final runner and left the source database unchanged.

```sh
python3 experiments/linux-steam/tools/test-real-x11-refresh.py \
  "$PRIVATE_LAB/host/ish" "$PRIVATE_LAB/run52/x11-state-clean-root" \
  "$NEW_PRIVATE_OUTPUT"
```

Hashes, package binaries, host receipts and Air snapshot metadata are in
`run83.real_guest_static_x11_refresh`. Build93 remains unsigned and
uninstalled pending matching development profiles. Once safe to upgrade,
compare the actual Air refresh counters with its framebuffer count and
guest crop. If decode and publication advance but the Air still displays
white, inspect current X11 composition before changing the transport.
Steam Play, a licensed game, and repeatable return are all unverified.

## Run83 follow-up — distinguish an incomplete RFB update from a quiet display

At 16:10 EST the exact Air Lab still returned Build86 PID 29952, health
22941, 17022 frames, zero Play, and a white guest crop matching the prior
readback. No input or lifecycle action. A fresh read-only profile check
found zero exact usable Air main/helper entries among four. No repeat of
the failed account/provisioning probes.

The existing one-shot Lab refresh receipt confirms a local write. The
new before/after connection counters distinguish no framebuffer update
started, a partial decode, and a complete decode. Sample again once,
nominally two seconds after the successful write, only if the same viewer
is still attached. Count a decoded message even when it has no rectangles.
These are numeric observations; an RFB server update carries no request ID.
Confirm visible changes separately with frame counters and a screenshot.

Use the Run83 `wake-wire-v2` host recipe with a fresh output directory.
All nine real loopback cases passed under ASan/UBSan. Including the first
good frame, the silent, partial, and empty-update cases respectively show
started/decoded/published counts of 1/1/1, 2/1/1, and 2/2/1. The complete
pixel update delivered a second verified fixture frame. The existing
lifetime and wake cases passed in the same suite.

Use the exact runtime90 evidence commands for the RFB source generator
with frame-pool enabled and the two ARM64 adapters (`LabRFBClient` and
`LinuxSteamViewController`). Redirect their outputs and generated include
path to a fresh tree, copy the runtime archives, and replace those two
objects with `xcrun ar rcs`. Member checks confirmed that only those two
objects changed, excluding the archive symbol index. The original runtime
hashes and LinuxRunner pin match. Run the Build92 private app recipe with
this new runtime tree, fresh app output, and build number 93. Xcode and
package checks passed. The final Mach-O contains both atomic increments,
both loads and the controller's baseline/request/delayed sample calls.
See `run83.build93_refresh_decode_progress` for hashes.

Build93 is unsigned and uninstalled. Once both matching Air development
profiles are available and the existing session can be safely replaced,
reproduce the white screen, send one full refresh, and compare the new
receipt with a real guest crop and independent frame count. The current
bridge still returns diagnostic125. No Windows game cycle or stable
return has been observed.

## Run83 follow-up — Build92 CLI provisioning renewal attempt

At 13:01–13:03 EST, the previous Apple Development identity was still
available in the local keychain. Both archived Lab profiles had expired
at 04:42 UTC on November 20. An isolated two-target `xcodebuild`
`-allowProvisioningUpdates` probe first used manual signing and the two
exact historical profile names. Xcode declined both with no matching
profile. A second probe targeted the selected Air and used automatic
signing with the exact certificate, which Xcode rejected as conflicting
settings. With Xcode's documented `Apple Development` identity type,
automatic provisioning returned `No Accounts` and no matching profiles.
All three probes exited 65. The two bundle IDs and existing team were
used throughout. No device registration flag was supplied. A fresh scan
of four local profiles still found no usable exact Air main/helper pair.
This is the CLI account/provisioning result for this invocation. App
compilation and runtime were not exercised by these probes.

Read-only Air observation confirms existing Build86 PID 29952, health
sequence 21819, 17022 frames, zero Play and the same white guest crop.
Build92's unsigned binary hash still matches its prior audit. There was
no Lab termination, signing of Build92, install, or device input. Obtain
the two renewed development profiles from an authorized Apple Developer
session. Require exact bundle/extension, Air device, existing certificate
and validity matches before signing a copy of Build92 and rechecking
the active Lab. See `run83.build92_cli_profile_renewal` for hashes and
results. Play, game execution, return and stability remain unverified.

## Run83 follow-up — recheck the selected Play request before native Dock handoff

At 11:01 EST the exact Air still showed Build86 PID 29952, health
sequence 21082, 17022 frames and zero Play submissions. The guest crop
matched the earlier white image with cursor. Read-only inventory at
11:01:32 EST found zero valid exact Lab main and helper profiles among
four entries. The running session was left in place.

The Lab-selected Valve option could survive a stale request or missing
shared executable while native Dock asynchronously finished its Steam
connection preparation. Carry its capture sequence with the option.
After preparation and the existing JIT/session checks, verify the same
staged sequence and recheck its physical executable through the retained
shared-library descriptor. Refuse on error before the existing Steam
sign-in handoff. A normal Dock launch with no staged request keeps its
usual launch option and needs no shared-library check.

Run `test-dock-selection.py` with a new private output. Its Swift/C
controls passed matching, stale/replaced, and late missing file cases,
as well as ordinary Dock, real sparse launch-option keys, and request
ownership. Run the existing `test-capture-launch.py --dock-storage`
against the pinned Lab host archives with a new output and the recorded
LLVM/MinGW tools. Its sanitizer control passed the real Linux ELF bridge
and shared-file revalidation. It inspected the included own PE fixture.

Replay the Build91 private app command with the unchanged
`runtime90-late-recheck`, fresh output, and `--build-number 92`.
Unsigned Build92 passed Xcode and package validation. The final ARM64
Dock async resume calls the validation after its Wine session check and
before the existing Steam handoff. Builds, dependencies and device
observation are indexed in `run83.native_dock_final_shared_recheck`.
Build92 has neither been signed nor installed. The exact valid Air main
and helper profiles are still required for a fresh deployment. Once
deployment is available and the prior session is safe to replace, check
a physical full-frame refresh before attempting Steam Play. The bridge
still returns diagnostic125. Windows gameplay, return and repeat
stability remain unverified.

## Run83 follow-up — separate wineserver return from pthread join

At 05:55 EST Build86 PID 29952 still reported 17022 frames, zero
Play, health sequence 19251 and the same white guest-area crop. No
Air mutation. A read-only inventory at 05:57 EST again found no
valid exact profile for the Lab main app or helper.

A successful server pthread join does not establish whether
`wineserver_main` actually returned. In the private Lab adaptation,
the normal return now carries a distinct zero or nonzero token.
The existing early `pthread_exit` path carries neither. A failed
join, no handle, or unrecognized outcome cannot produce a known
main result. The existing bounded native receipt records the new
numeric field. Production bridge sources and runtime guards are
unchanged. This supplies one exit observation, not full Wine
cleanup or consent to restart Linux.

Run `test-wine-initial-join.py` with a new private output. Three
host sanitizer modes passed. Real pthread joins used the exact
generated stop routine and generated return values, including a
thread directly exiting with `pthread_exit(NULL)`. Existing
initial-thread TLS, observer failure and server-join controls
also passed. The actual ARM64 iOS bridge and observer objects
partially link.

Fresh unsigned Build91 reuses the exact qualified runtime90 input.
Replay the Build90 app command with that runtime, new output and
build number 91. Its Xcode package and final ARM64 symbol audit
pass, including the token call after server main, separate
fatal-exit call, actual join call and the receipt field. See
`run83.wineserver_main_result` for hashes. No sign or install.

Next on Air still requires the exact valid main/helper development
profiles and the completed or explicitly authorized end of the
old session. The compatibility bridge remains diagnostic125.
Neither Windows gameplay nor repeated return to Steam is verified.

## Run83 follow-up — full Build90 late-handoff link

At 00:50 EST Air Build86 PID 29952 still reported 17022 frames and
zero Play, with health sequence 17419 and the same white guest-area
crop. There was no device mutation. At 00:50:37 a read-only inventory
of four local signing entries found zero valid exact matches for the
Lab main app or helper. The current session remains in place.

Fresh unsigned Build90 completed the full Xcode build and package
validation with the Build89 feature flags and the same LinuxRunner
pin. Use the Build89 runtime and app commands with newly named private
paths and build number 90. The final ARM64 Mach-O's exact setup method
contains the physical-file recheck and exact sequence rollback before
the ordinary terminal reserve drain and native setup factory. It
also contains the explicit restart's C discard call and the one-shot
RFB refresh handler. Host-tested controller and Swift bridge source
hashes still match. Build90 has not been signed or installed.

The evidence index `run83.linked_build90_late_recheck_candidate` contains
exact final call sites, source/dependency and artifact hashes. No
cause of the white frame or on-device fix is claimed. Use a matching
valid Air Lab main/helper development pair and preserve the old
session until it ends or there is specific authorization to stop it.
Then test a single physical full-frame recovery before attempting
Play and native launch. Windows execution, return and repeat
stability remain unverified.

## Run83 follow-up — recheck again before opening native setup

At 19:45 EST Air Build86 PID 29952 remained alive, with health 15587
and no new frames beyond 17022. The white crop hash matched and Play
remained zero. There was no device action. A read-only scan of four
local entries found zero valid exact development profiles for both
the Air Lab main app and helper.

A file can become unavailable after post-drain validation while the
user considers opening Madeira. Reuse the exact sequence/file check
on that action before the terminal reserve drain. On failure, retire
only the matching Swift snapshot. Keep the C request until the user
chooses the existing discard-and-restart action. A conflicting Swift
sequence leaves both sides untouched and blocks setup. No new
automatic restart, Wine admission or licensing behavior.

Run `test-native-setup-entry.py` and `test-dock-selection.py` with
fresh private outputs. The exact controller methods with counted
stubs verify no terminal drain or setup on either recheck failure
path, and no automatic Linux restart. The real Swift C ABI refuses
zero and wrong sequence values before accepting the exact one.
Both host regressions passed. Separately compile the ARM64 iOS
controller with the recorded runtime89 flags and the Swift bridge
with the harness's extracted model definitions. A relocatable link
resolves the discard symbol. This change is not in the earlier
Build89 binary and has no new final App, signature or Air test.

Commands, source, dependency and artifact hashes are in
`run83.staged_file_recheck_before_native_setup`. The current Git
window still excludes commit and push. Preserve active Air86. A
valid exact main/helper profile pair and a completed or specifically
authorized end to the current Lab are still needed before physical
testing. No Windows game, return or stability proof.

## Run83 follow-up — full Build89 handoff-link verification

At 14:40 EST the selected Air4 still reported
Build86 PID 29952, health 13756 and 17022 frames. The guest-area crop
matched its earlier white frame. Zero Play requests and no Air input
or lifecycle action. A read-only inventory of five local profile
entries found no valid exact main/helper pair for the Air Lab and
existing certificate.

A private unsigned Build89 passed the full Xcode build and package
validation with the already qualified Build88 flags and LinuxRunner
pin, rebuilt into fresh external directories. Staged App build input,
compiler flags, archive hashes and final Mach-O hash are indexed under
`run83.linked_build89_handoff_candidate`. Reproduce using the Build88
runtime and app commands with new private outputs, build number 89 and
the compiler temporary directory on easystore. The already recorded
host capture controls still match the sources byte for byte.

The final binary has a direct call in the retained-owner block to the
physical-library recheck before launch mapping, VDF binding and native
staging. The same exact-symbol disassembly identifies the read-only
validation calls, explicit restart discard and the retained one-shot
RFB handler. The evidence lists only these targeted call sites.
Build89 is neither signed nor installed. This is app integration
evidence. It adds no actual Steam Play, Windows execution or return
validation. Changes remain local outside the Git window. On-device
recovery still requires a matching valid profile pair and a completed
or specifically authorized end to the existing Air test.

## Run83 follow-up — recheck the game file before staging

At 09:34 EST Air Build86 PID 29952, health 11924 and frame count 17022
had the same white-area crop as the preceding device observation.
Zero Play requests and no device mutation. The seven-entry local
profile check again found no valid pair for the exact Air development
bundle, helper, and signing certificate.

The controller now checks the exact pending capture against the
registered physical shared library after a clean Linux frontend
drain, before path mapping, VDF binding or a Madeira request.
A missing, invalid, default-library, or stale capture remains unstaged.
The check is read-only, releases its descriptors, and preserves the
pending sequence for explicit restart recovery. It checks the current
file and path; it is not a cross-phase identity promise or storage
lease, and adds no game execution or licensing path.

Run the existing `test-capture-launch.py --dock-storage` recipe and
repeat with `--capture-off`, each with a fresh private directory.
The host ARM64 probe captured a valid synthetic PE. The native check
then refused it after it was removed or replaced with an empty file,
and accepted it when restored. Invalid, stale and default-library
requests were refused. The capture-off regression and all 48 existing
native file controls passed. No PE was executed.

Using the recorded runtime88 compiler flags, GameFilePolicy.c and
LinuxSteamViewController.m compiled for ARM64 iOS and
`xcrun ld -r -arch arm64` resolved the controller's new policy call.
This is a relocatable link, not a final runnable App. Artifacts and
dependency hashes are indexed in `run83.post_drain_shared_file_recheck`.
The branch remains uncommitted outside the Git window. The next
physical test still needs matching valid profiles and an ended or
specifically authorized existing Lab session. No refresh, Play, game,
return, or stability proof was added on Air.

## Run83 follow-up — recover from an unstaged Play request

At 04:29 EST Air Build86 PID 29952 reported health 10093 and 17022 frames.
The guest area crop matches the 23:21 white frame, including the pointer.
No captured Play and no device action. The two known exact Air profiles
expired before this observation. A read-only scan of the standard local
profile stores and the signed candidate inspected seven entries and
found zero currently valid exact matches for either bundle. No profile
or account action was attempted.

An unstaged Play capture remains owned by the C slot after a failed
Madeira handoff. On the explicit retained-frontend restart button,
discard only the still-matching unstaged sequence after the frontend
and display drained. A request already owned by Madeira refuses
restart. A mismatched sequence leaves the slot and display untouched.
The existing ordinary Metal reopen gate then governs the next Linux
wave. The button says it discards a Play request. This path grants no
Wine admission and performs no automatic retry.

Use the existing `test-capture-launch.py --dock-storage` recipe, with
fresh private output. The actual host ARM64 ELF and bounded IPC reject
a wrong sequence without freeing the capture, allow the exact discard,
then admit the next request. The synthetic Windows PE is never executed.
`test-native-setup-entry.py <new-private-out>` compiles the exact
restart and setup methods with counted host stubs. It verifies refusal
while the display is undrained, native ownership, stale discard and
Metal failure, as well as one explicit restart and a normal restart.
Both host controls passed under ASan/UBSan.

Replay the recorded runtime88 controller compile with a fresh output
path, once with and once without `IDECK_LAB_NATIVE_SETUP_TRANSITION`.
Both ARM64 iOS objects pass; only the transition object imports
`ideck_game_file_policy_discard`. This change has no new full App
link or device test. Evidence hashes in `run83.unstaged_handoff_retry`.
Next Air test still needs an exact valid main/helper development pair
and the authorized end of the existing Lab test. Diagnostic 125
remains; no game start, game exit, return, or stability claim.

## Run83 follow-up — late white frame and scoped refresh checkpoint

At 23:21–23:22 EST Build86 PID 29952 still responded to numeric health
queries. The guest area had changed from the screensaver strip to white,
with its pointer visible. Two screenshots were identical over the
60-second sampling interval, and the count stayed at 17022. Seven frames
had arrived since the last sample at 18:39. That rules out treating the
earlier frame stall as an uninterrupted decoder stop throughout this
period. It does not establish that the client recovered its interactive UI
or identify which display component accounts for the change. Play remains
zero; there was no input or app lifecycle action.

The exact two snapshots, crop hash, source pin and bounded copies of
Steam's current log files are indexed under `run83.post_idle_white_frame`.
Recent Steam log lines did not establish an interactive foreground view
at this time. No interpreting generic crash-related text as a proven crash.

The signed Build88 main and helper profiles both still matched the Air
development bundle and device and were within validity when read. The
earlier expires at 04:42:34 UTC Nov 20. The standard local Xcode stores
had no later exact match. Authorization to end a live
session and revalidation at install are still prerequisites. Keep the
existing Lab in place. Next physical discriminator is one full-frame
request on Build88 after reproducing the symptom, then a real screen and
frame readback. Genuine Play, licensed Windows game execution and
repeatable return are still unverified.

## Run83 continuation — after the sign-only checkpoint

18:39 Air check: the system notice is gone from the screenshot; no Codex
input. Same Build86 PID 29952 and frame count 17015, health 6555, zero Play.
The partial frame remains. Build88 is signed and verified but uninstalled.
The earlier profile expires at 04:42:34 UTC Nov 20. Revalidate at install
and preserve the old live session until it ends or there is explicit
permission to end only that Lab.

Seven host controls now pass. The partial-reply case proves the receipt
can be true while a guest frame remains stale, and the blocked reader
drains on ordinary viewer shutdown. Current Air has not run this test.
Changes are local outside the approved Git window.

## Run83 continuation — exact refresh linkage and Air signing

At 18:35 EST the same Build86 PID 29952 remained alive. Health 6530
still counted 17015 frames and zero Play requests. A system account
notice was covering the visible residual Steam frame. This belongs
to the physical device user. No input was sent and the Lab was
neither stopped nor upgraded.

Build88 was signed in a separate private copy using the existing exact
Air development profiles and certificate. The main app and helper
both matched the bundle IDs and the physical device. Deep-strict
signature and embedded profile checks passed, and signing preserved
the binary's `__TEXT,__text` SHA-256. The earlier helper profile expires
at 04:42:34 UTC on 2026-11-20. Revalidate the profiles before any later
install. Neither signature nor linkage verifies runtime recovery.

The prior audit used a generic disassembly option with the Mach-O
parser and accidentally retained unrelated instructions. Re-run
`xcrun llvm-objdump --macho --disassemble --dis-symname '<exact block>'`
on Build88. The exact block passes ten bytes to `write:count:` and
calls the completion block. Only the bounded audit is now indexed.
The original private output remains intact. See
`run83.refresh_signing_and_device_notice` for exact hashes.

Resume after the device user handles the system notice. Recheck the
existing session before any authorization-gated Lab test. Keep the
current Air application, accounts and saves. No new physical Steam
interaction, Windows execution, repeatable return or stability proof.

## Run83 continuation — full-frame refresh candidate

Air Build86 PID 29952 still shows a partial idle frame. At 13:10 EST,
health 4584 records 17015 snapshots, only two up from 08:01–08:03, and zero
Play. No app input, restart, signing or upgrade. Keep the existing session
until a physical wake or an authorized end to the current test.

Fresh private Build88 implements one full-frame RFB request in the existing
CLI input opt-in. Six host tests passed and the full unsigned iOS Mach-O
contains the new handler, queued send and receipt fields. The physical test
is a single refresh while reproducing the fault, a new local-write receipt
and independent picture/frame readback. No Air refresh, game or return
validation. See `run83.full_refresh_discriminator` for hashes. These scoped
changes remain local outside the Git window.

## Run83 follow-up — long-idle display stops producing frames

At 08:01–08:03 EST Air Build86 still had the exact existing PID 29952.
Four screenshots separated by roughly 90 seconds had the same cropped
guest content: a narrow strip of Steam artwork over a black lower area.
Health advanced 2729 to 2738 while the frame snapshot count stayed at
17013. The frame pool reported no failure and no Play request arrived.
This observation extends beyond the earlier brief black-to-art transitions.

The native append log is capped. The numeric X11 watcher ran its full
120-sample quota well before the stall, so its last focus/gallery state
cannot identify the current layer. Steam logs have no new fatal,
unresponsive or installation marker in this interval. Current evidence
locates the symptom at or before delivery of the next framebuffer
snapshot. It cannot distinguish Steam rendering, Xvnc, or the viewer
transport reading path. No input, install, or restart was performed.

Use the existing read-only receipt and health recipe for the exact Air
PID, then `sips -c 1400 2280` on each private capture to exclude system
chrome. Reproducible hashes are under `run83.long_idle_frame_stall`. Avoid
blind input to the obscured guest. A normal touch/readback on recovered
art, or a separately authorized Lab display recovery if stalled, comes
before game installation. The commit window had ended, so this evidence
remains in the branch worktree for the next permitted checkpoint.

## Run83 continuation — native server exit receipt

Same live Air86 PID 29952 still alternates between Steam idle artwork and a
black loading frame. Health 220 and 248 show frames 1161 and 1279 with no Play
request. No input or restart was performed. Keep Air86 in place. The device
boundary remains a physical tap while Steam artwork is visible, then a real
Install and Play check only after the interactive content returns.

The Lab-only native receipt now retains the actual wineserver pthread join
status, distinct from an absent handle or a failed join. Three real host
pthread modes passed with ASan/UBSan and the full unsigned Build87 iOS package
linked the observer in the real bridge. Build87 reuses the exact runtime86
Linux archive and was not installed. No game exit, all-worker drain, or
return claim. See `run83.wineserver_join_receipt` for exact evidence.

## Run83 continuation — black transition and wake transport

Current Air Build86 PID 29952 showed black with a loading indicator and
then genuine Steam screensaver art about 30 seconds later with no added
test input. Health 193 to 196 and frame calls 989 to 1003 confirm the same
live session. Dispatch sequence remains 11 and captured Play requests remain
zero. Preserve the active session. One physical tap while artwork is visible
is the next device discriminator. Verify the actual post-tap screen before
targeting Install or a library selection.

The host ASan/UBSan loopback now checks that the exact Lab wake packet
sequence arrives as move, press, release. Four existing RFB lifetime cases
also pass. This narrows the problem beyond intermittent host-fixture
coalescing and does not verify Air transport or Steam-side wake handling.
No new iOS build was deployed. See `run83.wake_wire_control` for hashes.
The actual game installation, licensed Madeira launch and repeatable return
are still open.

## Run83 continuation — repeated ARM64 stack regression

The same Air Lab86 PID 29952 still renders Steam screensaver artwork. Escape
was acknowledged as Lab event 11. The artwork continued to rotate after the
settling interval. Latest health 175 shows 914 frame calls, 223 successful
guarded stack reservations in 223 requests, and zero Play requests. A
physical wake tap is still the device test boundary. No installer or terms
screen is visible.

The opt-in retained-root regression now runs the exact guarded stack
shape through a real ARM64 ELF on the current host archive. Default and
opt-in modes each pass four waves with 16 assertions per wave. In the
opt-in mode the stack has a 64 KiB inaccessible guard, protection for the
usable stack, and a new thread that runs through the guest clone/futex path.
Each wave was joined and reaped with the same init/root/mm. Host counts
confirm exactly one additional eligible and successful reservation per wave,
with zero reservation failures. The harness default still exercises the
ordinary ELF fixture. A first default run caught macOS Bash treating an empty
array as unbound; both modes passed after correcting that harness issue.

Reproduce using the earlier retained-root command and a fresh private output.
Add `LINUX_LAB_RETAINED_STACK_ARCHIVE` pointing to the prepared host
`run83/stack-host-v1/libish.a` to select the new case. Raw fixture output and
device captures stay private. Host results do not establish an Air game
handoff or a return to Steam. Keep the current Air session available.

## Run83 follow-up — Steam screensaver transition and handoff controls

The brief black view during idle transitioned to Steam artwork in the same
Air86 PID. Webhelper recorded a screensaver transition at 05:46:25–31 UTC.
Numeric X11 showed the same two mapped 1280x800 windows and the same focus
before and after. Frame count advanced to 625. The capped native log has no
fault rows before its cutoff. Health counts 222/222 matching stack
reservations and zero Play requests. One wake on visible art delivered ACK
10. Its immediate readback still showed artwork. Preserve the session and
recheck the settled frame before any game action.

Host rechecks of the actual Dock selection, request staging and initial Wine
pthread/TLS join passed. The continue path still depends on a real installed
owned title and valid Play request, then verified shutdown and licensed
Madeira launch. Steam reports two libraries but zero installed app manifests
at startup. No game launch, game exit or return is verified. The initial Wine
join marker covers one thread. Full Wine worker/FEX/display quiescence needs
separate evidence before any return implementation can revive Linux.

After wake ACK 10 the next physical observation was still rotating Steam
screensaver artwork. Build86 health 140 and frame 684 were read back from the
same live PID. The safe interaction boundary is now one user tap on visible
screen-saver art, then the genuine Install control when it is visible.

## Run83 Air86 Library, Big Picture and navigation verified

The Air4 rendered the real Steam Store after the official updater. One
Library click led to the actual list, covers and news. The first Big Picture
click produced a tooltip. A repeat after the Library finished loading entered
Big Picture. Right moved focus to Ratatan and Enter opened its details. These
fixed Lab CLI events went through existing RFB input, with screen readback.
Physical touch and controller tests remain pending.

Health sequence 105 reports 220 successful lazy reservations on 220 matching
stack requests, zero placement or metadata failures and zero game requests.
Two bounded observers produced 62 successful native log copies through health
70, with two transient copy failures. No guest fault was observed in the
successful snapshots. The append log later capped, limiting claims about
faults after that window.

Ratatan is offered as Install, with 1.68 GB required. The Up/Enter path
highlighted Install but displayed Steam search instead of an install
destination. Idle artwork then covered the view. One wake moved the pointer
and eventually restored the game details. Back was acknowledged, but search
remained visible. The current path still needs a direct tap on the visible
Install control from the user. If prompted, the user should choose the
isolated `/mnt/ideck/SteamLibrary` and decide personally on any game terms.

Preserve Build86 PID 29952, installation
`6A3F5231-4CEE-4904-8743-2B76549237BA`, receipt
`kernel-29952-1220594-27127000.log`. Both bounded observers finished.
No game install, Play request, Madeira game or return verified. Goal active.

## Run83 Build86 installed and running on Air4

Build 86 passed full Xcode build, package verification, matching Air app and
helper profile and certificate checks, deep strict signing and final signed
Mach-O verification. The final binary dispatches guest mmap to both the
bounded lazy path and ordinary mapper. Its SHA-256 is
`c1baf24ffb241118393e230851a393ef4baf225ca721ee3924987e3d28bdb7f2`.

The prior failed Build85 was still black, with 996 frame calls and zero game
requests. CoreDevice confirmed its normal termination and absence before one
same-container install. Build86 version, installation
`6A3F5231-4CEE-4904-8743-2B76549237BA` and PID `29952` read back. The Lab
launch uses the retained interpreter with ISH_JIT=0. Receipt
`kernel-29952-1220594-27127000.log` matches the install. The first Air health
record counts 9 eligible requests and 9 successful lazy reservations, with
zero placement or metadata failures. It also shows zero game requests.

Bounded observer `monitor86-stack-private.py` in private workspace session
43870, artifacts under `run83/bounded86-stack-private`, follows startup and
ends at the first guest fault or 480 seconds. Preserve this session. A true
Library, BPM and game-return check remain pending.

## Run83 — glibc MAP_STACK reservation discriminator

Build 85 stopped at a thread-stack mapping request before clone. The requested
size was 0x410000 bytes and protection was PROT_NONE. Build 86 adds the
default-off `--lazy-stack-reservation` option. It routes this exact anonymous
MAP_STACK shape through LinuxRunner's existing lazy private VMA path. The
qualifying request retains guest address selection. Normal mappings still use
their existing paths. Post-cap health reports request, reserved, no-hole and
metadata-failure counts.

On Mac, the base and patched Linux kernel libraries both passed real syscall
handler tests covering guard read/write refusal, stack protection, zero-fill,
fork isolation, partial unmap, final cleanup and excluded mapping shapes. The
patched mmap translation unit and fixture ran with ASan/UBSan. This exercises
the host implementation. The Air test still needs to show whether the request
uses the new path and whether Library remains interactive.

The exact copied-archive builder and host test are
`experiments/linux-steam/tools/build-lazy-stack-map.py` and
`experiments/linux-steam/tools/lazy-stack-map-control.c`. The run83 evidence
record pins command and input/output hashes. Current Air85 PID 29444 remains in
place while the new binary is qualified. Full goal stays active. The Windows
bridge still returns diagnostic 125.

## Run82 Air85 Library result and follow-up (November 19, 00:19 EST)

On the selected Air4, Build 85 retained interpreter session PID 29444 rendered
the actual Store and Friends. One Library click was acknowledged. The center
went black. The startup observer and first-fault observer both exited. The
latest read-only CLI process check confirms the same PID and installation. A
fresh physical screenshot shows a black canvas and the Lab controls. Health
sequence 2566 reports zero Play requests.

The first fault follows a different path than Build 84. The saved instructions
match the current official ARM64 CEF executable at ELF 0x62fdc5c. Its helper
calls pthread_create and checks whether the return was zero. Guest tid 368
attempted anonymous MAP_STACK with length 0x410000 and PROT_NONE. It returned
ENOMEM. The retained call trace contains no later clone before the trap.
The initial failure log has zero realfs MMAP_FAILURE rows. Later capped-log
health reports 245 eligible shared-file attempts, 154 successful allocations
and releases, and 91 capacity refusals. The reserve reached 16 MiB peak and
zero live bytes. This verifies its use on Air and leaves Library stability
unresolved. The failing stack request is below LinuxRunner's 16 MiB threshold
for anonymous PROT_NONE lazy reservations.

The next discriminator uses the existing lazy reservation path for the exact
observed no-hint private anonymous MAP_STACK request. Guard access, partial
protection, fork, unmap and excluded mappings need real Linux syscall tests.
Keep the active Air session during qualification. See run82 in the evidence JSON
for source and artifact hashes. The game bridge still returns diagnostic 125.

# Run82 ACTUAL85 on Air29444: owned reserve prepared; preserve bounded test

2026-11-18 ~17:13EST. Signed85 installed/readback85, install58512AB8-BA56-48B3-
8F9D-96373A0FB1C9. Fresh old84/29037 black/noPlay normallyended once/absent;
no uninstall/data change. Before intendedlaunch, system already had85idle29384:
receipt85 butphase0/guests0/workers0/framepreps0/reservestate0 and Home screen,
retained_argument0. Guard refused overlap. After fresh exactidle proof, normalend
29384/confirmabsence, ONE correct retained interpreter launch29444. No Linux
crash/trust/credential or active Steam-test interruption inferred from prewarm.

CURRENT29444 receiptkernel-29444-1194383-255887000.log, actual state1 reserve
prepared16MiB/nativepage16384; activation0/blocks0/no debugger or preparedarena.
InitialrealUI is officialSteam updater extraction, NOT Library/BPM. Actual
bootstrap extraction22:10:03UTC/updatecomplete22:13:16UTC; wait live startup.
Active bounded observer WORKmonitor85-reserve-private.py unifiedsession3977,
private run82/bounded85-reserve-private,300s/read-only, stopsfirstfault. Do not
launch another observer/researcher/build/reinstall/restart. Latestcounters0
mapped/attempts, so allocator adoption and UI benefit remain UNTESTED. Read
actual summary/health/screens before any nextinput. No EULA/Guard automation.

HOST11module/13realLinuxPTE+memfd/10health gates, fullXcode85/finalsignedcalls/
matchedAirprofiles/deepstrict/text preservation PASS. Details below. GoalACTIVE,
bridge125 diagnostic/no game/return/stability, no STABLE_SUCCESS/unload.
Main2ac39/originexperiment9733746 unchanged; weekday17:13 outsideGitwindow,
leave editsuncommitted/unpushed. CLIonly/noMacunlock/security/FEX/Valve edits.

# Run82 / Build85: owned shared-file VA reserve, HOST-qualified; device test next

2026-11-18 ~17:08EST. Same HEAD9733746228f405670734b80b7b1c1964080ea84a /
originexperiment; main2ac39 unchanged, mount UUID580CADCD-33F5-4D78-9530-
2287615873CA verified. Git window CLOSED: scoped source/tests/docs remain dirty,
no commit/push. Continue this active writer; no parallel researcher.

Air last observed16:46: Build84/PID29037/install8858F329-3E17-444F-842C-
67CA4AAB61B0, receiptkernel-29037-1181169-763346000.log, real header but black
centralLibrary/noPlay/submitted0. Preserve until fresh identity+physicalscreen
check; no old EULA prompt/action, no credentials/Guard/lock/Mac unlock requests.

Run81 actual failed262144Bfilemaps/16MiBreserve-release success motivated ONE
allocator experiment. New default-off --shared-file-reserve owns16MiB preguest
PROT_NONE nativeVA; only originalENOMEM + regularnativefile sharedRW/offset0/
nativepage-aligned <=16MiB may map actual samefile into a free OWN span.
No guessed guest addresses, shared-file copy, mprotect/check suppression or
syscall retry loop. Old observational map/headroom probes MUST be off. Existing
PTE data references release live mapping only at lastref/failedpt_map transfer;
replace with ownedemptyreservation. Failure quarantines/poisons, never repairs
unknown VA. Terminal native setup refuses live/quarantined state; do not claim
this proves full Linux/Wine reclamation or game handoff. No FEX/vendor/Valve edits.

HOST PASS:11 realDarwin ownership/capacity/failure modes/800concurrentallocations;
13actualLinux realfs/sys_mmap64/PTE/fd modes include sharedalias/partialunmap/
fork/memfd seals+closedfd/data+metadatafailure cleanup. Nativehealth10gates and
post-logcap prepare/map/release/drain pass. Changedunits+ownhelper ASan/UBSan,
not wholedependencies. OriginalENOMEM HOST-injected, NOT actual iOS fragmentation.
Reproducible new scripts app/SharedFileReserve.[ch], tools/build-shared-file-
reserve.py/shared_file_reserve_patch.py/test-shared-file-reserve[-integration].py.

Private run82/runtime85 + hybrid85 fullXcode/package PASS; signed85 matches
existing Air app/helper/device/cert/unexpired profiles, deepstrict and exact
__TEXT preserved. Actual final reserve/old stack+pread+caller16/PTE/framepool
calls checked, HOST injection and oldprobes absent. New85 has NOT been installed
or device-run in this checkpoint. Build != runtimefix. Source identity still
com.kuschqin.ideck.freshtest/iDeckLinuxLab, existing container preserved.

NEXT single discriminator: revalidate exact current84 receipt/process/noPlay and
physical black screen; if still failed, normalend only Lab once, confirmabsence,
upgrade qualified85/verifyinstalledversion and launch interpreter0 once. Observe
structured reserve counters (including afterlogcap) and firstfault/actualUI;
bounded controls only after visibleview. Don't overwrite binary while testing.
Full goal ACTIVE: genuine repeatLibrary/BPM + Play->licensedMadeira game->return
stillunproven, bridge125 diagnostic. No STABLE_SUCCESS or scheduler unload.

# Current Run81/Build84: distinct compositor shared-map ENOMEM; HOST reserve prototype next

2026-11-18 ~13:40EST. Preserve Air84PID29037/install8858F329-3E17-444F-842C-
67CA4AAB61B0/receiptkernel-29037-1181169-763346000.log, ISH_JIT0/noarena/debugger.
No active build/LLDB/RFBrelay/boundedobserver. Initial observer41863 completed300s;
after-Library observer completed at firstfault. LatestCLI1/action0, health45,
noPlay/submitted0. ActualStore+Friends rendered, oneLibraryclick then central
black withFriendsstillvisible, not Library/BPM success. Do not repeat old EULA
request while no EULA visible. Main2ac39/originexperiment9733746 reverified13:32;
nine scoped files dirty, outside Gitwindow, no commit/push. All other apps/state
preserved. No STABLE_SUCCESS/unload or Mac unlock requests.

Actual84 diagnostic works:416code-only callerrows/maxframe15 before firstfault,
61distinctmatches/53unique in exact actualCEF. Re-read officialELF218132264B/SHA
891d85f97231fcafa5763b7140039c5d3cbbb99f2a42ede08de5991abcbc3cdb. FirstCURRENT84
fault Compositor286/group279/PCe84ae060→ELF635e060, NOT prior82Chrome_ChildIOT/
CrashHungProcess. Twooccurrence rows are SAMEfault. Static actualELF reference
nearcaller7a15364 is BitmapRasterBufferProvider; no invented exactsourcecause.
Main279pretrap16frames nowavailable (older8insideWaitMany), symbolizerresults
current84-callers-at-first-fault-private.json. Raw allprivate run81.

Most useful CURRENT discriminator: fourMMAP_FAILURE rows before firsttrap,
twoactualDarwin262144BsharedRWfilemaps offset0→ENOMEM (Compositor286 +browser188).
Samefd16KiBsharedRWcontrol succeeds;262144Bread-onlyshared/privateRW/anonymousRW
allENOMEM. ReleasingOWN16MiBPROT_NONEreserve thenfreshOS-selectedsamefd262144B
sharedRW succeeds andunmaps. Original-12 preserved. Nearbyfootprint2.26GB/
available745MB/regions52.9k. Supports contiguous usable nativeVA fragmentation/
placement hypothesis, NOT totalRAMexhaustion/strict64kcap proof; concurrent
allocationactivity remains uncontrolled. Different from Run80 finitefirsttrap
0MMAP_FAILURE/CrashHung and subsequentlateStore recovery; don'tconflate them.

NEXT independent HOST prototype: a bounded16MiB nativeVA reserve for eligible
regularfileMAP_SHARED/RW/offset0/nativepage-aligned maps ONLY after realENOMEM.
Use only addresses insideOWNreservation, never guest/arbitrary addresses; no
blind loop/retry or mprotect workaround. Preserve real sharedfilebacking/bytes,
validate ownership/lastref release, capacity/error paths, quarantine failures,
no-fallback ordinary paths and proper teardown. No production/sourceintegration
until meaningful realDarwin mapping/alias/refusal/concurrency tests PASS. This
prototype is PLANNED, not implemented. Keep current84 alive while HOSTwork.
Potential future Lab-only flag/copiedrealfs +data_release ownership hooks, no
FEX/Valve/vendor/JIT/ordinaryMadeira/sourceapp identity changes; not yet designed
or qualified, no successclaim. Future device test only after fullbuild/sign/link.

# Current: actual Build84 diagnostic, Air PID29037 — preserve startup

2026-11-18 ~13:31EST. HEAD9733746228f405670734b80b7b1c1964080ea84a,
experiment/linux-steam-madeira-ipad origin kuscholar/iDeck. Main2ac39 unchanged.
MountUUID verified. Nine scoped source/test/docs files dirty, outside Git hours;
no commit/push. No FEX/Valve/vendor/working-app/auth/save/security/lock changes.

Live Air Lab Build84 PID29037, install8858F329-3E17-444F-842C-67CA4AAB61B0,
receiptkernel-29037-1181169-763346000.log. ISH_JIT0/no debugger/preparedarena.
Oldfailed82/28690 normallyended after fresh identity/black/CLI1/noPlay; same Lab
upgrade install0 independently apps84 readback, then launch once. Data retained.
Earlyhealth2 phase7/21guests/activation0/nativeemission0, updater only. No true84
interactive frontend,16caller,game orreturn proof yet. No overlapping build/LLDB.

User black report WAS verified. Run78 motion-only/Escape/F1 failed; normal same82
recovery Run80 updater completed18:14:11UTC/verification18:14:20, new loginSuccess
OK18:15:13 without credentials. Account spinner thenblack; fresh X11 mapped
windows briefly then9allunmapped/focus0. Uncapped1119606B first-traplog has
0MMAP_FAILURE and2occurrences SAMEtid286/group281/PCe83d1504. Actual post-update
CEF218132264B/SHA891d85f97231fcafa5763b7140039c5d3cbbb99f2a42ede08de5991abcbc3cdb;
unique36B disk62714f4->ELFPC6281504, savedEBAF6800->ELF99a6800/BL99a67fc->6281514
matches prior exact-source CrashHungProcess, NOT independent two faults/canary/
nearestexport cause. Higher8frame main281 stops insidewait, producer UNKNOWN.
Later realStore fullyrendered by13:25 (exactreadytimeunobserved); so firsttrap
is NOT proven toexplain all subsequent black duration. ONE LibraryACK1 then
white dropdown/fullblack again; temporal sequence is NOT clickcausation proof.
No Library/BPM/game/return recovery. Current user has NO visible EULA to accept;
do NOT repeat old acceptance request or automate terms.

84 adds explicit diagnostic --blocked-wait-frames16; originaldefault4 and8 kept.
Same guard/helperbody, no arbitrary payloads/page materialization/wait/watchdog
changes. Symbolizer0..15/bounded256/all ambiguities. HOST42realPTE ASanUBSanWerror
and realownedELFframe15 unique/duplicate controls PASS. Fullruntime/Xcode/package,
actualSIGNEDhelper16/776B+sampler and oldstack/env/pread/pool/PTE/hash/headroom
linkage/deepstrict/text preservation PASS. Existing authorized profiles match
Air+main+helper+certificate+expiry; no GUI/account/security changes. Prior83wake
motionfixcompiledbutaction9UNUSEDthisrepro; do notclaimitrepairsoriginalblack.

ACTIVE bounded read-only observer WORKmonitor84-callers-private.py unified
session41863, max300s, health10s + nativeoncephase8. Do not start overlapping
observer/researcher orkillcurrentstartup. Artifactsrun81/bounded84-observer-private.
Use WORKobserve84-private.py UNIQUE_TAG for physicalscreenshot+identity. Do not
use old82controls/oldPIDs. NEXT current84 pre-watchdoghighercallers + firstfault,
exactcurrentELF matching, then onecause-specific test. UI stillmustbeactually
visible/interactive. No arbitraryblack clicks/terms/password/Guard/trust
operations. CLIonly NEVERMacunlock. FullgoalACTIVE/bridge125NOTgame/noReturn/
noSTABLE_SUCCESS or schedulerunload. Allrawprivate, hashesEVIDENCErun80/81.

# Current: user black screen confirmed; same82 recovery Run80 starting

2026-11-18 ~13:11 EST. Live Lab is now Build82 PID28690, SAME installation
25CA5426-78C8-4811-B23C-E35E716AF926; receipt
kernel-28690-1180035-983450000.log. Old Run78/28190 ended normally after user
reported black and exact process/health/noPlay checks. No reinstall/upgrade,
no debugger, no native arena, ISH_JIT=0. Existing accounts/rootfs/games/saves
preserved. Current source HEAD9733746, five scoped dirty files remain uncommitted
outside weekday Git hours. Private Build83/run79 unsigned/uninstalled.

User report overrides prior EULA as CURRENT screen. Real Air13:02 black; same
Linux RFB framebuffer also black. Pointer-only0,0 visibly moves pointer but does
not restore content. One Escape/CLI31 fails. One F1 creates white left panel,
real screenshot still black/white: no actual menu recovery. No Enter, click,
terms acceptance or credentials. Not stable and not solely Metal composition.
Native cap cannot establish later absence of faults. Fresh private browser logs
show screensaver hide/close18:00:58/59UTC then resource activity18:04:33, not a
proven fault cause. All current raw evidence/hashes in run78 JSON.

Old28190 got ONE normal SIGTERM. Immediate listing still showed process, later
read confirms absent. First launch CLI exit64 (option order, did not execute),
corrected command/fresh no-overlap gate launches28690 exactly once. Official
Steam updater is visibly extracting; health4/phase7/21guests, zero code emitted.
This is NOT interactive recovery. Current helper WORK
observe82-recovery-private.py UNIQUE_TAG ->run80; navigation helper
nav82-recovery-observe-private.py ACTION UNIQUE_TAG uses28690/exact new receipt.
Do not use old run78 controls. Do not touch unknown black/auth/EULA buttons.

NEXT preserve startup/updater42 normal restart and inspect real screenshot.
Once genuine Library/BPM is visibly interactive, restore Ratatan installation
EULA for human reading/acceptance. No account transfer/Guard automation,
no main/FEX/Valve/security/lock/Codex/working-app changes, no Mac unlock request.
Full goal ACTIVE; no STABLE_SUCCESS or scheduler unload. Bridge125 still only
capture, no actual Windows game/return. Do not call83 a black-screen fix.

# Current: Run78 genuine tool selection passed; waiting at game EULA

Updated 2026-11-18 around 12:10 EST. HEAD/origin experiment remain
9733746228f405670734b80b7b1c1964080ea84a; origin/main remains
2ac39beff91251d36f3ad6331d3f8402b3c10e18 (remote read-back at noon).
Mount UUID verified. Outside allowed commit/push hours: leave changes dirty.

Preserve live Air Build82 PID28190, installation
25CA5426-78C8-4811-B23C-E35E716AF926, receipt
kernel-28190-1162536-327396000.log. Same no-arena interpreter run, ISH_JIT=0,
zero native code emitted. No reinstall, restart or debugger this continuation.

Actual Steam Big Picture Properties > Compatibility dropdown displays our
custom `iDeck Madeira (Lab, diagnostic only)` alongside official tools.
ACK19 opens list; ACK20/21 focuses custom tool; ACK22 selects it and the real
Properties UI displays the selected name. No Linux Proton game execution used.
Back23/24 and left27/28 return to focused Ratatan Install. ACK29 opens Install;
a later read-only screenshot shows /mnt/ideck/SteamLibrary selected, 2.94GB free,
1.68GB required. ACK30 reaches official Ratatan EULA. User has been asked to
read/accept on Air. DO NOT automate acceptance, infer it from elapsed time, or
send blind input. Preserve EULA until a fresh reply/state. No depot completion,
Play, native bridge invocation, game or return demonstrated.

Wake limitation: center ACK9 while cursor already centered failed; real blank
header motion ACK10/26 restored menu/game. Keyboard navigation still allows
screensaver. Candidate action9 first moves at most8px, then center press/release;
width<2 refused, masks remain0/1/0 and all gates/throttle retained. Exact-method
ASan/UBSan test fails original on no displacement and passes candidate including
8 repeated-center cases/17 negatives/10 actions/1 narrow refusal. Source and
regression edits isolated. Private Build83/run79 copied runtime, full Xcode,
package and final Mach-O motion/guard/pointer sequence checks PASS. Existing
stack/env/pread/callers/PTE/hash/headroom/pool linkage retained. Build session63955
and verifier90435 finished; NO active build/debugger. Intentionally unsigned,
NOT installed or device-tested. First stack verifier expected absent signed83;
corrected unsigned verifier passes (test-path mismatch, not Linux failure).
Active Build82 remains unchanged. Evidence/hashes in run79 JSON.

NEXT after human EULA: inspect real download to shared library, verify actual
AppID/manifests/content before Play, then diagnostic125 capture and legitimate
Madeira launch/return work. For current UI use WORK nav82-noarena-observe-private.py
ACTION UNIQUE_TAG, observe82-noarena-private.py UNIQUE_TAG. Identity checks
28190/82 precede input. Latest sequence30, health1352, file_policy.submitted0.
Actual input/RFB dispatch ACK is not UI proof. X11 watcher capped120 rows and is
stale after this multi-hour run; do not treat it as current focus/map evidence.
Screenshots/health/raw logs stay private run78; redacted hashes in JSON.
Full goal ACTIVE; no STABLE_SUCCESS, no scheduler unload, no main/FEX/Valve/
security/lock/Codex/working-app/auth transfer changes; never ask Mac unlock.

# Latest Run78 ACTUAL Library/BPM/wake/input PASS initially — preserve28190

HEAD9733746228f405670734b80b7b1c1964080ea84a, originexperimentmatches/main
2ac39beff unchanged11:40EST. MountUUIDverified. DocsdirtyoutsideGitwindow; no
activeLLDB/build/ish/otherresearcher. CurrentSAME82/28190/install25CA5426-78C8-
4811-B23C-E35E716AF926/receiptkernel-28190-1162536-327396000.log. Noarena/
ISH_JIT0/activation0/allnativeemission0; noinstall/debugger/sourcechange.

ActualLibraryACK1 eventually40games/covers/news, screenshotafterLibrary82f.
BPMACK2initialblackthenunobservedgap. Fresh11:41stillSAMEPID/health1212, actual
genuineSteamart/screensaver. ONEwake9ACK3ACTUALLYdismisses tofullBPMhome;
RightACK4TombRaider->Ratatan, EnterACK5detailsInstall1.68GB, RightACK6Controller/
ACK7gearwhite. ThisisrealUIresponse, NOTdispatchonly/processexistence; not
continuous3hourUI/repeatedcoldstart/gamecycle/physicaltouch/Bluetooth proof.
NOgameinstall/Play yet, bridge125/noReturn/fullgoalstillACTIVE. Exactprivate
screens/health/hashesJSONrun78. Logcapped, laterabsenceoffaultNOTproven.

Currentsettingsgear EnterACK8 posted via WORKnav82-noarena-observe-private.py
activatesettingsNoArena82o; inspectactualscreenshot/ACK beforeANYnextinput.
NEXTgenuineSettings->Properties->Compatibility toverifycustomiDeckMadeira
discovery/selection, THENsharedWindowsdepots/download/SteamPlaycapture. Preserve
currentinteractive session/auth. Neverblindclickblack/authscreens/community
text, automatepassword/Guard, replaceworkingapp, editFEX/Valve/security/lock/
Codex/main/otherworktrees oraskMacunlock. NoSTABLE_SUCCESS/unload.

# Latest Run78 LIVE same82/no-unused-arena PID28190 — preserve current updater

SourceHEAD9733746228f405670734b80b7b1c1964080ea84a, docsdirtyoutside08:00
Gitwindow. Canonicalbranch/origin unchanged. NewPID28190/Build82 SAMEinstallation
25CA5426-78C8-4811-B23C-E35E716AF926, receiptkernel-28190-1162536-327396000.log.
Oldfailed28066freshhealth124/noPlay/CLI3/frame548/all8X11childrenunmapped/focus0
thenexactprocessidentitynormalLab-onlySIGTERM. Nootherappdata/processchanged.
SAMEsignedbinary82 noinstall/debugger/startstopped/terminateexisting; omitONLY
linux-steam-native-jit-prepared setup, keepISH_JIT0/TERM/limit200000/soft4MiB/
cacheoff/64KiBpread/8callers/headroom/allpriorflags/rootfs/auth. Nativefaultshim
foroptionalemitternotinstalled/used; interpreterearlyenv-offpathverifiedsource.

Actualhealth3phase7/21guests/activation0/allnativeemission0/noPlay; realofficial
updaterrenders. Earlybaseline96regions/5.39MBfootprint then307regions/16.94MB,
vspriorprepared15489/132.94MBbeforeLinux. Thismeasuresoverheadremovalonly; not
peakRAM/fix/UI/repeatedstability. Finite125575Blog0fault/0mmapfail; laterunknown.
WORK observe82-noarena-private.py NEWtag ->run78; nav82-noarena-observe-private.py
ACTION TAG supportsfixedwake9butONLYonactualSteamart/screensaver, neverblack/
authUI. collect82-noarena-private.py NEWtag numericmarkerlog/private; xstate82-
noarena-private.py NEWtag numericwindows. NoactiveLLDB/build/otherresearcher.

NEXTletnormalupdater42restartcomplete, actualdesktop/Library/BPM/inputthen
wake9discriminator ifscreensaver. Comparefirstfault/VMtomatchedprepared82; no
blindrestart/newruntimepatchduringcurrenttest. Last82hadStore/chromebutfailed
LibraryACK1+2 thenBPMACK3/rootblack/allwindowsteardown, capped1271mappingfail/
17faultrows. NoWake9deviceproofyet. FullgoalACTIVE/bridge125NOTgame/noReturn/
noSTABLE_SUCCESS/unload. CLIonlyNEVERMacunlock/security/lock/Codex/FEX/Valve/
main/otherapps/authsavechanges. RevalidatecurrentPIDbeforeanyaction.

# Latest: Run77 failed UI repeat / Run78 unused-arena control preparing

HEAD9733746 pushed; docsnegative82/run78pendinguncommitted (outside08:00window).
Exact82/28066/25CA5426-78C8-4811-B23C-E35E716AF926 stilllive untilfreshcheck.
No Librarysuccesson82; ACK1+2didnotselectLibrary, BPMACK3blackthenall8X11
childrenunmapped/focus0/frame548/health87noPlay. Wake9NOTsent. Nativeappalive,
notuseractivegame. Cappedlog4194272B/1271MMAP_FAILURE/17guestfaultrows, actual
CEFunchanged891d85f..., first285zygoteCrashHungchain/later353readfault/mmap
stormdistinct. Stablelogcopyaftercapworks; priorCore7000notcrashproof.

Nextonehypothesis: removeUNUSED120MiBpreparedRX+aliasfromISH_JIT0 control.
Actualstartupregion111->15489/footprint5MiB->133MiB beforeguest. SAMEsigned82,
NOrebuild/install, sameallotherflags/env/prefix/rootfs/auth, omitpreparedarg/
debuggerpreparation; existingordinaryinterpreterpathdoesnotneedJIT. Fresh
exactfailed28066/noPlay/allwindowsunmapped beforeLab-onlynormalterminate,
launchoncewithoutstartstopped/terminateexisting, requireactivation0/emission0.
CaptureactualVM/realLibrary/BPM/input; no blindblackclick orsolecauseclaim.
Run78executionPENDING, doNOTassumereplacementPID. Preserveallotherapps/main/
FEX/Valve/security/lock/Codex/account/game/save. CLIonlyNEVERMacunlock.
GoalstillACTIVE/bridge125NOTgame/return/noSTABLE_SUCCESS/unload.

# Latest Run77 ACTUAL82 Air28066 — preserve current updater/session

Source779ccfd1e7247f1dfdedd4f17ffdcd5478c8f45e (check HEAD). Actual installed82
installation25CA5426-78C8-4811-B23C-E35E716AF926, MachOUUID4F0781FB-43F0-3EC5-
A12A-BEC09882D6AD. NewPID28066/receiptkernel-28066-1161226-896401000.log;
NEVER target old27711. Prior81 exact fresh screen/health/CLI11/noPlay captured
then normal Lab-only termination; data-preserving82upgrade installCLI0. New
launch withoutterminate-existing, ISH_JIT0/same120MiB7680pagepreparation.
LLDB11450 normalBPdelete/detach/quit COMPLETE; noactiveLLDB. Initialattach was
asynchronous, firstcontinue saidprocessnotlaunched; afteractualSIGSTOP continued
normally; nootherPID/lock/auth changes. Newhealth2phase7/21guests/zeroemission/
CLI0/noPlay. WORK observe82-private.py NEWtag writes run77; noinput/restart.

ONLY newwake9centercontrol; same81 runtime/rootfs/flags. FullXcode/package/
deepstrictsigning/Airprofile+cert/finalMachOwake+pread+priorpolicies/hosttests PASS.
Not newUI/wake success yet. Letgenuine updater42restart finish, screenshotactual
desktop beforefixed Library/BPMinput. Onactualscreensaver onlyone wake9, wait
nativehealthACK thenphysicalscreenshot. Neednewnavhelperuses28066/build82/
newreceipt andacceptsaction9 (old81helperMUSTNOTreuse). No newruntimevariable
or blindauth/blackinput. Retain current until discriminating test.

Prior81 actual genuineLibrary/BPM/rightRatatan/detailsInstall1.68GBpositive;
no repeatedstablecoldstart/gamePlay/Madeira/return/physicaltouch/Bluetooth.
Bridge125 diagnostic; nogoalcomplete/STABLE_SUCCESS/schedulerunload. Nextafter
wake: configureactualcustomtool/sharedWindowsdepots andlegitimatePlay capture.
CLIonly NEVERMacunlock/security/lock/Codex/FEX/Valve/main/otherapps/authchanges.

# Latest Run76 UI positive / Run77 fixed wake candidate (07:50 EST)

HEAD031216f (inspect current HEAD); exact81/27711/F6A1A1A0/native receipt
kernel-27711-1158218-211890000.log still LIVE. Actual Library and BPM home render;
Right changes Ratatan selection; Enter opens real Ratatan details/Install1.68GB.
Private run76 screenshots81d/e/rightf/detail81m and health49/60/75/135 hashes in
EVIDENCE. No game installed/Play/bridge/game return; physicaltouch/Bluetooth/
repeated stability UNVERIFIED. Keep successful current session until next build
fully qualified. Screensaver art/Away recurs, fixed header clicks/Escape unreliable.
Actual freshhealth239, screenshot-centerwake81n stillart/noPlay. Native CLI ACK11.

Host shared RFB center control fixtures4PASS but actual USBmux5993 Connect
refused BEFORE auth/input; do not repeat unchanged route or infer Steam crash.
Run77/Build82 runtime/fullXcode/package/signing/finalcalls PASS, ONLY new Lab CLI fixed centerwake9
with existing gates/throttle. Source and realhealthwriter sanitizer controlsPASS.
Not installed/devicevalidated yet. WORK build82-private.py completed;
revalidate process/build and finish link/sign before any authorized Lab upgrade.
Same81 flags: ISH_JIT0/TERM/limit200000/prepared120MiB/soft4MiB/cacheoff/8callers/
64KiBregularpread/headroom/priorguards; vendor/FEX/Valve untouched. Existing
observe81-private.py NEWtag safe read-only; no active LLDB. After upgrade never
reuse oldPID/receipt. No success sentinel/unload/fullgoal claim.

# Run76 ACTUAL81 Air27711/updater; boundedpread effect PENDING

REVALIDATE27711/installF6A1A1A0-96AF-4AE1-8741-54FEBE61E072/receiptkernel-27711-
1158218-211890000.log. Build81signedSHA3b196e64..., MachOUUIDBC97841B-CB98-
3615-B94B-1BFBECA1757E. Sourceparent7e41ff0; pending5sourcefiles+docs inspectHEAD.
ONLYnew --bounded-regular-pread: privatecopiedsys_preadregularrealbackend/
request>64KiB<=16MiB/nonmemfd/validranges, one64KiBscratch. Partialprogress/
EOF/errors visible, no newallocation/backendfailure retry orfakebytes/checkpatch.
SameISH_JIT0/TERM/limit200000/soft4MiB/cacheoff/8waitframes/headroom16MiB/
prepared120MiB7680pages/allother80flags. LLDB42160 normaldetachquitCOMPLETE.
Health3phase7/20guests/zeroemission/CLI0/noPlay, actualUIlarge-readresult PENDING.
Workspaceobserve81-private.py NEWtag ->run76; noactiveLLDB. Keepcurrentalive.

FullXcode27nativeobjects/finalpackage/actualsignedpread->64KiBhelper/copy/cleanup/
logger/noHOSTinject/otherprioractualcalls/deepstrict/textPASS. HOST34realPTE/fd/
regularpread cases ASanUBSanWerror: original5170447Bread forcedallocrefusal
ENOMEM/0backend; candidatefullcorrectbytes/79backends/64KiBpeak/onealloc+free.
Independentbackendrefusal sameerrno, no claimactualAirfailuresiteproven. EOF/
short/partialerrors/offset/refcounts/cleanup/pipe/actualmemfdexclusion PASS.
PrivateHOSTv1missingprototypefixed, finalv4; allnegativeartifactsretained.

InstallCLI81timedout120sexit2; no blindreinstall. Actualappsreadback81/F6A1A1A0/
containeraccessible plusprocessesnone; launchedTHATinstalledpackagewithout
terminate-existing. Priorfailed80exact27183/black477/CLI1/noPlay normallyended.
DoNOTtargetoldpid. Source75actual8callers exposedFontServiceThread.MatchFamilyName
wait and earlierBlinkDiskDataAllocator.DoRead pread5170447ENOMEM->PCHECK212;
causalitybetweenfailureandfontreplyunknown.80hadlatermemoryguardsrefuse3/4,
notfixedby34HOSTtests. NEXTlet81updater/normal42restart complete; boundednative
logmarker IDECK_BOUNDED_REGULAR_PREAD_V1 actualrequested/fullresult/backend_error/
copy_failed; comparefirstfaultandknownactualUI. NavigateONLYactualdesktop,
no blindblack/authinput. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/unload.
CLIonlyNEVERMacunlock/credentialsGuardtrustautomation/security/lock/CodexDB/
FEX/Valve/main/otherworktree/app/auth/game/savechanges.

# Run75 ACTUAL80 eightcallers PASS; firstBlinkpreadENOMEM/fontwait; preserve27183

REVALIDATE27183/installF2945DF6-17DF-4ACE-862A-CBF29069CAC4/receiptkernel-27183-
1145336-891225000.log. Latest06:35processinventoryEXACT;health1102/1120 current,
Steamdesktopchrome/blackcontent, LibraryACK1/frame477nochange/noPlay. Noactive
hostLLDB/build/ish. Source80changespending scopedcommit (inspectHEADf4fe4f4).
Original8frameobserverACTUALLYworks(count8/154frame7rows);31codewindowsunique
inexactCEF/glibc. Capped4,194,217B log20MMAP_FAILURE/19guestfaults, finiteonly.
Actual80CEF218132264B/SHA891d85f... copied, matches79. No3hourUIstabilityclaim.

First80faultThreadPoolForeg280/group277/parent156 genericBRKE83D1504 is NOT
same79CrashHungProcesscaller. Actualprecedingpread67 fd31/buf3017204020/
size4ee50f/offset0 returnsENOMEM12. ELFcallerA7CED84+rodataDoRead/Blink
 disk_data_allocator.cc212/Likelyfilecorruption matchesexactChromium126 fullread
PCHECK. Main277highercaller580A6E4/rodataMatchFamilyName/font_service_thread.cc55
andhistogram, sourcepostsMojoquerythenWaitableEventWait59. CausalityUNKNOWN;
laterzygotechildpingmissing/networkservicerestarts cannotbeassumedfirstcause.
No Valve/assertion/watchdog/origin/securitychanges. FullprivatehashesEVIDENCE.

NEXT preserve27183; isolateexactrealregular5MiBsys_pread scratchmallocENOMEM
vsbackend onHOST. A possibledefaultoffbounded64KiB scratchpath requiresfull
bytes/EOF/offset/errors/refcounts/cleanup/nonregular/default regression proof
beforedevice. No blindresource retry/capraise orredesign. Existingpinned
LinuxRunner fs.c sys_pread allocates size+1; fdopsrealfs_pread returnsmappedhost
preaderrors too, so distinguishfailure sites. Do notinferfilecorruption/auth
failure merelyfromgenericfataltext. Workspaceobserve80-private.py NEWtag ->run75.
LLDB64232 detachedquitcomplete; sameISH_JIT0/TERM/limit200000/soft4MiB/cacheoff/
prepared120MiB/other80flags. Currentbridge125NOTgame; noLibrary/BPM/repeated
stability/game/return/noSTABLE_SUCCESS/unload. CLIonlyNEVERMacunlock/credentials/
Guard/trustautomation/security/lock/CodexDB/FEX/Valve changes.

# Run75 ACTUAL80 Air27183/updater; expandedcaller result PENDING

REVALIDATE27183/installF2945DF6-17DF-4ACE-862A-CBF29069CAC4/receiptkernel-27183-
1145336-891225000.log. Build80signedSHA0782a91d..., MachOUUIDBB889FC2-AD13-
3C61-B54B-CC211F263B71. Sourceparentf4fe4f4 (inspectHEAD forcheckpoint).
ONLYnewexplicit --blocked-wait-frames8 with existingobserver, default4 unchanged.
SameISH_JIT0/TERM/limit200000/guestsoft4MiB/cacheoff/headroom16MiB/allotherflags/
prepared120MiB7680pages. LLDB64232 normaldetachquitcomplete, noactiveLLDB.
Health4phase7/21guests/actualzeroemission/CLI0/noPlay. Workspaceobserve80-private.py
NEWtag ->run75. Keepalive, noanotherpatch/restart duringactiveupdater/test.

HOST28realPTEASanUBSanWerror4/8frames/longerchaintruncation/no-materialization/
locks/permissions/generation/accounting PASS, invalid6refused. OwnrealELFframe7
uniqueandduplicateinputambiguous testsPASS. FullXcode27nativeobjects/finalpackage/
actualsignedsampler->helper8bound392Boutput/unchangedinitial+retainedstackpolicy/
deepstrict/text PASS. NOTactual8CEFcaller/UIproofyet. AllprivateART/run75,
exacthashesEVIDENCE. Converterexceptionbinarydistribution remainsunresolved;
onlysourcepublishing, noValve/rootfs/profile/auth/rawlog Git.

Prior79actualStorecontentthenLibraryACK1/black.1453005Buncappedlog0MMAP_FAILURE,
2same282/group277Chrome_ChildIOT BRKreports. CurrentAirCEFactual218132264B/
SHA891d85f... unique36Bdisk6271504/ELF6281504/biasE2150000; savedcallerEBAF6800
BL99a67fc->6281514 sameexactRun60CrashHungProcess, notoriginalinvalidread or
canary. Main277last4cycles1571145624 frozen, untimedfutex393/ffff4390;4frames
stopatWaitManyImpl candidate, HIGHERcallerunknown. CurrentexactCEF/glibc17byte
matchesuniqueinsuppliedmodules. No timedwait/lostwake/allocator solecauseclaim.
Old26979exactblackframe253/CLI1/noPlay normallyendedbeforedata-preserving80;
neverusestalepid. NEXTcaptureboundednativewaitrowsBEFOREwatchdog; require
count>4/frames4..7thenexactmodulebytes/sources, no nearestexport/functionguess.
ObserveactualdesktopbeforeLibrary/BPM/fixedinput. Bridge125NOTgame, fullgoal
ACTIVE/noSTABLE_SUCCESS/schedulerunload. CLIonlyNEVERMacunlock/credentialsGuard/
trustautomation/security/lock/CodexDB/FEX/Valve changes.

# Run74 ACTUAL79 Air26979/updater; keep live, initialpolicy verified

REVALIDATE26979/install317D045A-A99D-40EC-9524-ADCDEE6032C0/receiptkernel-26979-
1144278-955785000.log. Build79 signedSHA640de536..., MachOUUID573D6CBE-C292-
3CD5-A5FD-445E65ED875F. NewLinuxSteam-onlysoft4MiB policy; initialactualfile
/tmp/ideck-steam-stack-policy.txt readssoft_kib4096/hard_kibunlimited. NOT
perCEFstackattributes orUIeffectproof. SameISH_JIT0/TERM/limit200000/cacheoff/
allpreviousflags and120MiBprepared7680pages. LLDB55790 normaldetachquitcomplete;
health2/15 phase7/genuineExtractingPackage/actualzeroemission/CLI0/noPlay.
Workspaceobserve79-private.py NEWtag writesprivate run74. No activeLLDB.

Sourceparent4eb7b86; scopedcheckpoint mayfollow (inspectHEAD). FullXcode/
27nativeadapterobjects (NOTunittests)/34actualPythonunits/envASanUBSan/X11gates/
actualsignedinitial+retainedpolicycommandreferences/deepstrict/text PASS. Initial
broadunittestdiscover errorwasCLIimport; correctedmodulesall34pass, artifactkept.
Hostfinalv2 real32threads4waves/allstacks/barriers/joins/numericreadback/policy
failureblockslaunch PASS. GuestVM32MiBlessat8activethreads, notDarwinRSS or
Steamperformance. Newdefaultoffflag onlyguestsoftlimit, hard/Darwin/explicit
pthreadattributes/nativecaps/FEX/Valve/vendor unchanged. Allartifactsprivate.

Old26573 was exactfailedwhiteBPM/frame450/CLI2/noPlay before normalSIGTERMand
sameLabdata-preservingupgrade. Run73 had actualLibrary game list/widgets after
ACK1; BPMACK2 white loading, nofullstability. Never targetoldPID. NEXT preserve
26979, observeupdate/normal42restartpolicyreadback/realdesktop then onlyknown
Library/BPM/navigation. Captureboundedfault/mmap/UIevidence, no guessingornew
patchduringactiveexperiment. Currentbridge125NOTgame; noPlay/game/return or
repeatedstabilityproof/noSTABLE_SUCCESS/schedulerunload. CLIonlyNEVERMacunlock/
passwordGuardtrustautomation/security/lock/CodexDB/FEX/Valve changes.

# Run74 preparing79; same78/26573 actual Library response, BPM white loading

REVALIDATE26573/installD31078A3-9BA2-40D7-A412-A71F41903558/receiptkernel-26573-
1142335-625714000.log. Same78/emitterOFF/prepared120MiB. Later real desktop
returned; Library fixedevent nativeACK1 -> visible Librarygame list/widgets,
partialcontent. BigPicture fixedevent nativeACK2 -> blackthenwhite loading,
health118/138frame448/noPlay. Actual Libraryresponse is positive partialUI,
NOT repeatedstability orBPM/game. Appendlog cappedbyhealth105; don'tinfer nofault.
Observe onlycurrentactualUI, no blindnavigation onwhite/auth/updater.

HOST real32pthread/glibc2.41 productionpolicy/default/cacheoff/soft4MiB tests
PASS: activeguestVM69943296->36388864B, 32MiBless; threadstack8->4MiB,
soft8->4MiB, sameunlimitedhard. NotDarwinRSS/Steamperformance. Defaultcommand
byte-identical, enabledonlyfixedpolicy, invalidgate2 refused. Newdefaultoff
--pthread-stack-soft-limit is LinuxSteam shellonly, afterX11, bothinitial/
normal42restart. Checkssoft/hard/readback; nohard/Darwin/explicitpthreadattributes/
FEX/Valve/vendor changes. Cachemarker removes misleadingstackunchangedclaim.
FullprivateBuild79 preparingrun74; NOTinstalled/devicevalidated. Finishfull
regressions/finalMachO/signing; revalidatecurrentAirUI/user/game beforeupgrade,
preserveanyrecoveredinteractiveUI. If eligiblefailedsession, authorizedsafeLab
upgradepreservesdata; retainISH_JIT0/TERM/limit200000/prepared120MiB/allotherflags.
Workspacebuild79-private.py; currentobserverobserve78-off-private.py NEWtag.
FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/schedulerunload.

# Run73 SAME78 emitter-off live26573; comparison inconclusive, preserve

REVALIDATE26573/installD31078A3-9BA2-40D7-A412-A71F41903558/receiptkernel-26573-
1142335-625714000.log. Source4eb7b86 published. No newinstall/source/runtimebinary;
SAMESHA40a96814..., ONLYISH_JIT=0 added, TERM=dumb/limit200000/guestcacheoff/
headroom16MiB unchanged. Stillnormalprepare120MiB/7680pages/ownoffer. LLDB7090
BPdeleted/normaldetachquitCOMPLETE. Actualhealth6phase7/20guests andhealth43
phase8/138guests, activation1 butEMISSION0blocks/0segments/0bytes. Activation
alone is NOT guestemitter use. Actualgenuineupdater/saveduserdataLoading, then
blackX11; NOinput/game. Workspaceobserve78-off-private.py NEWtag writesrun73.

Uncapped1952362B log131MMAP_FAILURE/0guestfault observed. First2MiBsharedfile
original+fullRO/private/anon fail12;16KiB succeeds; releaseown16MiB thenfullnew
sharedmap/cleanup succeeds, originalerror preserved. This is NOTUIrepair or
proofnativeemittercause; A/B INCONCLUSIVE because native allocation patterns/
failures differ. No roleinference fromhistoricPIDnumber matches, no suppression.

NEXT keepthissession while HOST-only genuineglibc default-stack softlimit
comparison is prepared. Need peakguestVM/realstacksize/hard-limit/function proof
before ANY newAirparameter/restart. DoNOTblindlowerstack/patchmmap/enablePIC;
no broadsmallPROT_NONE lazy change withoutmremap/signal correctness. On freshUI
observe ONLYknownnavigation ifactualdesktopappears; preserveanynewuser/game.

Old26470 endednormally after freshblackframe719/CLI1/noPlay/identity. Main/
allworkingapps/phone/auth/games/saves/FEX/Valve/vendor preserved. CLIonlyNEVER
Macunlock/credentialGuardtrustautomation/security/CodexDB/lockchanges. Fullgoal
ACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/schedulerunload. Rawartifactsprivate,
hashesEVIDENCE; scoped signedoffprogress onlyexperimentbranch allowedhours.

# Run72 actual78 native guestfault after Library; next SAME78 ISH_JIT=0

Revalidate current26470/installD31078A3-9BA2-40D7-A412-A71F41903558/receipt
kernel-26470-1141058-841604000.log. Full78/27units/finalinitial+retainedguestenv/
matchingprofiles/deepstrict/text PASS. ActualLinuxJIT and both cacheoff policy
markers observed. ActualAirlibc1716616B/SHA70fa4c4c matches realHOST32thread
control: guestVM33816576B less withunusedcacheoff, SAME8MiBthreadstacks; NOT
DarwinRSS/Steamperformance. Air4/iPad13,1/27.2(24B119) refreshedNov18.
Saved-auth realdesktopchrome thenONE Libraryclick nativeACK1 -> blackscreen,
noLibrary/BPM/game. Snapshot2463728B uncapped has0MMAP_FAILURE/29guestfaults;
first268/libcefPCe7fb2cf0 reads unmapped5200740079 (no solecause claim). Unique
36Bsite matchedretainedofficialELFfile5e52ce0, notreportedbiased5e55cf0.
Current78 same120MiBpreparedarena/200000attemptbound/JITactivation1. LLDB51014
normaldetachquitCOMPLETE. No repeatedinput/install, no presumeddeadPID.

NEXTONEdiscriminator afterfreshstate/failurecheck: SAMEsigned78 SHA40a96814...
SAMEprefix/data/flags, stillstandardpreparethe same120MiBownRXregion, ONLY
addhostenv ISH_JIT=0 (TERM=dumb/ISH_JIT_BLOCK_LIMIT200000 unchanged). Pinned
jit_init returnsbeforeemission; require actualzeroattempt/segment/bytecounters
plusrealELF/UIobservations. This does NOT patchFEX/Valve or throwaway the VA
region, avoiding thatresourceconfound. Hostnative/interpreter basicELF controls
alreadyqualified, realCEFstillneedsdeviceA/B. DoNOTlowerstacksize/changePIC or
makeanotherguess whilethispending. Workspaceobserve78-private.py NEWtags writes
run72; next runtimeA/B shoulduseNEWrun73artifactdirectory/config/receipts, not
modifythe binary or previousartifacts. Preserve any new user/game session.

Prior77/26281 endednormally onlyafterfreshblackfrozen148/noCLI/noPlay. Actual77
headroomprobe: full4198400B file/sharedmmapENOMEM,16KiBworks/fullRO/private/anon
fail12; releaseown16MiBPROT_NONE succeeds, newfullsharedmapping+cleanup succeeds,
originalguesterrorunchanged. Supports native VAheadroom, NOTUIrepair/solecause.
Sourceparentf559d75; currentRun72sourcecheckpoint pending scopedallowed-hour
review. CLIonlyNEVERMacunlock, credentials/Guard/trustautomation/security/CodexDB/
FEX/Valve/vendor changes. Main/allworkingapps/phone/auth/games/saves preserved.
FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS or schedulerunload.

# Run71 Build77 live26281: preserve, observe headroom trial and UI

Revalidate PID26281, installation9FF89F76-2D81-4E41-BBDF-759B66E71511 and receipt
kernel-26281-1139093-574003000.log before acting. Full27units/Xcode/finalcalls/
exactAirprofiles/deepstrict/text preservation PASS. Installed same isolated
com.kuschqin.ideck.freshtest, saveddata intact. StandardLLDB56990 detached and
quit normally. Actual early16MiB PROT_NONE reservation prepared1/error0; JIT
selfcheck result0, health5 phase7/21guests/activation1/200000attempts/158945
segments/124991884bytes, genuine SteamExtractingPackage. These are NOT actual
interactiveLibrary/BPM/game/return proof. Do NOT restart/reinstall or clickupdater.
Workspace/observe77-private.py NEWtag writesrun71. On first genuine eligible
mmapENOMEM, inspect IDECK_VA_HEADROOM_PROBE_V1 phase=trial in bounded native log:
reservation_released/fresh_mapping/map_errno/trial_released. No such trial was
observed yet. Then inspect realUI and only known navigation on visibledesktop.

ONLYnew77change: default-off --va-headroom-probe.16MiB untouchedPROT_NONE
reservation BEFORELinux; first eligible shared-file ENOMEM releases ONLY its
own reservation and tries one NEW OS-selected mapping; immediate cleanup,
original guest result/errno unchanged. No MAP_FIXED/hints/payloadaccess/retries.
Host8contractgroups,30exact hook-fixture and30default-regression cases pass.
These are not native capacity/UI fixes. Even a success-after-release cannot
alone distinguish contiguous VA holes from other mapping resources. No capraise.

Old76/26017 normalSIGTERMended after fresh blackscreen/frame317frozen/noCLI/noPlay
and exactidentity; NEVERtargetoldPID. It stayed alive~3h butUIfailed, PTEguard0.
Actual76log18MMAP_FAILURE; first2MiB completefile nativeENOMEM, 16KiB sharedmaps,
fullRO/private/anonymous fail12. No solecause orphysicalRAMexhaustion claim.
Rawartifacts/hash manifests private. Sourceparentf2f881e; inspect currentHEAD
for publishedcheckpoint. Onlyexperimentbranch signedoff/push in allowedhours.
Main, workingapps, phone, auth/games/saves/FEX/Valve/vendor untouched. CLIonly,
NEVERMacunlock, passwords/Guard/trust automation/security/CodexDB changes.
FullgoalACTIVE, bridge125diagnostic, noSTABLE_SUCCESS or schedulerunload.

# Run70 Build76 actual Air JIT/updater live26017, preserve

REVALIDATE26017/install97F66ABD-8575-49D3-850D-DC81AEC86C90.76signedinstalled
sameisolatedLab, preserveddata; standardinteractiveLLDB exactprepareBP,
freshRX120MiB/7680pagewrites/ownoffer/normaldetachquit95332COMPLETE. Actual
health2phase7/21guests/activation1/attempts200000/segments158956/code124992084,
pool3frames0errors/PTEfail0. ActualgenuineSteamExtractingPackage screenshot,
NOTLibrary/BPM/game/return. Preserveactive76; no duplicateinstall/restart/input
onupdater/auth. Workspace/observe76-private.py NEWtag writesrun70. Letnormal
42restart happen, inspectactualUI thenONEknownLibrary/BPMinputwithACK+screen.

Newdefaultoff --map-pte-preflight ordinarymapmetadataallocations BEFORE oldmap/
refcountmutation; failedrangeemptyPTEprune+ENOMEM, backing/accountingrollback.
OriginalHOSTreproduces EXACTnull+26880/0x6900;18realwholekernelASanUBSan cases
allallocations/fresh/replace/PROT_NONE/refs/accounting/metadatacleanup/retryPASS.
9healthgatesPASS, fullruntime26units/Xcode76/finalactualcalls/deepstrict/actual
Airprofile+textpreservationPASS. GuardbranchNOTyetexercisedonAir. InitialiOS
buildermissingbrokerheaderfixed innewruntime76-v2, failedoutputretained.
OnlyONEnewruntimechange vs69, sameISH_JIT_BLOCK_LIMIT200000, noPIC/capraise/
watchdogmask. NoFEX/Valve/vendor/security/CodexDB/lock/credentialGuardtrustedit.
CLIonlyNEVERMacunlock. Existingmain/apps/auth/games/savespreserved. Fullgoal
ACTIVE/bridge125diagnostic/noSTABLE_SUCCESS/schedulerunload. Newsourcecheckpoint
pendingfreshallowed22+localtime; previous9c9cfc6pushedonlyexperimentbranch.

# Run69 actual75 PTE-map crash; preserve newer25946

DoNOTtarget25808: actualOS22:02:20.4471EST SIGSEGV0x6900 atpt_map_accounted+432,
mem_pt_new uncheckedleafcalloc+index; signed75UUID57A9D87D matches. ONE Library
notification22:05 AFTERdeath, transport0/nativeACK0; NO Library/inputproof.
22:08 screenshot home; freshprocess25946 sameinstall1FBC... preservedunknown,
no blindkill/restart/upgrade. Revalidate receipt/process/UI before action.
RuntimeISH_JIT_BLOCK_LIMIT200000 applied; no completeUI/game/return stability.
Next ordinary-PTE failure negativecontrol and checkedpreflight+rollback with
backing/refcount/anonymous-accounting preservation. No PIC or secondhypothesis.
Sourceownedchanges+tests reviewed, checkpoint pending freshdate22+window.
Main/allworkingapps/auth/games/saves/FEX/Valve/vendor untouched. CLIonlyNEVER
Macunlock/passwordGuardtrustautomation/security/CodexDBedits. Bridge125still
diagnostic/fullgoalACTIVE/noSTABLE_SUCCESS/schedulerunload. Rawcrash/frames
private, hashesEVIDENCE. OriginalphysicalAir ELF +LinuxJIT succeeded, NOTfullgoal.

# Run69 SAME75 boundedemitter live25808; preserve, noUIproofyet

REVALIDATE25808/install1FBCBFC7-895D-4127-A67B-A6FB54A336C5. SAMEsigned75
binarySHA65ade143... SAMEprefix/RX120MiB/prep/allflags, ONLYruntimeenvadds
ISH_JIT_BLOCK_LIMIT=200000 (TERM=dumb unchanged, noPIC). Old25523failed
black~22min/15.65Mfulltranslationattempts/segments159610plateau/hashguard2;
normalSIGTERM after freshnoPlay/CLI0/frame335freeze. DoNOTtargetold25523.
Hostimmutableengine+sameownedELF limit2 arithmeticchecksum+16syscalls PASS,
actualattempts2/mixednative+gadgets. New25808standardLLDBattach/preparedBP,
publictools/lldb_prepared_jit.py withNEWprivateconfig,7680pages/offer/normal
detach PASS. No liveLLDB session61400 (quitcomplete). Actualhealth3/phase7/
20guests/JITactivation1/attempts200000/segments158931/bytes124992112, pool3
frames0errors. UpdatedUI stillunverified; observe SAMEsession (workspace/
observe75_limit_private.py NEWtags writesrun69), no duplicateinstall/launch.
NoMemorycapraise/watchdogmask/Valve/FEX/vendor/security/CodexDBchanges, no
credentialGuardtrustautomation. CLIonlyNEVERMacunlock. Main/allworkingapps/
auth/games/saves preserved. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS.
Countercorrection: st_blocks countsjit_translateattempts evenafternativepool
full, NOT allsuccessfultranslations; segments/bytes trackinstalledcode.
SourceOWNdirtyweekdaycommitpushCLOSED(last21:50EST); checkfreshlocaltimebefore
commit/push. Forkremoteexperiment971cea/main2ac39be revalidated21:50.

# Run68 initialJITworks but UIblack22min; unlimited25523 ended, nextbounded

DoNOTtarget25523: normalSIGTERM completed after fresh identity/noPlay/CLI0/
frame335frozen andactualblackscreen. Same75 remainsinstalled, UUID1FBCBFC7-
895D-4127-A67B-A6FB54A336C5. NewprewarmPIDmayexist; revalidate/preserveunknown
session. Lastnative receipt25523/health119/15648001jit_translate calls but
159610segments/124989800bytes plateau. Hashgrowthguardactuallytriggered2
onAir whileappalive; NOTgeneralOOM/CEFfix. CEFmain271 signals3 butremained
alive/nonzombie/cyclesadvanced; historicalwebhelperunresponsiveNOTnew75proof.
FullgoalACTIVE/LibraryBPM/game/returnFALSE/noSTABLE_SUCCESS.
NextONEexistingflag ISH_JIT_BLOCK_LIMIT=200000 only, SAMEsigned75/prefix/
120MiBregion/allotherflags, no reinstall/build/capraise/watchdogmask. Host
actualmixednative/fallback limit2 arithmetic+16syscalls qualification in
workspace/native-block-limit-host-private.py pending. Harvest beforedevice.
ThenstoppedNEWPID via existingAirLab, standardinteractiveLLDB +resolved
prepare_debuggerBP, public tools/lldb_prepared_jit.py acceptsONE newprivate
configpath (doNOToverwritepreviousconfig/receipt). Modearg remains linux-
steam-native-jit-prepared. Allcode/offercounts/imageUUIDgates; freshownedRX
only, noPCskip/FEX/Valve/vendoredits/credentialsGuardtrustautomation.
CLIonlyNEVERMacunlock/security/CodexDBchanges; preserveworkingapps/main/data.
SourceOWNdirtyweekdaycommitpushCLOSED(last21:47EST). Rootwritesreviewedonly.

# Run68 actual75 preparednativeJIT + genuineupdater; preserve25523

REVALIDATE PID25523/install1FBCBFC7-895D-4127-A67B-A6FB54A336C5.75signed/
installed sameisolatedLab, actualnormalLLDBattachdyld/prepare_debuggerBP,
newRX120MiB/7680pagewrites6.46s/allACK, ownofferpublished, BPdeleted andnormal
detach. Actualhealth5/phase7/21guests/activation1/212652translatedblocks/
159610segments/124989800codebytes, pool4frames/0errors. ActualgenuineSteam
updaterExtracting, NOTLibrary/BPM/game proof. Keep session, NOrepeatlaunch/
install; wait normal42/drain/restart andinspectactualUI thenONEknowninput.
Fixed120MiB codecache nearlyfullalready; no raise orperformanceinference.
Own prepared-region75receipt validatescodepreparation ONLY; laterhealth proves
selfcheck+faultinstall/actualELF. Private workspace/observe75-private.py NEWtags
writesrun68. No presumedliveLLDBsession (64358normaldetach+quitcomplete).
FullgoalACTIVE/bridge125NOTgame, game/return/stabilityFALSE/noSTABLE_SUCCESS.
NormalMadeira/main/apps/accounts/games/saves preserved. CLIonlyNEVERMacunlock/
credentialGuardtrust/security/FEX/Valve/vendor/CodexDBchanges. Source OWNdirty
weekdaycommitpushCLOSED(last21:27EST), sourceHEAD971cea. Rootwritesrequire
reviewedescalation, no bypass. Next actualLibrary/BPM/stability discrimination
before any further runtime patch.

# Run68 fullBuild75/finalcalls PASS; signing pending, no75deviceproof

Preserve exactAir/currentapps; actualownpaused25506 ended via debugger BEFORE
anyLinux/Steam. Revalidatefreshprocesses; iOS can prewarm newPID withoutargs.
Actual74 alias expectedRX wasRonly (SBMemoryRegionInfo Xfalse), onecode-page
debuggerwrite didNOTgrantX. Fresh native debuggerRX16KiB stayedRX afterwrite,
then freed. No codeexecution inthatcontrol. Wholeoldregion script REFUSED
BEFOREwrites onmissingX; no relaxedguard orknownfault replay.
NewDEFAULT-OFF--debugger-prepared-jit sourceimplemented. Classicdisabled; own
single-use nativeoffer magic/PID/exact120MiB/alignment/pagecount validated.
Copiedjit.c accepts genuineRXrange, normalRWalias/postXcheck/original42test,
existingreadypublication. NoTXM BRK/PCskip/FEX/Valve/vendoredits. HOST12contract
ASanUBSanPASS/backendOSfixtureboundaries explicit. Runtime26units/fullXcode75/
actualMachOcalls/classicdisabled/pool/hash/advicePASS. Signing75 active;
harvest beforedeployment. Private workspace/qualify-sign75-private.py.
Next exactLab-onlyupgrade signed75, NEWstoppedPID +standardinteractiveLLDB.
Set/resolve breakpoint ideck_lab_native_jit_prepare_debugger BEFOREcontinue.
Workspace prepare_linux_jit_offer.py allocatesONLYfreshown120MiB RX, validates
noimageoverlap, prepares per16KiB via developer API, publishes ownfixedoffer
LAST afterall7680writes. Config prepared-region75-config-private.json must
match NEWPID/actual75MachOUUID; nonewrittenyet. No external credentials/PCskip.
Then removeownBP andnormaldetach; check actualselfcheck/result/counters +
genuineSteamUI. All75device/JIT/UI/gameproofFALSEcurrently. OriginalgoalACTIVE,
bridge125NOTgame/noSTABLE_SUCCESS/unload. Main/apps/auth/games/saves preserved.
CLIonlyNEVERMacunlock/trustGuardcredentialautomation/security/CodexDBchanges.
Rootwrites stillrequire reviewed escalation; no approval bypass. Commitpush
weekdayCLOSED(last21:14EST).

# Run67 actual74 classic self-check protection fault; no Linux/JIT success

74installed in isolated existing com.kuschqin.ideck.freshtest, installUUID
1BF10146-010D-453D-B0CF-8BFFA23351CE. NO assumedlivePID: actual25477 dead on
freshinventory. OS20:41:21 SIGBUS/KERN_PROTECTION_FAILURE0x117bf8000 generated
selfcheck ->jit_ios_acquire ->ownprepareclassic ->startFrontend. Native
receiptkernel-25477-1120666-168517000.log health1phase0/0guests/0frames/JIT0.
Actualinteractive standardLLDB attached dyldSIGSTOP then detached. Classic
mprotect passed but generated code was not executable; NOTLinux/CEFfailure.
DO NOTrepeatclassic onthisAir. Needgateknownfailure, thenONEminimal own-region
authorizeddebugger-preparation experiment. OfficialStikJIT1.9.0INTEGRATION.md
andSources/ScriptRunner.swift reviewed: attachalone insufficient underTXM;
per16KiBdebugger-preparation required. No newTXM/adoption code yet.
Earlierprewarm25406 hadNOretainedarg/noLinux; failedlocalCLI launch64 was
argumentordering, notdevicecrash. Correctfreshlaunch25477 hadactualargs.
Rawcrash/LLDB/privatecontrols in workspace/2026-11-17/raise-cybersecurity-concern;
runtime74/fullXcode/finalcalls/deepstrict/matchingAirprofiles/textPASS. Host
realJIT+16syscalls/8health/pinnedDarwinfaultcontrolsPASS, notdeviceUI.
Rootwrites require reviewed escalation; quotaerror earlierresolved, no bypass.
CLIonlyNEVERMacunlock/credentialsGuardtrust/security/FEX/Valve/vendor/CodexDB
edits. Allworkingapps/main/auth/games/saves preserved. FullgoalACTIVE,bridge125
NOTgame/noSTABLE_SUCCESS/unload. CommitpushweekdayCLOSED(last20:44EST).

# Run67 Build74 signed; guarded Lab-only deployment pending

Harvest deployment observer before any repeat. Private command in workspace/
deploy74-private.py; runtime74/fullXcode/final classicfalse->OSacquire then
faultinstall + pool/hash/originaladvice/deepstrict/matchingAirprofiles/textPASS.
73 NEVERinstalled/superseded on fault-installer review. HOST repeated sameELF
+16syscall checks +8healthconfigs +pinned Darwin fault/chaining/failstopPASS.
Current72same25112/install302802A3... freshhealth1768/frame1703/CLI2/noPlay;
screenshot STILLgenuine0x3000 error, no newuser test. Guard preserves changes.
74 launches STOPPED explicitly; exact newPID/install must come from receipt.
Next standard authorized LLDB device attach/detach to NEWPID, then explicit
linux-steam-native-jit-classic tries ONLYclassic OS path BEFORELinux. NoTXM/
BRKscript/entitlement/lock/securitychanges. Refusal=interpreter, handlerfailure
stops beforeguest. Positivehealthtranslations not aloneinteractiveUIproof.
NoFEX/Valve/vendor/CodexDB/auth/Guard/trustautomation; preserveworkingapps/main/
games/saves. CLIonlyNEVERMacunlock. Rootwrite nowneeds reviewed escalation,
temporaryquotaerrorresolved, no bypass. GoalACTIVE/bridge125NOTgame/noSUCCESS.
JITsignal lifecycle/handoff toWine not qualified. CommitpushweekdayCLOSED.

# Run67 optional emitter HOST qualification; actual72 transport error

Preserve72native25112/install302802A3-CFEF-4D64-A4AB-EADBBDE083D9; REVALIDATE.
ActualLibraryblack then genuineSteam0x3000 recoverydialog visuallyverified.
GuestCEFhelper276 Chrome_ChildIOT CrashHungProcess; no primary nativehashfault.
ONE DownACK2; NO Enter/restartoptionactivation, don't infer recovery.
Latesthealth124/56guests/588436992B/pool1703frames0errors/hashfail0/noPlay.
GuardpathNOTexercisedonAir. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS.
Run67DEFAULT-OFF--native-jit builder only; completeHOSTengine qualification
being built, NOTiOSactivation orCEFfix. InitialrequiredvDSOlinkerPATHfailure
recorded; v2existingtool-bin/ld.lld. Harvest11934 beforehostcontrol. Keepall
main/apps/auth/games/saves; noFEX/Valve/vendor/security/CodexDB/lockchanges,
CLIonlyNEVERMacunlock/credentialsGuardtrustautomation. CommitpushCLOSEDweekday.

# Run66 actual72 installed/launched; initialphase0, preserve25112

ActualPID25112/install302802A3-CFEF-4D64-A4AB-EADBBDE083D9 mustrevalidate.
Receiptkernel-25112-1102162-361476000.log/build72, firsthealth1/phase0/pool0/
newfiber_hash_growth_failures0. NOLinux/UIproofyet; initialstartupobservation
only. ObserveSAMEsessionwithrun66/observe72-private.py NEWtags, don'trepeat
install/launch. Strictguardmatchedoldinert24805 andstale71receipt24602; only
thatLabnormallyended+samecontainerupgrade, accounts/games/savesunchanged.
Full72Xcode/finalhashcallocNULLbranch/actualflushguard/pool/originaladvice/
deepstrict/exactAirprofiles/signedtextPASS. HostoriginalNULLrepro/guardrollback
+fullengineactualARM64failure1/flush1/exit0 +7healthconfigsPASS. Initialengine/
otherallocsoutofscope, noCEFfix/stabilityclaim. CLIonlyneverMacunlock/security/
credentialGuardtrust/FEX/Valve/vendor/CodexDBedits. Main/allworkingappsuntouched.
Ownsource/docsdirtyweekdaycommitpushCLOSED. FullgoalACTIVE/bridge125NOTgame,
noSTABLE_SUCCESS/unload/goalcomplete.

# Run66 signing72PASS; guarded deployment96584 active

Harvest96584 beforeanyrepeat. FullXcode/finalactualhashNULLguard+pool+original
advice/deepstrict/matchingAirprofiles/signedtext preservationPASS. Freshold71
receiptSTILLdead24602/health38/frame234/noinput/noPlay; current24805sameinstall
03D2128C freshlymatchedbyguard, no newLinuxsessionobserved. Normalendonlythat
oldLab+samecontainerupgrade72inprogress. NOT72device/UIproofyet. Rawrun66
signing/deployreceiptsprivate. No workingapps/auth/games/saves/mainmodified.
One-hypothesishashgrowthcallocfailurepreservesoldtable/existingflush;initial
engine/otherallocsoutofscope. Hostactualfunctions+completeengineELF failure1/
existingflush1/guestexit0+7healthconfigsPASS. CLIonlyneverMacunlock/credentials
Guardtrust/security/FEX/Valve/vendor/CodexDBedits. Ownsource/docsdirtyoutside
commitpushwindow. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/unload.

# Run66 fullXcode72/finalNULLguardPASS; signing active, no72deviceproof

Runtime25units/fullXcode72PASS. FinalactualcallocNULL/oldhash/oldsizebranch +
linkedcounterADRPaddress/flush BEFOREoldlistmutation andinsertflushgating
verified. Existingpool/originaladvicecallsretained. Verifier-onlyglobalsymbol
annotationassumptioncorrectedusingnmaddress onSAMEbinary, no rebuild.
SigningonlydisposablecopyexistingexactAirprofiles; harvestobserver15988before
deploy. Private run66/qualify-sign72-private.py. Candidate72NOTinstalledyet.
Freshcurrent24805same03D2128C install; receiptSTILLdead24602/health38/frame234/
noinput/noPlay observedbefore72; preserveunknownnewsession andstrictguard.
HostcontrolledoriginalNULLfails, guardedrollback+completeengineELF/actualflush
PASS. NoCEF/rootcapacityfixclaim; INITIALengine/otherallocsoutofscope.
CLIonlyneverMacunlock/credentialsGuardtrust/security/FEX/Valve/vendor/CodexDB
changes; main/allworkingapps/accounts/games/saves preserved. Ownsource/docs
dirtyweekdaycommitpushCLOSED. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS.

# Run66 runtime72PASS/fullXcodeactive59848, preserve new24805

ActualhostoriginalNULLfailure reproduced; actualguardedresize+insert rollback/
retryboundPASS; COMPLETEengine ARM64ELF injection1/guard1/existingflush1/exit0
PASS. DefaultOFFhashgrowthguardonly; INITIALengine/otherallocsremainoutofscope.
Runtime72compiled25units. FullXcodeobserver59848 ACTIVE; harvestbeforefinal/
sign/deploy. Same71memory/RFB/CASPt lbsourcebytes, kernelarchivehashdifferent
(recompiledmetadata), noarchiveidentityclaim. SourceOWNdirtycommitwindowCLOSED.
Fresh14:54device24805same03D2128C installation preserved, receiptSTILLdead24602/
health38. Readbefore72unchanged. Don'ttarget24602/restartunknownnewusertest.
Private run66/verify-link72-private.py, qualify-sign72-private.py preparednotrun.
FullgoalACTIVE/bridge125NOTgame; noSTABLE_SUCCESS. CLIonlyneverMacunlock/
credentialsGuardtrust/security/FEX/Valve/vendor/CodexDBchanges. Preserveall
workingapps/main/accounts/games/saves.

# Run66 actualHOSThashfailure+engineflushPASS; runtime72building30924

Harvest30924beforeAppbuild. NewDEFAULT-OFF--fiber-hash-growth-guard copied
asbestos.c ONLY. ExistinggrowthcallocNULL preservesoldhash/requestsordinary
flush; no repeatedgrowthwhilepending. INITIALengine/otherallocationsoutofscope.
ActualextractedoriginalfailsNULLlist, guardedrollback/rehashPASS; COMPLETEHOST
engine ownARM64indirectbranchELF injected1growthNULL/guard1/actualflush1/exit0.
SevenhealthconfigsPASS inclnumericcounter. NoFEX/Valve/vendoredit/capraise.
Initialfullfixturezeroactualgrowthfailedgate, correctedindirectbranches(v2PASS).
Private run66 commands/evidence. Build72runtimeaddingonlyflagto71config.
Actual71native24602deadOSreport; new24805sameinstall03D2128C observedfresh14:54
andUNTOUCHED. Receiptold24602, noassumednewLinuxsession; revalidatebeforeany
upgrade. Main/allworkingapps/accounts/games/saves preserved. CLIonlyneverMac
unlock/credentialsGuardtrust/security/CodexDBchanges. CommitpushweekdayCLOSED.
FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/unload.

# Run65 terminal71 nativehashgrowthSIGSEGV; Run66 guard next

Actual71PID24602 DEAD10:35:29.9256EST exactOSreport build71/UUID2b509159...,
SIGSEGV0x200000 list_null->list_init_add->fiber_resize_hash->fiber_insert.
Lasthealth38/pool234NOerrorsSTale. Original-adviceA/BINCONCLUSIVE, no71Library/
BPMinputs. New24805sameinstall03D2128C-8695-49F7-B774-79EA7A7539F7 observed
anduntouched; fresh14:54inventorySTILL24805, receiptold24602. NoLinuxsession
assumed/no kill/restart. ActualcurrentCEF218132264B/fullSHA891d85...matches
historical. Rawrun65crash/hash/logsEVIDENCE.
NextONEcopiedenginegrowthcallocfailureguard; preserveoldhash/requestexisting
flush/avoidretryuntilflush. Firstcontrolledactualoriginal-vs-patchedhelper
HOSTfailureinjection, sourceguard/defaultOFF; nofalseCEF/capacityfixclaim.
Initialengineandotherallocfailuresremainoutofscope. CLIonlyneverMacunlock/
credentialsGuardtrust/security/FEX/Valve/vendor/CodexDBchanges. Preservemain/
allapps/auth/games/saves. Ownsource/docsdirty;weekday14:54commitpushCLOSED.
FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS/unload/complete.

# Run65 actual71 installed/launched; updater ongoing, preserve24602

Actual71nativePID24602/install03D2128C-8695-49F7-B774-79EA7A7539F7 (revalidate),
receiptkernel-24602-1083937-527073000.log. Initialhealth6/pool1prepare4buffers/
5frames/0errors/peak2; physicalofficialSteamupdaterExtracting, NOTLibrary/BPM
proof. DoNOTrepeatinstall/restart.71all70flagsEXCEPTexclusive-discardOFF,
finaloriginalsysmadvise+pool/deepstrict/matchingAirprofiles/signedtextPASS.
Old70whiteblankfreshguardmatched24250/frame359/ACK3/noPlay, normallyendedONLY
Lab thenSAMEcontainerupgrade; auth/games/saves preserved.
Private run65/observe71-private.py NEWtags; awaitnormalupdater42/drain/restart
thenknownLibrary/BPMsameboundedinputs. StrongerHOSTpure-spin metadata7checks
PASS/narrownegative; hostinterruptsallowed, notCEF/deviceclearance. Earlier63
sameCEFfaultpredatesdiscard;71onlycurrentcontributiontest, neverrootcauseproof.
Main/allworkingapps untouched; noFEX/Valve/vendor/security/auth/CodexDBedits.
CLIonlyneverMacunlock. OWNdirtysource/docs/windowCLOSED. FullgoalACTIVE,bridge
125NOTgame/noSTABLE_SUCCESS/unload/goalcomplete.

# Run65 signed71 PASS; guarded SAMEcontainerupgrade active

Harvestdeployobserver14319 beforeanyrepeat. FullXcode/finaloriginalsysmadvise+pool/
exactAirprofiles/deepstrict/textpreservation71PASS. Fresh70physicalWHITEblank/
health256/frame359/CLIseq3/noPlay at10:26; identity24250/install1C100DD2 matched
byguard. NormallyendONLYfailed70 +sameLabcontainerupgrade71 inprogress. No71
UIproofyet. Private run65/deploy71-private.py andair71 receipts.
Hostmetadata7checks andstrongerpure-spin7checksPASS (1exclusive/16brokeralloc+
release/15advice/live0; no guestwaitsyscalls, hostinterruptsstillallowed). No
CEFcorruptionrepro/rootfixclaim. Same63faultpredatesdiscard, so71onlycurrent
contributionA/B. Keepallotherflags/pool/kernelmemorysourceidentical70.
CLIonlyneverMacunlock/security/credentialGuardtrust/FEX/Valve/vendor/CodexDB
changes. Preservemain/allworkingapps/auth/games/saves. WeekdaycommitpushCLOSED;
OWNsource/docsdirty. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS.

# Run65 71fullXcode/finaloriginal-advice+poolPASS; signing observer pending

CurrentAir70historicalPID24250/install1C100DD2..., revalidate; Libraryactual
responded, BPMblackthenwhiteblank; ONEEscapeACK3/no recovery. Pool359frames0
errors/peak3; nativehealth142advanced, no newuserPlay. SourceOWNdirtywindowCLOSED.
Hostmetadata/payloadactualARM647checksPASS/12replacement/16alloc+release/15advice,
narrownegative only. Historical63SAMECEFfaultBEFOREdiscard/broker (coarserCoW),
so71iscontributioncomparisonCURRENTconfig, neversolecauseproof. Runtime71
25units/fullXcode/final_sys_madvise->_ideck_original_madvise andpoolcallsPASS.
SAMEallflagsEXCEPT --exclusive-private-discard removed. No71deviceproofyet.
Signingonlydisposable71copy usingmatchingexistingprofiles/cert; harvestexact
observerbeforesafeguardedupgrade. Private run65/qualify-sign71-private.py,
observe71-private.py NEWtags, deploy71-private.py requiresold70sameidentity/
healthpool359/CLIseq3/noPlay; refusals preserveunknownorchangedsession.
CLIonlyneverMacunlock/credentialGuardtrust/security/FEX/Valve/vendor/CodexDB
changes; keepallworkingapps/main/accounts/games/saves. FullgoalACTIVE, bridge
125NOTgame, neverSTABLE_SUCCESS/unload/goalcomplete.

# Run65 metadataHOST7checksPASS; runtime71 original-advice A/B building

Keepcurrent70native24250/install1C100DD2 aliveuntilqualifiedcandidate/freshstate.
ActualLibraryworked; BPMtransitionblackthenWHITEblank, notverifiedGamepadUI.
ONEEscapeACK3, health142/pool359unchanged, no recovery. Pool0errors/peak3 still.
ActualguestCEFfault272SIG11 classifiedreadonly, originunknown. Metadata/payload
HOSTactualARM64sevenchecksPASS,12exclusive replacements/16brokeralloc+release/
15nativeadvice/live0; narrowreproNOTobserved, NOTCEF/deviceclearance.
NextONEcomparison71keep70pool/broker/allflagsEXCEPTremoveexclusive-private-
discard ->originalpinnedmadvise. Runtime71inprogress; harvestbeforeAppbuild.
Private run65/runtime71-command-private.json/log. Noclaimedfix/newdeviceaction.
Userall-safeauthorizationpersists, neverMacunlock/credentials/Guard/trust/
security/FEX/Valve/vendor/CodexDBedits; preservemain/allapps/auth/games/saves.
WeekdaycommitpushCLOSED, OWNdirtyworkpreserved. FullgoalACTIVE,bridge125NOTgame.

# Run64 actual70 Library input works; BPMblack withguestCEF fault; preserve

Currenthistorical native24250/install1C100DD2-F194-4C55-99C3-B6D86803509E must
revalidate.70samecontainerinstalled; savedlogin andLibraryactualgamelist/covers
responded toONEknownclick. ONEBPMclick ->black. Health90/mono1082131385 pool359
frames/0allocfail/0invalid/0exhaustion/358releases/peak3; nativealive, noRFBerror.
Supportedboundedpoolhypothesis, NOTUIstability. ActualguestCEF272 SIGSEGV
E7FB2CF0 invalidpointer6f005200740061. Exact9codewords matchhistoricalofficialCEF
uniquelyfile5e52ce0/ELFfault5e62cf0/biasE2150000. FAULT_MAPoffsetwrong3000:
pinneddiagnosticomitsmapping_offset; nevernearestexport/offsetblindattribution.
PublicChromium126RawFree/FreeInSlotSpanpatterninference, corruptionoriginUNKNOWN.
NoValve/FEX/vendor/security/CodexDB/credentialedits; CLIonlyneverMacunlock.
NextONEminimalhostactualARM64metadata/payload/guardCoW+advicecoherencecontrol,
keepAir70alive, noinputretry oroverlappingdeviceexperiment. Ownchangesdirty
weekdaycommitpushCLOSED. FullgoalACTIVE/bridge125NOTgame/noSTABLE_SUCCESS.

# Run64 actual70 installed/launched; preserve live24250/updater

ActualBuild70PID24250/install1C100DD2-F194-4C55-99C3-B6D86803509E (revalidate),
receiptkernel-24250-1081241-365212000.log; initialhealth2 confirms poolprepared1/
4buffers16,384,000B,3frames/0invalid/0exhaustion/2released/peak2. Physicalscreen
genuineSteamupdaterExtractingpackage, NOTLibrary/login/BPM/gameproof. No
reinstall/restartwhileactive. Expectedexisting one-timeupdaterexit42 handling
retained. Private run64/observe70-private.py NEWtags capturesreceipt/health/screen.
FinalMachO/deepstrict/exactAirprofilecert/textpreservationPASS, signed70immutable.
Oldfailed69exact23891 normallyended thenSAMEcontainerupgraded; auth/games/saves
untouched. FullgoalACTIVE/bridge125NOTgame. AwaitactualframesandknownsafeSteam
Library/BPMnavigation aftergenuineUI appears. RawprivatehashesEVIDENCE. CLIonly
neverMacunlock/credentialsGuardtrust/security/FEX/Valve/vendoredits. Main/all
otherapps/worktrees preserved. WeekdaycommitpushwindowCLOSED; OWNdirtychanges
leftuncommitted. NeverSTABLE_SUCCESS/unload/goalcompletewithoutfullrepeats.

# Run64 fullXcode70/finalMachO PASS; signing7267 active

Samepreparedsource build initiallysandbox-refused workspaceinfo.plist; normal
Xcodeaccess samecommandPASS. Finalactualdecoder->poolselector,init->malloc,
snapshot->memcpy+immutableNoCopy,startup->prepare verified. Signingonlydisposable
70copy existingAirprofiles/cert; observer7267 ACTIVE, owncodesign36715 U at
lastcheck. DoNOTretry/kill/duplicate. Qualifiedartifactnotyetinstalled. Fresh
old69screen09:40stilldisplayallocationfailure, health3636same309calls/1failure/
0navigation; identity23891/installDAD4225A. Safealloperationsauthorization
permitsendONLYthisfailedLab +samecontainerupgrade aftersignpass/freshguard.
Private run64/deploy70-private.py validatesstrictidentity/state andsignedhash.
FullgoalACTIVE/noSTABLE_SUCCESS;25nativeunits/6health/hostpool+decoderPASS.
Main/workingapps/auth/games/saves untouched; noFEX/Valve/vendor/securityedits.
CLIonlyneverMacunlock. WeekdaycommitwindowCLOSED; leaveOWNchangesdirty.

# Run64 HOSTpool+actualdecoder+healthPASS; fullXcode70 active69541

Readactual69failurebelow. FreshAir69native23891/installDAD4225A alive but
displaycheckedmallocFAILED; noinputtest/restartduringhostwork. OneNEWdefaultOFF
--frame-snapshot-pool4slots1280x800 preparedbeforeLinux, immutablelastconsumer
release reuse/lifetime. HOSTASanUBSan/Werror +actualgenerateddecoderfull/partial/
lateallocatorNULL/exhaustion/no callback/cleanup PASS;6healthconfigsPASS;25iOS
unitsPASS. Guestmemoryidentical69/defaultRFBidentical68. Private run64 outputs.
FullXcode70 observer69541 ACTIVE, harvestbeforefinalverify/sign/install. No70
deviceproofyet. Newfiles+docs OWNdirty; weekday09xx closedcommitpushwindow.
DoNOTeditFEX/Valve/vendor/main/security/auth/CodexDBs. CLIonlyneverMacunlock.
SafetestLabupgradeauthorized; revalidatefailed69/anynewusertestbeforeaction.
FullgoalACTIVE,bridge125NOTgame; noSTABLE_SUCCESS/unload/complete.

# Run63 actual69 alive, display FAILED explicitly; new pool experiment next

FreshNov17 09:28 exactAir native23891/installDAD4225A revalidated.69installed/
launched, startup3snapshots0fail, latesthealth3565=309calls/1allocfailure/307
releases/1retainedframe. Actualscreen native Displayerror snapshotallocation
failed;Linuxsessionpreserved over real signed-in SteamStore. Failurecontained,
NOTinteractiveLibrary/BPM. DoNOTrepeatblindinput orclaimUIsuccess/nativeabort.
Rawprivate run63 hashesEVIDENCE. Safeoperations authorized; preserveapps/auth/
games/saves, noFEX/Valve/vendor/security/Codexedits, CLIonlyneverMacunlock.
NextONEdefaultOFF preallocated4slot1280x800 immutableframepool; validate lifetime/
exactpixels/NULL/exhaustion/concurrency thenbuild/link/device. At09:28weekday
commit/pushwindowCLOSED; leaveownedchangesuncommitted. FullgoalACTIVE,bridge125
NOTgame; neverSTABLE_SUCCESS/unload. Oldnotesbelowarehistorical.

# Run63 signing69 PASS; isolated deployment1572 inprogress

ExactAirprofilecert/deepstrict/signtextpreservation actualPASS. Existing26442
completed, notlive. Private run63/sign69-evidence-private.json. InitialnoLab
installguard REFUSED new23816 (retainednegative). ReadcurrentprocesssameoldURI,
receiptSTILLcrashed23696/health34unchanged, no newLinuxstartup. Saferevalidated
exactinert23816 normallyendonly thenSAMEcontainerLab69upgradeobserver1572 now
running. No69runtimeproof; harvestbeforeanyrepeat. Userall-safeauthorization
persists; no workingapps/main/auth/securitychanged. NoMacunlockrequests.

# Run63 aabdb23 pushed; signing69 VERIFIED LIVE, not finished

Sourceimplementation/tests/fullXcode69/finalMachOcalls checkpointaabdb23 pushed.
OwnnormalCLI signingobserver26442 ACTIVE; lastactualps64840 codesign STAT U,
0.3%CPU/elapsed2:53 at23:29EST, waitingdiskI/O; noCodeResourcesseal/receipt yet.
Parent64646/privatequalify-sign69, child64831resign-app,64840codesign onlyTHIS
Lab69disposablecopy. DoNOTkills/retry/rebuild/sign/installfromtimeout. Re-poll
samehandle26442 orrevalidateexactprocessandprivate sign69-evidence receipt.
Keepauthorization/constraints unchanged; not genuineuseractiongate/goalblocked.
No69install/runtimeproofyet. deploy69-private.py preparedrefuseanyoldLabprocess,
runONLYafteractualsignreceipt/deepstrict/textpass andfreshAirsessioncheck.

Useful63done: actualgeneratedRFBfull/partialdecoder withretainedimmutableframes,
forcedmallocNULL/no callback/errorreturn, hostrealFoundationmaxdims512concurrent
snapshots/all515released,5healthconfigs,25iOSunits/fullXcode/finalupdate->helper
andMachOnative_malloc/___memcpy_chk/NoCopyinit bindingPASS. DefaultgeneratedRFB
identical68; guestmemoryidentical68. NoattemptedtinyFoundationinfallibility/
ObjCexceptioncatch/assertionbypass. Existingauth/games/saves/main preserved.
FullgenuineSteamLibrary/BPM +licensedMadeiragame/return/repeatsgoalACTIVE;
bridge125NOTgame. NoSTABLE_SUCCESS/unload/goalcomplete. CLIonlyneverMacunlock/
credentialsGuardtrust/security/FEX/Valve/vendor edits. Rawprivate run63.

--- Prior63 ---

# Run63 signing69 observer26442 live — harvest before deployment

FullXcode69PASS, finalRFBupdate->snapshothelpercall and MachOsymbolizednative
malloc/memcpy_chk/NSDataNoCopyinit verified on SAMEbinary. Unusedmarkerdeadstrip/
genericdisassemblerunsymbolizedCstub verifiernegatives corrected, no rebuild.
Kernelmemoryidentical68. HOSThelper andrealgeneratedRFBdecoder/5healthconfigs
PASS. ExistingAirprofilecert checks signingonlydisposablecopy. Private run63/
qualify-sign69-private.py. Observer26442 active; doNOTduplicate. deploy69-private.py
prepared, refuses ANYoldLabprocess atfreshcheck; runONLYafterdeepstrict/signtext
pass. observe69-private.py NEWtags. No69install/runtimeproofyet. FullgoalACTIVE,
bridge125NOTgame; noSTABLE_SUCCESS/unload. CLIonlyneverMacunlock/credentials/
Guard/trust/security/FEX/Valve/vendor/main/workingapp edits. Data preserved.

# Run63 69 XcodePASS/finalRFBcallPASS; signing49984 inprogress

Harvestobserver49984 beforeanydeploy/signretry. FullXcode69exit0, realfinal
LRRFBClientupdate->checked_snapshot BLverified, nohostallocationinjection;
kernelmemorysourceidentical68. Private run63/final69-linkevidence +signed69
copyinprogress. HOSTsnapshothelper+actualgeneratedRFBdecoder+5healthconfigs
PASS; allnegativesretained. No69install/deviceproofyet. Airfreshinventoryat
runstartNO Labprocess; revalidatebeforeinstall, preserveanynewusertest.
Existingprofilematch/cert/signtext/deepstrict required. NoFEX/Valve/vendor/
main/security/authchanges. FullgoalACTIVE/bridge125NOTgame/neverSTABLE_SUCCESS.

# Run63 checked immutable frame snapshot — HOSTpass/runtime69 building

Sourceparent3b292fd pushed/cleanbeforeown63. Previousgoalturnprogress: exact68
nativeRFBcopyabort established plusactualrendererwaitcaptured. NOcurrentLab
process on freshNov16check. No69deviceactionsyet. Ownsource/tests/docsdirty.

SINGLEnewdefaultOFF --checked-frame-snapshot replaces ONLYgeneratedRFB
_pixels.copy with helpercheckedmalloc+memcpy+NSDataadopt/deallocator (no large
Foundationcopy). Independent immutablepixels; noalias/reuse, lastretainerfrees.
NULLpixelallocreturnsnil->existingfail/NO displaystop, Linuxpreserved. Tiny
Foundationobjectallocation notmadeinfallible; no exceptioncatch/assertionsuppress
orFAKEblankframe/Steam/FEX/vendor change. Other decoder resize/raw/patchallocs
unchanged. ThisdoesNOTpromiseRAMcapacity/CEFwait/gamefix.

HOSTFoundationASanUBSan/Werror maxdimensions+5refusals+retainer/immutability+
8threads512frames PASS snapshot-host-v2 (v1nullabilitycompileerrorretained/fixed).
515nativeownedbuffers released exactly, live0. DefaultgeneratedRFBsourcebyte
identical68. Health5config/postcap test +runtime69 nowobserver86113; harvest
beforeAppbuild. Private run63/runtime69-command-private.json +buildlog. No69
sign/install/UIproof. NEXT finishruntime/fullXcode/finalRFBupdate->helpercall,
exactAirprofiles/cert/signtext thenfreshsessioncheck/safeLabupgradeonly. Bounded
statscalls/failures/livebytes/release health distinguishes actualeffect. No
Macunlock/credentialsGuardtrust/securitysettings. Preservemain/allapps/data.
FulllicensedSteamPlay->Madeiragame/return/repeats ACTIVE; bridge125NOTgame.
NeverSTABLE_SUCCESS/unload/complete. Commit-s/pushonlyexperimentperAGENTShours.

--- Prior62 ---

# Run62 TERMINAL68 nativeRFBcopy allocation — no live Lab now

Source466c021 +actualcallerevidence6ee2eac pushed. Freshinventory NO Labprocess.
Exactnative23696 crash23:10:25.0041EST EXC_CRASH/SIGABRT NSAllocateMemoryPages->
NSData copy->LRRFBClientupdate+2464/appoffset10602620. Privatecrash68-native.ips
hashEVIDENCE. Health34wasstale; laterLibraryeventafterexitprovidesNOinput/UIproof.
Don'ttargetstale23696/restartjustforretry. No69candidateyet. SameisolatedLab68
installed/accountroot preserved. Checkdevicefreshbeforeanynewqualifiedtest.

Usefulprogress: actual namefree8main/4ABIframeprobe emitted12windows, allunique
inEXACTonAirCEF+glibc; renderer270cond_wait/CEFWaitManyinference. Maincycles
advanced, no deadlock/lostwakecauseproven. Source/default/gates/tests documented.
NEXT separate defaultOFF RFBfullframesnapshot allocation experiment toaddress
repeated63/64/67/68nativeabort. Usecheckedgenuineownedmemory/snapshot, preserve
pixelbytes/immutability/asyncMetal+RFBdrains/input; testerror/dimensions/lifetime/
coalescing; no catch-all/assertion suppression/fakeframes/Valve/FEXpatch.
Independentguestwaitdiagnostics unchanged. NeedactualLibrary/BPM/Play->licensed
Madeiragame/return/repeats; bridge125NOTgame. NeverSTABLE_SUCCESS/unload/complete.
CLIonlyneverMacunlock/credentialsGuardtrust/securitysettings. Allsafepermission
persists; preservemain/otherworktrees/workingapps/auth/games/saves. Commit-s/
pushonlyexpinhours. Rawprivate run62; nooverlappingobserversactive.

--- Earlier62 (historical) ---

# LIVE68 Run62: admission capture succeeded; Library request pending

HEAD466c021 pushed; newactual evidence docsdirty. Native23696/installDAB59580-
8BD2-4466-928E-50B7988614DE, kernel23696-1042878-945412000.log. Revalidate.
Private run62/observe68-private.py NEWtag. Normalupdater42/restart observed;
health34/153guests footprint2124208624/4970brokerslots/allerrors0. ONE fixed
Libraryevent justsent input68-library; don'trepeat/restartbeforefreshstate.

Actualname-free max8mainwaitsampler captures4frames for180/188/renderer270!
Privatekernel68-renderer945403B zeroFAULTinthatwindow,12dedupinstructionwindows
ALLunique inEXACTcurrentCEF+glibc. SHA/currentmodulepaths/EVIDENCE.run62.actual68.
Renderer270 untimed393 expected0/allbits ffff4390: libc82c4c/85648->CEF630fab4
(pthread_cond_wait@PLT)->6338580. Exactsource+disassembly infers WaitManyImpl,
notnearestcef_get_xdisplaysymbol. Cyclesadvancingaroundwait; NOpersistentdeadlock/
lostwake/rootcauseproof. Bound4framesdoesn'tgivehighercaller. NativeRFBcopy
abortseparateknownrisk. No68game/return/stability; bridge125NOTgame.

NEXT actualLibraryresult/samecurrentnativefaults andwaitercorrelation before
anotherpatch. Keep68live; no69prepared. FullgenuineSteam+licensedMadeiragame/
return/repeatsgoalACTIVE, neverSTABLE_SUCCESS/unload/complete. CLIonlyneverMac
unlock/passwordsGuardtrust/security; noFEX/Valve/vendor/main/otherapps changes.
Allsafepermission persists; scope/check hours beforecommit-s/pushonlyexperiment.

--- Prior62 ---

# LIVE68 Run62: updater actual; preserve new session

Actual68PID23696/installDAB59580-8BD2-4466-928E-50B7988614DE; receiptkernel-
23696-1042878-945412000.log. Revalidate. Private run62/observe68-private.py NEWtag,
air68-launch-private.json. SameLabupgrade/deepstrict/profilecert/signtextPASS;
physicalupdaterextracting. Firsthealthphase0 racedstartup; doNOTrestartfromthat.
No68caller/UI/game/returnproofyet. Oldinert22456 normallyended, noappdata/auth
change. NEXT observe normalupdater42/restart thenboundednativecallerrows +UI.
Keepcurrent68alive; no parallelobserver/reinstall. Name-free mainwaitscope8/
fixedABI/codehelper4 testedrealARM64withgenericname, no sync/watchdog change.
Symbolizergolden2uniquematches/loadbias0 andduplicateELF2ambiguouscandidatesPASS.
NoSTABLE_SUCCESS/unload/goalcomplete. Fulllicensedgame/returngoalACTIVE. Allsafe
permission persists; CLIonlyneverMacunlock/credentialsGuardtrust/securityedits.
NoFEX/Valve/vendor/main/otherworktree/workingapp changes. Commit-s/pushonlyexp.

--- Prior62 ---

# Run62 68 signed; deployment47348 running — harvest first

Build68deepstrict/exactAirprofilecert/textpreservation PASS, private
run62/sign68-evidence-private.json. Normalisolatedupgrade observer47348 now
freshchecksoldLab22456/URI thenendsONLYthat inertprocess and installs68/launch.
No68runtimeproofyet; harvestbeforeanyrepeat. NoMacunlock/password/Guard/trust/
security changes. Existingall-safeauthorization persists; data retained.

# Run62 LIVE signing68 — do not duplicate

Nov16 23:01EST resumed samewriter. Mount/origin/main/worktrees verified. Build68
runtime24units/fullXcodePASS/finalsampler->helpercall +MAIN_SCOPE_V2markerPASS;
broker memorysourceidentical67. ExistingAirprofiles/certmatched. Ownsigning
observer56587 preparingdisposablecopy signed68; harvestbeforedeployment.
Private run62/qualify-sign68-private.py/sign68-evidence-private.json expected.
No68installedyet. FreshcurrentAir22456 sameoldinstall2468CC7D phase0/noLinux,
receiptstillold kernel22456/904972. Noactivetest. Revalidatefreshbeforeactions.

run62/deploy68-private.py prepared exact22456 oldURI guard; ONLYrunaftersignpass.
observe68-private.py prepared NEWtags. No68runtimeproof. Code-symbolizergolden
2actualARM64matches/loadbias0 PASS. Allpendingown62source/docs retained. Full
scope/CLIonly/noFEXValvevendorsecuritymainauth edits. NeverSTABLE_SUCCESS/unload.

--- Prior62 ---

# Run62:67 ended by nativeRFB allocation abort;68 admission repair HOSTpass

Parent/source e7b39e7 PUSHED; ownRun62tinyobserver/tests/docsdirty. Native67old
22266 ACTUAL08:46EST SIGABRT NSAllocateMemoryPages->NSData copy->LRRFBClient
update+2464, exactOSreport/image5f4af0fa-87c9-36bb-93f0-a1d35faafd65. Notjetsam/
timeout/probeproof. Complete2,280,974B log zero callerrows evenmain266untimed393
present; controlledhostCrRendererMainname didnotqualifyactualthreadname. Two
sameguest271hungSIGTRAP reports, zero recordednativeENOMEM/MMAP_FAILURE.

Current12:11ESTactualscreenshotHOME, sameinstall2468CC7D-AA69-4C11-B21E-
16F80228C6DB newnative22456 receiptkernel-22456-904972-764429000.log phase0/
guest0/foot4.9MiB. NOactiveLinuxsession. Revalidatebeforeactions; don'ttarget
stale22266 orkillanunknownuser session. No68built/signed/launchedyet.

NewdefaultOFF observeradmissionremovesunverifiedtaskname, caps8MAINuntimed
waiters per sample. Existinghelper4ABIframes/GROWSDOWN/readablefileEXECwords/
trylock/statechecks unchanged; noarbitrarybuffers/strings, sync/timeout/mapping/
watchdog/policy/FEX/Valve/vendor/security change. HOSTactualARM64 ProbeMain
fixture name-independent-ELF-v1 PASS withnormalwake/exit0. NEXT build68same67
stackonlyadmissionchange, finalcode/profiles/signtext gates; freshinertLab
identitythen safeupgradeperall-safeauthorization. Boundedserialobservercollect
newcallers BEFOREwatchdog/nativeRFBexit; no overlappingexperiments. KeepRFB
allocationfailure separatefuturefeatureflag; no exception/assertion suppression.

TaskfulllicensedSteamPlay->Madeiragame/return/repeatedstability ACTIVE,
bridge125NOTgame. NeverSTABLE_SUCCESS/unload/complete. CLIonlyneverMacunlock/
credentialsGuardtrust/locksecurity edits. Main/otherworktrees/apps/auth/games/
saves intact. Rawartifactsprivate run61/run62. Commit-s/pushonlyexperimenthours.

--- Prior Run61 ---

# LIVE67 Run61: updater running; preserve actual session

Actual67installed/launched PID22266/install2468CC7D-AA69-4C11-B21E-16F80228C6DB,
nativekernel-22266-904309-209912000.log. Revalidatebeforeactions. Private
run61/air67-run-config-private.json and observe67-private.py <NEWtag>. Noobserver/
debuggercurrentlyactive. Warmhealth15 mono904449217/phase7 footprint894028648,
23guestentries,141broker slots/2chunks/errors0. Actualscreenshotupdaterextracting;
NOTLibrary/BPM/waiterdiagproof. Keepnormalupdater42/restart/session, norelaunch.

24nativeunits/fullXcode67/finalsampler->helpercall+markers/identical66broker
memorysource/exactAirprofilescert/deepstrict/signtext allPASS. Newexplicit
--blocked-wait-callers defaultOFF; HOST14PTE/busy/bounds/permission controls +
REALARM64ELF2validatedcallers/normalwake/exit0 anddefaultELFcontrolPASS. Own67
source/tests/docsdirty from7a8acc8pushed. Scopedcommit-s/pushonlyexperimentperhours.

NEXT afternormalupdater: boundednewnative log plusphysicalscreen. Inspect
LINUX_WAIT_CALLERS status/count and LINUX_WAIT_CALLER9codewords; onlyeligible
mainCrRendererMain untimedwait, existingGROWSDOWN ABIlinks/filebackedexecwords,
nonblockingmemorylock/statechecks. Noarbitrarygueststrings/buffers, nomapping/
sync/timeout/watchdog/origin/auth modifications. Byteverifyagainstexactcurrent
CEF andglibc; no nearest-export or manualhexguess. Prior66hungcaller351was
provenCrashHungProcess; LATERbadIPC213distinct, notcauseestablished. Needhigher
mainwaitcallertodiscriminate, notspeculativesemanticpatch. Goalrealinteractive
Library/BPM/Play->licensedMadeiragame/return/repeatsACTIVE, bridge125NOTgame.
NeverSTABLE_SUCCESS/unload/goalcomplete. Userall-safeauthorization persists,
CLIonly/neverMacunlock/credentialsGuardtrustlock/securitychanges. Preserveall
main/worktrees/otherapps/auth/games/saves. NoFEX/Valve/vendor changes.

--- Run61 qualification ---

# Run61 qualified67 deployment in progress; harvest3696 before more actions

FullXcode67/finalreal sampler->helper call/markers PASS. Broker/kernelmemory
sourcebyteidentical66. ExistingexactAirprofileappdevicecert/deepstrict andsigned
textpreservationPASS. Private run61/signed67/Madeira.app immutable/sign67evidence.
Fresh66receipt22068/health202/CLI2 andphysicalscreenstillblackStore verified,
no newusertest. Ownboundeddeployment3696 now normallyends ONLYfreshmatched66,
upgrade SAMEisolatedLabID andretainedlaunch perstandingall-safeauthorization.
No67devicecallerproofyet. Harvestlaunchreceipt beforeanyretry; norepeated
permission/unlock/credentials/trust/Guard/security actions. Keepallappdata/main.

# Run61 waiter-callers qualification — full67 building, preserve66

HEAD/pushed7a8acc8; newownRun61source dirty. CurrentAir66PID22068/install
D03CEFF5-7E05-4963-B71A-60595C51EEF5 preserved, revalidatebeforeactions. Native
66capped log confirms selectedmapreduction butnotUI. ReadRun60actual failure:
CrashHungProcess exactcallee/rodata351; laterorigin213 distinct. No solecause.

New defaultOFF --blocked-wait-callers, onlyblocked UNTImED mainCrRendererMain
futex0/9. Holds existinggeneral_lock mm lifetime; nonblocking tryreadmem, atmost4
frames, existing readable writable anonGROWSDOWN nonexecmainstack ABIlinksONLY;
file-backed readableEXEC code9words each, BL/BLR returncheck. No arbitrary
buffers/strings, nofaultmaterialization/PTEgeneration/accounting/sync/timeout/
watchdog change. RevalidatePC/cycles/FP/blocking; stale discards status5. Status
busy/unavailable/badchain explicit; BESTEFFORT, no rootcauseclaimfromabsence.
NoFEX/Valve/vendor/security/auth/main modifications.

HOST14actualPTE helperASanUBSan/Werror PASS wait-callers-host-v2; firstv1missing
realnative-loglinker symbol retained, correctedharness only. REALARM64ELF test
wait-callers-ELF-v2 exports2validatedcallerframes thennormalwake/exit0; firstv1
signedcyclecompareWerror fixedexplicitcast, notruntimefailure. DefaultELF-v2
passes, firstdefaultshell Bash3.2emptyarraynounset negative retained/corrected.
Allsource/test raw artifacts private run61. Runtime67 24nativeunits PASS;
fullApp67 BUILD runningobserver63151, app67-build-private.log, don'tduplicate.
No67sign/install/devicecallerproofyet. No reauthentication/Guard/JIT needed.

NEXT harvestfull67; finalactual sampler->helper call+marker; exactexistingAir
profile/device/cert/deepstrict/signtext gates. ONLYthen freshidentity/screensame
boundedowned66test andsafeisolatedLabupgrade67 underpersistentall-safepermission.
No repeatedapproval/unlockrequests. Observebeforewatchdog actualcallerrows,
byteverify againstexactonAirCEF SHA891d85f... andactualglibc, don'tnearest-export
label. Onehypothesisdiagnostic only, notfutexsemanticfix. FulllicensedPlay->
Madeiragame/return/repeats ACTIVE, bridge125NOTgame. NeverSTABLE_SUCCESS/unload.

--- Run60 ---

# LIVE66 Run60 failure checkpoint; next bounded waiter-callers discriminator

Source d12799d PUSHED; main2ac39 untouched. Actual66PID22068/installD03CEFF5-
7E05-4963-B71A-60595C51EEF5 preserved, revalidate. Newbroker actuallyworks for
selectedCoW mappingcounts but NOTUI: savedauthdesktopchrome; LibraryACK1 and
BPMACK2 stillblackcontent, lateremptyStoredata-page. Health75 guest147/
foot2000378136,5031slots/40chunks/80MiBreserved; brokerallerrors0. Capped4,194,282B
native66checkpoint hasZEROrecordedENOMEM/MMAP_FAILURE/probe, TWO same273SIGTRAP
reports only; absencelimitedtowindow, no capacity/stabilityclaim.

ExactonAirCEF SHA891d85f97231fcafa5763b7140039c5d3cbbb99f2a42ede08de5991abcbc3cdb,
unique36B→PCe83d1504/file6271504/ELFVA6281504/biasE2150000. Programmatically
correctsavedcallerELFVA99a6800/BL99a67fc→fatalhelper; rodata+EXACTfetchedChromium
126source proves child_thread_impl.cc351 CrashHungProcess/Crashingbecausehung.
Earliermanualhexcaller-rangeoff10000 correctedprivate; no falsefunc/canaryclaim.
Main268 priorfutex393 expected0/allbits/untimed ffff38d0 libcPCe134f22c/LR
e13428b8 cycles1559325936 unchanged, underlyingcauseUNKNOWN. LATERfreshprocess372
13:09:53 badIPC213==INVALID_INITIATOR_ORIGIN perexact126source; don'tattribute
thislaterrefusalas firsttrapcause. No policy/watchdog/Valve/assertion suppression.

NEXT Run61 defaultOFF nonblocking bounded existingmainstack ABI/code-only
waitcallers metadata toidentifyhigherwaitercaller; HOSTtests first. No new67
source/buildyet. DoNOT restart66 forguessing; usequalifiedconcretesuccessor under
all-safeauthorization. CLIonly/neverMacunlock/credentials/Guard/trust/security/
lockchanges. No FEX/vendor/Valve/main/otherworktree/appdata edits. Fulllicensed
SteamPlay->Madeiragame/return/repeats ACTIVE; bridge125NOTgame. NeverSTABLE_SUCCESS/
unload/goalcomplete. Private run60 allrawdiagnostics/source/artifacts outsideGit.

--- Earlier Run60 ---

# LIVE66 Run60: preserve new Air session, broker ACTUALLY active

Actual66 installed/launched, PID22068/installD03CEFF5-7E05-4963-B71A-60595C51EEF5;
receiptkernel-22068-902262-337296000.log. Revalidatebeforeactions. Private
run60/observe66-private.py <NEWtag>. No activeobserver/debugger now. ONEactual
startuphealthseq2 mono902272344 footprint461228520: brokeralloc290/release149,
live141slots/2chunks/4MiBreserved/2183168logical, mapattempts2/failures0/all
ownership/unmap/overlap/cap/adviceerrors0. Actualscreenshot Steamupdaterextracting,
NOTLibrary/BPMsuccess. Keepnormalupdaterautorestart/session; norelaunch/reinstall.
Signedmain865b8909d60790eacf6ab3c345fc12fc34fb881f07fb10402fb372a916f538a3,
text101aff116539910a564109cae993f8d742a504c0f498c8c0712a3b44bcfdeae4.

65wasfreshidentityverified thennormalended underall-safeauthorization; sameLab
upgradepreservedprivateprefix/auth/games/saves. No workingapp/main/phone changes.
NEXT boundedhealth/screenshot andnativeoriginalfailure/counterreadout. Never
inferUIfromupdater/process/counters. Goallicensedgame/return/repeats ACTIVE,
bridge125NOTgame. DoNOTSTABLE_SUCCESS/unload/complete. CLIonlyneverMacunlock/
credentialsGuardtrust/security/lockbypass. NoFEX/Valve/vendor edits.

--- Qualification chronology ---

# Run60 deployment66 in progress — harvest before touching device again

Actual finalMachO CoW->ownedallocate/data_release->ownedrelease/sys_madvise->
existingdiscard calls verified, hostinjection absent/defaultsource identical65.
Deepstrict/exactAirappdevicecertprofile and signed__TEXT preservation PASS.
Private run60/sign66-evidence-private.json, signed66/Madeira.app immutable.
Own deployment observer82652 nowends ONLY freshlyidentitymatched65/21759,
installsameisolatedLabID preserving data, launchesretainedfrontend. HARVEST
before repeating launch/install. No66runtime/UIproofyet. No overlappingtests.
All safeauthorization persists; no workingapp/main/FEX/Valve/securitychanges.

# Run60: owned CoW broker qualification; preserve65 until candidate ready

Active writer unchanged. HEAD14432ce pushed; own Run60 source/tests now dirty.
Volume/remote/worktrees verified. Actual65 receipt still21759/installF0183973-
5915-427B-A6E7-8646A52B46F1; latest health295 mono901701034 footprint2106677648,
guest139 CLI6/filepolicy0 diagnostic125/gamefalse. Actual07:52EST physicalscreen
WHITE nativeLab content, keyboard/restart-disabled/spinner visible; this is NOT
current interactive Home proof. EarlierHome/screensaver-wake remainshistorical.
Don't infer native death from blankguest; no stop/install/auth/security changeyet.

New DEFAULT-OFF --cow-backing-broker routes ONLY compatible private anonymous
CoW groups(originalspan1) into genuinelyowned dynamic128nativepagechunks.
Exactlast-dataref releases slots; finalchunkrelease realmunmap; partialfreedslot
publicMADV_FREE advisory only, zero before reuse. Nativealignment isolates slot
protection. No fixedaddress/softgrant/coarsercopies/file/shared/FEX/Valve/vendor
change/capraise/assertionsuppression.128slots*4096chunks bounded; sparseobjects
can retain MUCH more virtualcapacity. No claimphysicalRAMreclaimed/capacityfix.

Hoststandalone13 ASanUBSan/Werrorcontrols PASS run60/broker-host-v2 (v1tenwithout
advice retained). Real memory-unit12 boundary/rollback/concurrency/dense/sparse
controls PASS cow-broker-integration-v2: dense64logicalbackings->1native2MiBmap,
sparse32->1native2MiBvsoriginal512KiBrounded; unchangedguestbytes/refcounts.
Composedcurrentlazy/checkedfork/discard/broker72checks PASS composed-broker-v1
includingrealARM64ELF/SVC. Healthgate0/1/postcapstats4configurationsPASS.
Runtime66 23iOSunitscompiled. Fullapp66 nowXcodePASS withcorrectCLI/toolchain; finalcalls/defaultsourcePASS; signinginprogress, private
run60/app66-command-private.json/app66-build-private.log; harvestbeforeanysign.
No66install/UI/Steam/bridge/game/returnproofyet. Native65 staysunchanged.

NEXT qualifyfinalMachO calls+defaultgeneratedsource unchanged, exactAirprofiles/
cert/text/deepstrict, then freshidentity andnormal isolatedLabupgrade perexisting
all-safeauthorization. One hypothesis only: nativeCoWmappingcount reduction,
measure actualbroker stats+originalENOMEM/UI/input. DoNOTmixinputdurationfix.
Preserveauth/games/saves/allworkingapps/main. CLIonly/neverMacunlock/credentials/
Guard/trust/lockbypass. Fulllicensedgame/return/repeatedstability goalACTIVE,
bridge125NOTgame; neverSTABLE_SUCCESS/unload/goalcomplete frombuild/UIalone.

--- Prior Run59 ---

# LIVE65 Run59 checkpoint: preserve actual session, partial effect not stable

Actual65PID21759/installF0183973-5915-427B-A6E7-8646A52B46F1, private run59/
air65-run-config-private.json, nativekernel-21759-898761-18690000.log. Revalidate
beforeactions. No observer/debuggeractive. Genuine savedauthdesktopLibrary and
BPMHOME/menu/DownLibraryhighlight worked. EnterACK5 didn'testablishLibrary;
coverartLittleNightmares->Ori/avatarAway =realSteam screensaver, NOTgame/hang
proof. ONEpointerclick allowedLibraryactiononblankAway ACK6 wokeHome menu.
Current65functionalpartial; don'trestartuntil concretequalifiedsuccessor.

Actualdiscard3749calls/461864960guestbytes; NOTRAMreclaimed. Complete capped
4,194,242B log includesONE native4.55MiB sharedfileENOMEM12->-12 tid270/group267.
Boundedprobe16KiBsharedRWsuccess/released,fullsharedRO/privateRW/anonRW allENOMEM12,
allreleased/originalpreserved. Adjacentfoot2239289864/avail766977528/regions56857
NOTatomic/exactcap. ZeroGUEST_FAULT in cappedwindow; no nativeRFBabortobserved
inthiswindow, notuniversalabsence. Health99 guest140/CLI6/filepolicy0/gamefalse.
BPM Library/game/bridge/return/repeatedstability unproven. NeverSTABLE_SUCCESS.

Sourceparent4735700 pushed, own59flag/72checks/docs dirty; qualifiedfull65/
finalcalls/Airprofiles/deepstrict/signedtextPASS, signedmainSHA
7eec54c15831d81fd8ee74b25d87a0465111cef93d16c40f1d5698b6e1752ba1.
Review/commit-s/pushonlyexperimentperhours; preserveallmain/worktrees/apps/data.
Latestall-safeauthorization persists, no oldpendingpermissionquestions. CLIonly/
neverMacunlock/credentialsGuardtrustlockbypass. NoFEX/Valve/vendor/securityedit.

NEXT ONEhypothesis: bounded genuinelyowned DYNAMIC smallprivatebacking broker
can reduce native mmapcount WITHOUTcoarserCoWmaterialization. Inventory actual
pt_map_nothing/CoW/data_release andPrivateDiscardrollback contracts FIRST, then
isolated dense/sparse/ownership/refcount/concurrency/failure/cleanup/coherence
tests, defaultOFF. No nativefixedaddresses/softgrants/sharedfile/caps/mprotect/
assertionsuppression. No66sourceorbuildyet. InputheldEnter/Screensaver remains
unproven; don'tmixnewinputpatchwithmemoryexperiment. DeviceHubtoolunavailable,
no pymobiledevice3; no other tool/password/privateRFBsecret extraction attempted.
FulllicensedSteamPlay->existingMadeiragame/return/repeats stillobjective,
bridge125NOTgame. Keepcurrent65 whileindependentwork; newcandidateonlyaftermilestone
gates. NoSTABLE_SUCCESS/unload/goalcomplete.

--- Run59 earlier chronology ---

# LIVE65 Run59:actual Library visible; oneBPM event justsent, preserve session

Actual65PID21759/installF0183973-5915-427B-A6E7-8646A52B46F1, NativeDiagnostics/
kernel-21759-898761-18690000.log. REVALIDATEbeforeactions. Private run59/air65-run-
config-private.json andobserve65-private.py. No activeobserver/debugger now.
Genuineupdater/normalretainedautorestart/savedauthdesktop/Library visible07:09EST,
LibraryACK1. OneBPM fixedevent sent input65-big-picture; resultPENDING, don't
repeat/restart. ActualSteamdiscard1717calls/38649856guestbytes observed, NOT
physicalRAMreclaimed. Health40 footprint2168199592/guest146/filepolicy0/gamefalse.
No stableBPM/game/return success. Neverclaimfromprocess/splash/counteronly.

HOSTv5 now72checks inclrealSVC233 reachesreplacement1/65536; full65Xcode23units/
finalcall/marker/counters/nohostinjection/span2absence/deepstrict/exactAirprofile
cert/textpreservationPASS. Signedmain7eec54c15831d81fd8ee74b25d87a0465111cef93d16c40f1d5698b6e1752ba1.
Verifieroffset65mistakecorrected64 onSAME signedapp READONLY, norebuild/resign.
Parent4735700 pushed/main2ac39unchanged, own59flag/tests/docsdirty. Latestuser
heartbeatcontinues currentwriter; no parallelresearcher. Allsafeauthorization
persists; workingapps/main/worktrees/accounts/games/saves untouched. CLIonly/
neverMacunlock/credentialsGuardtrustlockbypass. No66prepared.

NEXT observeBPMactualscreen andboundedfreshfailure/resources/replacementcounts,
thenifusable sameone-step Library/game-details flow. Don'tequate replacements
withphysicalreclamation or singlevisibilitywithstability. Ifsamecapacityfailure
recurs, classifyoriginalguest vsnativeRFBallocation independently, preserve
negative; no blindretry/cap/assertion/mprotect/FEX/Valve patch. Fulllicensed
SteamPlay->Madeiragame/return/repeats stillgoal, bridge125NOTgame. NoSTABLE_SUCCESS/
unload/goalcomplete. Commit-s/pushonlyexperimentperhours.

--- Run59 earlier chronology ---

# LIVE Run59:65 qualified; safe isolated install/launch observer7470

Sameactive writer, no new researcher. Userheartbeat preservesall-safeauthorization.
ReverifiedvolumeUUID/origin/branch/main2ac39/experiment4735700/worktrees. Own59
flag/tests/docs dirty, keep. HOSTv5 72PASS including REALARM64 SVC233 reaches
exclusive replacement1call/65536guestbytes, notphysicalreclaimedmemory. Full65
Xcode23units/finalsys_madvise->discardcall/marker/counters/nohostinjection/span2
pass. Deepstrict/exactAirprofilecert/signedtext PASS on SAME signed65; verifier
initialnsects65 errorcorrected64 READONLY, noresign/rebuild. SignedmainSHA
7eec54c15831d81fd8ee74b25d87a0465111cef93d16c40f1d5698b6e1752ba1.

Fresh Air64 original21278 alreadydead; inertpostexit21469 exactoldLabURI/
receiptstill21278/no newLinux main, normallyended perapproval. ONLYLabupgrade
65currentlyexec7470, harvestreceiptbeforeclaim/repeating. No workingapps/data
changed. Private run59/sign65-evidence-private.json andruntime65/app65commands.
No newauthentication/credentials/Guard/trust/JIT/lock action.

NEXT harvestactual65PID/installUUID andnewreceipt, observegenuineupdaternormal
autorestart->savedauthLibrary/BPM/input. ActualLINUX_PRIVATE_DISCARD counters
mustadvance; noteeligibility/busy/fallback mayyield0. Replaced/requestbytesNOT
RAMreclaimed. Captureboundednativefailures/resources+physicalscreen, don't
claimstabilityfromhost/build/process/splash. NativeRFBcopyfailure remains
unchanged forsinglehypothesis comparison. No66prepared. CLIonly/neverMacunlock.
FulllicensedSteamPlay->Madeiragame/return/repeats goalACTIVE, bridge125NOTgame.
NoSTABLE_SUCCESS/unload/complete. Commit-s/pushonlyexperimentperAGENTShours.

--- Run59 earlier chronology ---

# LIVE Run59: discard65 fullApp building; not installed yet

Parent4735700 pushed/readback, main2ac39 unchanged. New defaultOFF hybrid
--exclusive-private-discard uses unchanged historicalPrivateDiscard.inc only
on copiedmmap + observers, requirescheckedfork/defaultspan1CoW. HOSTcurrent
composition normal22/failsecond22 + realARM64ELF20 + adjacent4 =68PASS v4.
Earlier3 harness failurenegatives preserved/private; readMD/EVIDENCE, notruntime
faults. Defaultgeneratedsource equalsactual64.23nativeunits65compilePASS.
FullXcode65 runningexec26560, doNOTspawnanother. Private run59/hybrid65/source,
app65-command-private.json/runtime65-command-private.json. No65signed/installed
yet. No sourcePrivateDiscard/FEX/Valve/vendor/security/lock changes.

64alreadyactualnativeSIGABRT sameRFBallocationslot,21278gone. No new65session
started; revalidatefreshdevice/currentLabidentitybeforeupgrade, keepdata.
Userall-safeauthorization persists/no repeatedpermissionquestions. CLIonly/
neverMacunlock/credentialsGuardtrustlockbypass. ExistingAirprofilesexpireNov20,
useexactmatch/cert checks and disposablecopy. Final65 sys_madvise->discard
callsite/marker/counts linked andnohostinjection/spantwo, signedtextsame required.

NEXT finishbuild/sign65 thenactualAir single experiment: eligible replacement
countermustactuallyadvance; replacement/requestbytes NOTphysicalreclaimedRAM.
Compare genuineLibrary/BPM/input andsame nativeallocation failures. Prototype
canfallbackunsupported/busy/allocationfailure; no effect is validnegative.
DoNOTclaimfix fromhost/build/processpresence. NativeRFBgracefulfailure separate
futurehypothesis; don'tmixwith65. FulllicensedSteamPlay->Madeiragame/return/
repeats stillgoal, bridge125NOTgame. NoSTABLE_SUCCESS/unload/goalcomplete.

--- Run58 and earlier ---

# CURRENT Run58 FINAL:64 default-span ALSO native RFB allocation SIGABRT

ReadRun58 MD/EVIDENCE FIRST.64originalspan1 actuallyrendered savedauthdesktop,
LibraryACK1 but UIHome/noLibrarycompletion/BPM/game. ExactPID21278 absent, OSreport
03:38:38EST EXC_CRASH/SIGABRT NSAllocateMemoryPages/NSData-copy/RFBupdate appoffset
a1c240, same63nativefailure. Original2MiB sharedfilemmap nativeENOMEM12 at
guest203/group178;16hostfailure rows. Actualprobe16KiBsharedRW succeeds/released;
2MiBsharedRO/privateRW/anonymousRW allENOMEM12,allreleased/originalpreserved.
Adjacentfoot2134366680/available871900712/regions49095 NOTatomic/exactcap. No
GUEST_FAULT in complete64log, doesn'texclude63coarsecontributiontopointerfault.
No liveuserLinuxsession found after64exit; revalidatebeforefutureupgrade.

Sourcecheckpointcd63898 pushed; current58 ownadjacentELFfixture/docsdirty. Both
span1/2real ARM64fork/CLONE_VM adjacentread4checksPASS; nanosleepwaitnotpure
no-syscallTLBproof. Main/vendor/FEX/Valve/security/lock/accountdata untouched.
No activeobserver/debugger; no65built. Rawrun58 private, evidencehashes public.
FullgoalstillACTIVE, bridge125NOTgame. Latestall-safeauthorizationpersists.

NEXT onehypothesis: audit/revalidate historical exclusivewholebacking private
DONTNEED replacement fromRun18 on CURRENTlazy/fork/CoW stack, source
PrivateDiscard.inc/build-madvise-stats.py. NeverAir-qualified, currenthybrid
hardcodesPRIVATE_DISCARD=0. Ifhostbarrier/rollback/ARMELF controls pass, addnew
explicitdefaultOFF hybridflag andcompare actual65 eligibilitycounts, resource
behavior andrealUI, notrequests=reclaimedRAM. No speculativecap/mprotect/soft
backing/assertion suppression. NativeRFBgracefulfailure canbe separate later
fix; don'tmix hypotheses. StaticMachOsegments don'texplain475GBcoldvirtual,
sourceguestsetrlimit doesn'tforwardhostAS/DATA. Nativeallocationcauseunknown.

Preserveallapps/main/worktrees/auth/games/saves. CLIonly/neverMacunlockrequests/
credentialsGuardtrustlockbypass. Commit-s/pushonlyexperimentperhours. NoSTABLE
SUCCESS/unload/complete withoutfullrepeatedAirSteamUI/licensedgame/return.

--- Run58 live chronology and earlier ---

# LIVE Run58: baseline64 actualAir updater; do not interrupt

Parentcd63898 checkpoint pushed/readback. Current original-span64 sameotherflags
fullXcode/23units/finalcall/span2absence/sign/Airprofilecert pass, sameLab upgraded
preservingallauth/games/save. ActualPID21278/installEF1FE8B8-2071-4EA1-9316-AE5B08538BC5;
REVALIDATE beforeactions. Nativekernel-21278-886169-545242000.log. Interpreter.
Currentgenuineupdater underway, no Library/BPM64 proofyet. Noobserver/debuggerlive.
Private run58/air64-run-config-private.json andobserve64-private.py. Initial
phase7/20sec/22guests/553MB observed; notCEFsuccess. Continue bounded observations.

New own ARM64 adjacent-reader/CoW/fork test4checks PASS eachspan1/2host combined
stacks. Waits cancrosssyscalls; notexclusion ofCEFpointercorruption. Noenginepatch.
Runtime64 is controlonly, no newfix. ReadRun57originalCEFfault/nativeRFBabort
below. Native63originalPID20893 wasOSaborted, notjetsam. New21122 recognized
sameURI/no newreceiptLinux; stoppednormally forapprovedsafe64upgrade. Main/
otherapps/data untouched. Latestbroad safe-operationauthorization persists,
NEVERrepeatoldpermissionquestions. CLIonly/neverMacunlock/credentialsGuardtrust.

NEXT finishsameflowLibrary/BPM64, getfreshoriginalfailure/nativecapacityprobe/
OSreport ifany; distinguishchanged/intermittent failures, don'tclaimssolecause.
Source58tests/docs currentlydirty; no65prepared. Historic exclusivewholebacking
MADV_DONTNEED prototype fromRun18HOSTtested butNEVERdevicequalified; current
hybridbuildexplicitlyPRIVATE_DISCARD=0. Ifcapacityrecurs, revisitactualeligible
reclamation onlyaftercurrentcontrol; don'tblindlyturnon oldcandidate orassume
requestedbytes=reclaimedmemory. FulllicensedMadeiragame/return stillgoal,
bridge125NOTgame. NoSTABLE_SUCCESS/unload/complete.

--- Run57 and earlier ---

# CURRENT Run57 FINAL:63 Library worked; BPM failed, native RFB allocation abort

Read Run57 MD/EVIDENCE FIRST. User explicitly allows safe isolated upgrades;
old approval questions superseded. Sourceparent7ca5490; current scoped span2
feature/test/docs changes await checkpoint. Default1; vendor/FEX/Valve untouched.
Host24 actualmemory ASanUBSan controls: dense64->32backings/both1MiB; sparse32
both/512KiB->1MiB. Full63/23units/finalcalls/doubleinstruction/deepstrict/exactAir
profiles/signedtext pass; real spanmarker configured8/copied2 observed.

Actual63 sameLab installed, auth preserved, genuine saved-auth Library/inputACK1
works. BPMACK2 black/header only. First guest269 SIGSEGV PCe7fb2cf0 /unmapped
0x110005f007d /LDRw8[x8+18], actualCEFdiskSHA891d85f97231fcafa5763b7140039c5d3cbbb99f2a42ede08de5991abcbc3cdb
unique36B ->file5e52cf0/ELFVA5e62cf0/bias e2150000. Reporter+3000offset wrong.
Later guest415 BRK PCe733b270/ELFVA51eb270, recent prot0 anonymous8.06MiB
mmap-12; NOT Run56sharedfile failure, no sharedprobe rows. No solecauseclaim.
Native63PID20893 actuallySIGABRT03:20:20EST: OSreport NSAllocateMemoryPages/
NSData copy -> LRRFBClient update+2464, appoffseta1c240. Notjetsam/timeout.
Actual63signed mainSHA3d43820c0f37e9bd2bf39553eb4dd3e90fc31f41164323a5b0f7a58eb5f39084,
install25570A03-E897-4B09-8225-286DC854001A.20893gone; NEW21122 sameURI listed,
receipt still20893/no newLinux evidence. Revalidate beforeactions, preserveuser
session. No observer/debugger active. Private run57 evidence only hashespublic.

NEXT samehypothesis baseline span1 actualAir control, allotherflags same. Combined ARM64ELF20 hostregression nowPASS on lazy+checkedfork+span2 stack. No64built
yet. NativeRFBallocation and firstCEFpointerfault are separate layers; no blind
fallback/assertion suppression. Bridge125stillNOTgame, fulllicensedgame/return
objective active. NeverSTABLE_SUCCESS/unload/complete without repeated actualgoal.
CLIonly/neverMacunlock/credentialsGuardtrustlocksecurity changes. Main/other
worktrees/accounts/games/saves untouched. Commit-s/pushonlyexperiment perhours.

--- Historical Run56 and earlier ---

# CURRENT Run56 FINAL:62 UI eventuallywhite; real native capacity probe observed

Latest explicit safe-operationapproval persists; oldquestions below superseded.
Current62 PID20594/install590D1B80-44C2-433B-BE8D-0A734A25A5CC, revalidate before
actions. Actual Library/BPMhome/Back-menu/Down-Library worked, butActivate restored
DDLCdetail background only ->white02:40EST, no Install/Play. Nativehealth132/
guest141/CLIseq5/filepolicy0/gamefalse. Not game execution or stableUI. Preserve
allauth/game/save data; experimentalLab safe upgrades approved, no newquestions.

Capped/stopped native4MiB log copiedONCE successfully (livecopy7000 was transient
observer failure, notdeath). ACTUAL probe sixrows: tid163/group140 original
sharedRW/offset0/4767744B ENOMEM12->-12;16KiB samefile sharedRW succeeds/released;
full4767744 sharedRO/privateRW/anonymousRW allENOMEM12. attempted4/allreleased1,
originalresultpreserved. Finalmmap importlibSystem, notdefinedWine/FEX override.
Closest periodicfootprint2236537304/available769730088/regions57043/virtual
483073245184 non-atomic. Supports size-sensitive native processwide allocation/
placement/capacity issue, NOTsolefilepermissions or provenregioncap/RAMcause.
Differentrequest/group from61tid379/9.08MiB. Firstappvirtual475568488448 already
at5MBfootprint, doNOTattribute allVA toLinux or allVA tophysicalmemory.

Source62: FileMmapProbe.inc/generator/buildflag defaultOFF,HOST30exactfunction
ASanUBSanWerror + nativeunlinkedownfile, ownershipregression/defaultsourceequal,
23native/fullXcode/FINALcallsite/textsame/deepstrict/Airprofiles PASS. Actual
probe nowexecuted, butNOTfix. No activeobserver/debugger left. Private run56
artifacts/sourcehashes inEVIDENCE; repo ownchanges currentlyuncommitted. Publish
reviewedcheckpoint onlyexperiment perAGENTShours; main/otherworktrees untouched.

NEXT onehypothesis: coarser compatible anonymousCoW groups could reduce native
mapping pressure. FIRST extend real-kernel dense/sparse/backing/rounding/bytes/
flag-boundary/accounting/rollback controls; quantifyextra materialization. Then
defaultOFF boundedparameter ifsupported, no file/shared/protection crossing,
no cap/assertion/mprotect/FEX/Valve/security/lock changes, actualAir compare.
Stillcontinue genuineSteamPlay/customtool->licensednativeMadeira game/fullreturn/
repeats. Bridge125NOTgame. NoSTABLE_SUCCESS/unload/goalcomplete. CLIonly/neverMac
unlock; no credentials/Guard/trust automation or accountdata transfer. Permission
is NOTthe blocker. Do not repeatstatusonlyresearch; implement thenactualtest.

--- Detailed prior Run56 chronology, superseded by final state above ---

# LIVE Run56: genuine62 BPM/input works; safe-operation approval persists

READ Run56 MD/EVIDENCE FIRST. Sourceparentb512255, own62patches/docs currently
uncommitted; don't overwrite. All safe recovery/normal isolated upgrades are
EXPLICITLYapproved by latestuser; NEVER repeat old61/Ctrl-C approval questions.
Still no lock bypass/Macunlockrequests, credentials/Guard/trust automation,
FEX/Valve/security/Codexstate edits, workingapp/account/game/save changes.

Old debugger gone, same60 health4972->4996 recovered, no newinterrupt. ExactAir
UUID/migration/origin/branch/remote/worktrees verified. Fresh Air4/iPad13,1 OS27.2/
24B119 RAM4056186880. Only com.kuschqin.ideck.freshtest remains Labidentity.
61installed/actualLibrary input succeeded, BPMwhitefailed with same-thread379/
group270 host sharedfilemmap9,523,200B ENOMEM12 -> Linux-12 -> libcefBRK/group5.
Native appnotdead. Adjacent available675898896B/region56728 notatomic/solecause.
OldNov12/14CEF CHECK/badIPC213 NOTcurrenterror. Main/otherworktrees preserved.

Critical61Cefbytecorrection: actualELF SHA891d85f97231fcafa5763b7140039c5d3cbbb99f2a42ede08de5991abcbc3cdb.
RuntimeFAULT_MAP literalfileoffset0x6351060 WRONG fordiskBRK; unique36B pattern
at0x634e050 givesBRKfile0x634e060, ELFVA0x635e060, candidatebias0xe2150000.
Reportedoffset+0x3000 samplebias likelynativealignment; reporterNOTfixed/proven.
No nearestexportedfunctionlabels, disassembly/binaryprivate only.

NEW FileMmapProbe.inc + explicit --file-mmap-failure-probe composedwith existing
file-map-cleanup into COPIEDreal.c. Defaultsourcebyte-identical61. Firstmatching
sharedRW/offset0/ENOMEM regularfile1nativepage..16MiB only:4different controlmaps
sharedpageRW/sharedfullRO/privatefullRW/anonymousfullRW, immediateunmap/no
contents/PTEwrites/originalretry/fallback. Stopreleasefailure, preserveoriginal
result/errno. Oncepernative lifetime. HOST30 ASanUBSanWerror exactfunction +
realunlinkedownfile, existingownershipregression PASS.23adapters/fullXcode62/
FINALrealfs->probeCALL/deepstrict/exactAirprofiles/cert/textpreservation PASS.
Signed62mainSHAe354566eae9a0628589818c134266f4fa1e1060bc24e5632ff951f5c33a01db8.
Private immutable run56/signed62/Madeira.app installed SAMEID/no uninstall/data
transfer, old61normallyterminated afterfreshidentity.62 ACTUALPID20594,
install590D1B80-44C2-433B-BE8D-0A734A25A5CC; revalidate beforeactions. Config
run56/air62-run-config-private.json has exactdevice/URI/currentreceipt. Native
kernel-20594-881693-786674000.log. Interpreter; no newJIT/debuggerrequired.

Actual62 genuine desktopLibrary thenBPMHOME rendered. Screensprivate contain
account/friends, no publication. Back opensMainMenu, Down visuallyLibraryselected,
lastoneActivate sent to thatverifiedLibrary item: RESULT STILLTOOBSERVE.
NativeCLIactions totalexpected5 (Library,BPM,Back,Down,Activate); oldackonlyseq2
was earlier. Do NOT doubleActivate blindly. Current62 remains live; preserve.
No SteamPlay/download/game/return proof. Defaultsteamappsno appmanifests; shared
steamappslistCoreDeviceActionError3 (possiblynotcreatedyet), not installedgame
proof or root corruption. Need legitimate smallowned/free Windowsgame+custom
compattool choice/sharedinstall and actualbridge->nativeDock auth/JIT/launch.

Firstcomplete62 boundedobserver samplehealth71 no probe rows. Nextlive native
copy CoreDevice7000 (healthcopy succeeded) -> observer33852 TERMINAL, stopped.
Notappcrash/no rootfix claim. Other4early file_backend220MB failures have
native_errno0, outside sharedhostENOMEM gate. Never conflate. Can collectsmall
health/window/screenshot independently; ifneedlog use strictlyserial bounded
identityverified stop/copy/finallySIGCONT with verifiedresume, NEVER newLLDBSB
poll duringattach. Do not stopfunctional62 merelytoforce failure; keepactualgoal.

NEXT capture actualLibrary result frompendingActivate, navigate safelybyone
verifiedstep atatime. RequestArrow/EnteronlygenuineUI, no credentials orhidden
execcontract. Ifmappingfailure recurs, completeprobe/originalcontext then
minimalbackedmemoryfix. StableinteractiveLibrary/BPM->realSteamPlay/licensed
Madeiragame/fullteardown/reliableSteamreturn/repeats remain objective. Bridge125
NOTgame. NoSTABLE_SUCCESS/unload/goalcomplete/newresearcher/cadencechanges.
Commit-s/pushonlyexperimentAGENTShours afterreview; currentSundayallows.

--- Historical Run55; pending approvals below are SUPERSEDED ---

# URGENT Run55 V4: debugger cleanup pending, NOT currently verified detached

Read latest Run55 MD/EVIDENCE before ANY action. V3 snapshot/resume below was
successful, but later V4 LLDB session38994 is still open/hung on async attach/SB
state query. Optional callercollector NEVERexecuted. Same Air60/PID19384/
installationB55DD703-F281-4556-9A49-09550951953B was freshly verified beforeV4.
Two duringV4 health copies bothsequence3638/mono864840006; apppossiblypaused.
No actualstop event/ready state/capture/detach confirmation. Official process
`detach --keep-stopped false` QUEUED, notexecuted/confirmed. No debuggerkill.

Ctrl-C ONCE requested but AUTO-REVIEW REJECTED: may leave pendingattach/native
pause unverified. No workaround/retry. Userquestion PENDING specifically allows
oneCtrl-C hungquery interruption then officialdetach/resume + healthverification.
Wait actualreply; no inferencefromelapsedtime/genericcontinue. No newdebugger/
experiment/input/install/restart/quit/kill/security/lockchange. Keep currentTTY.
Resolve cleanup FIRST; update evidence before saying sessionrecovered. NoMacunlock.

Restricted-executor CoreDevice initialization timeout was CONTEXT-only: outside
restrictedcontext exactAir19384 verified promptly. Do not call Air unavailable
or infer Linuxcrash fromthaterror. Python SB statepoll during attach canblock;
futureobservers should waitactualnative stopEVENT beforecollectorimport. Source
warns, optionalcaller path remainshost-only. Preserve61permissionpending/auth/
game/save/main/otherworktrees. No STABLE_SUCCESS/scheduler/APIstatuschanges.

--- Earlier V3-only observations; NOT current detach status ---

# LIVE Run55: actual Air PC snapshot/resume; white UI unresolved

Read MD/EVIDENCE.run55 FIRST. Parente68a668; volumeUUID/origin/branch/remotes/
main/worktrees verified, initiallyclean. No other researcher/hostruntime active.
Actual Air60/PID19384/installationB55DD703-F281-4556-9A49-09550951953B still
current on last successful preflight; REVALIDATE before any next attachment.
Current142 guests; old wave1 updater42/DORMANT is NOT current shutdown.
Fresh physical white screen/nativeoverlay observed; no usableLibrary recovery.

NEW official Xcode LLDB device backend works despite older profiler21 failure.
Exact60 Mach-O UUID/profile/device/PID/URI gate, frame0 nativePC only,16 of149;
actualStop5 -> capture150ms -> Detach(False) success/state9. Collector-through-
detach158ms AFTER stopped; outercommand/statewait16.260s NOT exactpause duration.
No locals/arguments/objectpayload/expressions/targetwrites/restart. Actual60main
SHA3f1603b74ad6c041763123c67366391e85224e7835f66c55b155bfd23fd75350.
SamePID health3565->3574/90s afterdetach;142guests/footprint2103007800B. CPUdelta
115.726367s/90s (aggregate128.585%singlecore), notUIresponsiveness/FPS.

Offline app offset0xaf3f84 = gadget_scvtf_int_vec/math.S6019. Other14 PCs at
kernel0x70dc candidate __psynch_mutexwait+8; mainthread0xcd4 mach_msg2_trap+8.
Systemcache model/OS matches, but runtime systemUUID not captured. Singleinstant
sparsePCs cannot name guestowner/lockowner/rootcause. _pc=x28 sourcecomment is
NOT actualguestELFPC proof: gadget consumes translated parameterstream. No
arbitraryregister/CPUobject dumps or gadget-fix assumptions.

IMPORTANT async LLDB correction: device-select and attach canreturnStarted5 or
Connected2 beforeactualstop. Earlier prematurecollector trieddetach/error3,
keptdebuggeropen; afteractualSIGSTOP official processdetach --keep-stopped false
succeeded/state9 and health3518->3537 advanced. Its2ms NOTpause duration. Third
attempt waits5 beforeimport and9 beforequit; that V3 debugger fullyexited (V4 later pending above). NEVER
unconditionallyquit/kill ontimeout or issueprocesskill. Toolfinally resumes/
detaches onlymatchingPID; foreignPID preserved. Configpreflight remains external.

Final opt-in PCcollector +11 fakeSB hostcontrols pass. Optional atmost2threads/
3callerPC each is HOST-only (unwinder mayread return-address slots, no payload).
Attempted next freshprocess preflight FAILED CoreDevice code1 serviceinitialize
TIMEOUT. That was restricted CLI context; later authorizedCLI succeeded and V4 attempted
attach but is now pending cleanup as above. No reset/restart/inferredappcrash.
Private run55 has report/screen/health/transcript/hostcontrols; hashes inJSON.
No app/runtime/vendor/FEX/Valve/profile/auth/game/save/security/lock changes.

NEXT resolve V4 cleanup as above; no further optionalcaller test now. Keep current60 session; signed61 run52/signed61 unchanged,
NOTinstalled, specific61 choice stillpending (old60approval used already).
On explicit61 choice orauthoritative naturalend, revalidate andnormalLab-only
sameIDupgrade, preserveauth/games/saves/no uninstall/transfer. CapturefreshX11
windowstate+actualgoodLibrary/BPM/input, then targetedfix and genuineSteamPlay->
licensedMadeira game->qualifiedallruntime/display/storageteardown/return/repeats.
Bridge125NOTgame. Prior only-upgrade-can-add-evidence claim superseded byactual
LLDBpath. ExistinggoalAPIblocked unchanged; noSTABLE_SUCCESS/unload/cadencechange.
CLIonly; NEVERMacunlock/credential/Guard/trust automation. Pushsignedoffscoped
checkpointonlyexperiment duringAGENTShours. Fullobjective remains incomplete.

--- HISTORICAL; header supersedes older current-state claims ---

# LIVE Run54: exact watch ELF hostPASS; current60 live, specific61 choice needed

Read latest MD/EVIDENCE.run54 FIRST. Parent8233c3e branch/origin/remotes/main
2ac39be/worktrees/volumeUUID verified. No unrelated/FEX/Valve/vendor/app/auth/
game/save/security/lock changes. CLIonly. Fresh Air60/19384 installationUUID
B55DD703-F281-4556-9A49-09550951953B stillpresent; no input/stop/install. Last
physicalwhite isRun53, no fresh screenshot thisrun. Do NOT infer crash/end.

NEW real HOST control executes EXACT signed61 watch ELF SHA9fca248acfe0180079a157b7de152bc7a312127554d1d0114d3c5fb6767f9e60.
Newunauthedroot only, no Steam/VNC/device. 2rows30008msapart/36.465s hostwall:
ownwindowa hide/focusb accurately observed. Own guestchild24 intentionally
SIGTERM0 thenreaped1/status15; hostobserver56818terminal0/PID26723ended.
Expected synthetic control outcome, NOTCEFcrash orfullruntime/device teardown.
Default ownfixture optimizedARM64IR exactlyequivalent toHEAD(exceptfilename
metadata). Optional runner watch mode only; app/observer sourceunchanged.
Analyzer realstreamnewrow+time advance true, allsession/UI/game qualifiersfalse.
Private run54, signed61main+watchhashesstillunchanged, no rebuild/resign/install.

BOUNDARY AUDIT: same specific61 choice pending3goalturns (Run52asked after
signedartifactready; Run53/54noactualanswer). Latestrepeatgoal forbidsactive
restart, NOTconsent; original60upgradealreadydone. Independentpreparation now
complete atcomponent scopes. NextdecisiveAirtest needs current60end/61install;
more hostcontrols cannot substitute. Aftercheckpoint markthreadgoalblocked on
thisuser-onlyboundary. Never markcomplete/writeSTABLE_SUCCESS/unloadLaunchAgent
or change research cadence. Preserve app/root/artifacts; no repeatedquestions.

NEXT after actual specificupgradechoice orauthoritative sessionstate change:
revalidate exactcurrentPID/URI/profile/device, normal authorizedLab-onlysameID
upgrade/no uninstall/authtransfer. Collectfresh61 own complete state rows with
independentnative identity + physicalgoodLibrary/BPMvsblank, discriminate
mapping/focus/render. Then actualSteamPlay->licensedMadeira game->qualified
Linux/Wine/display/storage teardown->reliableSteamreturn/repeatedstability.
Bridge125NOTgame. Goalunchanged; no Mac-unlock/password/Guard/trust automation.
Pushsignedoffsource/redactedevidenceonlyexperimentallowedhours.

--- HISTORICAL; header supersedes earlier current-state claims ---

# LIVE Run53: Air60 stillwhite, signed61 unchanged; pending specific upgrade choice

Read latest MD/EVIDENCE.run53 FIRST. Parent4e7b105, branch/origin/remote/main
2ac39be/worktrees/volumeUUID verified; initiallyclean. No unrelated/vendor/
FEX/Valve/runtime/app/account/game/save/security/lock changes. CLIonly.
Fresh exactAir60/19384 installationUUIDB55DD703-F281-4556-9A49-09550951953B
process present; physical16:21EST screenwhite. No input/stop/restart/install.
Specific61 choice fromRun52 STILLpending. Repeatedgoal/no-restartinstruction
is NOT that approval. Do not ask repeatedquestions or infer elapsed consent.

Independent HOST artifact analyzer analyze-x11-state.py + testscript:32controls
PASS including4 existing realLinux/Xvfb receiptcases fromRun52. No newruntime
execution. Boundedcomplete numeric rows only, exactappendprefix/partialbyte/
cap/time advancement/error flags. Duplicates/clockstalls/failed samples notfresh.
Root-child rectangle/stack/focus metadata only; extra focuseddescendant has
UNKNOWN coordinateparent. Lost attrdefault0 notknownunmapped. No pixels/WM/
render/Steam qualification. Native-session-bound,cause,UI,game_return always
FALSE; must independently bind nativePID/build and physicalUI. Private run53.

SIGNED61 run52/signed61/Madeira.app stillUNCHANGED main+watchSHAverified.
No newbuild/sign/install. Prior full61 Xcode/finalMachO/resource/deepstrict/
matchingAir/app/cert/profiles valid; profileexpiryNov20. Do NOT overwrite or
resign while pending; interpreter needsnoJIT. Details and exacthashes Run52.

NEXT only after actual61 upgradechoice: revalidate current60 identity, normal
Lab-only stop/sameID upgrade preservingauth/games/saves, no uninstall/transfer.
Capturecompletefresh own /data/tmp/ideck-x11-state.jsonl before/after with exact
native-session and physical goodLibrary/BPMvsblank evidence. Useanalyzerwithout
claiming fromstale/unboundmetadata. Then narrow mapping/focus vs renderingfix,
realSteamPlay->licensedMadeiraGame->fullteardown/reliableSteamreturn. Bridge125
NOTgame; noSTABLE_SUCCESS/unload/complete. Commit-s/pushonlyexperiment during
allowedhours. Never main/forcepush/upstream messages. User-onlygate recorded;
continue independent useful work wherefeasible, not repeatedstatus-onlyturns.

--- HISTORICAL; header supersedes current-state claims below ---

# LIVE Run52: signed61 ready, active60 preserved; specific upgrade choice pending

Read latest MD/EVIDENCE.run52 FIRST. Sourceparent5720f81 Run51 pushed. Same
experiment branch/origin/main2ac39be preserved. Private artifacts run52.
Fresh exactAir current60/19384 UUIDB55DD703-F281-4556-9A49-09550951953B
STILLPRESENT. No input/stop/install. Last physicalwhite, metadataScreensaver
continues; no current browser-unresponsive message, old4events historical.
CLIonly,noMacunlock/auth/Guard/trust/security/Valve/FEX changes.

New --x11-window-state defaultOFF, signedbundle-copy/PID1-VFS/nooverwrite.
Oneguest <=120numericJSONLrecords/30sdelays/20sdeadline/stopfirsterror. Dedicated
/data/tmp/ideck-x11-state.jsonl survivesnativecap. Lastpartial/staleness and
non-atomic nature explicit; no title/property/pixel/input/WM/clientmutation.
HOST21 ASanUBSan protocol+watch,8realVFSinstaller modes,5actualcompilegates,
17negative+9eventnavigation regressionPASS. CurrentARM64LinuxRunner/Xvfb/Xlib
own-window4cases0/46.695shostwall underbuildIO, NOTdevice/performanceproof.
23iOSunits/currenthashes match. FULL61 Xcode72673terminal0, actualfinalparent
configure+nativeinitinstallcalls/linkedwatchcommand/ARM64ELFresources verified.

DISPOSABLESIGNED61: run52/signed61/Madeira.app. Sign20551terminal0,
validation95643terminal0; deepstrict/existingAir+IDs+cert+profiles/entitlements/
unchangedcode+resourcesPASS. ProfileexpiriesNov20. No profile/account/keychain
setting changed. Unsigned61original+live60/root untouched. WatchELFSHA
9fca248acfe0180079a157b7de152bc7a312127554d1d0114d3c5fb6767f9e60.
SignedexeSHAb96aa2ae2a9e2d6713f809ee9ea2178094d0c3b1379264c6879bbbf2277e8a90.
TextSHA81446f26cc7af400a5357b4442ce1c1a7b59be0c28a637fe7f5dc3a93718af0e.
NOTinstalled/Air-tested. No binarydistributionlicenseclearance.

USERQUESTIONPENDING after concrete signed61 ready: allow endCURRENT60+upgrade61
or preserve. Origin: user no-active-session-restart rule. Old60 upgrade consent
alreadycompleted, not61 approval. No elapsed-time consent. Revalidate reply/
actualidentity BEFORE normal Lab-only stop/install. SameID preserveauth/games/
saves, no uninstall/accounttransfer. Ordinary retainedlaunch, interpreter noJIT
required. Need fresh complete JSONLsamples + physicalgoodLibrary/BPMvsblank
viewability/focus before causalpatch, then actual licensedWindowsPlay/game/
fullteardown/reliableSteamreturn. Bridge125 NOTgame, noSTABLE_SUCCESS/unload.
Commit-s/pushonlyexperimentallowedhours; never main/forcepush/upstreammessages.

--- HISTORICAL; header supersedes old current-build claims ---

# LIVE Run51: Build60 actual Library/BPM/input, blank after screensaver; preserve

Read latest MD/EVIDENCE.run51 FIRST. Parentbb3ac02, UUID/origin/worktrees/main
verified. User explicitly approved ending CURRENT59 and upgrading60; DONE.
Actual sameID install/launch0, current60PID19384 installationUUID
B55DD703-F281-4556-9A49-09550951953B. Revalidate before actions, never stale59.
No uninstall/auth transfer/working-app or phone changes. CLIonly,noMacunlock.

Real desktopLibrary + BPMhome/menu + BPMall40/installed0 Library physically
confirmed. Saved auth restored, no credentials/Guard/EULA automation. Fivegrid
keys did not prove exact target; no activate/download. Sequence12/action7 means
native dispatch only. Screensaver visible16:41:59UTC; one pointer wake logs
WasHidden1at16:43:30, but content black. Oneback no menu. Later shared read-only
RFB and later physicalframe whiteblank; no causal/nativeMetal claim. Bothowned
observers terminal0, no input/pairing records. Owntransportsecret private.

CPU sampler cannot-find-pid21 is NOT crash: subsequent exactPID/UUID live and
health115 advances:140entries/2218465752bytes; captrue; bridge0/gamefalse.
Winegeneration0/UNKNOWN; legacyphase8 NOT stop. Preserve60; no samplerretry or
new device experiment. Host ps review could not complete due usage limit; NOT
executed, no unsafe determination/bypass/retry. Independent work continues.

Finalhealth1511/142entries/2093537680bytes, bridge0/nav12. Current webhelper
Screensaver lifecycle advances through20:41UTC despitewhite; ALL4 cumulative
unresponsive-kill lines historicalNov9/10/12, NOTcurrent60. No browserdeath or
renderinghealth claim. No deviceinput/restart during finalreads.

Independent new x11-window-state.c: fixed :99 read-only window/focus/geometry
metadata, no pixel/property/input/auth. HOST19 ASanUBSan protocol cases pass,
actual staticARM64ELF SHA850282bb7d1683de241b2892db81d84c1ed4b3e22ea3ef45f43d81300832e1d7.
Private run51/x11-state-v4. NOT bundled/Air-run, no new Xcode build. Actual HOST LinuxRunner+Xvfb+Xlib
control4casesPASS0/2.859s: map/unmap/remap/focus/destroy, negative geometry and
no-WM mask. Ownobserver87492terminal0. FreshunauthedCoWroot/privateartifacts;
no Steam/VNC/device write. Basic no-WM X11 semantics work; CEF-specific/pressure
and Air behavior unresolved. Current60/19384 revalidated15:36EST, stillwhite.
Quota reset passed and normal read-only checks worked; no bypass. Root
status/validity/race/cap/deadline explicit. Testscript test-x11-state.py.

NEXT discriminator: integrate the qualified read-only state ELF behind an
explicit Lab build gate, capture goodLibrary vs blank mapping/focus before
causal WM patch. Do not overwrite live60/root. No Android graphics copy/FEX/
Valve/security edits. Need genuine Windows download/toolPlay->qualifiedLinux
shutdown->nativeDocklegitimateauth/JIT/game->fullteardown/return. Bridge125
notgame; repeatedfullstability incomplete. NoSTABLE_SUCCESS/schedulerunload.
Rawrun51 private; scopedsource/redactedrecords only experiment permittedhours.

--- HISTORICAL; header supersedes old pending-user/current59 claims ---

# LIVE Run50: one approvedEscape sent, no UI exit; signed60 ready, userchoice pending

Read latest MD/EVIDENCE.run50 FIRST. Parentc47252c, volumeUUID/origin/branch/
worktrees/remotes verified, main2ac39be unchanged. Exactcurrent59/19056 URI UUID
CED6F4B3-5948-4663-A9BE-FFE0ED4677D9+receiptmatch. Preserve apps/auth/games/saves.

User replied“允许” to ONEEscape question. Exactlyone backnotificationposted0.
Physicalinitial+settledscreens STILLSteamScreensaver; NOTdelivery/UI success.
No repeat/alternate input.59logcapped, no new numericack onthisinstalledbuild;
admission/RFB/Steam stage unknown. Health1808/143guests/1629084072bytes/bridge0.
No termsacceptance, restart, upgrade or debugger. Do NOTclaimfrozenapp/rootcause.

NEW asyncchoicepending: user permits endCURRENTLab+upgrade60 OR preservesession
and personally lighttouchscreensaver. NOanswer yet; consumedEscape consent is
NOTthischoice. Keepcurrent59 untilactualreply; no repeatedbuttons/lockrequests.
CLIonly,noMacunlock/security/auth/Guard/trustautomation.

Independentfull60 nowDISPOSABLESIGNED: run50/signed60/Madeira.app. Existing59
main/helperprofiles exactAirUDID/app/cert/expiryNov20 verified; no newprofiles.
Signobserver23224terminal0,validation59116terminal0;deepstrict/entitlements/
unsigned-signedcodeidentityPASS. SignedSHA
3f1603b74ad6c041763123c67366391e85224e7835f66c55b155bfd23fd75350.
TextSHA23a336df6bc5e389b35b4f3d1ef19760dca6959ac8b189b0466b6901a46cd18f.
Codesign '-' output formatparse failed; read-only ':-' XMLfixed, notsignfailure.
Originalunsigned60andlive59untouched. NOTinstalled/devicevalidated. No public
binarylicenseclearance. Rawlogs/screens/profiles/privatepayloads outsideGit.

Afteractualchoice revalidate exactcurrentidentitybeforeend/install. Ownnormal
retainedCLI launchmode perpreviouslaunchreceipt, no credentials or accountcache
transfer. Verify numericnavigation ack/physicalUI, genuineinstall/Windowsdepot/
customtoolPlaycapture, then qualifiedLinuxshutdown/nativeDockauth/JIT/game and
fullteardown/return. Bridge125notgame, no stablecycle. FullgoalACTIVE; noSTABLE_
SUCCESS/unload/merge. Signed-offsource/redactedevidenceonlyexperimentallowedhours.

--- HISTORICAL states below; currentheader supersedes liveclaims ---

# LIVE Run49: actual59 Screensaver preserved; Escape approval pending; unsigned60 ready

Read MD/EVIDENCE.run49 FIRST. Parent3c839d0 branch/origin/worktrees/remotes verified;
main2ac39be unchanged. VolumeUUID580CADCD-33F5-4D78-9530-2287615873CA mounted.
Exact live59PID19056 URI UUIDCED6F4B3-5948-4663-A9BE-FFE0ED4677D9+receipt match.
No install/restart/debugger/deviceinput thisrun. CLIonly,noMacunlock/security/
auth/Guard/trust changes. Preserve account/games/saves/workingapps/allworktrees.

Realwebhelper proves Screensaver_uid2 created11:39:11/visible11:39:14. Changing
full-screen gameart is NOTgame. Health1577/143guests/1620482496bytes/bridge0;
legacyphase8 NOTstop. Longintervalhealth CPUavg2.282cores incl idle, not UI/
interaction/stability/game proof. ActualLibrary/BPM/navigation remainsRun48.

ONE Escape request rejected by auto-review (possiblependingEULA/manualtest).
NOTexecuted; no workaround/retry/alternateinput. Separate read-onlylogs passed.
Async specificapproval questionpending, prior RatatanEULA personalchoicealso
no reply. DO NOT acceptterms or sendEscape untilactualrequiredanswer. Continue
independentcode; preservepossibleuserlive59. No repeatedlock/unlock requests.

New ownLab Winebodyresult provenance: UNKNOWN vs normal-return vs longjmp,
fulluint32code, actualinitialpthreadonly/once/pergeneration, invalid/foreign/
duplicate refused. PrivatecopiedWineProcessBridgeonly; noordinary/FEX/vendor/
Valvechange. One small atomicnumericreceipt surviveslogcap with explicitfalse
allWineworkers/gameexit qualification. Initialjoin/result NOT fullteardown.
HOSTrealpthread/heldTLS/abnormal0xc0000005/knownnormal0/unknown/generation/
create+observerEAGAIN ASanUBSanPASS;3actualiOSunitsWerrorPASS;22runtimeunitsPASS.
Fullunsigned60 normalreviewbuild37034 TERMINAL0 afterdefault-sandbox65failure.
Finalactual2bodycalls+originalmain+guards+delegatewrite+packageverified; SHA
773445334c3fe7c4fd1340bb1879a5c48973e4892a2c909c7bd4b50f6ca4d0e1.
PRIVATE run49/hybrid60 andruntime60; NOT signed/installed/devicevalidated.
Do NOT upgrade current59 whileuser/inputchoicepending. Preserve currentapp.

Next permitteddeviceaction: awakenverifiedUI afterexplicitinputapproval, inspect
install/Windowsmanifest/PE and genuine customtoolselection/Playcapture, then
qualifiedLinuxshutdown/nativelegitimateauth/JIT/game. Bridge125 notgame; no
repeatedgame/return/fullstability. FullgoalACTIVE,noSTABLE_SUCCESS/unload.
Combinedbinarylicensegateunresolved; scopedsource/redactedevidencecommit/push
onlyexperimentduringallowedhours. Keeprawlogs/screens/binaries/profilesprivate.

--- HISTORICAL states below; header supersedes currentstateclaims ---

# LIVE Run48: actual Air Library/BPM/input; unexpected UI change, preserve user test

Read latest MD/EVIDENCE.run48 FIRST. Source checkpoint1db7fcb signed-off/pushed
experiment only, remote verified; main2ac39be unchanged. Current59PID19056 same
UUIDCED6F4B3-5948-4663-A9BE-FFE0ED4677D9; revalidate before mutation. NO new
install/restart/debugger this continuation. Preserve session/prefix/auth/games.

ACTUAL screenshots: Store ->Library list/artwork ->BigPicture home ->right
changes selected game ->Enter opens Ratatan details. Genuine LinuxSteam, no
fakeUI/credentials. Fresh compat_log registers ideck-madeira-lab+manifest+prefix.
Not physicaltouch/Bluetooth/repeatedstability/SteamPlay/game/return success.
BPM initialblack eventuallyrendered; no permanentfreeze/causalfix claim.

Official install dialog1.68GB/free4.46GB, shared /mnt/ideck/SteamLibrary chosen.
Ratatan online-service EULA was observed06:39; agent didNOT accept.06:44screen
changed to othergameartwork withNOagentinput. Usertextreplystillpending; cause/
manualactivityunknown. PRESERVE possibleliveusertest; no input/restart/upgrade
or assumedacceptance/gameproof. After freshuserchoice/state inspectrealWindows
manifest; choose realregisteredtool ifneeded and testactualPlaycapture. Bridge
still125, nativeDock/JIT/auth/worker/signal/storage/return gatesnotqualified.

Latesthealth163:59/19056,140guests,1602148728bytes, logcap4MiBreached. Retainedphase8
NOTstop.1029samples,maxsample2425035272bytes,11memorywarnings; nottruepeak/cause.
Private run47/screen59-* and logs; hashes EVIDENCE48, no rawpayloads inGit.

New ownLab numeric CLIack sequence/action inatomic health afterdispatch;cap
retained,no text/coordinates/accountdata/perkeyfilewrite. ActualhostASan/UBSan
8writers4001events/gates0/1/refusals/postcap and4iOSunitsWerrorpass. NOT full
linked/deployed, running59unchanged. Exact17negative/9pairedhandler regression
passeswithUI/RFBstubs. Keepcurrent usertest alive; noinstalljustforthispatch.
CLIonly,noMacunlock/lock/security/auth/trustautomation. FullgoalACTIVE,noSTABLE_
SUCCESS/unload/complete. Combinedbinarylicensegateunresolved,sourceonlypublish.

--- HISTORICAL states below; currentheader supersedes liveclaims ---

# LIVE Run47: actual59/19056 Linux startup+CLI registration; preserve session

Read latest MD/EVIDENCE.run47 FIRST. Parent/remoteexperimentbe0de64, main2ac39be
unchanged. Source43..47 DIRTY; permittedSaturday hours, scoped checkpoint due.
Verifiedvolume580CADCD-33F5-4D78-9530-2287615873CA. Allmain/worktrees/working
apps/accounts/games/saves preserved; CLIonly noMacunlock/auth/trust automation.

Original59 build62216 andsign5008 TERMINAL0. Startup markers actuallylinked,
deepstrict/profile/codeequality pass. Signed59SHA
533647a310420f5dbfb7d2cc18f32d5f910be511a80d1d4efbcc9f9b8d6cb7a7.
Same-ID install+normal-launch81782 TERMINAL0, actual59PID19056 new installedUUID
CED6F4B3-5948-4663-A9BE-FFE0ED4677D9. Do NOT reuse58/19052/19041/18911.

First actual59 native receipts kernel-19056-809681-609389000.log, healthseq21
phase8/92guests/~734MB. Legacyphase8 does NOT mean noLinux; retainedworldlive.
Withoutdebugger actual logs retained_argument1/cold0, scene_connect, frontend
selected, viewDidLoad, Metalready, CLIregister step andregistered1. Initial
physicalscreen X11root/cursor NOT SteamUI/login/Library/BPM. Observer20530
TERMINAL0. Preserve live59, no restart/reinstall/newbinary whiletestactive.
Next observe realauthenticated SteamUI; only then ONE bounded event + actual
ack + physicalscreenresponse. NoCLIevent posted yet. Physicaltouch/controller
still unqualified, host243coordinatepoints notdeviceproof.

58 nativeforeground stayedphase0/noregistration. Combinedterminate/start10004
notLinuxcrashproof. Ordinary19041 stillphase0; debugger didnotreturnstopped
startupvalues, later noSuchProcess, mightperturblifetime. AllLLDBsessionsclosed;
NO debuggerattach on59. Do notclaimmissingarguments/causalfix. New59 onlyfixed
route markers/readablemodeguard; modechecksunchanged. Unexpected19052guard
abortedfirstinstall, identitycheckedLab58; no matching newstartupreceipt and
screenHOME/oldNativeidle. Only exactpre-runtime19052 normallyterminated under
userpriorauthorization, then same-ID59install preservedcontainer. MacAllocator
untouched. Approvalusagefailedinitial46launchNOTexecuted, laternormalreview
resumedafterreset; no bypass.

Prior53actualsaved-loginStore/Friends observed, finalhealth142/144guests/2.245GB
andcappedlog, endreasonunknown. NOT repeatedLibrary/BPM/input/game/return proof.
OneWineinitialpthreadjoin observer NOT allWineworker/signal/storagequiescence;
no autoLinuxrestore, bridge125 notgame execution. Full goalACTIVE, no STABLE_
SUCCESS/unload/completion. Keep rawscreens/logs/Valve/profiles/privatepayloads
outsideGit; unresolvedcombinedbinarydistributiongate. Source-only/redacted
scoped signed-off checkpoint + push only thisexperiment, no mainmerge/forcepush.

--- HISTORICAL states below; currentheader supersedes live PID/build claims ---

# CURRENT Run47: signed59 startup trace; install/launch81782 NOT YET COLLECTED

Read latest MD/EVIDENCE.run47 FIRST. Parent/remoteexperimentbe0de64, main2ac39be
unchanged; volume580CADCD-33F5-4D78-9530-2287615873CA verified. Source43..47DIRTY,
Saturday local allows scoped signed-off checkpoint/push; review/check stilldue.

COMPLETED46 full58/59681, finalcallsite+signature+unchangedtext verified, same-ID
install58exit0. SignedSHA8d21ad7aa4a59b5e0970bad4f942ff1247cbf4ca8a78238fddf5af79af574b67.
Initial launch was NOT executed: automatic review usage limit, not unsafe verdict.
No bypass. After suggestedreset passed, normalreview resumed05:34EST.

Actual58/18911 native receipt, foregroundscene+timer but phase0/guest0/no CLI
registration/Winegeneration0. Blacknativeview, NOT Linuxfailure/UI proof.
Fresh-mode combinedcommand10004 terminated prior instance with no newreceipt;
ordinary afterverifiedabsence launched19041, stillphase0/noregistration.
Debugger never suppliedstopped startupvalues, later noSuchProcess; mightperturb
lifetime. NO debugger on next test. All LLDBsessions CLOSED; no password/rawargv
read. Do notattribute cause toprewarming/trust/Linux/assertions.

Unexpected same-name19052 aborted planned install, exactURI verified Lab58
6A88B111-AF15-4A48-93CD-1287040B1F1F (MacAllocator untouched). ScreenHOME,
no matching newreceipt (old19041phase0/guest0/Wine0); only exactpre-runtimeLab
19052 normallyterminated afteridentitycheck underexistinguserauthorization.

New59 only fixed stage markers+readable missing-mode label, NO guard relaxation.
Main retained_argument bool/cold_selection; scene route; frontend entry/Metal
beforeafter/CLIregistration. No rawargv/account/authlogs. Actual mainiOScold0/1
Werror+22frontendunits pass. Full59/62216 TERMINAL0; final actualstartupcalls
verified. Disposable signing5008 TERMINAL0/deepstrict/profiles/codeequalityPASS.
Signed59SHA533647a310420f5dbfb7d2cc18f32d5f910be511a80d1d4efbcc9f9b8d6cb7a7.
Private run47/hybrid59+signed59; existingAirprofilesexpireNov20, no newprofile/
security/account/keychain changes. Samecom.kuschqin.ideck.freshtest, no datareset.

CURRENT install+normal-launch observer81782: endedknownidle19052, installation
started; result NOT YET COLLECTED. Poll SAME81782/read install59-final-observer/
launch59-final-observer. NO reinstall/restart or duplicate experiment. Once OS
launch succeeds verify actualfresh59PID/receipt/stage markers+screen, no debugger.
If unexpected liveuser session preserveit. Identity ALWAYS path+PID, sameMadeira
name is insufficient. No Macunlock request or credential/Guard/trust automation.

53 historical genuineStore/Friends/savedlogin valid, not repeatedLibrary/BPM/
input/game/return/stability proof. NoCLI events ever posted to58 because listener
notregistered. InitialWinejoin notfullworker/signal/storage teardown, bridge125.
Full goalACTIVE, no STABLE_SUCCESS/unload/complete. Publishonlysource/redacted
receipts, allrawimages/logs/Valve/profiles/private payloads outsideGit. Keepmain/
allotherworktrees/apps/accounts/games/saves; no FEX/Valve edits or upstreammsgs.

--- HISTORICAL states below; currentheader supersedes livebuild/PID claims ---

# CURRENT Run46: idle newer53/18539;58 BUILD ACTIVE59681; real Store seen45

Read latest MD/EVIDENCE.run46 FIRST. Parent/remote experimentbe0de64, main2ac39be
unchanged; volume580CADCD-33F5-4D78-9530-2287615873CA verified. Source changes
43..46 DIRTY, now Saturday local allows commit/push after actual scoped review.

DO NOT reuse old18355. It genuinely rendered saved-login Store+Friends on Air,
not Library/BPM/input/game success. Final health142 still144guests/~2.245GB;
append log capped4MiB, no end reason. Logged max~2293.65MiB/1127samples;4memory
warnings. Current actual debugger list contains NEW53PID18539 same installed
UUID AEE12339-C654-431C-AAFE-1863B8240CB6. ScreenHOME, nativehealthphase0/guest0/
sequence1/~5MB. New process cause unknown. Preserve/revalidate before actions.
No new install/restart this run yet. Old manual Library question no reply; no
input success assumed. Account preserved, no credential/Guard automation.

Source adds OFF-by-default --cli-input-controls (9 fixed notifications, existing
RFB, no text) and tools/post-lab-navigation.py. Host actual handler17negative/
9paired/throttle ASan/UBSan pass,22iOS units compile. No53listener, do NOT send
notifications to53 or call transport success inputproof. Pinned Metal fullquad
fillsdrawable but old touch usedaspectfit: actual baselinehostAirLibraryY6
expected46. Own guestRect nowbounds+finitecheck; exact methods243points+negative
ASan/UBSan pass. No vendor/production change. Physical touch still unqualified.

Full57 original34128 TERMINAL0/package app+helperIDs pass, UNSIGNED/UNINSTALLED,
SUPERSEDED by newly reproduced touch offset. Never deploy57. New current full58
59681 ACTIVE (snapshot copies may precede prepare receipt); runtime private
run46/cli-input-touch-ios22units pass. Poll SAME59681/read build-result/log,
never rebuild on observer timeout. Once terminal success verify final linked
notifyregistration, sender, touchbounds and package identities before signing.
56/55/54 also completed private only;53 currently installed.

Existing Air main/helperfreshtest profiles expireNov20 match samecertificate;
common identity verified available in existing login keychain. No new profiles/
account/security/entitlement operation. Follow manual-resign skill disposable
copy; source --lab-bundle-identifier accepts only .linuxlab or knownfreshtest,
final app+helperexpectedIDs checked. Revalidate nativecurrentidle before user-
authorized oldLab-only terminate/upgrade; preserveallaccounts/games/saves.
No phone/main/MacAllocator edits. CLIonly NEVER askMacunlock or autoauth/trust.

Next actual Library/BPM/control on58, captured SteamPlay->native authorizedDock
game->proper full cleanup/return/repeatedstability. One Wineinitialpthreadjoin
observer NOT allWineworker/signal/storage readiness, no autoLinuxrestore.
Bridge125, goal ACTIVE, no STABLE_SUCCESS/unload/completion. Raw images/logs/
ValveELF/profiles/private roots NEVER Git, unresolved binarylicensing gate.

--- HISTORICAL headers below; current header supersedes live PID/build claims ---

# LIVE Run45: actual53 Steam update on Air18355; old trust gate superseded

Read latest MD/EVIDENCE.run45 FIRST. Preserve CURRENT actual53PID18355,
installedUUID AEE12339-C654-431C-AAFE-1863B8240CB6; revalidate before actions.
New actual native receipt53/18355 kernel-18355-770279-621974000.log. DO NOT
restart/reinstall/upgrade56 or alter active prefix while this test runs.

Previous18113 CoreDevice record contradicted Instruments/actual LLDB process
lookup. CLI screen read showed home, then normal foreground black launch shell;
no current OS prompt. Persistent official debugger reported no such process and
real list noLab; closed own debugger. User already authorized ending oldLab.
ONE terminate-existing Lab-only restart succeeded new18355, same53/container.
No install/trust/profile/credentials/Guard/security/lock/FEX/Valve action. CLIonly.
Old pending trust/system-prompt assumption superseded by actual successful start.

Fresh physical screen genuine Steam extracting; new actual bootstrap log
stable_linuxarm64 manifest1792618285 update00:21:36, complete00:24:41UTC,
verify00:24:42; steamrtarm64/steam -nobigpicture -cef-disable-gpu. LaterX11cursor
NOT Library/login/BPMsuccess. Five40s actual numeric samples sequence14..18,
footprint324..939MiB, ~1.75nativeCPUcores; not true peak or stability proof.
Bounded observer56011 TERMINAL0. Current post-update health/native/screen
observer90435 was launched; re-poll same handle/read actual artifacts. No new
experiment until current actual status read. Private run45 holds raw screenshots/
logs, NEVER Git. Next user credentials/Guard only if genuine login visible.

Prior unsigned56 actual full/final link PASS (34110 terminal0) and55/54 completed
local only, do not rebuild. Source parentbe0de64; remoteexperimentbe0de64/main
2ac39be last verified. Run43+44 code+45evidence DIRTY outsideFriday22-08, preserve.
Native request/entry and initial pthread join observer implemented but no actual
licensed game handoff/return. One initial join NEVER all Wine workers/signals/
storage readiness; no automatic Linux restore or fake bridge result125success.
Full genuine Library/BPM/input + licensed game/return repeatedly stable goal
ACTIVE, no STABLE_SUCCESS/unload/complete. Main/allotherworktrees/apps/accounts/
games/saves preserved; no Macunlock request or auth/trust automation.

--- HISTORICAL states below; current header supersedes old gate/live PID claims ---

# CURRENT Run44: full56 initial Wine pthread observation; NO device/game success

Read latest MD/EVIDENCE.run44 FIRST. Isolated experiment HEAD/remotebe0de64,
main2ac39be unchanged; volume580CADCD-33F5-4D78-9530-2287615873CA verified.
All Run43+44 code/tests/docs DIRTY UNCOMMITTED/UNPUSHED outsideFriday22-08.
Preserve all source and main/worktrees/installations/accounts/games/saves.

Exact Air read-only current53PID18113 pathUUID AEE12339-C654-431C-AAFE-1863B8240CB6;
last-native receipt STILL52PID17126. No new53start/Steam/crash/trust/lock proof.
User OS-prompt reply PENDING. No launch/kill/install/sign/credential/security
operation this turn; don't repeat gate request or retry refusal. NEVER ask
Mac unlock. Revalidate identity/session before any future mutation.

Original full56 observer34110 TERMINAL0, no wait/rebuild. FinalSHA
2a24d1dbaf8fe31491756e5a0c53a7fa1343ac7088c6fd85677cd35b617938a4.
Private run44/hybrid56 final-initial-join-evidence + bounded disassembly:
actual Wine start calls early-idle+join-observer create; no initial detach;
actual health snapshot and native setup factory calls. Package/platform pass.
56 UNSIGNED/UNINSTALLED;55/54 also completed local only,53 installed unchanged.
Earlier file-name search20616 and remote/check93277 also completed, no live jobs.

DefaultOFF --observe-wine-initial-join requires --madeira-setup. Only disposable
WineProcessBridge initial create/detach adapted; original entry/attributes same.
Observer joins actual initial pthread including TLS; early refusal before prefix/
socket mutation. Failed observer creation preserves real started thread and
records ambiguity. Numeric health all_Wine_workers_qualified=0. Actual host held
TLS-destructor + create/observer EAGAIN + nextgeneration controls ASan/UBSan pass.
Current native source supports further starts subject to checks/optional once
flag; old unconditional single-session characterization superseded. Still NO
full Wine child/worker/signal/global/storage cleanup proof, no automatic Linux
restore. Initial join NEVER game-return permission.

Next physical experiment remains already installed53 Library/input/CoW memory
once user gives fresh official OS-prompt result. Next actual hybrid launch uses
normal native user sign-in/JIT/Valve Dock authorization; no credential transfer
or directEXE. Need measured remaining Wine shutdown and real game->return loop.
Bridge diagnostic125, stable goal ACTIVE; no STABLE_SUCCESS/unload/complete.
Continue meaningful independent work at user-only boundary, preserve earlier
request/option/native entry/Metal/backend drain safeguards. No FEX/Valve edits.

--- HISTORICAL earlier results; current header supersedes state/phase claims ---

# CURRENT Run43: full55 complete; native setup entry HOST/link qualified only

READ current MD/EVIDENCE.run43 FIRST. HEAD+remote experiment be0de64e1e3ce9a2db41b9150418c675000f07e0;
main remote2ac39be unchanged. Volume580CADCD-33F5-4D78-9530-2287615873CA verified.
All Run43 source/tests/docs DIRTY UNCOMMITTED/UNPUSHED outside Friday22-08.
Do not reset, restart builds, re-wait completed handles or overwrite source.

Completed full54 original51811 AND full55 original80444 terminal0. No active
build observer. Final55SHA ed5700c94f946bff145e72ed7f0c95c1dc460c8b499469e5ed237fd5d17ea6f5.
Full Swift/UI source typecheck+link/package/platformIOS pass; final disassembly
verifies native factory/pending-sequence/callback calls.55 unsigned/uninstalled.

DefaultOFF --native-setup-transition requires stage/capture/Dockstorage/Metal
drain and private full --madeira-setup. Actual normal0/DORMANT captured request
stages one native slot; explicit button checks current state/counts0/drain/
window/sequence, disables Linux restart and presents existing native setup.
Native user login/JIT/Play unchanged. Private Linux-arg auto-start excluded;
ordinary source untouched. Delegate bounded16/readiness callback route wired.
Exact method18negative/single/duplicate HOST controls + callbacks ASan/UBSan,
actual C->Swift model/option/sequence regression and22iOS units pass. Host UI/
runtime services stubbed; no real UI/auth/JIT/game/return proof. Receipts private
run43/native-setup-ios-v3,hybrid55,native-entry-controls,native-callback-reproducible.

Installed53UUID AEE12339-C654-431C-AAFE-1863B8240CB6 untouched; last read-only
currentPID18113, native receipt STILL52PID17126 (do NOT reuse PIDs blindly).
Pre-Linux system refusal not a Linux crash. User manual-open/system-prompt reply
PENDING; no new install/launch/kill/trust/security/lock/auth action or repeated
request. CLIonly, NEVER request Mac unlock. First actual device discriminator
remains53 genuine Library/input/CoW memory once OS permits. Check fresh reply/
identity before any action; don't interrupt unknown active user session.

Next actual hybrid handoff must qualify measured Linux/backend/viewer/storage
ownership and native supported licensed Dock launch. No directEXE or token
conversion. Initial Wine pthread detached, wineserverstop joins server only;
DO NOT auto-restore Linux from game-exit/running flags. Clean return remains
unimplemented/unverified; bridge diagnostic125, repeated stability incomplete.
No STABLE_SUCCESS/unload/goalcomplete. Preserve full goal, all installations/
accounts/games/saves/main/vendor source. Private combined binary not distributable.

--- HISTORICAL notes below; current header supersedes completed/live/phase claims ---

# LIVE full54 integration build51811; do NOT repeat or install at pending53gate

One private unsigned54 local compile job ACTIVE, source snapshot complete.
run43/hybrid54/prepare-evidence includes real Swiftrequest/slot, C headers and
actual private native ContentView option hook.22stage-ios units already PASS.
Xcode resource packaging, no errors observed yet. Poll SAME51811/read actual
build-result+xcode.log; timeout not terminal. If passes verify final exported
receiver/realcontroller call and native launchOption method/package. No signed/
installed54 or actual UI/game proof. Installed53/userOSprompt remains untouched.

Return path source recheck initial Wine pthread detached, server stop joins
server only; not all Wine worker/global teardown proof. No automatic Linux
restore from game-exit flags. Full goal ACTIVE, game/return/stability incomplete.
Source Run43 DIRTY UNCOMMITTED/UNPUSHED outside Friday22-08; preserve changes.
No main/FEX/Valve/account/trust/lock/security edits. Next actual53device test
requires user officialOSprompt resolution; don't retry system refusal.

# UPDATE Run43: private native Dock option hook implemented, actual game NOT run

All Run43 edits UNCOMMITTED/UNPUSHED outside weekday22-08 (Friday18:29+).
HEAD/remote be0de64 main2ac39be unchanged. Preserve dirty source. New exact
private ContentView.startDock option block calls LabDockPending.launchOption:
no capture keeps ordinarychosen/default untouched; captured request requires
real manifest/model+native product options, errors BEFORE prepareDock/authfile.
All original login/JIT/cloud/session/installers/ValveLaunchApp downstream source
preserved; no directEXE route. HOST dispatch fallback19/realindex11/3negative
cases and existing CABI/concurrency15/7/49 pass. Actual adaptedFULLContentView
parsed only (not typechecked); new Swift method+Cmapper iOSdylib linked, export
verified. No54fullbuild/install or automatic native UI transition yet.

Read-only Air current18113 installed53UUID AEE12339-C654-431C-AAFE-1863B8240CB6;
last-native-log STILL52PID17126. No fresh53start/Steam proof; no crash/lock/trust
inference. No start/stop/install/security action. User OS prompt still pending,
preserve current instance. Once permitted qualify installed53 Library/input/
memory first. Next native UI/game handoff+runtime/storage ownership and Wine
exit/Steamrestore still need implementation+deviceproof. Bridge125, no stable
marker/unload/goalcomplete. See latestMD/EVIDENCE.run43 for receipts/hashes.

# UPDATE Run43: real capturedRequest->Swift metadata slot wired, defaultOFF

ALL Run43source UNCOMMITTED/UNPUSHED, Friday18:23+ outside22-08; HEADbe0de64/
main2ac39be. Preserve11scoped dirtyfiles. No53device retry/prompt reply yet.
New --stage-dock-request needs capture/Dockstorage/Metaldrain and private
full --madeira-setup. Actual UIKit owner after normal0/DORMANT+prefixbound
calls public CABI receiver, stages owned request in one native Swift slot.
No Wine or original pending-capture consumption. Duplicate/stale/busy/discard
and8writers accept1 HOST via actual C->Swift ABI, prior15/7/49 controls pass.
22iOS units compile; actualcontrollerreference and independent iOS linked
publicexport verified. First INTERNAL cdecl stripped, made PUBLIC+reverified.
No new full54 final app link/deploy, licensed game/return still unimplemented.

Next user53officialOSprompt -> installed53 actualLibrary/input/memory.
Independent nextcoordinator uses stagedrequest realmanifest+Valveoption then
normal native sign-in/JIT/Dock LaunchApp, after measured storage/runtime
ownership. No directEXE or metadata-as-license. Bridge125; no STABLE_SUCCESS/
unload/goalcomplete. CLIonly, no Macunlock/security/auth/Guard/FEX/Valve edits.

# UPDATE Run43: real8216byteIPC->Cmapper->ownedSwiftrequest->Dock model verified

Run43 ALL edits still UNCOMMITTED/UNPUSHED outside weekday22-08 (Friday18:19+);
HEAD/remote be0de64/main2ac39be unchanged. Preserve7scoped dirty files.
New LabDockRequest uses actual C validator/map, aligned immutable request copy
then Swift strings/argv; no borrowed guest pointers/raw logs. HOST valid frame
plus3malformed/mutation isolation+prior15/7/49controls PASS. C/Swift UBSan.
Actual iOS Swift+C mapper dylib links, unresolvedmapper absent; corrected
inheritedmacOSsysroot warning with explicit iphoneos/SDKROOT/syslibroot, vtool
IOS/min17/sdk27 checked. No full new app/device runtime test. Future PRIVATE
--madeira-setup includes adapter and C headers in copied bridging header ONLY.
Installed53 untouched; userOSprompt still PENDING, no install/launch/trust retry.

NEXT once user resolves official Air gate test53 actualLibrary/input/memory.
Independent next coordinator dispatch must retain existing Dock sign-in/JIT/
ValveLaunchApp and true Linux/Wine storage/runtime handoff; no directEXE or
metadata-as-license. Bridge125 remains; game/return/stability incomplete.
No STABLE_SUCCESS/unload/completion. Read latest MD/EVIDENCE.run43 first.

# UPDATE Run43: install+Valve launch-option matcher qualified, source UNCOMMITTED

Run43 dirty source NOT pushed: Friday18:15+ outside22-08. Remote/HEADbe0de64,
main2ac39be verified. Preserve all6 scoped files/edits, no reset or mainmerge.
LabDockSelection now resolves exactly one real config.launch key with same
AppID/path/cwd/Windows-style argv. Actual production option parse tested: sparse
index7 selected,7 contradictory sets rejected,49 argument quoting roundtrips
pass; existing15install-record negatives pass. iOSARM64 symbol/object PASS.
No fallback0/arrayoffset/directEXE, license inference or actual dispatch.
Initial own Swift precondition-throw test error fixed; no product regression.

Air53 system-prompt question STILL PENDING, no new device action. Keep53
installed and its saved state; no rebuild54/launch retry/trust/lock/credential
automation. Once user resolves official OS gate, test53 actual Library/input/
memory. Independently next integrate typed capture to real Dock coordinator
with legitimate native sign-in/Valve LaunchApp and measured Linux/Wine writer/
lifecycle handoff. Full game/return/stability incomplete; bridge125 remains.
No STABLE_SUCCESS/unload/goal complete. Read EVIDENCE.run43/latestMD first.

# CURRENT Run43:53OS prompt pending; native Dock selection component qualified

Source parent be0de64 pushed/readback, isolated branch. User question about
Air53 manual-open/system prompt still PENDING, no approval inferred. No new
device launch/install/security/trust/lock/account action. Keep installed53
unchanged; future CoW-device result still unverified.

Independent source LabDockSelection.swift matches captured AppID/install to
exactly one real installed shared-library DockGame and preserves argv/working/
exe/customExecutables. HOST actual production parser/model+15 contradictions
PASS; iOSARM64 object/symbol PASS, full app link not done. Own harness duplicate
method extraction fixed. Only future explicit private cold Lab source package
includes it; production unchanged. No actual dispatch/game/auth/runtime/lease
permission; bridge125. Extra argv still needs real Valve launch-option matching.

NEXT read fresh Air OS prompt; once allowed test already installed53 Library/
input/memory. Future coordinator MUST use ContentView.startDock normal native
sign-in/Valve LaunchApp rather than direct EXE, and qualify Linux/Wine ownership
and return. No new54 build/install until53 device outcome. Current changes
pending signed-off allowed-window checkpoint. No stable marker/unload/complete.

--- Earlier history; above supersedes outdated source/phase notes ---

# CURRENT Run42:53 installed; OS launch refused pre-Linux; user prompt pending

Original sign70342 terminal0, full/deep/mainhelper/package pass. SignedSHA
02d583e1b51c6629b7b475d8a5ba1d82777cf49eb1e79a90dd44139baa40be88.
Idle17126 revalidated phase0/guest0, ordinary SIGTERM+absence then samecontainer
install53exit0; appsversion53 confirmed. UUID AEE12339-C654-431C-AAFE-1863B8240CB6.
NO actual53 Linux/Steam execution: one launch CoreDevice10002/FBS Security3
refused for generic signature/entitlement/profiletrust reason. Local actual
signer/profile/Air/expiry/gettask/appID/team audit passes. Sole trust cause NOT
proven. User asked to manually open Lab on Air, report actual prompt and do
any official developer trust/verification themselves; question PENDING. Don't
repeat installs/launches/refusal/Macunlock asks or bypass security/locks/auth.

Independent HOST actual ARM64 ELF20checks PASS on combined lazy/fork/group
stack (cow-arm64-guest-v2). Initial harness lacked private log initialization
and correctly refused idle-5 before guest; corrected runner starts own sink.
11native CoW/concurrency/rollback controls and7log/16ELF regressions also pass;
NOT device UI/memory/stability proof. Source c24ac82 pushed. New runner/docs
pending scoped signed-off checkpoint. Full goal ACTIVE, bridge125, licensed
Madeira game/return unimplemented. No stable marker/unload/completion.

Next read fresh user reply and actual Air state. Once OS allows execution,
one controlled installed53 same-prefix run to Library/input/memory metrics.
No old profile gate (current main/helper valid Nov20, old47 expired irrelevant).

--- Earlier history; above supersedes old signing/process/build state ---

# SIGNATURE WAIT VERIFIED: original70342, actual codesign13616 MAIN53

Do not repeat/restart signing. Source b100272 pushed/readback. Extra HOST
four-concurrent-writer control passes;11cases now pass, helper/runtime53
unchanged. New tests/evidence pending commit. Signer13616 exact target is
run42/hybrid53-air-sign/Madeira.app; another unrelated codesign rollback153
exists and is untouched. This is verified ongoing signing, not a new
credential/lock gate. No device upgrade/53UI proof yet.

# UPDATE Run42: full53+final Mach-O PASS; signature live70342, not installed

Actual helper/caller/error branch/invalidate/release inspected; HOST injection
absent. Package resources pass. Build66631 completed0, do NOT rerun. Signature
70342 uses already-existing current Xcode profiles matchingAir/Lab/helper/cert,
expire Nov20 04:42:34/36Z. Old embedded47 expired but not current gate. No
account/security/profile changes. Re-poll70342 then revalidate current17126
identity/health before upgrade. No actual53 device benefit/test yet.

# CURRENT Run42: HOST CoW grouping10pass, full53 live build observer66631

Read latest MD/EVIDENCE.run42 FIRST. Parent checkpoint e1a6005 pushed/readback.
New defaultOFF --cow-native-group qualifies compatible PRIVATE ANON same-backed
flags/offsets inside native-page group only; original file/shared/ptrace paths
unchanged. HOST64writes16backings256KiBrounded vs baseline64backings1MiB.
10controls memory-unitASan/UBSan incl both-side writes, partialunmap, boundaries,
filemetadata fallback and injectedfailrollback PASS. Existing7log/16ELF pass;
22iOS compile. No device benefit/RSS/exactregionlimit/solecause claim.

Actual full unsigned53 building private run42/hybrid53, live exec session66631.
Re-poll same handle/read build-result+xcode.log; DON'T restart due timeout.
Not signed/installed/final artifact verified yet. Profile main expires
2026-11-13T04:43:44Z, helper+2sec; revalidate before every signing/use.

Air fresh current17126 same52 installedpath, own native receipt now exists,
healthphase0/sequence1/guest0. No action taken, preserve/revalidate before any
upgrade. Actual52test17010 died RFB NSAllocateMemoryPages/NSData abort after
native mmapENOMEM; NOT50 forkNULL. No stableUI/game/return; bridge125.

CLIonly/no Macunlock/security/auth/Guard/trust/FEX/Valve/vendor/Codex edits.
Main2ac39be unchanged. Run42 source pending scoped signed-off allowed-window
checkpoint; no STABLE_SUCCESS/unload/completion. Finish full53/final marker
then actual Air discriminator when signing/connectivity permit.

--- Earlier history; above supersedes stale build/process fields ---

# CURRENT Run41: actual52 RFB allocation abort; qualify CoW granularity next

52 full build/final linked branch inspection/deep matchingAir sign/install and
actual17010 updater verified. Later exact52 crash SIGABRT NSAllocateMemoryPages
->NSData->LRRFBClient update; NOT50 fork NULL store. Repeated native file mmap
ENOMEM persists. No capacity/stableUI/game/return proof. Exact receipts/hashes
in EVIDENCE.run41.actual52. Native historical sequence54/phase8 is NOTlive state.
New unexpected17126 same installed52 path exists, Air Home. Preserve/revalidate
identity/current receipt before any stop/upgrade; no blind restart.

New HOST actual pinned CoW measurement:64 adjacent4KiB writes ->64backings;
16KiB host rounding yields1MiB for256KiBguest (ratio4). Parent/child bytes and
accounting PASS. test-cow-backing.py + private cow-backing-reproducible. Not
RSS/exactVMregions/solecause proof. NEXT qualify privateCoW compatible-native
page grouping and rollback on HOST before iOS runtime changes. No grouping
patch yet. PureLinux51 parked/neverinstalled. Fork52 avoids tested NULL crash
onHOST25 but device failure-path execution not proven.

Keep full hybrid objective active, bridge125/game/return incomplete. CLI ONLY,
no Macunlock/security/credentials/Guard/trust/FEX/Valve/vendor/Codex changes.
Profiles expire2026-11-13T04:43:44Z main/helper+2sec, check fresh everyuse.
Do not bypass or claim signature refusal is Linux crash. User oldLab upgrade
consent resolved; preserve all unrelated work/apps/accounts/games/saves.
Main2ac39be unchanged; scope Run40+41 source pending reviewed signed-off
checkpoint in current weekday22-08 window. No STABLE_SUCCESS/unload/completion.

--- Historical details; above supersedes old process/build state ---

# CURRENT Run41: actual50 SIGSEGV in fork PTE copy; host fix qualified,52 building

Read latest MD/EVIDENCE.run41 FIRST. Actual50PID16772 CRASHED, exact device
SIGSEGV/KERN_INVALID_ADDRESS0 pt_copy_on_write+232 -> mm_copy -> clone. UUID
and final disassembly match NULL child PTE store. NOT47 RFB NSData abort.
Final trace18mapping failures/max sampled67,702regions; root native pressure
cause/region limit unproved. Numeric futex diagnostics observed, not cause proof.

Unexpected16901 same installed50 executable exists; last-native-log copied now
STILL dead16772. Inspect receipt/scene/state BEFORE stopping/upgrading. Never
blindly target stale PIDs. User permits old Lab termination/upgrades; preserve
unexpected actual user tests, all auth/root/game/save/apps/production/phone.

New defaultOFF --fork-map-failure: checked fork-only tables, allocation before
ref transfer, partial anonymous accounting, reservation errors -> mm_copy cleanup
-> clone ENOMEM. HOST exact baseline memory.c722 fault reproduced;25 fixed
actual kernel copy/clone controls ASan/UBSan PASS. Private fork-map-control-v4.
No iOS failure injection, cap/clock/watchdog/FEX/Valve/vendor changes. Other
unchecked engine/ordinary-map allocations remain. Full52 not yet built/installed;
fork-ios components building. Pure Linux51 PARKED, never installed.

CLI ONLY; no Mac unlock/security/credential/Guard/trust/Codex changes/subagents.
BranchHEAD/remote b12d781, main2ac39be untouched. All scoped Run40+41 DIRTY
UNCOMMITTED/UNPUSHED outside weekdays22-08. Existing profile main expires
2026-11-13T04:43:44Z, recheck before signing/use. Bridge125; licensed Madeira
game/return/stable loop unimplemented. No STABLE_SUCCESS/unload/goal complete.

--- Earlier history below; above supersedes stale active process state ---

# LIVE Run41: actual50 PID16772 running, preserve active Library navigation test

Read latest MD/EVIDENCE.run41 FIRST.50 full Xcode/finalscene+resources/futex
marker/deep matching Air signing PASS. Actual same-container install50 exit0,
app list50. Signed MachO a474144def1982630d980407d1ab663b43d1b8828a8fff61c76a42c43034cad6.
Unexpected postinstall16757 at Home had stale49 receipt (NOT current health);
first guard refused BEFORE launching. Own source Linux starts only after
didFinish/scene. Controlled fresh --terminate-existing -> actual50 PID16772,
new current native receipt, real updater screenshot. Prewarm hypothesis only.

Current16772 native file kernel-16772-664772-554414000.log, session auto42->wave2
RUNNING. Actual real Steam Store/chrome rendered after initial black. One Library
click opens white menu; Library first-row follow-up observer underway/recent:
read private run41/rfb50-library-home-click before/after. Do NOT restart/install
over this live test or infer UI success from ACK/PID. Current bounded log had no
MMAP_FAILURE/signal5 yet. Numeric futex metadata really appears; decode actual
hung renderer thread only after failure, no arbitrary memory dereference.

Separate PRIVATE Linux-only CONTROL51 prepared, not signed/installed, same
qualified kernel/engine/frontend/archive hashes as50, no Windows runtime linked.
Purpose only to isolate combined-link/initializer side effects IF50 fails. It
is NOT a replacement architecture/game bridge success. Generator
build-linux-frontend-control.py; actual symbols/bytes inspected. First link missed
CoreGraphics, corrected v2 passes. No runtime changes to make it link.
Do not install this control over a recovered or active user50 session.

49 prior renderer267/272 CrashHungProcess FATAL captured, not original ENOMEM.
Its21min final health still guest165, no usableUI; owned failed49 ended SIGTERM
(no forced kill), absence verified before50. Known file-map failure leak patched
defaultOFF and provenhost; no claim original capacity solved. No clock/budget/
watchdog/FEX/Valve/vendor/security/Codex changes. CLI only, no Mac unlock asks,
credentials/Guard/trust automation or subagents. Main2ac39be unchanged, source
dirty UNCOMMITTED/UNPUSHED outside weekday22-08 (HEAD/remote b12d781).
Profiles expire2026-11-13T04:43:44Z; recheck at sign/use. Shared auth/root/games
preserved, bridge125, actual licensed Madeira game/return/stability unqualified.
No STABLE_SUCCESS/scheduler unload/goal completion. Full objective ACTIVE.

--- Earlier details/history below; above supersedes stale live state ---

# LIVE Run41: actual49 PID16532, automatic update->retained wave2 verified; renderer hung

Read latest MD/EVIDENCE.run41 FIRST. 49 actual signed/installed same .freshtest
container; PID16532 (REVALIDATE) active. Official updater42 completed, real
backend/RFB/Metal drains then ONE automatic restart -> RUNNING wave2 SAMEPID.
DO NOT restart/install over it blindly. No root reimport/auth transfer.

Wave2 partial desktop chrome -> black X11 cursor, not usable Library/BPM. Actual
renderer267/thread272 emits Chromium126 child_thread_impl.cc351 CrashHungProcess
Crashing because hung -> wait5; public exact source fetched. Main267 blocked
futex98 with small/unchanged cycles. Bounded current log MMAP_FAILURE count0,
not proof original memory cause fixed. Pretrap footprint2313361424/available
692905968/regions52593. Repeated official update version1792618285 installed0
also observed47, not proven cause; pinned DroidDeck installer/session inspected,
no Android/sandbox/repair copied. No watchdog/assertion suppression or blindretry.

DefaultOFF --file-map-cleanup proven host baseline3 failed-transfer leaks/fixed3
releases+3 successful transfers; actual full host copied backend7 logging+16ELF
regressions pass.22iOS/full49/finalmarkers/deep signing passed, narrow scope.
New own task snapshot blocked-futex numeric metadata source added (op/expected/
bitset/timed/caller addresses only, no memory read); existing controls running.
Next finish actual-futex host fixture then build50 diagnostic WITHOUT altering
wait/wake/clocks/budget/watchdog. Don't claim diagnosis from a sent input or PID.

CLI only, no Mac-unlock/security/credentials/Guard/trust/FEX/Valve/vendor/Codex
changes or subagents. User old Lab upgrade consent RESOLVED, preserve unrelated
user tests/apps/data. Existing profile expiry2026-11-13T04:43:44Z. Dirty Run40+41
UNCOMMITTED/UNPUSHED in daytime (HEAD/remote b12d781), main2ac39be unchanged.
Bridge125; real licensed Madeira game/return/stable loop still unimplemented.
No STABLE_SUCCESS, scheduler unload or goal completion.

--- Earlier detail retained below; above supersedes stale live/candidate fields ---

# LIVE Run41: genuine Store -> transport0x3000 -> actual47 native allocation abort

Read latest MD/EVIDENCE.run41. Current47 PID16203 died SIGABRT: exact crash
NSAllocateMemoryPages -> NSData -> RFB update. Unexpected new47 idlePID16392
observed Home/phase0/guest0, inspected but not stopped. Revalidate identity and
active state before next upgrade. One Exit radio selected, confirmation never
connected; NOT normal exit/game return. No other local writer found.

Store really rendered; ordinary Library click visibly affected menu/content,
but explicit0x3000 and black content, NOT usable Library/BPM. Native first2MiB
shared mmapENOMEM then networkservice100 signal9; later utilities exit127 with
libcef map-segment errors. Original cause still unqualified. New defaultOFF
--file-map-cleanup fixes separately proven pt_map metadata-failure mapping leak
in copied realfs.c; baseline3 leaks/fixed3 releases +3 success ownership controls
ASan/UBSan/Mach coverage pass,22iOS units pass, vendor/base unchanged. Do not
increase caps/retry/suppress assertions or call this original-root fix.

Full48 update-exit policy/package/link PASS, NOT signed/installed. Full49 building
with cleanup + public self VM region/internal/external/compressed accounting.
Next inspect49 receipts, exact current Air/profile/idle instance before isolated
sign/install/test; preserve auth/games/root and all other apps. Signed47 still
installed. Profile expiry2026-11-13T04:43:44Z. No Mac unlock/security/credentials/
Guard/trust/FEX/Valve/vendor/Codex changes or subagents. No stable marker or goal
completion. Bridge125; licensed native game and return still unimplemented.
Dirty source/docs UNCOMMITTED/UNPUSHED outside weekday22-08, main unchanged.

--- Earlier continuity below; latest live state above supersedes it ---

# LIVE Run41: real47 updater complete; post-update Steam PID16203 active

Read latest MD/EVIDENCE.run41 FIRST. Actual47 installed, initial16191 real updater
completed42 (wait10752)/native0/DORMANT4/reaped1, guests/workers0 and RFB/Metal
drain marker. Empty probe dirs3/no files removed; library registration0/changed1.
UI incorrectly labels successful42 cleanup as failed. Same47 fresh post-update
PID16203 now shows saved-login splash -> actual desktop chrome/black content.
REVALIDATE identity; preserve this live session, no blind new install/restart.
New source handles exact42 Linux-only restart, automatic max1 after all real
drains and no captured game; all65536 wait statuses ASan/UBSan pass. NOT installed
or device-validated yet. No Wine/game permission, bridge125. Build48 pending.
No Library interaction/BPM/current game/return/stability result. Main unchanged;
dirty Run40+41 UNCOMMITTED/UNPUSHED outside weekday22-08. User upgrade consent
resolved; CLI only, no Mac-unlock/security/credentials/Guard/trust/FEX/Valve/vendor
or Codex edits, no subagents. Never copy account secrets. Full goal ACTIVE.

--- Previous detail/history follows; live state above takes precedence ---

# Latest Run41 update: real45 cold UI verified; Linux mount empty-probe fix building47

User authorized old Lab end/upgrade; no pending consent gate. Read EVIDENCE.run41
and latest MD Run41 first. Keep Run40+41 edits UNCOMMITTED outside weekday22-08;
HEAD/remote b12d781, main2ac39be unchanged. CLI only, no Mac unlock/security/
credentials/Guard/trust/FEX/Valve/vendor/Codex changes or subagents.

Real missing scene manifest caused44 UIKit SIGTRAP, exact UUID confirmed. Fixed45
full build/sign/install completed AFTER installer observer175s timeout; actual
placeholderLoading meant pending, not Linux failure. No duplicate install.
First45 PID16132 stayed black/idle; LLDB batch only connected, never stopped,
expressions failed; later health sequence advanced8->31, no stale suspended state.
Do NOT claim inspected window state/JIT success. SAME45 controlled fresh launch
--terminate-existing + madeira-linux-lab-setup produced PID16153, actual native
setup screenshot and cold receipt prefix_bound1/Linux idle1/game_started0.
Extra UISceneClassName proposal46 is REJECTED as necessary fix, built but NEVER
installed; only own proposal source/log edits removed, main.m matches actual45.
Keep the REAL scene-manifest fix in private generator/final package checker.
Fresh-launch receipt is not proof args reached an existing process; require a
verified fresh own test and actual current receipt/window. Native UI's Windows
Steam32 VA warning was not lowered/bypassed; no Wine/game ran.

Then actual45 fresh linux-steam-retained-frontend PID16155 failed BEFORE guest
exec: native -39 ENOTEMPTY, no Steam UI success. Actual bounded app-directory
inventory confirms old fakefs mountpoint contains ONLY empty
steamapps/common/Control from old owned compatibility diagnostics. No files.
New --retire-empty-probe defaultOFF requires registration+Dock flags. Linux VFS
validates exact empty chain, rmdir only those empty dirs BEFORE native mount;
any file/other name/symlink refuses, old empty-mount guard remains. No raw host
rmdir behind meta.db, no game/account/data migration or deletion. Categorical
retired-directory count/files_deleted0 log only. No runtime-lifetime reset.

Host actual fakefs/realfs sanitizer controls7 pass: OFF refusal preserved, ON
full/partial/empty okay, file/other-dir retained/refused. Actual ARM64 ELF read
through cleanup->shared mount->registration passes fresh+merge; interrupted0
means preservation/no guest. iOS retire-ios + full47 next; read receipts first.
Current device remains owned failed45 PID16155 (REVALIDATE) until verified47 ready.
No overlapping runtime/overwrite. Native profile expiry2026-11-13T04:43:44Z.
Next47 launch Linux frontend FRESH, verify actual dirs_retired3, registration,
real Steam UI/saved auth/input/storage, not just PID/Frame/BrowserReady. Bridge
still125, no real game/return/stability. No combined binary distribution clearance,
STABLE_SUCCESS, scheduler unload or goal completion.

--- Older Run41 detail follows; live state above takes precedence ---

# Run41: user explicitly authorized ending old Lab and upgrading

The user NOW says “允许结束旧 Lab 并升级”. Prior pending-choice gate is RESOLVED;
do not ask again or treat it as pending. Same isolated Lab/iteration authorization,
CLI only; preserve unrelated apps/main/accounts/games/saves. No Mac-unlock asks,
credentials/Guard/trust automation, settings/lock/security/FEX/Valve/Codex edits.
Read MD Run41/EVIDENCE.run41 and actual newest private receipts FIRST.

Run40 uncommitted source/docs preserved. HEAD/remote b12d781, main2ac39be. Current
weekday daytime means NO commit/push, do not drop these edits. Volume UUID verified.
Old Lab23 PID4952 got SIGTERM; immediate query still present but later exact query
absent, so NO SIGKILL was sent. This is not clean frontend/game teardown proof.
Verified matching unexpired Air main/helper profiles/cert, upgraded SAME .freshtest
container to actual44, no uninstall/data erase; before/after Linux root marker
matches. No auth/save transfer. First CLI launch64 was argument-order harness
error corrected; actual launch44 PID16066 immediately exited back Home.

Actual specific .ips UUID matches the final44 Mach-O. UIKitCore top symbol
UIApplicationEvaluateRuntimeIssueForNoSceneLifecycleAdoption, EXC_BREAKPOINT.
Final44 Info has NO UIApplicationSceneManifest; standalone working Lab DOES.
last-native-log still23, no fresh cold setup result, process absent. These are
actual startup failure evidence, not Steam/CEF or entitlement refusal.

Smallest fix: private generator copies EXACT standalone Lab UIScene manifest
(LinuxLabSceneDelegate), new final package gate requires it. Actual old44 fails
new gate. Full fresh45 Xcode passes; sign/install/device test IN PROGRESS, read
actual private run41 newest receipts/status first. Do not overwrite/restart a live
new45 blindly. Existing profile expiry2026-11-13T04:43:44Z, recheck at actual use.
Native CoreDevice screenshot command works: no DeviceHub GUI/Mac unlock needed.

NEXT actual45 cold native setup should show real UI, write new build receipt
with Linux idle. Then actual Linux frontend retained mode with preserved saved
login + registered shared library, normal real input/Storage/windows depots.
Native game bridge still125 and no real game/return. No Valve acceptance/stability/
full teardown/license distribution clearance/STABLE_SUCCESS or goal completion.

--- Earlier continuity retained as history; pending-choice text below is obsolete ---

# Latest Run40: opt-in Linux shared install-library registration

Read MD Run40 + EVIDENCE.run40 FIRST. Source parent b12d781, main2ac39be retained.
Recheck actual status/remote/time; Run40 source/docs are UNCOMMITTED/UNPUSHED:
validation finished after08:00 weekday. HEAD/remote b12d781. Do not drop edits or
commit/push before a fresh allowed-window check. Preserve every unrelated worktree and app/state.
CLI only, no Mac-unlock requests, cybersecurity/settings/auth/Guard/trust/FEX/
Valve/vendor/Codex edits or subagents. Full goal ACTIVE; no completion claim.

New qualified builder --register-shared-library requires explicit Dock/shared/
capture/Metal flags. Native initial PID1 registrar BEFORE first Steam guest,
not on retained restart/cold native setup. Caller owns private root exclusively;
PID1 alone is not writer admission. Bounded256KiB KV span plan appends one unused
numeric entry; keeps original bytes/comments/unknown fields/other libraries.
Fresh config has primary /Steam + /mnt/ideck/SteamLibrary. Exact backup and
original mode retained, O_EXCL stage verified + old content rechecked + rename.
Existing interrupted stage/backup retained; error is not automatic cleanup/retry.
Only categorical V1 numeric result, never raw file/account data. No migration.

Actual HOST fresh/merge each run a real ARM64 ELF via Linux syscalls reading the
new fakefs config + shared realfs. Own wrappers ASan/UBSan; deps not rebuilt with
sanitizers. Both native guest0, repeat byte-identical, old metadata/mode retained.
Interrupted fixture harness0 verifies original/stage retention, NO guest started.
Exact existing native KV reader sees default/old/shared entries, NOT Valve proof.
Initial test header AT_PWD corrected only in own harness. Final test receipt
run40/library-registration4. Final22 namespaced iOS units pass; actual optionOFF
Runtime.o no registrar reference, ON has it. Full App44 PASSES; actual register/plan/controller calls + distinct Linux TLS/
Wine global + processed rootfs/resources/callback verified. Unsigned SHA
9f1fdeb6...ccfaa39. Private signed44/deep strict0/embedded main+helper Air coverage
and post-sign package checks pass; signed SHA07dbcc4e...4f4605a. NOT installed.
See final44-linked.json and sign44-verified.json for exact hashes.

ONE Air query still exact old Lab23 PID4952/installB265FEBE; revalidate before
any action. No device input/stop/install/restart/auth. Existing old-session end +
isolated upgrade/iteration question remains pending, do not repeat/infer consent.
Signed43 retained; corrected signed44 includes registration and has finished
actual final package/link + own matching-profile checks. No silent
install/substitution. Existing profile expiry2026-11-13T04:43:44Z; never assume
validity later or work around expired/missing authorization.

NEXT after valid old-session choice: isolate-only upgrade; first real native
setup/Linux idle/JIT/auth, then real Steam storage/library UI and Windows depot
download to fixed shared library. Don't borrow/copy Linux or production auth.
Actual Steam Play -> license-checked Madeira -> full teardown -> Linux restore
still absent, response125. No stable repeated Air game-return/Bluetooth/perf proof,
combined binary license clearance, STABLE_SUCCESS or scheduler unload.

--- Earlier continuity retained below ---

# Latest Run39: cold Madeira setup prerequisite; use corrected App43

Read MD Run39 + EVIDENCE.run39 FIRST. Source parent4f57a965; next source checkpoint
may now be newer, verify Git/remote/status/time. Main2ac39be and all unrelated
worktrees/production/phone/account/game/save state preserved. Full goal ACTIVE.
No cybersecurity/lock/settings/auth/Guard/FEX/Valve/vendor/Codex changes, no
Mac-unlock requests or subagents. Required volume UUID verified.

New --madeira-setup PRIVATE full target, explicit madeira-linux-lab-setup ONLY;
reject mixed Linux/other Madeira args before existing retained-Linux guard.
Linux stage must stay idle; prepare pinned root/known binding then actual
ContentView/bootstrap/controller/hardware/JIT URL handlers. No automatic Linux
initialization, credential entry, runtime/session reset or game handoff. Exact
old auto-start rule excludes madeiraprefix arg. Initial last-cold-setup.json is
NOT continuing status. Queued URL cap16, no raw URLs/auth logged.

Real HOST exact installer method rejected Run38 logical Documents/wine alias.
App41 compiled but not a qualified native setup candidate. New LabMadeiraPrefix
resolves ONLY known binding -> physical MadeiraPrefix; unrelated paths unchanged.
Builder wraps two exact native root expressions in PRIVATE MadeiraDock and
SteamUIExperiment copies; normal source and all installer/PE/path checks retained.
Exact production destination method now passes physical prefix, old alias still
fails. This is NOT full installer/network/registry/Wine/auth/device success.

Inherited callback could return to working-app madeira-steamui after resign ID.
App43 now ONLY registers ideck-linux-lab; exact production callback selector and
FINAL processed Info verified. App42 is pre callback correction. Preserve old
intermediate outputs, do not install them just because they built.

Final corrected full unsigned43 passes; SHA6f32f08a...c283382a, actual C/Swift/
prefix calls and separate Linux TLS/Wine current verified. FeatureOFF actual ObjC
entry has no cold symbols. ASan/UBSan C chooser + exact Swift auto-start/callback
and real filesystem/prefix destination controls pass. See private run39 receipts.
Rootfs input/pin/resources remain required and no Valve/rootfs/auth bundled.
Disposable .freshtest43 signed/deep strict0, post-sign package checks + actual
embedded main/helper Air coverage verified. NOT installed. Existing profiles
expire2026-11-13T04:43:44Z; recheck at use, no account/profile workaround. See
EVIDENCE.run39.signing; signing is never installation/runtime success.

ONE read-only Air query: exact old Lab23 PID4952/installB265FEBE still present.
REVALIDATE before actions. No device input/stop/upgrade/restart/auth. Existing
old-session termination + isolated upgrade/subsequent iteration question still
pending; no repetition/inferred consent from continue/time/heartbeat. Current
candidate43 supersedes35–42, explain this if permission arrives. CLI only.

NEXT after existing user choice: revalidate actual app/profile/device, upgrade
ONLY isolated .freshtest Lab preserving container, launch cold setup explicitly,
verify real native UI and Linux idle, then normal user auth/JIT/runtime setup.
Never automate credentials/Guard/trust or borrow production/Linux auth. Then
Steam Play -> clean Linux/exclusive writer -> real native Madeira launch ->
full Wine teardown/Linux restore. Bridge still125, NO Windows execution or
repeated Air game/return proof. Converter/component license scope unresolved:
NO combined binary distribution, STABLE_SUCCESS, scheduler unload or completion.

--- Earlier continuity retained below ---

# CRITICAL Run38 packaging correction: use candidate40, NOT combined35-39

Source18f1aef733d1831bdad73217dad5a3b5ca5feb00 signed-off/pushed/read back;
remote main unchanged. Subsequent correction may be a newer commit: check actual
Git state/remote and fresh allowed-hours clock. Read MD Run38 final-package
correction and EVIDENCE.run38 first. Full goal still ACTIVE.

FINAL App39 (and earlier combined generator) omitted RootFS Info pin and three
LabCompatibility resources. Earlier build/sign/link claims were narrow only;
DO NOT INSTALL old signed35 as a functional frontend. Old user Air23 untouched.
Fixed PRIVATE build generator derives pin from compiled flags, compiles own
ARM64 helper + exact VDFs, adds actual main resource phase and validates FINAL
Info/hashes/ELF. Fresh generated full40 passes; real39 fails new artifact gate.
verify-hybrid-package.py can check post-build/re-sign candidate independently.
No Valve/rootfs/auth payload in bundle/Git; private rootfs input still required.
Actual unsigned40 SHA6cd4ea83...e294516; matching-profile signed40/deep strict0
and post-sign package verification PASS. Signed40 NOT installed. Read final40/
sign40 receipts for exact hashes; no device/UI/game inference.
Preserve old immutable artifacts as evidence. Candidate40 supersedes35-39; pending
old-session upgrade choice remains, no silent install/substitution or inference.

# Latest Run38: physical drive_c shared storage + Windows mapping/native Dock discovery; App39

Read MD Run38 and EVIDENCE.run38 FIRST. Source parent815ddc5; origin main2ac39be
unchanged. Run34-38 source may now be published after22:00EST; verify actual Git/
remote receipt and fresh clock EACH commit/push, never assume publication from
this note. Preserve all other worktrees/changes. Full goal ACTIVE/incomplete.
CLI only; no cybersecurity/settings/lock/credentials/Guard/trust/FEX/Valve/vendor/
Codex-state changes, Mac-unlock requests, second researcher or concurrent runtime.

Actual Dock.games rejects external drive_c symlinks. New --dock-storage requires
capture/shared/Metal and uses Lab-root/MadeiraPrefix/drive_c/SteamLibrary, mounted
at same guest /mnt/ideck/SteamLibrary. Refuses old outer SharedSteamLibrary, no
migration; old layout default unchanged. WindowsLaunchMap maps only shared paths,
retains NUL argv boundaries, no shell/MADEIRA_ARGS/permission/auth claim.

Native prefix binding Documents/wine -> dedicated MadeiraPrefix; fresh Windows
libraryfolders metadata only if absent, pinned client root read from actual
SteamRuntimeFiles. Existing settings and other prefix/save retained. Controller
post-frontend successful/DORMANT path maps/binds, NOT starts Wine/writer/auth.

Actual HOST ARM64 device IPC/capture with physical C layout + mapped argv passes;
old-layout regression passes. Two native requests/own PE fixture only, never
Windows execution/license proof. HOST Foundation binding/idempotence/settings/
existing-save retention passes normal execution; sandbox atomic fixture update
Cocoa513 is environment, no system setting fix. EXACT selected real Dock discovery
methods + actual parser find synthetic C-contained manifest, not Valve acceptance.
Read-only prefix-template138 names have no shared/config collision, not Wine init.

Full App39 + FINAL mapper/binder calls and separate current identities verified.
Immutable private run38/hybrid39-unsigned/Madeira.app SHAed727d64...e6049ef,
UNSIGNED/UNINSTALLED. Signed35/immutable35-38 preserved. New flagOFF iOS controller
compiles with mapper/binder refs absent. Protocol remains125, NO game started.

ONE Air query still old Lab23/4952/installB265FEBE (REVALIDATE). Existing combined35
+ subsequent same-Lab-iteration choice unanswered, no repeat/continue/time consent
or silent substitution39. No device input/stop/install/auth/signing this run;
production/phone/Mac Allocator/auth/games/saves preserved. No active runtime tests.

NEXT explicit COLD native Madeira setup/auth/JIT mode in SAME isolated app, no
Linux initialization/concurrency or one-session reset; use existing supported
ContentView lifecycle/input/URL handling, no auth/cache transfer. Then actual
Steam Play -> clean Linux/exclusive-writer handoff -> genuine Windows LaunchApp.
Runtime setup, Wine execution/teardown/Linux return/repeated game cycles remain
incomplete. Linux library registration and old-library migration NOT supplied.
Actual Air upgrade still waits existing choice. No STABLE_SUCCESS/task unload/
completion/combined binary distribution before license scope is resolved.

--- Earlier Run37 continuity ---

# Latest Run37: real ARM64 IPC -> native shared request capture; final App38 receiver present

Read MD Run37 and EVIDENCE.run37 FIRST. Published/source parent815ddc5,
remote main2ac39be unchanged. Run34-37 dirty UNCOMMITTED/UNPUSHED outside
weekday22-08 (last16:25EST). Preserve all edits/worktrees. Full goal ACTIVE.
CLI-only, no cybersecurity/settings/lock/account/credential/Guard/trust operations,
Mac-unlock requests, FEX/Valve/vendor/Codex-state edits or subagents.

Fixed actual shared-source mismatch: native preparation BEFORE Linux init,
explicit separate shared fd registration, GameFiles_from_roots; from_data keeps
legacy/default mapping. One bounded owned8216-byte request reserved under mutex
before file inspection; concurrent requests cannot overwrite/in-flight-repopulate.
Native peek/discard APIs, NOT execution/license/storage/Wine permission. No raw
argument/frame serialization/logging. ProtocolV1 response125 remains NOT launched.
--capture-launch requires --shared-library AND --metal-drain, default flags0.

Actual ARM64 ELF via real /dev/ideck-madeira in LinuxLabRuntime -> native separate
shared-file inspection -> owned request peek. Busy/decline/next and two native
concurrent callers/join controls pass. Capture OFF actual IPC also passes with
no pending request. Ordinary/default file routes pass. ASan/UBSan own wrappers,
static deps not instrumented; archive hashes before/after unchanged. New own
Windows PE fixture ExitProcess7 INSPECTED ONLY, NEVER executed; no Steam license.
Native EAGAIN test corrected -11->-EAGAIN(Darwin35), not production workaround.
Real fakefs/shared I/O regression two serial native processes0/0, NOT app restart.

First full App38's final nm missed pending getter due no product caller. Added
ACTUAL retained-owner post-frontend peek + categorical seq/AppID/not-started
private result/status, rebuilt. Final full App38 now actual receiver+registration+
bridge-inspect calls and separate current identities verified. Immutable private
run37/hybrid38-unsigned/Madeira.app SHAfd4f26d0...d466824, UNSIGNED/UNINSTALLED.
Default iOS controller flags0 compiles with new receiver refs absent. Final
auditor tool handle missing after completed receipt; no restart/crash inference.

ONE readonly Air query still Lab23/4952/installB265FEBE (REVALIDATE). Own last
native-log receipt read-only confirms23/4952, no usable health path, no health/
CPU/UI claim. No Steam/account data extraction or device input/stop/install/auth.
Pending combined35 + subsequent same-Lab-iteration choice unanswered; don't repeat,
infer from continue/time or silently substitute38. Signed35/immutable35-37 and
production/phone/Mac Allocator/auth/games preserved. No active runtime tests left.

NEXT real native path mapping/shared writer handoff, isolated Windows prefix/
Steam-library metadata and existing Madeira JIT/full-init/genuine Dock login/
LaunchApp. Do NOT equate Linux auth/PE/AppID/capture/DORMANT to permission.
Native discard currently source/host only. No Windows execution/teardown/Linux
return/repeated game-cycle proof. No fakeUI/DRM/auth bypass/reset. Combined
binary exception unresolved; no distribution. No STABLE_SUCCESS/task unload.
Actual Air upgrade still waits existing user choice; advance independent work.

--- Earlier Run36 continuity ---

# Latest Run36: separate shared library, real ARM64 I/O PASS, full App37; NOT Air/game proof

Read MD Run36 and EVIDENCE.run36 FIRST. Published/source parent815ddc5,
remote main2ac39be unchanged. Run34-36 dirty UNCOMMITTED/UNPUSHED, weekday
13:45EST outside22-08 window. Preserve all edits/worktrees. Goal ACTIVE/incomplete.
CLI only, no cybersecurity/settings/lock/account operation, Mac unlock request,
credential/Guard/trust automation, FEX/Valve/vendor edit or subagents.

New SharedSteamLibrary mounts native Lab-root/SharedSteamLibrary as realfs at
/mnt/ideck/SteamLibrary, outside fakefs data. Empty guest placeholder only; no
native-lifetime remount or existing-file hiding. Initial native owner, no reset.
Opt-in --shared-library / IDECK_LAB_SHARED_LIBRARY(default0), Linux adapters only.
Default /Steam/auth/games/prefix untouched. NOT exclusive-writer permission.

Actual ARM64 ELF f0ff60e5...e5c7d9, scratch fakefs-root -> realfs library reads
native seed, writes/fsync/closes/renames, real fork-child writes/wait4, native
verifies bytes. TWO serial native processes repeat over same files. SAME ELF
also TWO actual LinuxLabRuntime-entry processes over realfs root; original
repeat-start-16 retained. Both ASan/UBSan wrappers nonrecovering, static deps not
instrumented; before/after archive hashes unchanged. NOT same-app restart/Wine/
Steam depot/ownership/device/game/return proof. No active tests left running.

Namespaced iOS adapters/full App37 PASS. FINAL actual mount->do_mount and unique
Linux TLS/Wine global + GPU methods verified. Immutable private
run36/hybrid37-unsigned/Madeira.app SHA7cafbe42...d528a4, UNSIGNED/UNINSTALLED,
source .linuxlab, label iDeck Linux Lab. Signed35 and immutable35/36 preserved.
Default actual iOS runtime object compiles with shared-mount reference ABSENT.

Steam library NOT yet registered in real Steam or wired into GameFilePolicy.
Existing GameFiles_from_data addresses fakefs data, NOT new native shared source;
use explicit shared common-directory capability for eventual bridge. Dock's
Windows client login/LaunchApp is separate from Linux Steam auth. Never copy/
convert tokens or treat AppID/fixture/executable as ownership. Normal ContentView
JIT/full-init contract must be preserved; bridge remains diagnostic125.

ONE readonly current Air query still Lab23/4952/installB265FEBE (REVALIDATE).
Pending concrete combined35 + subsequent same-Lab-iteration choice unanswered;
no repeat, time/continue inference or silent substitution37. No Air input/stop/
restart/install/auth/signing this run. User live session/apps/accounts/games
preserved. Independent storage work advanced; no mere blocker restatement.

NEXT shared native capability/path mapping + actual writer/runtime handoff and
legitimate Madeira init/JIT/license flow. On actual permission, choose qualified
signed Lab artifact and run actual Air UI/close/restart, then genuine Play/game/
return. No combined binary distribution until exception scope resolved. No
STABLE_SUCCESS/scheduler unload/goal complete. Earlier notes are historical.

--- Earlier Run35 continuity ---

# Latest Run35: FULL combined app35/36; old Air session preserved; game bridge still125

Read MD Run35 and EVIDENCE.run35 FIRST. Published815ddc5, remote main2ac39be
unchanged. Run34/35 UNCOMMITTED/UNPUSHED outside weekday22-08 EST window;
check clock EACH commit/push, preserve all edits. Full Air game/return goal ACTIVE.
CLI-only normal app development; no cybersecurity/settings/lock/account operations.
Never ask Mac unlock or automate credentials/Guard/trust. No subagents/overlap.

Full actual App35 links namespaced Linux + real Wine/FEX/DXMT, separate TLS/global
current identities, CASP translation-before-mutex verified in FINAL Mach-O.
FEX/Wine sources/vendor untouched, prepared component inputs read-only. Reused
compiled payload provenance not rebuilt merely by pinned source HEAD. Initial
missing .m/uninitialized deps/global helper LDFLAGS failures corrected and logged.

Immutable run35/hybrid35-unsigned/Madeira.app SHA7a459f77...9419f. Disposable
hybrid35-air-sign copy explicitly uses SAME existing com.kuschqin.ideck.freshtest
and .JITHelper, display iDeck Linux Lab. Existing profiles cover Air/debug,
expire Nov13 UTC, exact identity matched. Signed/deep strict normal environment0,
SHA5b41400c...8410f2. NOT installed. Sandbox verify NOT_TRUSTED is environment
boundary, NOT device/Linux failure; no trust change. Profile recheck before install.

New shared LabMetalDrain + generated PINNED view tracks REAL command/main bodies;
close rejects new submissions, no completion-before-accounting, no reentrant
reopen, subsequent actual GPU wave passes. REAL HOST Metal blit/readback+3commands+
2subscribers bounded natural0/PASS; NOT Air/driver-global/storage/Wine permission.
Opt-in --metal-drain (source IDECK_LAB_METAL_DRAIN default0), Linux-only flags.
Controller RFB actual tasks -> Metal real completion -> retained boundary.
Full App36 + actual final drain methods/TLS identities verified, immutable
run35/hybrid36-unsigned/Madeira.app SHAde7db5ce...a7acaf, UNSIGNED/UNINSTALLED.
Default controller separately compiles; no full default build35 claim.

ONE readonly Air35 query still old Lab23 PID4952/installB265FEBE (REVALIDATE).
Old selected25 question superseded by materially changed pending combined35+
subsequent same-Lab iteration choice. Await actual YES to end old Lab/preserve
its data/upgrade. No reply yet: no repeated question/time/continue inference,
no silent selected-artifact substitution. No device stop/input/install/auth this
run; phone/production/Mac Allocator unchanged. Don't target stale host test PIDs.

Next on approval: recheck exact current identity/profile, choose qualified signed
Lab artifact transparently, exercise Air genuine Steam/input/normal close/restart.
Then explicit shared-game filesystem writer and actual Madeira init/JIT/legitimate
license contract; bridge remains diagnostic125. No game/return/Stability proof,
no global reset/secret transfer/FEX/Valve edit, no combined binary distribution
until converter/component exception resolved. No STABLE_SUCCESS or scheduler stop.

--- Previous Run34 continuity (historical) ---

# Latest Run34: real CASP/CoW fix + TWO HOST Steam/embedded-RFB cycles, NOT Air/game success

Read EVIDENCE.run34 and MD Run34 FIRST. Parent/last published815ddc555d7a1c3e10fdc067bf0ebf395ca0fdf7.
Run34 source UNCOMMITTED/UNPUSHED outside weekday22–08 local window; check current
clock before EACH later commit/push. Preserve these edits and all other worktrees.
Main2ac39be/vendor d141978 pristine. User additionally forbids cybersecurity work;
normal app compatibility/build/runtime only. CLI only; no Mac-unlock/security/
lock/credentials/Guard/trust automation. Full Air game/return goal ACTIVE/incomplete.

Original-engine embedded RFB test black562s: TWO actual native samples show
CASP mutex owner in CoW MM-writer wait, other CASP waiters hold MM readers.
Not the prior pre-Steam AF_UNIX ACK issue (still a separate unfixed limitation).
Minimal extracted actual helper + modeled native locks reproduces; strict v2
ASan/UBSan model passes candidate (initial recovering-UBSan shim result rejected).
REAL static ARM64 CASPAL64/fork/CLONE_VM/128-page CoW ELF also reproduces baseline
lock cycle; own bounded termination -15, not crash/cleanup. SAME ELF candidate
naturally0/0.813s with real CoW isolation/worker wait4 PASS. Host-only, not Air.

Shared casp_order_patch.py moves ONLY writable translation before global CASP
mutex; exact model/production helper byte equality checked. Copied engine archive,
original/vendor/FEX/Valve unchanged. CASP/STXP mix + existing CASP32 misalignment/
cross-page remain unqualified, no broad atomic correctness claim. Explicit
LINUX_LAB_CASP_ORDER=1 requires frontend/native logs, default0 unchanged.

Actual candidate real embedded RFB same hostPID38304/root/owner TWO visually
inspected genuine LOGIN windows -> actual RFB close -> actual decode/input group
completion BEFORE signal restore -> backend0/guest0/DORMANT/reaped7 EACH -> owner
joined -> NATURAL process0/453.777s total incl operator delay. No auth submitted.
90/240s native samples lack original cycle. ALL host tests TERMINAL; no stalePID.
First candidate observer went missing/PID35003 absent/no receipt: UNKNOWN cause,
not crash/fix proof; detached bounded later observer preserved actual final result.

Full unsigned iOS feature34/default34 builds + FINAL actual instruction order
and marker/hidden methods verified. Feature SHA87480606...b4a9 immutable private
run34/feature34-unsigned/LinuxLab.app; UNSIGNED/UNINSTALLED, source .linuxlab ID.
Default excludes marker/retained UI and preserves old engine order. Gate3 refuses
before writes. No new profiles/device action. Never claim build proves Air/game.

NEXT advance qualified components into correctly namespaced COMBINED Linux+
Madeira target and explicit GPU/storage/runtime boundaries; genuine game handoff/
return remains diagnostic125, NOT executed. No permission inferred from DORMANT,
no global/consumed/counter reset or auth-secret copying. Kernel/root retained,
4096 cumulative handle capacity/profiling-off remain. Resolve converter/component
license scope before binary distribution. No Bluetooth/Metal/game stability proof.

ONE Air readonly query still23/4952/B265FEBE. Preserve live user session and
console29282; revalidate identity before touching it. Pending SELECTED25 upgrade
choice unanswered: no repeat/inferred consent/substitution34. No Air restart/
install/input/login or phone data changes. No STABLE_SUCCESS/scheduler unload.

--- Earlier Run33 context ---

# Latest Run33: retained-owner integration built; final transport Steam cycle NOT verified

Read EVIDENCE.run33 and MD Run33 FIRST; parent3d56582, actual publication via Git.
Source/default app/main/other worktrees/vendor/FEX/Valve preserved. CLI ONLY;
never Mac-unlock/credentials/Guard/trust/lock automation. Full Air goal incomplete.

Before mandatory embedded transport callback, actual dedicated-pthread C backend
TWO genuine login render/normal-close/restart cycles NATURAL0, both reaped8;
734.527s includes manual delays, NOT startup performance. Exact OLD source snapshot
run33/pre-transport-boundary-source/hashes.json. Does NOT validate current API.

CURRENT API binds same owner/root/transport. Requires actual child/native joins/
reap then embedded RFB completion BEFORE signal restore. Failure poisons; original
one-shot consumed/stage NOT reset. App process-lifetime NSThread/NSCondition mailbox,
wave-guarded display, restart only DORMANT+drained. Profiling refused;4096 cumulative
child capacity; no owner rebinding. GPU/Metal/storage full barrier UNVERIFIED;
never infer Wine permission from this boundary. Bridge still125/no game.

Current host test900s bootstrap stall, Steam/callback NOT reached. x11vnc native
sys_connect waits managed peer ack; no later Xvfb thread in sample, PID6 exits0
~23.873s but exact cause/role not proved. Minimal real ARM64 ELF confirms early
accept+roundtrip0, late accept cannot get beyond connect5s; intentional own kill.
No socket runtime patch. Peer refs/SCM_RIGHTS/credentials require a real ownership
solution, not deleting ACK. Native path root-length theory unsupported by source.
Second current binary observer session expired: original PID absent, NO terminal
receipt. Never call a crash/clean close. Copied old Steam/x11vnc logs predate start,
excluded in run33/owner-boundary-observed/reconciliation.json. All run33 host tests
now terminal/identity absent; no stale PID target or live host test assumed.

Full current feature33/default33 Xcode + final markers/resource11/syntax pass.
Feature bceaf5ce...cdbbd6 immutable run33/feature33-boundary-unsigned/LinuxLab.app,
UNSIGNED/UNINSTALLED. Generic Xcode output DEFAULT. No current Air UI/game proof.

NEXT discriminate actual Xvfb process termination/pre-accept lifetime; minimal
pending-connect/SCM_RIGHTS/credentials/cancellation controls before copied patch.
Then complete CURRENT callback+embedded viewer cycle, verified namespaced
Linux/Madeira combined linkage and real licensed game/return. Do not restart
completed audit or call old source success current validation.

ONE Air query observed23/4952/B265FEBE. Preserve live session/console29282, revalidate
identity before any action. Pending SELECTED25 upgrade choice still unanswered;
no inferred consent/substitution33. No Air input/stop/restart/install/auth. No
STABLE_SUCCESS/scheduler unload. Publish -s scoped experiment only in allowed hours.

--- Earlier Run32 context ---

# Latest Run32: opt-in native RFB completion integrated/final-linked App, NOT Air tested

Read EVIDENCE.run32 and MD Run32 first; parentf6c1bcdb1bd4d405cccac360027112e6f8b65f2f.
Current git gives published revision/status. Main2ac39be/vendor d141978 pristine,
origin kuscholar/iDeck/experiment/linux-steam-madeira-ipad only.

Prior31 HOST TWO genuine Steam login render/normal-close/restart cycles NATURAL0
verified, no auth/game/device success.32 adds missing native viewer boundary:
explicit LINUX_LAB_RFB_LIFETIME=1 generated pinned-source copy, recursive admission
lock + actual GCD decoder/input group. Stop closes starts/input then main-queue
completion after task bodies/callbacks return. Default includes original source.
Feature controller closes input/frame admission at guest return, refuses late
client start, drops queued frames/clears CPU frame after completion. GPU in-flight
UNVERIFIED explicitly; not Linux/Wine/game quiescence. No App restart enabled.

Four actual host socket/callback-held controls ASan/UBSan PASS, default RFB
instructions identical. Full feature32 FINAL methods+GPUmarker verified, SHA
1945259685fb50f4d932bc3b7e581f60f621804cab1166fd2193ea04b15a08b2, immutable
private run32/feature32-unsigned/LinuxLab.app. Full default32 excludes new methods/
marker/resources; current generic run32/xcode products DEFAULT.32 UNSIGNED/
UNINSTALLED/device UI untested. Backend archives reused29, so run31 joined waves
NOT included. No full Metal/GPU/storage/captured-object lifetime guarantee.

NEXT real App integration: dedicated serial native session owner retains root,
actual child/native joins+signal leases per31, coordinates native RFB completion
and GPU/storage boundary. Do not reset consumed/global/counters or start Wine
from task counts. Then namespaced exact Linux adapters + verified Madeira link
and genuine Steam Play/owned game/return. Bridge125 still diagnostic.

ONE current readonly Air23/4952/B265FEBE still alive. Preserve live session/
console29282 noCtrlC, pending25 choice unresolved; no repeat/infer/substitute32.
No device input/stop/upgrade/restart/login. CLI only, no Macunlock/lock/security/
credential/Guard/Valve/FEX modifications. No stable sentinel/unload; full Air
Library/BPM/input + licensed Madeira game/return/repeated stability goal ACTIVE.

--- Earlier Run31 context ---

# Latest Run31: TWO genuine HOST Steam login render/close/restart cycles pass

Read EVIDENCE.run31 and MD Run31 first. Baseline35ff61c + exact run30/31 dirty
source snapshots; check Git for current revision. Branch experiment/linux-steam-
madeira-ipad/origin kuscholar/iDeck, main2ac39be/vendor d141978 preserved.

Actual same native PID/root/kernel first login window -> close -> real all
tracked joins -> reap8/0left -> signals restored -> explicit reacquisition ->
new init child -> second REAL login window -> close -> joins -> reap7/0left ->
signals restored -> NATURAL native0,239.934s total incl observations/manualclose.
No credentials/Guard/submit. Private run31 QR/screenshots/logs stay out of Git.
Initial black frames resolved; cannot call them a hang/causal failure. First
sandbox attempt Xvfb bind/connect EPERM pre-Steam, native5; authorized SAME
binary displays both. Both old owned host children TERMINAL, no stale PID use.

--worker-waves requires --join-workers; owner can recreate reaper ONLY after
actual finish joins, sealed/zeroactive/noerror. No history/generation/error reset
or provider-global revival. DefaultENOTSUP. Profiler OFF and remains lifetime-
closed.20 real worker/reaper waves + all10 old regressions ASan/UBSan PASS.
iOS object compile only, NOT new App/sign/install/Air/Wine/game evidence.
Run30 FOUR real ELF waves also pass, one-shot runtime API remains EBUSY.

NEXT explicit isolated App retained-frontend lifecycle: native viewer close,
storage-writer/signal ownership then correctly namespaced Linux adapters and
verified Madeira linkage. Actual Steam Play -> licensed game -> return still
absent, bridge125. No reset consumed/counters/remount/kernel blanket workaround.
Cumulative4096 child handles and timer-create semantics remain limitations.
No authenticated Library/BPM repeat/stability/game/Bluetooth qualification.

ONE readonly Air still23/4952/B265FEBE. Preserve live session/console29282 no
CtrlC; pending selected25 choice unresolved, don't repeat/infer/substitute newer
candidate. No Air input/stop/upgrade/restart/account action. CLI only, no Macunlock
requests/locks/security/trust/password/Guard/Valve/FEX edits. Preserve all main/
other worktrees/data. Goal ACTIVE, no STABLE_SUCCESS/scheduler unload. Publish
only scoped signed-off checkpoints in local allowed hours; git gives publication.

--- Earlier Run30 context ---

# Latest Run30: retained-root FOUR real ELF waves HOST verified, no Steam/device cycle

Read EVIDENCE.run30 and latest MD first. Parent35ff61c0ec5f59f1fe8d6299a5694af7452ff92b
actually pushed earlier; new30 edits UNCOMMITTED outside weekday22–08 at20:01EST
Nov10. Main2ac39be/origin kuscholar/iDeck/experiment branch verified, vendor
d141978 pristine; preserve all unrelated worktrees/installations/data.

Explicit --guest-waves requires --join-guests. Owner-only reopen after sealed/
actual full joins, no error/join underway, no counter/handle reset. Default
ENOTSUP; cumulative4096 capacity remains (2-slot unit exhausts ENOSPC). Real
TLS/body-complete-but-unjoined refuses; foreign owner refuses. Not a full Linux
restart/handoff certificate. No App target enabled.

Actual HOST same root/init/mm FOUR ARM64 ELF waves,16 separate PASS rows each,
status0, child slots/joins2/4/6/8, complete PID2+ reap each. Original runtime
one-shot API STILL EBUSY. ASan/UBSan own controls and all4 prior guest-join
regressions pass; iOS registry object compile only. No actual Steam/CEF or
Madeira game/return/device validation, no memory-reclamation claim. New helper
keeps native init/root rather than reinitializing/remounting/resetting consumed.
Private run30 has exact source/binary/regression/per-wave hashes.

NEXT actual genuine Steam close then new frontend child in retained private
fakefs root. Must address auxiliary-worker restart/epochs, native signal owner
reacquisition, stale sockets/viewer and SQLite/storage writers before game.
Profiler off first discriminator (run28 profile-on setup stalled). No blindly
reopening/resetting resource registries or starting Wine from zero counters.

ONE readonly Air check still4952/B265FEBE. Preserve Lab23, pending selected25
choice/console29282 noCtrlC; no input/stop/install/restart/account actions. CLI
only, no Macunlock/security/trust/credentials/Guard automation. No completion
sentinel/unload; full genuine Air Steam -> licensed Madeira game -> reliable
return/repeat remains required, diagnostic bridge still125, no game.

--- Earlier Run29 context ---

# Latest Run29: actual kernel/Wine symbol collision isolated; no new App/device test

Read EVIDENCE.run29, MD Run28/29 and private run28/29 FIRST. Baseline parent
f962015e551bd95fedb60bcf284270f3c6445a47 already pushed; use fresh Git/remote
state for current checkpoint. Branch experiment/linux-steam-madeira-ipad,
origin kuscholar/iDeck, main2ac39be unchanged, vendor d141978 pristine.

Run28 genuine HOST Steam login visually confirmed, normal close only (2 mouse
packets, NO authentication), real guest/native joins, init wait4 reaped7/0left,
signal restoration, NATURAL native0. Both old own host PIDs TERMINAL, don't reuse.
Profile-on setup stalled in VNC connect; no-profile reached Steam, one A/B pair
not sole-cause proof. Residual footprint248202320/resident706707456, pages0/
blocks0/tables1; NOT complete reclamation/reset. Native init retained mm source-
consistent; actual run28 didn't record per-mm identity. Raw QR/logs private.

Run29 actual ordinary iOS kernel+prepared wineserver -r pair fails duplicate
_current. New opt-in assembler label isolates Linux TLS _ideck_linux_current.
NO token macro/ObjC selector/Wine/FEX/Valve/default target edits. All Linux task
consumers require same forced header; Linux-only audit rejects forgotten adapter.
Actual fresh host-v4+iOS-v5 archives,16 real ARM64 ELF checks/two TLS threads/
regular-global fixture/ObjC selector pass. ASan/UBSan own harness/adapters only.
Actual namespaced pair -r passes distinct globals; engine/system refs unresolved,
NOT final App/Wine runtime/device. Twelve prepared native archives no observed
overlap; pairing archive nm incomplete, not comprehensive. Wine source pin clean
9129e968 matches, prepared archive provenance still not rebuilt/verified.
Configure platforms SEQUENTIALLY: pinned BSD mktemp probe's fixed /tmp names
collide under parallel setup; ios-v4 failure preserved, fresh ios-v5 passed.
Initial assembler/asm-label/dirfd setup errors documented, not counted success.

ONE fresh readonly Air check still identifies Lab23 PID4952/executableB265FEBE.
No Air input/stop/install/restart/auth, no new App candidate deployed. Prior
selected25 retirement choice PENDING; don't repeat, infer consent or substitute.
Preserve console29282 noCtrlC. Old capped logs/updater4942 not current exit proof.
CLI only, no Macunlock requests/security/trust/password/Guard automation.

NEXT real implementation: qualify native retained-root frontend lifecycle,
viewer/storage/mapping/signal ownership and exact Linux-only adapter archive
linked with verified Madeira resources in isolated app. Potential dormant-kernel
new-init-child restart is only a hypothesis; don't reset consumed/counters or
reinitialize root from zero entries. Registry epochs and return not implemented.
Do not enable joined prototypes by compilation alone. Bridge125 still NO GAME.
Full genuine Air Library/BPM/input -> licensed Madeira game -> reliable return/
repeat ACTIVE. No STABLE_SUCCESS/unload/goal completion; preserve all worktrees,
working apps/accounts/games/saves. Raw packages/Valve/profiles/log/auth stay out
of Git. Publish scoped signed-off checkpoints only during allowed local hours.

--- Earlier Run27 context (historical) ---

# Latest Run27: real profiler stop/join/buffer release HOST verified, not app linked

Read EVIDENCE.run27/latest MD/private run27/profile-controls FIRST. Baseline
source5cfce802f932f7fad6fc43e1d25efaa28552bafc and documentation
208e65441a97696173b6fdcc0342887816a5b57e are actually pushed/read back.
Parent208e654 is test-time source parent; use git for current revision/status.

Builder --stop-profile requires --join-workers. Native owner only, actual
guest-exited + child joins + sealed worker admission before stop; profiler
checks outside locks, final dump then returns. Release requires actual full
tracked worker/reaper joins and no TLB producers BEFORE disable/free. No new
cancel/reset/revival/default/FEX/Valve change or Wine permission.

Actual3 ASan/UBSan host cases PASS: enabled133samples/0dropped, disabled ordinary16,
producer-leak cleanup EBUSY until explicit unregister. Real joins completed,
file stable, logical retained allocations6291456->0 (NOT physical RSS/iPad).
Wrong-owner/early/open-admission refused, idempotent release/no init revival.
Default4 generated sources/counter text identical Run26, old feature29 MachO
1693d0... unchanged/no new APIs. iOS arm64 ARCHIVE compile/symbols only, NOT
new final app linkage/sign/install/device execution. Raw profiles/PCs private.

NEXT implement/qualify actual genuine unauthenticated Steam/CEF graceful exit
with joined guests/native workers and profile release, then real signal/root/
memory/storage boundaries toward Madeira. No actual licensed game/return;
bridge125. Child registry still4096 cumulative, no restart epochs, failed pre-
exec cleanup lacks returned-call receipt: don't call phase6 safe. No complete
Linux teardown or STABLE_SUCCESS/unload. Full Air UI+game+return goal ACTIVE.

One fresh readonly Air old23/4952+B265FEBE alive; no device input/stop/install/
restart/auth. Prior one-time25 retirement choice PENDING; don't repeat/infer
continue/time consent or substitute29. Preserve console29282 noCtrlC, native
viewer and all auth/games/saves. Capped kernel/updater4942 status not current
exit proof. Lab29 unsigned, host-qualified v3 trace only;28 tracer obsolete.
CLI only/no Macunlock/security/credentials/Guard/Valve/FEX changes. Main2ac39be
and all other worktrees/installations preserved.

--- Historical Run26 publication context ---

# Current published source checkpoint: 5cfce802f932f7fad6fc43e1d25efaa28552bafc

Source/docs checkpoint signed off and remote-readback verified22:02EST Nov9.
Branch experiment/linux-steam-madeira-ipad, origin kuscholar/iDeck. Main still
2ac39beff91251d36f3ad6331d3f8402b3c10e18. Per-run parent82b7861+dirty fields below
refer to exact test-time snapshots; use git status/rev-parse for current state.
No binary/auth/rootfs/profile/Valve payload published, no Air installation or
restart. Read Run26 evidence next. NEXT real implementation is explicit
cooperative profiler stop and actual provider join/resource cleanup; preserve
the unanswered25 retirement choice and active Air session. Full genuine Air
Library/BPM/input, licensed Madeira game/return and repeated stability remain
required. No STABLE_SUCCESS/unload or goal completion.

--- Run26 test-time evidence before publication ---

# Latest Run26: native auxiliary join/TLS ownership verified on HOST, not app linked

Read EVIDENCE.run26/latest MD and private run26/full-controls-v2 FIRST. Previous
turn PROGRESS: genuine host Steam login and fixed input/erase, not Air/game.
New NativeWorkerJoins.c/h + builder --join-workers: managed joinable timer/
profile/TTY via owned reaper, forwarders retain original join owner captured
before join. Slots reused ONLY after actual pthread_join including TLS; seal
closes starts, finish joins reaper, sticky errors cannot certify completion.
No new cancel/detach/reset. One native owner/lifetime, not runtime permission.

10 ASan/UBSan controls PASS: held TLS with counter0 (including actual pinned
timer), original native-forwarder owner/return37 through real ARM64 ELF,8slots
reused10008joins/4producers,1000 creation-fail rollback, failed-join no false
quiescence, real timer/TTY/ordinary16. TTY calls source's EXISTING private-pipe
cleanup cancel; no user-terminal/device input.7 old default regressions pass.
Default4 provider sources byte-identical and counter text identical/no registry
reference. New iOS arm64 OBJECT compile only; NOT app/Xcode-linked, installed,
Air-tested, complete Linux stop or game. Feature29 actual MachO1693d0... intact,
registry symbols absent. Full source/hashes/builds/tests private run26.
Three actual TSan TLS/owner/concurrent-reuse controls also pass; specific HOST-
injection iOS compile refusal verified. Not blanket LinuxRunner race coverage.

IMPORTANT next gate: actual old profiler test STILL shows sampler1 after guest
end; source loop infinite. Implement explicit cooperative profiler stop in
copied archive then real provider test; don't fake quiescence or call counts
TLS completion. Child-guest join prototype separately still4096 cumulative
identities/unlinked. Native worker active slots now reuse; no frontend epoch/
reset/resume API. Timer original ignores create failure; qualify before app
enablement. Need real guest shutdown, signals/storage/global cleanup, legitimate
Madeira linkage/auth/game/return. Bridge125 NO GAME, no success sentinel/unload.

One fresh readonly Air query old23/4952+B265FEBE alive. No device input/stop/
install/restart/auth. Prior one-time25 retirement question PENDING, don't repeat
or infer continue/time approval/substitute29; console29282 noCtrlC. Old caplog/
updater4942 status not current exit. Safe session end/explicit reply before
selected25 health/discard, then separately selected v3 window trace if needed.
Lab29 unsigned, host-qualified probe only;28 probe obsolete after actual v2
loader defect (not earlier Air white root cause). Preserve raw QR/screenshots.
HEAD82b7861/experiment branch, origin kuscholar/iDeck, main2ac39be/other worktrees
preserved. Source uncommitted outside weekday22–08. CLI only, no Macunlock/
credentials/Guard/security/FEX/Valve changes. Goal ACTIVE/full UI+game+return.

--- Historical Run25 context ---

# Latest Run25: real HOST Steam login/input confirmed; diagnostic v3, Lab29 unsigned

Read EVIDENCE.run25/latest MD and private interactive-host/evidence.json FIRST.
Prior28 build success was NOT Steam proof. Actual v2 host Steam ended125; real
RTLD_LOCAL plugin control distinguishes plain0/traced125, global0/0. This is a
PROBE defect, NOT earlier Air white-screen root cause. Do NOT deploy28 tracer.
V3 uses RTLD_NEXT then fixed-soname NOW|NOLOAD|LOCAL existing libX11 reference;
no new DSO/global promotion/Valve/FEX/GPU/assertion changes. One handle retained
changes Xlib unload lifetime; not transparent all-loader/unload qualification.
Numeric phase2 routes1/2 or fatal-125, same bounded partial stderr coverage.

All4 scope cases now0 with local plugin visibility preserved; real Xlib normal/
fork/cap plain-v-traced reports/pixels match. Actual VFS8modes/23checks pass.
ELF SHA b24c76df23870634a81e29ef893f4359d71234f3fc86b2db4600d44bb1a6b432.
Genuine HOST Steam login visibly rendered twice; SECOND held-live session shows
fixed ideck-test insertion then Backspace-clear, each22packets and separately
inspected screenshot. No real account/password/Guard/submit. Raw QR screenshots
are PRIVATE, never publish.60 parsed actual Steam/webhelper rows/4guestPIDs;
zero OBSERVED false attributes, not complete coverage/no-fault proof.

First observer ended220s, then native/port absent; initial zero-packet input
probe INVALID as Steam input failure, disappearance cause unproven. New owned
parent-held observer keeps runtime alive for UI, then intentionally stops ONLY
its own child on stop-request. Second host44845 ended by owner SIGTERM at242.386s,
not crash/clean-teardown/Wine-handoff proof. No current HOST test remains.

Source29 explicit flag+launch argument uses path/markerV3. Full feature/default
iOS builds and FINAL linked symbols/resource hashes pass; current generic xcode
products DEFAULT29, immutable feature run25/lab29-unsigned. Feature MachO1693d0...
Lab29 NOT SIGNED/INSTALLED/DEVICE TESTED. No ordinary baseline delta. Full evidence
source/artifact hashes private run25; source uncommitted outside weekday22–08.

ONE Air readonly query confirms old23/4952+B265FEBE; preserve current session.
No Air input/stop/upgrade/account action. Prior one-time25 retirement question
PENDING; don't repeat/infer continue/time consent or substitute29. Console29282
noCtrlC. Capped kernel/updater4942 status not current exit. After actual end/
explicit approval qualify selected25 health/discard A/B; v3 trace only separately
selected next. JoinableGuests still unlinked partial child prototype, not full
native stop/TLS/auxiliary-worker/signal/storage reset. Need legitimate Madeira
linkage/auth/game/return; bridge125 NO GAME. No STABLE_SUCCESS or scheduler unload.
CLI only, no Macunlock/security/credentials/Valve/FEX changes, goal ACTIVE.
Main/other worktrees/accounts/games/saves preserved; origin kuscholar/iDeck
branch experiment/linux-steam-madeira-ipad HEAD82b7861, remote main2ac39be.

--- Historical Run24 context ---

# Latest Run24: explicit Xlib diagnostic Lab28 signed, NOT installed

Read EVIDENCE.run24 and latest MD first. Full feature/default Xcode, actual
VFS8modes/23checks, resource11cases, ordinary byte-identical launcher and host
ARM64/protocol regressions pass. Diagnostic build flag AND explicit argument
linux-steam-window-trace required. Ordinary frontend is unchanged even in the
capable build. Preboot trusted bundle ELF -> /ideck-diagnostics, no live injection.
Actual Steam namespace/trace activation is UNVERIFIED. Final linked/source/sign
hashes in run24; signed28 immutable run6/signed-lab28. Current xcode products
DEFAULT28, do not mistake them for feature candidate. Discard/gameFile off in28.

Run22 diagnostic stub collided with preexisting glibc-start.S; restored original
EXACT HEAD, new xlib-glibc-start.S; three rebuilt controls byte-identical run23.
No runtime/helper rewrite or historical artifact modification.

Air23/4952+B265FEBE preserved and last readonly identity still alive. Current
white-screen/root cause/stability unresolved. Prior one-time retirement25 async
question PENDING, don't repeat or infer consent/substitute28. No console29282
CtrlC. Capped old log/updater4942 status not current exit proof. Next independent
step: real unauthenticated host Steam loading/trace, then safe selected Air
experiment only after actual end/absence or explicit reply. Bridge125 NO GAME;
full native stop/storage/signals/legitimate Madeira execution/return still open.
CLI only, preserve all auth/games/saves/main/vendor/FEX/Valve; no Macunlock.
HEAD82b7861, origin kuscholar/iDeck; outside weekday22–08 UNCOMMITTED/UNPUSHED.
Goal ACTIVE, no STABLE_SUCCESS/unload.

--- Historical Run23 context ---

# Latest Run23: v2 numeric Xlib lifetime tracer host-verified, NOT app integrated

READ EVIDENCE.run23/latestMD FIRST. Prior22 PROGRESS: real wire+libX11 pixels
matched; Air23 stillWHITE after one F1 menu key. No visible UI response/focus
proof. No current-session stop/restart/upgrade/auth action. Exact23/4952 B265FEBE
was reverified22 and again18:06EST23; no stop/upgrade. Current library/game/stability remain unverified/failed.

Own ARM64 .so wraps ONLY XGetWindowAttributes/XDestroyWindow, real argument/
output/return forwarding and errno save/restore by source. No XError handler,
assertion/mapping/GPU/Valve/FEX patch, credentials or new native thread. V2 logs
fixed numeric PID/TID/call/window/op/phase/result/time to existing PRIVATE stderr;
no owned fd/lock. Explicit512KiB budget/omission marker; forkcopies/CLONEVMshares,
so cap/short/interleaved/absent rows never prove completeness or no failure.
RTLD_NEXT/LD_PRELOAD propagation in real Steam NOT yet established; missing real
symbol exits diagnostic125, never fabricates Xlib success. Not for live injection.

Four actual HOST ARM64/distro-glibc/libX11/Xvfb controls PASS: normal/stress plain
versus traced complete reports/pixels EXACTLY match. Warmup root query BEFORE
fork then independent clients. Normal130/128 rows;33/32 get-success,16 expected
get-failure and16 destroy each. Stress adds4000 successful queries EACH, caps
parent524122/child523976 numeric bytes, then completes same pixels/counts.
FNV hashes4133264837/658546117. Build script reproduces exact3 artifact hashes.
V2so SHA333057792adbb13e10a88219b09d422a2e5fa356ef860b35f2e88a4a74d56c19.
Private run23/compiled-v2-source,v2-controls/evidence.json,repro-build. Own source
only. V1 passed tests but file-handle ownership design superseded BEFORE appuse;
old sources/artifacts preserved, NOT actual Steam failure. run22 old5 sourcefiles
reconstructed aftertests, verified against ALL recorded hashes, snapshot private.

NOT in project/app/Steam launcher/signed25–27/device root; no new iOS build or
install this run. NEXT actual implementation: explicit defaultOFF build+runtime
opt-in, signed-bundle ELF payload, guarded preboot VFS installer, fixed Steamchild
LD_PRELOAD environment. Prove final linkage/resource/defaultabsence, then actual
selected Steam processes/events (not just load markers). Keep ordinary path and
all auth/game/save/production state intact; no blanket injection into live23.

Prior one-time retirement25 question remains PENDING. Don't repeat or infer
consent from continue/time. Preserve current23/CLIconsole29282 noCtrlC; capped
kernel/old updater4942 status not current exit. After real end/absence/explicit
approval, qualify chosen25 health/discard A/B first; don't silently substitute.
Then native policy27/actual SteamPlay, complete native stop/storage/signals and
legitimate Madeira game/return. JoinableGuests21 only unlinked childprototype,
not full teardown/reset. Bridge125 NO GAME. No success or scheduler unload.

HEAD82b7861, origin kuscholar/iDeck experimental worktree; main/other worktrees/
apps/account/games/saves/vendor preserved. Outside weekday22–08, edits uncommitted.
CLI only, no Macunlock/security/credentials/Guard or Valve/FEX modifications.
Goal ACTIVE, no GO/completion. Raw ELF/distro/Valve/log/profile/auth stays private.

--- Historical Run22 context ---

# Latest Run22: raw X11 AND real Xlib window/pixel controls PASS; Air still WHITE

READ EVIDENCE.run22/latestMD FIRST. Prior21 was PROGRESS (joins/TLS + white frame).
Exact Air23/4952+B265FEBE reverified before test. One F1 menu press/release after
host controls ended,2 packets written; actual native screenshot remains WHITE.
No visible UI response/focus qualification. Legacy nav utility's hardcoded
visually-verified scope is WRONG for this run; ignore it, use screenshots.
No exit/restart/install/auth/Guard/data-transfer or active-session termination.

New real ARM64 diagnostics: raw core-X11 wire versus distro libX11/glibc through
own glibc-start.S, two process/client connections each16 windows on own Xvfb:97.
Both PASS with identical counts and per-client FNV pixel hashes4133264837 /
658546117: each control32 windows,64 live attributes,32 expected destroyed-window
BadWindow errors,32 images/65,536 pixel comparisons. Host durations2.994/3.622s,
NOT iPad performance. NEW private unauthenticated root clones, VFS-installed own
ELFs, no Steam/auth launch or host SQL metadata fabrication. Original root/Air
unchanged. First sandboxed server bind failed/setup placeholder+ENOENT; fresh
normal socket access in a NEW root passed. Do NOT call initial failure Air fault.

Rejects broad basic-X11/live-window/Xlib/pixel failure as sufficient HOST cause,
NOT Chrome ownership race/copied-archive pressure/sharedmem/GPU/common decoder/
Air-specific causes. Steam's logged XGetWindowAttributes failure may be stale
window or another failure; no root-cause/fix claim. Diagnostics NOT in app, no
new app build/install. Exact source/ELF/lib/package/log/screenshot hashes private
run22 and EVIDENCE. Source only; no Valve/game/auth/profile binary in Git.

Prior retirement25 question still pending; do not repeat or infer permission from
continue/time. Current23 kernel log capped, updater4942 status not current.
Preserve CLIconsole29282 noCtrlC. After genuine end/absence/explicit approval,
bounded25 health/discard A/B then actual SteamPlay policy27; don't silently
substitute27 for pending25 choice. Signed25/26/27 unchanged/uninstalled.

21 JoinableGuests remains UNLINKED prototype, only child pthreads/TLS and4096
cumulative nonrecycled slots. Auxiliary workers, signal/global/mount cleanup,
storage lease and legitimate Madeira/Windows Steam auth remain open. No Wine
permission/reset certificate from zero counts/joined children. Bridge125 NO GAME.
No stable Library/BPM, licensed game/return, full app/control qualification yet.

Branch experiment/linux-steam-madeira-ipad HEAD82b7861; primary/main and other
worktrees/apps preserved. Vendor d1419782 pristine. Source UNCOMMITTED outside
weekday22–08. CLI only, no Macunlock/security/FEX/Valve/credentials changes.
Goal ACTIVE; no STABLE_SUCCESS/unload. Next concrete work: narrow Xlib lifetime
instrumentation/current long-session pressure discriminator and complete native
handoff; keep full UI+game/return goal, not passing test subsets as completion.

--- Historical Run21 context ---

# Latest Run21: actual Air white-screen; child-native join prototype verified on HOST

READ EVIDENCE.run21, white-screen-evidence.json private summary and latestMD FIRST.
Previous turn PROGRESS (file policy/feature-default27/signed candidates). Current
Air23/4952+B265FEBE exact identity reverified17:19EST. Fresh native screenshot AND
independent passive shared RFB frame are WHITE with cursor. Steam logs continue
updating; exact source XGetWindowAttributes failed for window at21:23. Not proven
original cause/death; may be stale windows/commondecoder/server/rendering. Broad
crash word counts are INVALID as crash events, rejected. No input/auth/Guard,
stop/upgrade/restart; viewer preserved, no pairing operation. Private run21.

UNLINKED JoinableGuests.c/h plus --join-guests copied task-archive option:
tracked JOINABLE child pthreads, seal creations under mutex, native owner and
actual joins include TLS completion. Four ASan/UBSan HOST controls PASS: actual
TLS held after entry return/join waits;1000 native creation failures no handle
leak; ordinary ARM64 ELF16 with2registered/2joined; real orphan join waits2011ms,
late marker then exists,1registered/1joined. Child ended naturally, no signal.
Default generated task.c byte-identical prior default;3 existing lifetime modes
PASS, ordinary16 included. iOS arm64 OBJECT compiles only; not an app/device test.

NOT full Linux teardown: timer/profile/TTY/forwarder TLS/ownership, mappings,
global mounts/signals, writers/storage lease still open. Registry cumulative4096
slots not recycled, so NOT ready for long Steam lifetimes. No cancellation,
detach/reset, timeout workaround or Wine permission. Source27 app snapshot
predates this UNLINKED generator option. Signed27 unchanged/uninstalled, as25/26.

Pending prior ONE async question: may retire only live23 and install25? No reply.
Don't repeat or infer approval from continue/time. Capped kernel/old updater4942
status doNOT prove current exit; CLIconsole29282 noCtrlC. After actual end/absence
or explicit approval, qualify25 health/discard A/B first. Pending choice is25,
don't silently substitute27. Then actual SteamPlay native policy request27 and
full lifecycle/storage/legitimate Madeira launch/return. Bridge125 still no game.

Remote main2ac39be/experiment82b7861 reverified17:23EST. Vendor d1419782 pristine,
primary/other worktrees/apps/accounts/games/saves unchanged. Source UNCOMMITTED
outside local weekday22–08. CLI only, no Macunlock/security/credential/Valve/FEX
change. Goal ACTIVE; no STABLE_SUCCESS/scheduler unload. Independent next work:
auxiliary native worker joins/stop ownership and current X11 failure discriminator,
not more repeated build-only claims or assertion suppression.

--- Historical Run20 context ---

# Latest Run20: signed27 ready; native file policy host-verified; live23 preserved

READ EVIDENCE.run20 and latestMD FIRST. Prior turn was PROGRESS (health25, real
library-path parser). This run adds native file capability/policy integration,
48 ASan/UBSan controls,3 actual host ARM64 helper/bridge+health controls,7 logging
modes/ordinary16/protocol and6 resource-phase cases PASS. Diagnostic125 still
NO GAME. No actual Steam Play, ownership/Wine/game/return/stability proof.

One read-only CoreDevice query revalidates exactAir23/4952 executable B265FEBE-
DE84-4F31-AB6A-235C8BF6F8F8. No device input/stop/upgrade/restart/data/auth action.
Prior async question to end only this experiment and install signed25 PENDING.
Do not repeat or infer consent from continue/time. Current cappedlog and updater
4942's status are not fresh exit evidence. Preserve CLIconsole29282, noCtrlC.

27 has explicit LINUX_LAB_GAME_FILE_POLICY=1 (requires compat/frontend/nativeLog).
Registers trusted native LinuxSteamRootFS/data fd before guest, follows only two
fixed common roots, refuses native symlinks/nonregular/aliases/unsupportedPE.
Files are read-only, metadata/path revalidation NOT an atomic freeze/license.
Only counts/AppID/errno/library/machine in atomic health; game_launched=false.
No shell/Wine launch, arbitraryroot, credentials/args/path logging. Still one
native lifetime; full stop/writer lease/signals/TLS and Madeira auth needed.

Default26 resource audit FAILED despite compiled default success: helper was
always copied. Fixed Xcode phase now explicit-opt-in; removes only3 generated
files on reuse, preserves unknown files. Source bumped27; full default27 excludes
all experimental policy/health/discard symbols/markers AND tool resource. Full
feature27 linked marker/symbol/resource hashes and exact Air/profile deep-sign
PASS. Signed27 SHA c4336e4ff9c08bd25215d4624a4e2d0333c59fd7c0e7742f467887896e549cde.
Private run20/compiled27-source, lab27-unsigned, final-linked27.json; disposable
run6/signed-lab27/LinuxLab.app. 25/26 preserved; NONE newly installed. Current
xcode output FEATURE27. Pending user choice concerns25, don't silently substitute27.

Actual UI baseline remains genuine user-auth LinuxBPM/Library40 in16/17, with
severe latency/memory pressure. Air policy/discard/health25–27 untested. Native
file parser is conservative ASCII/.exe/singlylinked; no full PE verification or
Steamworks licensing. Linux login is not Windows Dock login; never transfersecrets.

HEAD/remoteexperiment82b7861, remotemain2ac39be reverified unchanged; source edits
UNCOMMITTED outside local weekday22–08 window. Vendor/LinuxRunner d1419782 pristine,
no FEX/Valve/primary/security/lock changes or Macunlock request. Goal ACTIVE, no
STABLE_SUCCESS/unload. Next after genuine23 end/approved retirement: bounded25
health/discard memory+UI A/B, then actual SteamPlay policy request27, then full
native shutdown/storage lease and legitimate Madeira game/return. Continue
independent safe implementation while current user session is preserved.

--- Historical Run19 context ---

# Latest Run19: signed25 ready, active-session approval PENDING; source26 parser prepared

READ EVIDENCE.run19 and latestMD FIRST. Exact Air23/4952/executable B265FEBE-
DE84-4F31-AB6A-235C8BF6F8F8 verified09:46EST, screen genuineAway. Kernel log is
CAPPED; old result10752/zero entries belongs updater4942. No current normal exit
proof. Preserve this live session/auth/games/saves. CLIconsole29282, noCtrlC.

ASKED ONCE via async question: may end this specific active experimental session
and install concrete signedLab25, because user prohibits restarting active tests.
Reply PENDING. Do not repeat or infer approval from time. If user approves, verify
current exact identity first; only that Lab process may end. No other app, logout,
erasure, security/lock operation or Macunlock request. If current actually ends,
fresh authoritative absence/completion can allow already-authorized isolated
upgrade; never use stale updater result, capped absence or observer timeout.

25 adds current session-specific atomic health JSON in NativeDiagnostics,
health_file in receipt. Updates every10s even after append4MiB cap; PID/build/
native_log+sequence/time+phase+limited counts+self CPU/footprint. Schema2 result
reports now carry identity too. Counts0/initial-returned doNOT grant full cleanup/
Wine permission; missing/stale health is not death. Seven host modes incl cap/
collisions/symlinks/fork/atomicreader PASS; ordinary16 and task progress controls
PASS, affected unitsASan/UBSan only. Full feature/default25 builds, finalsymbols/
markers/defaultabsence and exactprofile deep-sign PASS. NoAir25 validation yet.

Candidate: private run6/signed-lab25/LinuxLab.app, signedSHA
ba05a3b0ca88943ec002dc2329a3dbf8cce877219afae2c61820e30ba108c9c0.
Immutable source/artifacts run19/compiled25-source, final-linked25.json.
Do NOT install current xcode output (it is DEFAULT25). Signed24 also preserved.

After25build, sourceCFBundleVersion bumped26: actualAir library metadata ONLY
/Steam, while old bridge fixture only/mnt/ideck/SteamLibrary. Host syntax parser
now accepts exactly both fixed/common roots, preserving per-install containment,
hostileprefix/traversal/arg checks. ASan/UBSan protocol tests PASS. This fix is
NOT in signed25, no26Xcodebuild. Guesthelper/VDF unchanged, diagnostic125 only.
No real SteamPlay/ownership/Wine/game/return or repeated stable operation.

HEAD82b7861, remote main2ac39be unchanged. Scoped editsUNCOMMITTED outside local
weekday22-08 window. Keep everyotherworktree/app/account/save/privateartifact.
No FEX/Valve/vendor edits, no auth transfer, JIT activation or combined release.
GoalACTIVE; no STABLE_SUCCESS/unload. Next actualAir25 A/B after safe session end;
independently native path capability/launch lifecycle toward real Madeira.

--- Historical Run18 context ---

# Latest09:41EST Nov9: preserve live23;24 compiled/linked/signed, NOT installed

Actual4952/executable B265FEBE-DE84-4F31-AB6A-235C8BF6F8F8 reverified on exactAir.
Real saved-authBPM home, Ratatan details, Steam menu and full Library40 verified,
but severe delay/incomplete areas and pressure FAIL stable operation. No Play/
Install or account action. Steam Power focus+Return has NOT established exit;
lastscreen genuine Away/screensaver. No user test forcibly stopped/reinstalled.

IMPORTANT current23 kernel log reached4MiB CAP after last1560s resource sample.
Repeat identical2383rows/820warnings is HISTORICAL capped data, NOT fresh health,
no-fault, exit or quiescence. Old last-runtime-session10752/zero workers is4942's
updater result, NEVER use it for4952. CLIconsole29282 remains alive, don'tCtrlC.
Do not install over this live session merely because candidate ready. Native
process presence also does not prove guest Steam responsive or still running.

24 full experiment build SUCCESS, final actual sys_madvise callsite+symbols/
markers inspected. Savedimmutable run17/lab24-unsigned, final-linked24.json,
compiled24-source. Existing exact Air/profile disposable signed+deepstrict:
run6/signed-lab24/LinuxLab.app, signedSHA eac5fd463bccdbe437dbd9280626ab75cc22b19de45a5005d2178d0f4f321fc9.
Full default24 build/final absence of discard markers also PASS; missingflag
combination refuses beforebuild. 80hostchecks pass (22normal/22failure/20lazy/
16ordinary); samealigned host grouped64MiB discard releases66699336bytes vs0
baseline, eagerpartial0deliberately. NO Air24 reclamation/UI/effect validation.

Read EVIDENCE.run17/run18+latestMD. BranchHEAD82b7861, source editsUNCOMMITTED
outside weekday22-08 window. Keep main/everyotherworktree/app/auth/games/saves.
No FEX/Valve/vendor/security/JIT/cap edit, credentials/Guard/lock automation or
combined binary distribution. CLI only, never requestMacunlock. GoalACTIVE,
bridge125 remains diagnostic/no game/no return/no STABLE_SUCCESS/unload.

NEXT discriminate actual normal Steam session completion/absence and preserve
if still active. Then only isolatedLab24 upgrade and actual Air memory/request/
replacement/UI A/B. Do not count successful build/host/scripted packets as device
success. Future long sessions need an independent current identity/health receipt
because bounded kernel log saturation removes later exit/resource evidence.

--- Prior run18 context ---

# Run18: real Air Library/BPM works slowly; conservative discard candidate24 building

Read EVIDENCE.run17/run18 and latestMD FIRST. Main/pins unchanged; branchHEAD
82b7861, scoped edits UNCOMMITTED outside allowed weekday22-08 window. Preserve.

CURRENT actualAir23/4952 (revalidate; console29282), same freshtest app/prefix.
Saved-authSuccess14:10:01UTC without credentials/Guard. Genuine BPM home,
Ratatan selection/details, full Steam menu, and actual Library AllGames40 /
Installed0 visually verified. Input/render delay MINUTES and at947s~2.62GBpeak/
820warnings: NOT stable. KeyboardRFB packets != actual response; await frame.
No Install/Play/account actions; bridge125 still diagnostic, no Wine/game/return.
Testing Steam's visible normal ExitSteam route to end this bounded UI session.
Do NOT native-kill/reinstall just because candidate ready or observer timesout.

Host prototype PrivateDiscard.inc replaces ONLY whole exclusively owned private
anonymous backing; bounded64MiB/try-write-lock, allocateALL beforecommit, exact
refcounts/offsets, nofile/shared/COW/exec. Preserve flags/reservations/logical
account, invalidate code/generation, releaseold. Busy/unsupported/failure falls
back to original. NoMAP_FIXED/mprotect/cap/FEX/Valve/vendor/security edits.
Normal+second-allocationfailure controls22each, realARM64lazy20/ordinary16 PASS;
concurrency100cycles and busy-lock refusal covered. ChangedunitsASan/UBSan,
rest not fully. Earlier fixture/null-exefile/Bash3/double-read failures retained
and corrected; first tight-reader timeout prompted nonblocking optimization.
Same aligned64MiB host test: baseline0 reclaimed both; prototypegrouped lazy
66699336bytes released, eagerpartial deliberately0. HOST, not Air fix proof.

DEFAULT OFF LINUX_LAB_PRIVATE_DISCARD=1 requiresstats1/lazy1;24 runtime marker+
numeric replaced calls/guestbytes. Host-only option still refusesiOS; separate
explicitexperimental option supports candidate. Full24 build firstfailedmissing
CMAKE, now rerunning with preparedCMake. NOT installed. Current23 unchanged.
Before any new build use CMAKE=$privateparent/bin/cmake (see buildflags/docs).
Snapshot actual compiledsource/finalsymbols/hashes, sign with exact existing
Air/app/cert/profile only; do not infer linked/signed/app effect from source.

Continue CLI ONLY; never ask Mac unlock, automate credentials/Guard/trust, or
modify security/locks. No success sentinel/unload; actual licensed game+return,
physical touch/Bluetooth and repeated stability remain open. Preserve every
other app/account/game/save/worktree. Candidate24 may deploy only after current
actual Steam completion/absence is verified, not a stale updater result.

--- Historical run17 context ---

# Run17: Lab23 installed; genuine Air22 Big Picture home verified once

Read EVIDENCE.run16/run17 and latest MD FIRST. Branch parent82b7861; main/pins
unchanged. Real22/4057 saved-authSuccess02:19UTC + own Big Picture icon click and
scripted Return onboarding => actual full genuine Big Picture HOME screenshot
run16/after-finish-guide.png. No credentials/Guard/security action.1325s sample
peak2.8877GB/483warnings/~1.975CPUcores: NOT repeated stable Library/navigation,
physical touch/Bluetooth, game or return. Bridge125 still diagnostic.

Nov9 old4057 absent, cause unknown. New4320 foregrounded without termination,
actual completed ordinary16/status0 screen/current receipt. Identity-verified
completed4320 retired, absence confirmed, then ONLY isolated Lab23 upgraded with
existing exact Air/app/cert/profile/expiry/deep-strict checks. Auth/root/games/
saves and every other app intact. CLI only, NEVER request Mac unlock.

23 observation-only default-off LINUX_LAB_MADVISE_STATS requires NativeLog1.
Copied pristine mmap unit wraps original syscall unchanged, counts numeric
requests/bytes. Host64MiB DONTNEED zeros contents but reclaims0bytes (eager/lazy),
munmap releases; not proven sole Steam cause. Five log+ordinary16 and counted/
no-discard host controls pass; affected units ASan/UBSan, rest not fully.
Full feature23/final Mach-O markers/deep-sign PASS. Full default23 Xcode and
final absence of experimental symbols/markers also PASS (authorized build; initial
sandbox build stalled and only that own xcodebuild was stopped).

CURRENT actual23 post-update Steam PID4952 (REVALIDATE), console29282,
private run17/active-session23-postupdate.json/collect-native.py. Own4942 updater
initial tid2 exit10752/currentresult guest0+worker0 verified before retirement;
afterabsence freshSteam. Saved authSuccess14:10:01UTC, desktop header rendered,
black maincontent. At181s footprint2.362GB/0warnings,2725DONTNEED calls/
1021263872requestedbytes (not unique/reclaimed). Fixed Big Picture icon click
through shared app-local USB RFB underway; don't infer UI success from packets.
No credential/Guard/account/security action. Preserve this live session; never
reuse updater result or CtrlC console.

Run17 source+evidence uncommitted outside weekday local22-08 window; leave so.
No FEX/Valve/vendor/main/security edits or combined binary distribution.
No actual game/return/stability, no STABLE_SUCCESS/scheduler unload.

--- Historical run16 context ---

# Run16: Lab22 installed, fresh launch pending;21 GPU1 black not fixed

Read latest EVIDENCE.run15/run16 FIRST. Main/pins unchanged, parenta395868.
Actual20/3845 SIGKILL with~2.989GB/26warnings. Only after absence installed21.
Actual21/3992 updater exits42/counters0, rechecked before retirement. Fresh
21/4025 helper really gets --disable-gpu/--disable-gpu-compositing.650s sample
~853MB/peak994MB/0warnings/0.215CPUcores but BLACK guest/cursor, no UI success.

IMPORTANT failed debugger caveat: no actual stack. SB select returnedStarted;
hyphenated script refused. Standard CLI still state2Attaching/0threads, detach
false; immediately later noLab + SIGKILL9. Confounded by debugger attempt, NOT
spontaneous Linux/pressure crash evidence. No further attach attempts. No
credential/Guard/security/lock action. Use in-app numeric sampler instead.

Lab22 only adds LINUX_LAB_NATIVE_LOG opted-in bounded nonblocking task sampling
every10s (1024IDs/128rows, skipbusy/truncated explicit). Numeric IDs/wait flag/
lastsyscall/progress counters; no names/argv/registers/addresses/payload. Writes
after unlocking; snapshots best-effort, last syscall can be stale. Default stub
empty.5host log modes+real ARM64 live wait/touch/unmap/contended-lock checks PASS,
wrapper/log/task hooks sanitized, rest not. Initial test scanned unrelated kernel
address lines; corrected new-row scope, NEW run PASS. Full22 feature/default
build/final payload checks, signed/deep-strict PASS.

22 installed ONLY after exact4025 absence, same isolated freshtest/auth/root/
games/saves. Fresh launch CLI console14583, private run16/launch22-steam.json
and steam22-console.log. ACTUAL new PID4056/build22 receipt verified;11 real numeric task samples
on Air and screenshot shows legitimate updater extracting package.110s resource
window, no warnings, peak991791880bytes. This is NOT CEF/Library/login success.
FIRST collect current completion/progress before touching4056. Source noarg can
launch diagnostics: don't infer mode from requested args. If genuine updater42,
verify completion/current identity before retirement, then after absence fresh
Steam. NEVER reuse stale updater result, PID or overwrite live test.

Full Library/BPM/input/Play->licensed Madeira game->return/repeated stability
remain absent; bridge125 diagnostic. No FEX/Valve/vendor/JIT/cap changes, no
Mac unlock request, no auth transfer/automation or combined-binary release.
Keep task active, no STABLE_SUCCESS/unload. Private raw artifacts excluded.

--- Historical run14/prior context ---

# Run14: real20 CPU/classes active;21 CEF GPU A/B prepared, NOT installed

Read current EVIDENCE.run14 and latest investigation FIRST. Primary/main/pins
unchanged; branch source parent9c69a1b. Actual19 Steam3640 endedSIGKILL9 after
443.001s, ~2.9847GB footprint/21.55MB available/15warnings. Genuine saved login
Success-OK00:59:02 and account header verified, contents black; no Library/input
success. Fixed Library/View clicks only move pointer; no passwords/Guard.
ActivityMonitor ended0.988s disconnected/onlykernel, no app CPU metrics.

20 adds ONLY private public self CPU + existing independent atomic Linux counters.
Full feature20 build/final markers/sign/install;5 logging host modes+16 real
controls and default-off iOS unit Werror PASS. First3801 was actually completed
ordinary16, NOT Steam. Verified completed+retired it. Fresh3836 Steam updater
returned42/counters0; verified completed+retired it before post-update launch.

CURRENT actual20 Steam PID3845, install9BB06401-21A9-40BF-A202-C0ACE2F64FA8.
REVALIDATE; console18291; native kernel-3845-341595-865524000.log. Private
run14/active-session20-postupdate.json. At229s CPU647.19s=2.826native cores,
footprint2.271GB/peak2.406GB,3warnings. Logical anon582571pages, codewords105.9MB,
13 tables,17cap/12pressure flushes. Noncoherent logical counters != footprint,
codewords exclude metadata/disconnected blocks, no sole-root-cause claim.

NEXT preserve this active test and collect complete real UI/resources/exit.
Prepared21 adds default-off LINUX_LAB_CEF_DISABLE_GPU=1 -> official Steam
-cef-disable-gpu ONLY (current actual GPU uses ANGLE/Mesa llvmpipe). Full21
build/final launch+policy/CPU markers verified, shell command on/off syntax checks
PASS, signed/deep-strict copy ready, NOT installed/device-qualified. Existing
working target/root/auth/games preserved. Do not install/restart while3845 active
or call compilation an effective GPU-path/content fix. After genuine end, test
actual helper switch + real Library/input/memory/CPU before further changes.

Noarg still diagnostic: actual launch mode must be observed, not assumed from
CLI request. Old updater42 file belongs3836, not3845 result. Saved20 immutable
unsigned and21 candidate private run14; reconstructed20 source is explicitly
reconstructed, not build-time snapshot. No private entitlements/JIT claim, no
Valve/FEX edits or credential/Guard/Mac-unlock automation. Bridge125 remains
diagnostic, no game/return/repeat stability. Keep schedule active; no success
sentinel/unload. Preserve every unrelated worktree, main, app and private data.

--- Historical run13 and prior context ---

# Run13: Lab19 grouping deployed; updater42 completes, fresh Steam active

Read latest EVIDENCE.run13 and investigation FIRST. Source parent ca8216c, main
unchanged. LINUX_LAB_LAZY_PAGES=1 copied memory.c co-materializes absent neighbors
within same native-page group AND SAME reservation under existing lock; existing
data refcount ownership, COW/shared/JIT/logical cap preserved. Default off.
Host64MiB lazy delta68517936 vs eager67158064 (1.02025x vs old4.0324x). Actual
ARM64 base/grouped20 lazy contract + base/grouped16 ordinary controls PASS,
wrapper/grouped memory unit sanitized; remaining archive not fully sanitized.
Full feature19 build/final linked lazy+log+scene markers/sign/deep-strict/install
PASS. Full default19 build/final absent lazy/log bridge PASS.

Exact same Air/app/profile/certificate checked before upgrade, prior3600 visible
completed16/status0. Actual19 PID3625 completed official Steam extraction/update,
returned raw10752(exit42)/guest0/worker0, peak1018481440/0warnings during217s.
This does not prove whole-Steam stability; update state differs from18. Only
AFTER exact completion verified, combined terminate/relaunch refused10004 and
no new PID/receipt. Plain launch AFTER verified absence succeeds fresh3640.

CURRENT active19 Steam PID3640, executable install UUID
CFAF156B-6A09-41F4-AF18-0899415498BC (REVALIDATE). Console handle37953; native
file kernel-3640-340467-766994000.log; private run13 active-session19-postupdate.json.
At78 samples footprint2.103GB/available903MB and0warnings, black guest/cursor.
Memory still growing: no stable-memory/Library/login/BPM/input success. Preserve
this actual current test; no overlapping experiment or kill for timeout. Old
last-runtime-session10752 belongs3625, NOT3640 completion evidence.

NEXT current real UI/resources/exit diagnosis. If grows to limit again isolate
next allocating layer; don't claim first fix sole root cause or raise limits.
Auth data/games/root remain intact. No credentials/Guard/Mac-unlock automation
or new login request absent genuine login screen. Bridge125 still diagnostic;
no actual game, return or repeat-stability proof. No STABLE_SUCCESS/unload.
CLI only and all older isolation/licensing/private-artifact boundaries remain.

--- Historical run12 and prior context ---

# Run12: Lab18 actual SIGKILL preceded by memory-limit pressure

Read EVIDENCE.run12 and latest investigation FIRST. Main/pins unchanged. Private
run12 real-launch18-steam.json PID3571 is TERMINAL SIGKILL9:111 samples, footprint
3004584152/available1683240 and4 memory warnings. This supports memory pressure,
not exact allocating-layer or formal jetsam cause. App scene lifecycle unlogged;
no background exclusion. Later PID3600 is a DIFFERENT unclassified instance;
revalidate/preserve before install/launch. Do not reuse stale PIDs or console IDs.

Host unsanitized actual interpreter page control reproduces4.0324x footprint
for same64MiB writes:128MiB eager67174472 vs512MiB lazy270876888 bytes. Native16KiB
vs guest4KiB independent lazy-page mmap. No runtime allocator fix yet. NEXT add
opted-in copied-memory.c native-page-group co-materialization bounded by same
reservation and absent contiguous pages, using existing refcounts. Test edges,
protection, COW and unmap before Air. No memory-limit increase, FEX/Valve edits,
blind retries or assertion suppression. Original guest cap remains.

Lab17/18 built/final linked/signed/installed in SAME isolated freshtest container;
Air17 real diagnostic PASS0/request1/guest0/worker0. Lab18 resource metrics proven
on Air, not successful Library. Default full build/bridge-absent check PASS,
5 logging controls plus ordinary regressions PASS. Source noarg still launches
diagnostics, not automatic Steam. Activity Monitor capture missed the actual
process window; NO app CPU/ledger results. Real pending human force-close question
from run11 remains unanswered; don't repeat login absent actual login screen.

Auth/games/saves preserved. Full product goal remains unachieved; bridge125
is only a diagnostic, no game or return. Keep scheduled research active, no
STABLE_SUCCESS/unload. CLI only, NEVER request Mac unlock. Preserve other
worktrees/apps/main and all private rootfs/auth/log/profile artifacts.

--- Historical run11 and prior context ---

# Run11 8eaf7b6: Lab16 installed, Air diagnostic PASS; Steam process ended

FIRST current state supersedes old Lab13 auth-wait notes: PID2676 is gone. The
new Lab13 PID3054 was activated without termination; actual screen showed a
COMPLETED ordinary16 diagnostic/status0. Only then signed Lab16 was installed
into SAME isolated freshtest container with exact existing Air profile/certificate.
No working app/root/auth/games/saves erased. Actual Lab16 compatibility PID3186
completed status0/request1/guest_entries0/worker_entries0, guest helper PASS.
This is synthetic AppID480 + diagnostic125, not licensed game or Steam Play.

Completed diagnostic was identity-verified before explicit fresh Steam PID3190.
New shared USB display observer actually works and captures genuine account
startup splash1280x800; no key/pointer/auth action. It is NOT interactive Library
or successful authentication evidence. A later observer failed and authoritative
CoreDevice then listed NO Lab process:3190 really ended. Cause UNKNOWN. Current
crash/jetsam listing has no new matching report; runtime result absent, guest log
no fatal/assertion. User question PENDING: manually force-closed or spontaneous?
Do not assume OOM, successful login, stability or an active old PID. No blind
restart. Preserve same root/account state; no new login request without UI evidence.

Worker flag LINUX_LAB_NATIVE_WORKERS=1 requires guest lifetime opt-in. Copied
archive reserves before native pthread_create and retires after original body/
nested cleanup or failed start across4 providers. Host7 modes PASS incl actual
timer/free, private-pipe real TTY, guest->harmless native handler2 forwarders,
optional profiler1 surviving guest count0, roles/underflow/EAGAIN. Actual iOS
failure-injection guard refuses compile. Full Lab16 feature/default builds and
final Mach-O markers/query + native-handler object inspected. Runtime query is
LOCAL symbol; nm -gU falsely missed it, full nm confirms link. Signal lease NOT
linked; no restart/stop/Wine permission. Original vendor/base/primary unchanged.

IMPORTANT CORRECTION: iOS Apple native-handler forwarding is real, not a stub.
Only posix_spawn is macOS-only. Older run10 inference was wrong and corrected.
Current counters exclude UIKit/RFB/TLS/VM/Mach/future starts; zero not full cleanup.
NEXT collect delayed termination evidence and wire a private native log sink:
pinned kernel LOG_HANDLER_DPRINTF writes fd666, but Lab never connects it. Keep
native log private, input tracing disabled, no credential/Guard automation.
Full genuine Library/BPM/input -> licensed Madeira game -> reliable return and
repeat stability remain required. No success sentinel/goal completion.

--- Historical run10/prior context ---

# Run10 9348bb8: unlinked native signal lease; Air13 auth pending

Fresh actual15:27 physical Air screenshot remains genuine empty Steam login/
expired QR; same native Lab13 process/executable alive. Preserve it. No install,
restart, input, credentials, Guard, auth copy or LLDB attach. Human login/input
question remains pending; do not repeat trust/Mac unlock/login questions.

New NativeSignalLease.c/.h is NOT linked into the Lab target. It is an isolated
native signal-resource component, not permission for Wine or runtime restart.
It captures original actions before Linux initialization, records exact expected
USR1/PIPE ownership, requires one native owner thread plus serialized other
signal owners, and refuses unknown/incomplete native cleanup. Foreign pointer,
mask or flag changes poison it without restoring either signal. Real OS component
fixture tests5 modes pass ASan/UBSan; standalone iOS object compiles. This is not
an iOS app build/link/device success. No actual new signed app exists from run10.

Actual real ARM64 standard16 host control + recorded Linux ownership PASS;
other_native_workers=-1 correctly refuses release/EAGAIN with both actual Linux
handlers preserved. The lease stays owned until this one host test process exits.
Current Lab CANNOT supply a measured complete worker certificate. Full native
cleanup, lease integration, Wine/game/return and repeated stability remain open.

Pin review identifies native timer, optional profiler, real TTY and Apple native-handler
forwarding pthread providers beyond guest entries. NEXT independent
work: authoritative worker lifetime accounting or explicit exclusion per provider
before enabling signal restore. Do not invent zero from the task counter. No
atomic sigaction CAS exists: native owners must serialize; syscall-failure paths
are poisoned but not fault-injected. Existing runtime reentry guard stays intact.
Active Air13 and saved unsigned Lab15 unchanged; bridge remains diagnostic125.

--- Prior run9 and historical evidence ---

# Run9 6fb631d: native signal ownership persists; active Air13 unchanged

Read run9 actual host evidence before designing handoff. Standard ARM6416-control
guest finishes0, all guest table entries and native lifetime reservations drain,
but native SIGUSR1 STILL points to LinuxRunner and SIGPIPE remains SIG_IGN.
Prior sentinel actions/masks are NOT restored. A separate HOST ONLY child-start
EAGAIN case has the same ownership leak after actual guest wait256/exit1. The
first negative harness mistakenly expected old orphan-probe512; corrected and
rerun into NEW output. Both final controls pass8 checks, no runtime fix claimed.
Native restart remains refused-16. No FEX/vendor/Valve edits or signal reset.

Next independent experiment is a serialized opt-in native ownership lease with
capture-before-init, full quiescence, foreign-owner refusal and exact restore;
not an assumption that counter0 means Wine may run. Do not restore handlers in
the active Air app or remove the one-lifetime guard. Current Lab15 is still only
a saved unsigned build; no new app/runtime build or install required for run9.

Fresh CoreDevice verifies same Lab13 process/executable alive. User Steam login/
Guard/input reply STILL PENDING. No restart, upgrade, key/pointer/credential action
or LLDB attach. Preserve current app, account/game/save isolation. Prior run8
remains authoritative for tool125 and failed second-viewer policy. No authenticated
Library/BPM/game/return/repeated stability; no success sentinel or goal completion.

--- Prior run8 and historical context ---

# Run8 checkpoint e61ed82; preserve Air13 genuine login

FIRST preserve the SAME active installed Lab13 session (run6 d865032); fresh
CoreDevice and actual15:15 physical screenshot show genuine empty Steam login,
expired QR, no authenticated Library. User auth/input question STILL PENDING.
No new installation, restart, input, passwords or Guard action this run. Do not
repeat trust/Mac unlock/login requests. Never copy this root/auth to another app.

New optional LINUX_LAB_COMPAT_TOOL=1 installs OUR signed-bundle ARM64 helper and
VDFs through real fakefs before guest execution into fixed versioned
/Steam/compatibilitytools.d/ideck-madeira-lab-v1. Matching files reused; unknown
conflicts/stale stages preserved; init-only and bounded validation. Host24 checks
pass. ACTUAL installed helper executes with synthetic AppID480, returns125;
native_bridge_requests1 and outer diagnostic shell0. This is NOT real Steam Play,
license ownership, game execution, discovery or game-return success.

Unsigned Lab15 full feature build and final Mach-O/resource inspection pass;
all-flags-off iOS build and ordinary16/protocol/package/Python34 regressions pass.
Saved run8-lab15-unsigned; NOT signed/installed/on-Air qualified. Optional
LINUX_LAB_SHARED_DISPLAY=1 adds x11vnc -shared only to this experimental frontend.
Current13 rejects second ordinary AND shared developer viewers, leaving original
viewer alive. Do NOT keep retrying or alter that active server live. New public
usbmuxd observer uses only exact-device ListDevices/Connect to app5993, ephemeral
Mac loopback, bounded time/bytes, no pairing records/trust/security/credentials.
Actual observer delivered no frame or input. Private display password is NOT a
Steam account credential; never publish either. Host-only wire fixture confirms
shared bit1, not device success. No LLDB attach/expression was performed.

A separate unauthenticated host Steam discovery observer was bounded/terminated;
no tool-discovery/UI proof. No competing host experiment remains from that run.
After user login/input/Library qualification, preserve that auth; only after live
user session ends, sign/upgrade Lab15 if needed, run explicit
linux-steam-compatibility-diagnostics then fresh frontend lifetime. Collect
last-compatibility-control.json and guest tmp/ideck-compatibility-results.txt.
Actual Steam discovery/Play must be measured separately. Preserve one-lifetime
Wine/runtime guard and finish full Linux cleanup before real Madeira handoff.
Bridge125 is still diagnostic; all full product/stability gates remain open.

--- Previous run7 and historical context follow ---

# Run7 source/build progress (09d2347); preserve active Air Lab13 login

FIRST respect the human auth boundary below. Fresh CoreDevice confirms SAME
Lab13 process alive; no device restart/install/input or account inspection this
run. User login/Guard reply still pending. Never repeat Mac unlock/trust requests.

Independent lifecycle experiment now reproduces guest-exited with a real orphan
still running. Host virtual-namespace SIGTERM stops that controlled orphan; this
is not a production stop API or Wine handoff proof. New optional
LINUX_LAB_GUEST_LIFETIME=1 copied-archive hooks count pending starts before
pthread_create and retire only on create error/outer guest-entry cleanup after
nested TLB cleanup. Native initial embedding reservation included. Default query
is -95 unsupported; invalid tracking fails closed. Original archive/vendor unchanged.
Host actual observe/signal/standard16 and injected-EAGAIN rollback controls pass.
Full tracked/default iOS Lab14 builds pass; final tracked query/hooks/marker
verified after initial unused query was dead-stripped. Raw artifacts/hashes under
run7* in private base; saved tracked app run7-tracked-unsigned/LinuxLab.app.
Lab14 NOT signed/installed/device-tested. DO NOT upgrade the live Lab13 to test
it while the user may be authenticating. No runtime restart guard removal or
actual Madeira launch: bridge125 remains diagnostic, all native/global cleanup
and Wine/FEX coexistence still need measurement. Preserve full user goal.

--- Air user-login boundary and prior evidence ---

# FIRST: live genuine Linux Steam login on Air, human auth pending

Actual13:57 frontend13-later.png visibly confirms Valve's real ARM64 Linux Steam
login window (account/password + official QR). This SUPERSEDES older black-frame
notes below. User was asked via async question to scan using Steam Mobile or
enter credentials/Guard directly and report Library/touch. Preserve active Lab13
session; no rebuild/restart/install/credential automation or repeated login question.
Do not export/copy this root/browser/account state. CLI-only, no Mac unlock ask.
Actual auth/input/Library/BPM/game/return/stability still unverified; no success
sentinel. While awaiting user response, continue independent bridge/lifecycle
source work without touching this active app or auth. Implementation d865032.

# Current active session — Lab13 genuine Steam/CEF (run6)

Read latest run6 evidence before older notes. User trust DONE, no Mac-unlock
requests ever. Actual Air8 TCP17 PASS; actual Air11 complete clean fakefs import
PASS/current image8afdfb2b9dfa76eef305865ec64994451a7cf953fd1bc2eb3a53fd10d066d84a.
Image/root already installed; do not re-copy2GB or replace data. Native X11/RFB/
Metal desktop/cursor is real physical evidence, not Steam UI/login.

Air11 XOpenDisplay failure: borrowed NSString filesystemRepresentation outlived
its autorelease pool. Host ASan reproduces UAF, fixed malloc-owned absolute prefix
passes9 actual socket/cwd/lifetime controls. Air12 advances into InternalAPI_Init.
Exact ARM64 ldd finds libnm.so.0 absent. Air13 explicit fixed normal signed-apt
libnm0=1.52.1-1 install and ldd complete status0/guest-exited. No credentials used.
Completed diagnostic PID was identity-checked/ended; SAME Lab13 fresh normal
linux-steam-desktop session is ACTIVE, recorded private
run6/trust-cleared/launch13-steam.json PID (revalidate; never use stale IDs).

FIRST inspect this active session, don't restart/reinstall while genuine Steam
may still initialize or user interacts. New actual CEF/webhelper65 initialization
progresses, original InternalAPI_Init fatal absent; screenshot at13:55 still black
X11 cursor, no interactive login/Library/BPM. D-Bus/GLib/Vulkan warnings are not
proven root causes; don't add blind flags/patches. Read fresh bounded
LinuxSteamRootFS/data/tmp/ideck-steam.log and Steam/logs/{steamwebhelper.log,cef_log.txt,
steamui_html.txt} through private app container, plus screenshot. Preserve session.
If actual login appears, user-only credentials/Guard, no native credential automation.

Run6 implementation checkpoint `d8650325a90534452317e0b13d0c40a41e626e38`; signed off. Actual CEF logs have
BrowserReady65536 and PopupHTMLWindow/BrowserReady131073 by18:56:06, but collected
frame does not yet prove a visible interactive login.
Private run6 EVIDENCE hashes include final signed Lab13/debugging receipts. Scope:
ordinary host16 ELF + diagnostic125 bridge and protocol/package regressions pass;
Python24, socket9, header7 and actual Air TCP17 pass. Rootfs UTF8 locale workaround
was REJECTED on actual iOS; final image uses per-entry PAX BINARY preserving known
UTF8 bytes. Don't reintroduce unavailable locale or copy old browser state.

No controller/Library/BPM/game/return/repeated stability evidence. Bridge125 is
still diagnostic, not Madeira execution. Continue actual full goal, no success
sentinel or scheduler unload. Preserve original apps/account/games/main and all
unrelated worktrees; never FEX/Valve/security/auth edits.

--- Previous step-by-step context follows ---

# Latest: run6 — user trust completed, actual Air controls passed

Read the run6 section and EVIDENCE.json before older notes below. User repeatedly
confirmed developer trust; do not ask again or ask for Mac unlock. CLI only.
Air iPad13,1/iPadOS27.2(24B119); exact private device selection unchanged.
Lab8 actual17 TCP controls exit0 with real visible results. Lab6 failure was
native UIKit Scene adoption (SIGTRAP), now corrected, not a Linux crash.

Lab10 is installed in the existing isolated com.kuschqin.ideck.freshtest container
and launched with linux-steam-desktop. Revalidate its recorded PID from private
run6/trust-cleared/launch10-frontend.json; never use stale PID. Preserve live user
sessions; don't restart/reinstall while import/frontend/user login is active.
Original working iDeck, Mac Allocator, accounts/games/saves unchanged.

The clean2GB image is already staged at Documents/LinuxLabInput/steam-rootfs.tar.gz;
SHA07676e4c820a7cca7c9db46df80e681de6a294260e37273a9f1a8e0c479921ea.
No auth/cache transfer. Lab8 verified hash but failed import; Lab9 exact failure
archive79 at copied fakefs.c251 (header iterator), native cwd restored. Same pinned
no-iconv host libarchive reproduces UTF-8 PAX warning in C locale. Lab10 attempted a thread-scoped UTF-8 locale, but actual iOS creation fails;
no guest started. That approach is removed. Seven pinned-library native header
checks now prove per-entry PAX hdrcharset=BINARY preserves validated filename
bytes in C locale; global-only header is insufficient. A new image is being
repacked from the original verified clean image with only this header change.
FIRST finish/inspect new image receipt before building/deploying the next Lab; collect Library/Application Support/iDeckLinuxLab/last-root-import.json
and screenshot. Complete root import is not yet recorded. No JIT needed for interpreter.
If import succeeds, root is LinuxSteamRootFS; inspect data/tmp/ideck-{steam,xvfb,x11vnc}.log
without publishing raw state/QR/account text. A black frame/process is not UI.

Prior relative native socket prefix was wrong: pinned FIFO changes native cwd.
Absolute prefix with same-inode /var alias budget check now passes real8-test
contract. Exact clean embedded host run advances beyond X11 but Steam then reports
InternalAPI_Init failure; exact-env ldd finds missing ARM64 libnm.so.0. No sole
cause claim or assertion suppression. Isolate this dependency through signed normal
guest packages if the physical run corroborates it. Do not restore old host browser
state to make it work. Original host warm root's real login proof remains host-only.

New frontend build gates: LINUX_LAB_PACKET_PIPES=1 LINUX_LAB_TCP_VIEW=1
LINUX_LAB_STEAM_FRONTEND=1 LINUX_LAB_ROOTFS_SHA256=<actual verified pin>, plus pinned
static libarchive via tools/build-ios-archive.sh. Default frontend off. Current
root importer/source/Metal/RFB/input are experimental; no on-Air interactive Steam
or controller/Library/BPM/auth/game/return stability evidence yet. Bridge remains125.
Continue actual goal; no STABLE_SUCCESS.json or scheduler unload justified.

---

# Linux Steam + Madeira iPad continuation

User requested every305 minutes until repeatedly stable on **iPad Air4/iPad13,1**.
As of run4, user LaunchAgent com.kusch.ideck-linux-steam-ipad-305m is loaded,
interval18300seconds. Fresh readback runs2/last0 and this continuation prompt
actually entered research work. The official CLI daemon/queue serializes the
existing thread. This is a macOS task, not a native app Scheduled-UI task; future
sleep/storage outages can delay it. Do not create another overlapping job.

## Required context and constraints

Work in `/Volumes/easystore/GitHub/FunProjects/iDeck-linux-steam-ipad`, branch
`experiment/linux-steam-madeira-ipad`, origin kuscholar/iDeck. Read migration status
and verify volume UUID580CADCD-33F5-4D78-9530-2287615873CA before writes. Read
AGENTS/CONTRIBUTING, LINUX_STEAM_MADEIRA.md and its EVIDENCE.json FIRST. Inspect
current branch/remote/uncommitted work and active processes. Preserve all other
worktrees, apps, accounts/games/saves. No main merge, reset/force push or FEX edit.
Check the user's commit/push window immediately before each operation and sign off.
Do not restart completed audits or overwrite an active experiment's executable.

**User requires command-line operation and explicitly prohibits any further Mac
unlock requests.** Do not operate around locks, alter security settings or extract
credentials. Normal authorized CLI tools are allowed. Never automate Steam login,
Guard or user trust approval. Continue independent verifiable work at real human
authorization gates; do not repeat unchanged prompts or assume unsupported paths.

Implementation checkpoint: `fef1bb73214e223f4e5d641422236f29198ede4c` (signed-off run5 isolated branch; host login/input, not Air success).

## Latest resume: run5 (supersedes run4 host UI result)

Genuine ARM64 Linux Steam login is now VISIBLY INTERACTIVE ON THE MAC HOST only.
Two CEF WebUI/client WebSockets previously403 now101. Native pinned RFB click,
fixed public test text insertion and Ctrl-A/backspace deletion actually appear
in private frames. NO login submitted, no auth/cache transfer, no Library/BPM.
Raw frames contain transient QR login material; never publish them.

Actual discriminator: Valve GetIPCConnectionDetails invokes real lsof. Initially
missing ->127; install normal Debian lsof4.99.4+dfsg-2 ->1 because LinuxRunner
lacked TCP tables/socket inode identity. Optional app/LinuxProcTCP.c plus
build-tcp-view.py overlay only copied archives: real guest FD ownership/inodes,
native TCP state, proc/net/tcp{,6} and per-PID net. NO Steam/FEX/vendor patch or
security-check bypass. Partial ABI: guest-visible FD-backed sockets only, no
orphan sockets, queue counters/network namespaces/UDP completeness. IPv6 header
must say remote_address; real lsof tests caught and corrected that distinction.

Reproducible test-tcp-view.sh now passes base-negative1 (13 expected failures),
positive17, real Debian lsof19 IPv4/IPv6 including actual owner PID. Changed units
ASan/UBSan, not whole runtime. Ordinary16 with correct embedded adapter and bridge
fixture125/repeatEBUSY plus protocol sanitizers pass;15 Python tests pass.
An earlier CLI ordinary run lacks embedded urandom/bridge and fails those fixture
requirements, not proof of a TCP regression. Sanitized Steam run also stalls in
CEF and shows inherited proc task-list alignment diagnostic; no causal claim.
Unsanitized same-source Steam run captures login/input and ends0 after366.673s.

Unsigned Lab5 rebuilt with both LINUX_LAB_PACKET_PIPES=1 LINUX_LAB_TCP_VIEW=1.
Final Mach-O TCP_V1/packetV3/dirfdV3 and linux-tcp-diagnostics markers verified;
embedded tcp ELF checked. NOT signed/installed/on-Air. linux-tcp-diagnostics
uses TCPRootFS and last-tcp-probe.txt. Air still has old Lab1; pending user trust
confirmation unchanged (run5 single probe-file read missing). No repeated trust/
unlock requests or device launches. Native Mac stack sample timed out, no stack
artifact; no success or fault inferred. One attempted resource sample found the
observer had already ended; no memory/CPU measurement exists.

NEXT: carry genuine rootfs/X11/RFB/Metal/input into isolated iOS frontend and
qualify Air controls after human trust. Keep guest Steam state app-private and
never copy account secrets from any existing app or host. Current root run2/
steam-fakefs-v3 is UNAUTHENTICATED but has private transient QR/browser/log state;
prepare clean installation state rather than transporting that session. Inspect
fakefs metadata/symlinks/hardlinks before exporting a portable root. Bridge still
only diagnostic125; licensed Madeira game/return remains wholly unverified.

CEF debug is explicit --cef-debug, unauthenticated only. Steam endpoint [::1]:8080
was identity-verified; unrelated Docker owns IPv4:8080, leave it alone. Safe CDP
returns numeric ports/boolean key presence and101/403 metadata only; never save
raw headers/frames/auth. Observer refuses stale X99 state. Normal cleanup passes;
if forced termination left old display artifacts, verify no runtime before any
explicit private-root-only recovery. Never copy/delete live metadata or overwrite
an active artifact. All host runs ended; no assumed live PID. See run5 private
receipts and EVIDENCE hashes before a new experiment.

## Historical resume: run4


Air4/iPad13,1 is freshly connected, iPadOS27.2(24B119). Read-only last-probe check
still missing; trust confirmation has not arrived. No repeated launch/install or
Mac-unlock request. Preserve installed Lab1/production/Mac Allocator and all state.
Lab4 is prepared UNSIGNED, not installed: explicit linux-packet-pipe-diagnostics
uses separate PacketRootFS, current report and feature-flagged private archive.
No rootfs importer, iOS Steam display or Madeira linkage yet. Verify exact profile,
certificate/device/current availability before any later deployment.

Packet-at-creation is now IMPLEMENTED in app/PacketPipe.c, enabled only via
--packet-pipes / LINUX_LAB_PACKET_PIPES=1; default/base stream code unchanged.
Immutable copied-source/archive receipts and final iOS marker V3 are required.
The corrected probe expects O_DIRECT on WRITER ONLY (Linux source), unlike the
initial test's wrong read flag expectation. Baseline still EINVAL; basic now0.
15 contract cases+complete=16PASS with changed-unit ASan/UBSan: boundaries,4096
splits, short discard/zero, flags, byte counts, EOF/HUP/dup/fork, blocked wakeup,
signal cancel, capacity and EFAULT/partial-EMFILE cleanup. Ordinary16 and diagnostic
compat125 pass. tools/test-packet-pipes.sh reproduces this in a NEW private root.
Packet-to-stream writer conversion and proc writer reopen without DIRECT remain
explicit EOPNOTSUPP, now bounded numeric diagnostics; ordinary stream conversion,
splice/SCM_RIGHTS of these descriptions and full API coverage are not qualified.
Don't claim complete kernel semantics or silently drop flags.

Real Steam advances past controller pipe fatal. Missing genuine helper IBus/NSS/
accessibility/XKB and SDL dependencies were actually identified and installed in
the private guest. Genuine CEF logs and BrowserReady now exist. A300s actual X11
observation gives a screenshot of **Unexpected Transport Error0x3009**, NOT a
working login/Library/BPM. Wrapper0 only means display session ended. The UI test
used packet-v5; final packet-release/iOS also correct full-closed poll masking and
add refusal diagnostics. Exact binaries differ: read hashes/evidence first.
CPUinfo/inotify/D-Bus log errors are NOT a proven root cause; referenced Chromium
code logs cpuinfo failure nonfatally. Do not spoof CPU features or patch checks.

NEXT single discriminator: use final artifact to see whether documented packet
conversion/reopen limits occur, then trace bounded numeric WebUI/client local
transport and socket/FD-pass establishment/close failure causing0x3009. Preserve
fresh unauthenticated root run2/steam-fakefs-v3; no logged-in cache transfer.
Observer --seconds1..600 enables longer observation; no blind retries/timeouts or
Continue Anyway. All bounded runs end before checkout/build mutation; revalidate.
Continue real rootfs/X11/RFB integration as useful in parallel with diagnosis; actual Air testing remains mandatory. Credentials/Guard/
trust are user-only. Game bridge remains diagnostic125 and launches no game.

LaunchAgent readback runs2/last0/18300s; this continuation arrived and performed
real work. Keep schedule active; no STABLE_SUCCESS.json exists. No GO/stability,
physical ELF/UI, Bluetooth, licensed game launch/return or JIT coexistence proof.

## Earlier recorded state (run3; historical, superseded above)

## Current actual status and next gates (run3)

Selected Air4/iPad13,1/iPadOS27.2 is paired and available over CoreDevice. The
fresh lock-state query reports passcodeRequired=false. Device Hub control's
executor failed on the inherited writable-root symlink; do NOT change sandbox/
trust/config or ask Mac unlock. Public devicectl screenshot works and shows the
actual **Untrusted Developer** dialog. One Lab1 launch still returns10002; this
is a user trust boundary, not Linux failure. The async Air trust question is
pending. No further install/launch for this unchanged gate. After user confirmation,
first collect the installed Lab1 control; no device ELF result exists yet.

Default source ID linuxlab has no profile. Air-installed Lab1 uses the previously
absent, already-authorized com.kuschqin.ideck.freshtest; production/Mac Allocator
and phone apps untouched. Validate exact app/profile/device before upgrades.
New unsigned **Lab3** adds explicit linux-distro-diagnostics, fixed prepared
DebianRootFS fakefs control. Final iOS arm64 build/linked v3 and mode markers pass;
not installed/signed yet. Host prepared distro adapter passes6results, wait0 and
repeatEBUSY; ordinary16 controls/ASan/UBSan/packages6 pass. Preserve single lifetime.
Source docs describe app-private root placement and last-distro-probe.txt. No
in-app rootfs importer or Linux Steam iOS display target yet.

LinuxRunner vendor pin d1419782 and optional libarchive fc6563f5 source remain
pristine. Interpreter-only Lab excludes JIT, GUI and Madeira linkage currently.
Host genuine ELF tests cover fs/entropy/shared mmap/clone/wait/socketpair/futex,
invalid openat/faccessat2 and absolute-dirfd plus NULL-path file utimensat; all16 pass. Native
bridge and actual ARM64 compatibility wrapper return diagnostic125, never a game.
Protocol sanitizers/package/archive/scheduler tests pass. No Steam discovery or
native host path/license/symlink/TOCTOU authorization is implemented by syntax-only
IPC. Complete Linux shutdown and Wine's session-once lifecycle remain gates.

Important correction: v1 common-path guard broke touch. v2 moved the guard to
relative openat, allowing full Debian initialization. Full-root real Steam then
still aborted: actual backtrace shows generic_accessat -> sys_faccessat2.
Current v3 checks relative openat AND accessat with explicit non-directory fds;
it preserves absolute-dirfd behavior, file-null utimensat and the original common
normalization/assertion. Generated fs_path.c.o is restored pristine, fs_generic.c.o
replaced, linked marker IDECK_LINUXRUNNER_DIRFD_GUARD_V3 required. Host16 controls
and final unsigned iOS2 marker pass; installed Air1 still has v1, no device fix claim.

All103 pinned Debian base packages verified, assembled and configured IN the
Linux guest, with normal CA setup. ARM64 glibc2.41/curl8.14.1/OpenSSL3.5.7 and genuine
Valve HTTPS download pass on host outside the tool network sandbox. Prior sparse
root http0/DNS errors are not evidence of an intrinsic LinuxRunner network failure.
All17 official stable ARM64/resource packages verified/extracted. Root assembly
is under run2; read latest import/client logs before claiming startup. Codec ../
links resolve to regular same-package targets, escapes/chains rejected. A native
host-only fakefs importer patch accepts only existing SAME regular inode aliases
on case-insensitive storage (PAM/pam doc hardlink), rejects different-inode conflicts.
It is not a guest filesystem/runtime or permission workaround.

Full-root run2/steam-fakefs-v3 now completes the official Steam update naturally
(exit42/268.075s; Valve steam.sh defines42 as restart). Following launch actually
fails steamui.so loading because libGL.so.1 was missing. Signed guest apt refresh
and normal installation supply libGL/minimal X11/VNC. ldd then identified direct
GTK/GLib/PipeWire/PulseAudio/GdkPixbuf/EGL/VA dependencies; their guest apt install
also completes. Keep exact package versions/hashes in private evidence; no GPG or
TLS bypass, Valve patch or host package install. No account data in this root.

Actual Xvfb960x540 plus authenticated loopback VNC works: unchanged pinned RFBClient
captures a true empty desktop/cursor. New tools/rfb-capture.m builds a host-only
private PNG observer (never claim a captured frame proves Steam UI). A second
1280x800 real Steam X11 experiment shows Valve's actual Verifying installation
window. Read run3/steam-x11-control.json and private tmp/ideck-steam-x11.log before
repeating; bound/cleanup are not Steam crash proof. No Library/login/CEF success.
With OpenAL fixed, VGUI loaded but the GLX-disabled control failed glXChooseVisual.
Mesa25.0.7 packages were already present. Enabling XvfbGLX advances beyond this,
then real Steam fatals controllerxinput_linux.cpp31 on negative pipe descriptors.
Numeric discriminator now DONE: separate host pipe observer (base/vendor/iOS
unchanged) logs SteamPID11 pipe2flags0x90000 -> -22/EINVAL; other calls0. ARM64
O_DIRECT=1<<16, so this is packet+CLOEXEC. Pinned pipe.c rejects O_DIRECT.
Freestanding guest/packet-pipe-probe.c reproduces ordinaryPASS, packet-22 and
exit1 (expected FAILURE evidence, not passing semantics). Next design real packet
pipe behavior with isolated boundary/short-read, fork/dup, poll/EOF/cancellation
and fcntl tests; never strip the flag or suppress assertions. No EMFILE/CPU/clone
sole-cause inference. No runtime behavior fix or device pipe execution yet. Exact source
observer and guest script are now committed with four boundary tests. Wrapper
exit0 does not prove Steam success; its bounded private per-run guest logs do.
Do not overwrite host/ish during an active guest. No CEF/login/Library success.

After actual Air ELF controls, bring up complete rootfs and minimal X11/display,
then genuine Valve ARM64 Steam login/Library/BPM. Reuse LinuxRunner RFB client/
Metal framebuffer only after checking dependencies; no fake Steam UI. Only then
validate Steam-discovered compatibility tool and Madeira's real licensed game
launch/return. Keep Wine/FEX/DXMT and ordinary iDeck unchanged; no Proton substitute,
DRM/auth bypass, assumed private entitlements, converter-exception expansion or
unreviewed combined binary publication. Wired controls are not Bluetooth proof.

At every run record exact revisions, experiment hypothesis/discriminator, real
artifact evidence/hashes, regression results/limits and next action in the log.
Private artifacts: `.madeira-install/linux-steam-ipad`, raw device/profile/auth
files excluded from Git. Observe only bounded identity-checked processes. Never
call build/install/process/BrowserReady a working interactive UI.

Stop this scheduled task only after repeated actual Air ELF/interactive genuine
Library+BPM/input, Play->licensed Madeira game->return and stability evidence.
Record evidence-backed STABLE_SUCCESS.json privately, then boot out **only**
`gui/<uid>/com.kusch.ideck-linux-steam-ipad-305m`; do not stop other services.
The task itself does not evaluate milestones; the agent must verify evidence.
