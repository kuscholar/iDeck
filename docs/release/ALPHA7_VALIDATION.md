# Alpha 7 validation

## Device and baseline

One iPhone 15 Pro Max running iOS 27.0. The test installations used
iLoader 2.4.5 over USB, increased memory enabled, extended virtual
addressing disabled and a 512 GiB ceiling. The existing installations and
data stayed in place. The tests used separate lab identities for the
cold-start comparison and the installed game.

| Version | Check | Result |
| --- | --- | --- |
| Alpha 6, Build 145 | Fresh app processes in the comparison container | Loopback reachable three times, built-in JIT timed out three times |
| Build 739 | Same container and signing setup | Three JIT attachments, remembered login and game details on the final run |
| Build 739 | Separate game installation | Library navigation succeeded, game failed before the menu |
| Build 773 | Diagnostic game build | Five consecutive menu visits and normal exits in one session, then a successful Steam tab change |
| Build 774 | Game build without the diagnostic recorder | Second exit left the launch overlay visible until the user interface received input |
| Build 775 | Extra redraw requests | First exit reproduced the overlay problem |
| Build 776 | Pointer refresh on return | Two normal cycles including a 134-second session. Third start failed to map the game executable |
| Build 777 | Added executable fallback | Two normal exits, then a blue screen. No main executable fallback on the failed round |
| Build 778 | Same native runtime with a private log reader | Two normal exits including a 122-second session. Steam exited before the third menu |
| Build 779 | Process-local TLS cleanup | Three menu visits and automatic returns. Fourth game hung before the menu |
| Build 780 | Recycle records for confirmed dead threads | Five menu visits and five normal exits. The third return needed manual input. Four automatic returns |
| Build 781 | Second hover refresh | Three automatic returns. The fourth game failed to create nine threads and crashed before the menu |
| Build 782 | Shared stack reservation | Four menus. Third return needed input. Fourth completed automatically. Fifth failed to load D3D11 |
| Build 783 | Refresh via the Wine hardware queue | Host checks only. Included in 784 with the JIT pool fix |
| Build 784 | First game after nearly two hours idle in Steam | Exit 3 before menu. Eleven failed stack reservations |
| Build 784 | New process, same installation | First round passed. Second exited normally after 155 seconds but required manual refresh |
| Build 785 | Short hover on return | Two normal launches and automatic returns. Steam blocked the next request before starting a game because the account was active elsewhere. |
| Build 785 | New Steam session without a conflict prompt | Four automatic returns. The fifth game exited with 0xc0000135 before the menu |
| Build 786 | Reserve space for large guest images | Five menu visits, five normal exits and four automatic returns. The fifth needed a touch to change Resume to Play |
| Build 787 | Delayed vertical hover | Two automatic returns. The third game exited normally, but Launching executable remained visible until a manual touch |
| Build 788 | Queued pointer moves and frame updates | Four automatic returns. Game five stalled before the menu and did not respond to normal exit |
| Build 789 | Single Unity job worker by default for Crab Game | Two automatic returns. The third game exited with 0xc0000135 while loading shell32.dll |
| Build 790 | 112 MiB margin for large code allocations | The first game stalled at launch. Steam did not record an exit and only the frozen test app was stopped |
| Build 791 | 64 MiB margin, first Steam launch | Built-in JIT attached. The 512 MiB fallback pool filled before login |
| Build 791 | Same installation, fresh process | Five consecutive 3D menu visits, normal exits and automatic returns, then Game Info and Activity |

For the earlier test procedure and baseline details see
[Build 739](BUILD739_RESULTS.md). Alpha 6 did not reach the game through
the tested built-in JIT path. This is a setup comparison. It does not
measure game performance or reliability with external JIT.

Standalone Steam64 now allows 15 browser tables within the same reserved
address range. The FEX arena falls from 7 GiB to 5.5 GiB. Larger games
may exhaust this space earlier.

## Build 791 on the game installation

