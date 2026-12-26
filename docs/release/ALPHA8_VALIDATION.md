# Alpha 8 validation

Build 793 passed the [five-cycle check](#five-consecutive-games) on December 26, 2026.
The test used a separate installation on one iPhone. The public release
remains [Alpha 7](RELEASE_NOTES_ALPHA7.md).

## Startup failure in Alpha 7

[Build 791](ALPHA7_VALIDATION.md#build-791-on-the-game-installation) attached
the debugger but ran out of JIT space before Steam could sign in. A second
process on the same installation completed five games. The address layout
changed between launches.

In the failed process the app could not reserve the entire 128 MiB image
window at `0x140000000`. The free runs below are in address order. Sizes
in the device log are rounded down to whole MiB.

| Free run start | Size | Role in the replay |
| --- | ---: | --- |
| `0x11fd88000` | 575 MiB | Earlier first-fit candidate. A 512 MiB pool here prevents a split across the image window and consumes the lower run. |
| `0x145c00000` | 608 MiB | The first 36 MiB lie inside the image window. Above it, 572 MiB remain before rounding. |
| `0x16c288000` | 317 MiB | Space for the remaining 144 MiB below the shared region. |

The host replay requests 704 MiB. With the default 16 MiB granularity,
the new plan asks for 560 MiB starting at `0x148000000` and leaves
144 MiB for the normal second request. The lower run remains eligible
for region C. The replay tests the planner. Only the device can establish
which mappings the debugger actually returns.

## Scope and fallback

This path requires a Steam UI session with the CEF64 source layout,
`pool-split` and `pool-low` enabled, `pool-pair` allowed and an early placeholder at the
upper boundary of the image window. It runs only if reserving the entire
window failed. Explicitly skipping the window bypasses the change.

The allocator checks the full budget before making temporary fixed
reservations. It claims only free space, without overwrite. A failed
reservation releases earlier pins and runs the existing first-fit fallback.
Successful pins last through the first allocation attempt and any retries.
The normal address, overlap and alias checks still apply. A different layout
or a concurrent mapping may still leave too little space.

## Host checks

Run `python3 -B tests/host/check-cef64-pool-plan.py` on macOS with Swift
installed. It compiles the production Swift helpers and replays the
Build 749 and 791 layouts, failed reservations and 2,405 combinations of
window suffix and available space. For the 56 host checks use the
[Alpha 7 procedure](ALPHA7_VALIDATION.md). The same pinned inputs and
local Chromium patch check were used for this candidate. All 56 checks
passed for Build 793. The lab relinked the app and helper with the existing
Alpha 6 inputs and updated runtime components. The device results apply to
the side-loaded test instance only.

## A second failure during repeated game starts

The first Build 792 process on the iPhone 15 Pro Max had a fully reserved
image window. It signed in with the existing account and received a 560 +
144 MiB JIT pool and a 224 MiB region C. The first four Crab Game processes
reached the 3D menu, exited normally and returned to Play with cloud sync
complete. An initial tap on Play for round five did not start a process.
After verifying that the process log was unchanged, a second tap started
the fifth process. It exited nine seconds later with `0xc000001d` before
the menu. Launching executable stayed visible until a touch.

The Wine trace links this exception to address space exhaustion. In the
separate 5.5 GiB FEX arena the largest gap at a guarded stack request was
`0x3f4000` bytes. The request needed `0x802000`. On the game main thread,
a subsequent 5 MiB allocation needed a `0x501000` reservation aligned to
4 MiB. The largest remaining gap was `0x112000`. The allocator logged its
stop condition and the same thread raised the illegal instruction exception.
The JIT pool had no exhaustion message.

Build 793 extends Wine's existing records of private game allocations to
the two-guard-page return stack and the 2 and 4 MiB committed read/write
buffers. It records allocations at creation and removes their records on
view removal or split. A new game can reclaim a previous game's views only
after a normal exit, matching thread counts, dead thread ports and a clear
registry. It rechecks the generation, view, extent, page state and guards.
The arena, browser reservations and stack sizes are unchanged.

The lifetime test uses real macOS thread ports and synthetic views under
AddressSanitizer and UndefinedBehaviorSanitizer. It checks both guards,
changed protections, mismatched generations, missing records, active
threads and repeat retirement. Run it with
`python3 -B tests/host/check-steam64-lifetime.py`.

## Build 793 on the game installation

The test used an iPhone 15 Pro Max on iOS 27.0 with a separate Auto Test
identity. The app was updated in place using iLoader over USB. The iLoader
signed cache was unavailable. Device startup confirmed Build 793, increased
memory enabled, extended virtual addressing disabled and a 512 GiB ceiling.
The existing account reached Steam Big Picture. Before the first Play
action, Steam Cloud was up to date.

| Session | Round | Time in game | Result |
| --- | ---: | ---: | --- |
| First | 1 | 43 s | 3D menu, normal exit code 0, automatic Play and cloud sync |
| First | 2 | 120 s | 3D menu, normal exit code 0, automatic Play and cloud sync |
| First | 3 | No game process | Steam reported an active game on another device. The request was cancelled. |

Both completed games ran in the same app process. At the second launch
the runtime reported four guarded stacks and 28 MiB of buffers reclaimed,
about 60 MiB in total. The complete image window was reserved, with
608 + 96 MiB for the main pool and 272 MiB for region C. The partial
window path was exercised by the host replay only in this comparison.
The different address layouts limit comparisons across launches.

## Five consecutive games

After cancelling the conflicting request, two fresh processes checked
built-in JIT only. Each attached with no change in the Steam login or game
process histories. A fourth fresh process reached Steam with the existing
account and ran the following sequence without a conflict prompt. All four
processes started with no debugger attached and enabled JIT successfully.
Both processes that launched Steam reached login success.

| Round | Game PID | Start | Exit | Seconds | Exit code | Automatic Play and cloud sync |
| --- | ---: | --- | --- | ---: | ---: | --- |
| 1 | 776 | 02:47:34 | 02:48:21 | 47 | 0 | Yes |
| 2 | 1068 | 02:49:29 | 02:51:29 | 120 | 0 | Yes |
| 3 | 1360 | 02:52:36 | 02:53:17 | 41 | 0 | Yes |
| 4 | 1648 | 02:54:28 | 02:55:04 | 36 | 0 | Yes |
| 5 | 1928 | 02:56:26 | 02:57:03 | 37 | 0 | Yes |

Times are local to the test phone. The same app process and Steam session
recorded exactly five pairs of start and exit events. Each launch reached
the Crab Game 3D menu. Each normal exit returned to Play with no refresh
input. Both Game Info and Activity responded after the fifth return.

The JIT pool again used 608 + 96 MiB with a 272 MiB region C. Each of the
four subsequent launches reclaimed four guarded stacks. The corresponding
buffer totals were 48, 40, 36 and 52 MiB. Together this represents about
304 MiB of cumulative address space reclamation. The largest sampled arena
usage was 5,143 MiB. The last sample showed 825 MiB free with a largest
gap of roughly 327 MiB. The log had no JIT pool exhaustion or fatal
FEX allocation failure. This run cannot isolate the contribution of the
new cleanup from the different layout and workload.

The Steam and game executable inventory and userdata listing matched.
The process log and manifest changed as expected. The inventory identified
no individual save files. Cloud status alone cannot establish save
restoration. No multiplayer, save restore or extended idle test was run.
