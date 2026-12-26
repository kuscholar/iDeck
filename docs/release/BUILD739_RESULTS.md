# iDeck v0.1.3-alpha.7 candidate, Build 739

Historical result. See [later Alpha 7 tests](ALPHA7_VALIDATION.md).
The built-in JIT and Library checks improved on the test
phone. The game acceptance test remains open. Do not describe this build as a
fix for repeated game launches.

## What to test

- Update in place using the same signer and app identity. Keep the JIT
  extension, check the address-space and memory results, then follow the
  [iLoader and JIT guide](../JIT.md#updating-ideck-with-iloader).
- The host discovers the local Remote Pairing port in the foreground for
  each setup or enable request. The helper receives a port for that request.
  Keep iDeck open and allow Local Network access. A new process needs JIT
  activation again.
- Standalone Steam64 can now reserve a fifth group of three 512 MiB V8
  tables. The same total virtual range is used. The FEX arena drops from
  7 GiB to 5.5 GiB. Translating large games may exhaust it sooner. Native
  reservations stay single-use. No live browser claim is recycled.
- When the in-process iOS Wine server releases a Steam session window,
  it also queues removal of a leftover swapchain layer if the normal driver
  callback did not consume the entry. The lookup uses the full window handle.
  The host race test checks one retirement with 16 competing callers.
  Physical game exit and visible Steam return remain unverified on this build.

## Physical evidence

One iPhone 15 Pro Max on iOS 27.0, iLoader 2.4.5 over USB, increased memory
enabled, extended virtual addressing disabled, 512 GiB address ceiling.
All tests used isolated development-signed installations with existing app
data. No uninstall, fresh pairing or empty Steam download was required.
Only the tested device and signing setup are covered.

| Check | Observation |
| --- | --- |
| Alpha 6, Build 145 | Three fresh app processes. Loopback was reachable in all three. The built-in helper timed out three times. The original host and helper debug libraries matched the release payload. |
| Intermediate Build 738 | Three successful built-in JIT attaches on the same lab identity. The third launch restored Steam login and opened Big Picture. |
| Build 739, same A/B container | Three new app processes and three successful debugger attachments. On the third run Steam restored login, showed Big Picture Home and opened the Crab Game details page. |
| Build 738, game container | Global search displayed a content error. V8 reported an ExternalEntityTable allocation failure and WebHelper repeatedly restarted. A separate cold session reproduced the allocation failure in Library. The numeric trace recorded 12 distinct table slots followed by a refusal with status 0xc0000017 at event 54. |
| Build 739, game container | Existing game manifest and process log hashes matched across the upgrade. Steam restored login. Opened the 40-entry Library, scrolled down and back up, selected Installed and opened Crab Game. All 15 table slots were used. No refusal in the 77-event sample, new V8 fatal or WebHelper restart through the game attempt. No spare group remains. |
| Crab Game, Build 739 | After Steam Cloud showed Up to date, Steam tracked a process for three seconds and recorded exit 0xc0000005. A 0x1ffff000 address reservation failed in the same run. The final guest exception was a write to address zero in UnityPlayer.dll at offset 0x582aba. The game menu was never reached. Play became visible again. The idle app later needed forced termination. |

The earlier Cloud Out of Date prompt on 738 was canceled. No save conflict
was overridden. Matching the game manifest does not verify save integrity.
The A/B container had no installed games. The separate game container had
one installed title. A matched gameplay comparison against 145, a Hot Roads
run, uninterrupted five-cycle gameplay and a global search fix are outstanding.
Do not attribute the game failure to the smaller FEX arena without a control.

## Reproduction and release checks

Start from alpha.6 at `2ac39beff91251d36f3ad6331d3f8402b3c10e18`. Follow
[Building](../BUILDING.md) to regenerate the native Wine libraries, including
the Unix virtual memory and iOS server window objects. Rebuild the main app
and JIT extension together. Use `CURRENT_PROJECT_VERSION=739` for both
targets. The local Xcode check used Debug, generic iOS, deployment target
26.0 and disabled signing. It was separate from the relinked lab packages.

The device IPAs reused the verified alpha.6 payload and relink inputs.
Recompiled the app Swift sources, JIT helper, local discovery, iOS driver,
native allocator, Unix virtual memory and server window units. The lab IPAs
and candidate use identical main and helper code-section hashes. Only the
lab identities were installed. Regenerate and verify matching source, relink,
licensing and checksum assets per [distribution requirements](../DISTRIBUTION.md)
before publishing.

All 28 checks below passed locally. Run them from the repository root on macOS.

```sh
set -e
sh tests/host/check-jit-bonjour.sh
for test in ideck-return-layer ideck ideck-waterfall ideck-runtime-selection \
  ideck-startup-failure jit-method jit-network jit-pairing jit-env \
  jit-shortcut-file steam-game-return steam-return-focus steam-menu-existing \
  steam64-game-launch cef64-native-owner cef64-twelve-transfer cef64-owned-slots \
  cef64-owned-transfer cef64-image-spill cef64-fixed-guard cef64-fex-pack \
  cef64-layout cef64-lease-trace cef64-lease-file cef64-lease-analysis \
  cef64-pool-plan cef64-image-data-policy
do
  python3 -B "tests/host/check-$test.py"
done
```

For each cold run record a new process, successful debugger attachment and
only newly appended Steam events. Exercise Library and Installed, then wait
for cloud sync. For each of five cycles require an interactive game menu,
a normal exit, a matching Steam PID exit code of zero and a responsive
Big Picture action before launching again. Keep one app process throughout.