The five-cycle check passed on December 25, 2026. Built-in JIT attached
in all three fresh Build 791 processes. Two launched Steam and the third
checked attachment only. The first Steam launch failed before login. The requested 704 MiB JIT pool fell
back to a single 512 MiB region below the executable window. No region C
was available. Steam web helper startup failed after the pool ran out of
space. Closing the idle test app and starting a fresh process restored
the remembered session. This is a known startup limitation.

That second process had a split pool and a 224 MiB region C. Its first
large buffer in region C was 64 MiB. The difference in layout means the
effect of the budget change cannot be isolated from this run alone.
Before the first game Steam showed Play and an up-to-date cloud status.
No account-in-use prompt or save decision appeared during the sequence.
One login and exactly five new pairs of Steam game process events were
recorded. The app process stayed the same throughout all five rounds.

| Round | Steam game PID | Start | Exit | Seconds | Exit code | Automatic Play and cloud sync |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 780 | 23:12:40 | 23:13:24 | 44 | 0 | Yes |
| 2 | 1072 | 23:14:50 | 23:16:48 | 118 | 0 | Yes |
| 3 | 1360 | 23:17:54 | 23:18:38 | 44 | 0 | Yes |
| 4 | 1664 | 23:19:43 | 23:21:38 | 115 | 0 | Yes |
| 5 | 1960 | 23:22:44 | 23:23:27 | 43 | 0 | Yes |

Times are local to the test phone. Each launch reached the Crab Game 3D
menu. Each exit used the normal iDeck confirmation. The next Play action
worked after rounds one through four. Game Info and Activity both
responded after round five. No touch was needed to refresh Steam.

Before round two the test driver paused on a Play image mismatch before
sending a tap. In round four a screenshot request failed with the normal
exit dialog open. The driver verified the same pending process and dialog
before confirming. Neither interruption restarted the game or the app.
The successful session recorded 12 image placements in slot 16 and no
JIT pool exhaustion. The last sampled FEX arena usage was 90%.

The Steam executable, three game executable sizes and user directory
inventory matched before and after. The game manifest and process log
changed. No individual save files were identified by this inventory.
This run covers the main menu, exit and Steam navigation. Multiplayer,
save restoration, extended idle time and other games remain unverified.

## What failed

- Earlier failures had different causes. Build 748 exposed a Metal blit
  failure. In the pinned DXMT upload code a command could join a batch
  before its backing allocation succeeded. Host fault injection reproduced
  an invalid command and a failed ring block that could return to service.
  The [ARM64EC overlay](../../build/dxmt-ios/README.md#steam64-arm64ec-texture-uploads)
  publishes a completed command, discards failed blocks and propagates a
  persistent error after one retry.
- Build 749 needed a guarded 0x802000-byte stack where the largest suitable
  gap was 0x800000 bytes. In Build 768 two previous games still held
  239 reservations of 4 MiB each. Two workers per game remained alive.
  Symbolication identified an alert wait. A successful suspension did not
  establish thread death. A completed worker can leave its own wait path
  only after a normal game exit and the runtime lock checks. Reclamation
  requires a distinct game, complete thread accounting, dead Mach names,
  an inactive registry and exact matching view ownership. A split or
  removed view loses its ownership record. Stack reuse waits for Wine's
  delayed deletion queue.
- A zero game exit code plus a focused Big Picture window did not guarantee
  a new frame. After a completed exit the control helper checks focus,
  visibility, process and thread ownership. Build 781 refreshes the
  hover state once and follows up with a leave and move message if the same
  client window is still under the stationary pointer. This does not move
  the cursor, click, send a key, or start another Steam client.
- Build 776 failed before Steam tracked another game. Both normal Wine
  scans failed to place the 0xa5000-byte executable. The loader returned
  `STATUS_NO_MEMORY` and Steam showed error 0x8. The prior fallback only
  covered DLLs. Build 777 checks the main image section name, architecture,
  size, flags, layout and caller bounds before trying the existing guest
  intervals. Wine still checks every view and kernel mapping. No borrowed
  browser table or replacement mapping is allowed for this image.
- In Build 778 the Steam main thread requested an invalid allocation while
  saving a coroutine stack. The low 32 bits of the saved stack top were
  zero. Subtracting the stack pointer and sign-extending the difference
  produced the observed allocation size. Steam exited with code 1. The
  game subsequently faulted reading address 0x10. The native log has
  gaps and does not show what cleared the stack top.
- Wine's thread list covers all guests in one iOS process. Freeing a
  thread-local storage index cleared that slot across the list. A host
  harness using the previous implementation reproduced the loss of a
  parent's data on child cleanup. Build 779 checks the caller's native
  process environment block before accessing a thread's slots. The test
  covers both slot types on native and WoW64 threads. This isolation bug
  is independently reproducible. Its role in the Steam failure remains
  under investigation.
- Build 779 logged 1,288 new thread requests in the third game, compared
  with 47 in each earlier game. The tracking table failed closed after
  1,024 entries, including threads which had already finished. The fourth
  game did not restore the previous game's private heap reservations.
  Build 780 retires only secondary thread records confirmed dead by Mach
  when the table fills. The primary thread and any unconfirmed records
  stay pinned. A pending start still vetoes reclamation. A host test
  exercised 1,324 sequential workers plus a delayed start. In the device
  run the third game generated 1,083 thread requests. The fourth restored
  nine private heap reservations and reached the menu. The source of the
  high thread count remains unresolved.
- Build 781 logged failed 1 MiB support stack allocations. Wine needed a
  0x110000-byte gap including alignment. Nine attempts to create threads
  in the game failed with insufficient memory. UnityPlayer subsequently
  read a null pointer. Build 782 serves these unguarded stacks from the
  high end of the existing 512 MiB game reservation. Guarded 4 MiB stacks
  still use the low end. Both use the same occupancy records and wait for
  delayed deletion. A failure to restore a free range keeps it out of
  circulation. The host test checks collisions, guards and failed remaps.
- In Build 782 the third exit returned code zero and the Steam window
  acknowledged focus. The screen still showed “Launching executable”
  over a minute later. Touching an empty part of the banner restored
  Play. Directly posting mouse messages bypassed Wine's hardware queue.
  Build 783 uses the Wine cursor path at the current screen coordinates.
  It checks foreground ownership, the client area, mouse buttons and
  pointer position. The follow-up is cancelled on a position or target
  change. These observations do not identify why Chromium kept the old
  frame.
- The fifth game in 782 found an address for the 0x478000-byte D3D11
  image. Its executable copy needed 0x480000 contiguous bytes. The
  main pool had only 0x50000 unused bytes and its largest free entry was
  0x80000. Both D3D11 attempts failed with `STATUS_NO_MEMORY`. The free
  list had reached 256 entries after game three. By the first failed
  allocation, 102 refused returns totalled 61.8 MiB. Build 784 budgets
  1,024 records, matching the allocation ledger. The same pool size,
  three-second grace, ownership and executable range checks apply.
  A host regression returns four batches of 72 separated blocks, then
  a D3D11-sized block. The old table refuses the 257th return. The
  updated allocator can use the large block after the grace period.
  Long sessions can still fragment the pool or fill the table.
- In Build 784 after a long idle session the last sample before starting
  the game showed 5,154 MiB in use in the 5.5 GiB arena. During launch
  the largest remaining gap fell to 272 KiB. Eleven 0x802000-byte
  call-return stack requests failed before the game exited with code 3.
  A new app process had 3,440 MiB in use in the last sample before game
  startup and reached the menu. These samples do not establish a safe
  idle time or show what retained all of that space.
- In the fresh process, two same-position cursor requests and a successful
  focus response still left the pre-game frame visible after exit two.
  A touch in the empty part of the banner restored Play. Build 785 tries
  one eight-pixel hover within the same client if the pointer has stayed
  still. It checks the foreground window, pointer and buttons again before
  restoring the original position. A change of input cancels restoration.
- The new Build 785 run began after a Play tap that moved the pointer
  without starting a tracked process. The next four games ran for 80,
  197, 72 and 67 seconds. Each reached the 3D menu and returned to Play
  with cloud sync complete. Game four generated 1,138 thread requests.
  The fifth ran for four seconds. Free address space reported near the
  five starts fell from 1,183 to 945, 656, 410 and finally 123 MiB.
  The last 0x980000-byte image could not fit in either spill interval.
  Earlier loads at this size were shell32.dll. The failed line carries
  no module name. Two subsequent 0x3b1000-byte section mappings failed
  with STATUS_NO_MEMORY. The kernel scan reported a largest gap of 2 MiB.
  There were no JIT free-list overflows or failed thread creations.
- Build 786 gives three large, relocatable AMD64 images a separate
  placement option when normal mapping runs out of space. The loader
  checks the Crab Game process, file names and sizes for UnityPlayer.dll,
  GameAssembly.dll and steamclient64.dll. It can claim one unused 512 MiB
  reservation (slot 16) in the 15-table layout. The claim then stays
  unavailable for browser tables and other consumers for the rest of
  that app process. Each slice is used at most once. Native backing is
  read-write without execute permission. If placement is unavailable,
  the existing spill search still runs. The host test covers five sets
  of three images, ownership conflicts, invalid layouts, failed mappings
  and exhaustion.
- Build 786 recorded 12 successful image placements in slot 16. At the
  fifth start, the log reported 569 MiB of free virtual address space.
  Initial free space and worker counts differed between sessions, so the
  full difference from 785 cannot be attributed to this change. The
  last game exited normally. The helper reported focus and the cloud
  status was current, but Resume remained visible for over a minute.
  Touching an empty part of the banner restored Play. Game Info and
  Activity then responded. This run failed the automatic return check.
- Build 787 changes the second hover attempt from eight pixels sideways
  after five seconds to a vertical move after about 11.5 seconds. The
  latter can leave the button even when the pointer starts near its
  center. Travel is one eighth of the client height, capped at 128
  pixels. The helper checks for intervening input and only restores the
  pointer after 180 ms if the foreground, client coordinates, pointer
  and button checks still pass. There is no click or keystroke.
- The third 787 exit left a stale launch screen even though the helper
  reported focus. In 788 the helper asks the current Big Picture window
  to recalculate its frame without activation, resizing, moving or
  reordering. It sends movement through Wine's input queue instead of
  setting the system cursor position. Event markers record requests
  and pointer restoration without recording coordinates. They cannot
  establish which request led to a new frame.
- In 788 the fifth start still had 688 MiB of free virtual address space
  near launch. The large Unity images mapped. The main thread and three
  other threads remained busy, the screen stayed dark and the Steam API
  library load seen in the other four games was absent. The normal close
  request timed out. Only the test app was terminated. The sample does
  not identify a specific lock or prove which subsystem stalled.
- Build 789 adds `-job-worker-count 1` to the existing Crab Game launch
  defaults. An explicit foreground or background worker option prevents
  adding that limit. Existing allocator or graphics options and explicit
  child arguments retain priority. A host test covers other titles, other
  prefixes, overrides and the UTF-16 command length limit.

- Build 789 reached a different limit from 785. The third game requested
  0x984000 bytes for the shell32.dll copy and trampoline. Only 512 KiB
  remained at the head of the main JIT pool. Of 187 free ranges the
  largest was 0x508000 bytes. Region C had 0x59c000 bytes available for
  images after the 4 MiB code reserve. Two large code buffers had consumed
  192 MiB of its 304 MiB. A common exit code alone cannot distinguish this
  failure from a guest address allocation failure.
- With image overflow enabled, Build 790 keeps a 112 MiB margin when
  allocating new code buffers larger than 16 MiB in region C. Small code
  buffers and image copies still use the same atomic cursor. The margin
  can be consumed by those allocations. It does not guarantee a successful
  load. Reuse still requires the existing checks.
- With 256 MiB in region C this left only a 32 MiB first large
  translation buffer. The FEX arena already held 4,619 MiB before the
  first game. During startup it reached 5,518 MiB with a 4 MiB largest
  gap. Allocation failures followed. The Steam launch overlay stayed
  visible, and a normal exit request reported no game. This observation
  alone does not establish that smaller buffers caused the extra usage.
- Build 791 lowers the margin to 64 MiB. A host replay of the 304 MiB
  layout permits the first 128 MiB buffer and refuses a further 64 MiB
  allocation from region C. A 256 MiB layout permits 64 MiB and reuse
  without advancing the cursor. Smaller generations can increase
  translation work. The budget applies only with image overflow enabled.


## How to repeat

1. Follow the [iLoader update procedure](../JIT.md#updating-ideck-with-iloader).
   Preserve the same signing identity and container. Record the installed
   build, address ceiling, memory entitlement and new attachment for each
   fresh app process.
2. Restore the existing session. On the details page verify Play and an
   up-to-date Steam Cloud state. Stop on any sign-in or save decision.
3. Launch from Steam. Confirm the animated 3D main menu. Use the iDeck
   exit command and confirm normal exit. Match each Steam process start
   with a new exit record for the same PID and exit code zero.
4. Verify that Steam automatically returns to Play and completes cloud
   sync. Repeat in the same app and Steam session. Exercise Game Info
   and Activity after the fifth exit. A forced close, relaunch, manual
   refresh or failed start breaks the sequence.
5. Compare the Steam and game binaries and user data inventory. A matching
   inventory does not establish the contents of all saves. Steam updates
   its own history, play time and application metadata during the test.

## Building and host verification

Follow [Building](../BUILDING.md) and rebuild the changed Wine Unix units,
iOS server and app targets. The app build runs
`build/ideck-control/bundle.sh`. Supply the matching LLVM MinGW toolchain.
[Stage the ARM64EC upload patch](../../build/dxmt-ios/README.md#steam64-arm64ec-texture-uploads)
before packaging. A stock D3D11 DLL omits the upload fix. Override
`CURRENT_PROJECT_VERSION` on both app and extension with the candidate
build number. The lab packages reused the Alpha 6 payload and relink inputs
with updated components and separate app identifiers.
The [release kit](REBUILD.md#alpha-7-build-791) uses the Alpha 6 app
identifiers and ad-hoc signatures for re-signing. The final public IPA
was not installed over the test phone’s primary app.

Run the following from the repo root with pinned submodules. Set
`CHROMIUM` and `CEF` to the source checkouts for the CEF experiment and
`PARTITION_HEADER` to the pristine pinned `partition_address_space.h`.
The 56 host checks on macOS used Wine headers and DXMT from matching
sibling checkouts. For the CEF glue check the lab read the ten patch inputs
and four build files directly from a local copy of Chromium revision
`2e81dea53f5ecdc1c057e4c70ecd66151987296a` in place of the two
`git show` calls. The patch hash and assertions were unchanged.

```bash
set -eu
sh tests/host/check-jit-bonjour.sh
for check in tests/host/check-{cef64-*,pool-*,ideck,ideck-*,jit-network,jit-method,jit-pairing,jit-env,jit-shortcut-file,steam-game-return,steam64-lifetime,steam64-game-launch,steam-menu-existing,steam-return-focus,steam-cloud,steam-games,steam-ui-keyed-events,steam-ui-native-vm,steam-ui-pool-inventory,steam-ui-pool-owner,dxmt-upload}.py
do
  case "${check##*/}" in
    check-cef64-source.py) python3 -B "$check" "$PARTITION_HEADER" ;;
    check-cef64-cef-glue.py) python3 -B "$check" "$CHROMIUM" "$CEF" ;;
    check-cef64-root-store.py) CPATH="$PWD/wine/include" python3 -B "$check" ;;
    check-dxmt-upload.py) python3 -B "$check" "$PWD/dxmt" ;;
    *) python3 -B "$check" ;;
  esac
done
```
