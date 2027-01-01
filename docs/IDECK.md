# iDeck · Beta 1 architecture

[Install](INSTALL_IPA.md) · [Setup and JIT](GETTING_STARTED.md) · [Playing games](USAGE.md) · [中文教程](GETTING_STARTED.zh-CN.md) · [Build from source](BUILDING.md)

The [0.2.0 Beta 1 release](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) uses the native Steam backend in Build 811. The iPhone hosts Valve's Mac Steam client through a compatibility layer. Windows games still need a separate compatibility runtime. All of this runs on the phone.

| Stage | How it works in 811 |
| --- | --- |
| Setup | The [SwiftUI flow](../app/Madeira/SteamUIExperiment.swift#L526-L561) uses the [native launcher](../app/NativeSteam/Launcher.swift) to check installation, connection, pairing, JIT, signing and address space. Only the next incomplete step is actionable. |
| Download | [ValveUpdate.m](../app/NativeSteam/ValveUpdate.m) prepares the bundled Windows runtime, then verifies downloads from Valve. It selects Mac client and browser packages, shared resources and the support files required by Windows games. Steam and games are outside the IPA. |
| Pairing and JIT | [JITNetwork.swift](../app/Madeira/JITNetwork.swift#L33-L156) checks the local route. [Unlock.m](../app/NativeSteam/Unlock.m) advertises the pairing service and locates the developer service for the bundled Unlock extension. The host checks JIT again before opening Steam. |
| Launch | [Runtime.m](../app/NativeSteam/Runtime.m) prepares the Steam home folder and hands control to Steam in a foreground landscape window. The browser address check measures virtual address availability, independently of the signing check for Increased Memory Limit. |
| Input and graphics | [Overlay.swift](../app/NativeSteam/Overlay.swift) manages the floating menu and touch settings. The [iDeck layout](../app/NativeSteam/iDeckPadLayout.h) uses the [controller bridge](../app/NativeSteam/ControlsBridge.m). The Windows runtime draws on Madeira, Wine, FEX, DXMT and Mesa. |

## Differences from Alpha

- The released app identifier is `com.kuscholar.ideck.native`. The embedded extension is `Unlock.appex`, with a bundle identifier ending in `.JITHelper`. A signing tool may change the final identifiers.
- Steam handles login and account changes. Beta 1 keeps its data in its own app container. It does not import the old Wine prefix, library or saves from Alpha.
- The [native source kit](BUILDING.md) and [component record](../app/NativeSteam/PROVENANCE.md) document the host, runtime and third-party sources. The earlier Madeira Xcode scheme still builds the older target.

## Historical reference

For the Windows Steam client used by earlier versions, see the [Alpha install guide](INSTALL_IPA_ALPHA8.md), [Steam64 setup](STEAM64_SETUP.md), [earlier build notes](GETTING_STARTED_ALPHA8.md) and [Alpha 8 results](release/ALPHA8_VALIDATION.md). Device observations below belong to their original builds.

## Original integration notes

User-directed product integration, 2026-10-23. iDeck runs Valve's genuine Windows
Steam Big Picture locally through Madeira/Wine/FEX. It does not install Linux
SteamOS, stream another computer, replace Steam UI, or bypass authentication or
licensing. Madeira's licenses, exception and component attribution still apply.

## User flow

The launcher presents six sequential prerequisite checks: local runtime,
complete Steam/CEF files, development signing, JIT configuration, device
connection, and active JIT with a fresh session. **Check all prerequisites**
re-evaluates current observations; its results are not persisted as proof.
It offers the next action for each missing condition. Returning to the app or
finishing a JIT request runs the checks again. The check button does not start
Steam, enable JIT or change network settings. Account login stays inside Steam
and is explicitly outside the launcher's preflight checks.

Manual launch/account entry waits for all checks. Existing opt-in automatic
startup still uses the established JIT-on-launch path. Steam clients in either
`Steam32BundleLab` or `Steam32Lab` must be complete within the same directory;
files from different installations cannot combine into a passing result.
Runtime preparation works with an already supplied client and does not require
a second bundled copy or overwrite the user's Steam/login/save data.

1. Open iDeck. Prepare its runtime/official Steam resources once in the launcher.
2. Configure the existing Madeira device pairing/JIT flow. Credentials, passcodes
   and pairing approval remain the user's responsibility.
3. Choose **Launch Steam Big Picture**. iDeck requests JIT for the current app
   process, then starts Valve's client with `-bigpicture` in its own Wine prefix.
4. Sign in inside genuine Steam. Steam owns its Remember me state; iDeck never
   copies passwords, refresh tokens or another app's authentication cache.
5. Automatic startup is on by default after setup. Disabling it returns future
   launches to the launcher. JIT must still be obtained for each new process.
6. Use an iPhone controller directly, or tap the guest interface at the touch
   position (existing direct-touch mode, rather than relative trackpad mode).
7. The floating menu offers keyboard, virtual Xbox controls, layout editing,
   settings and automatic-start preference. Home / Back+Start opens it through
   the existing controller routing. Menus consume controller input while open.

## Isolation and data

Build30 upgrades the existing `com.kuschqin.madeira.steamui` installation and
changes its display name to iDeck, preserving the prefix, login state, games and
saves. Retaining this identifier avoids a new free-signing slot and destructive
migration. It is separate from the working Madeira app and main checkout.

The product shell defaults on through `IDeckEnabled` in this branch's Info.plist,
requires the existing `.steamui` bundle isolation, and can be disabled with
`env.MADEIRA_IDECK = 0`. Explicit diagnostics never run concurrently with automatic
startup. Incomplete existing prefixes are preserved, not overwritten by setup.
No Valve executable, game, profile, credential or private log is committed.

## Build

Follow BUILDING.md for the pinned submodules and native dependencies. Source
checkouts alone do not include all required runtime assets. For the research
client resource preparation, use tests/steam-ui/README.md and the verified
`tools/fetch-steam-ui-client.py --architecture win32` flow. Stage that complete,
authentication-free official tree as the private generated app resource
`Steam32OfficialClient`, alongside the existing `prefix-template.tar.gz` and
runtime binaries. Setup copies it once to `wine/drive_c/Steam32BundleLab`.
Missing resources produce an actionable setup error, never a fake ready status.
Do not redistribute Valve components without satisfying their terms.

This PoC currently uses the frozen official 32-bit Steam client. Valve ended its
32-bit Windows client support in January2026; a maintained production solution
is not demonstrated. The 64-bit CEF address-space and intermittent Crashpad
failures remain documented separately.

Example local unsigned compile:

```sh
xcodebuild -project app/Madeira.xcodeproj -scheme Madeira -configuration Debug \
  -destination 'generic/platform=iOS' -derivedDataPath /path/to/private/build \
  CODE_SIGNING_ALLOWED=NO CURRENT_PROJECT_VERSION=30 build
python3 tests/host/check-ideck.py
python3 tests/host/check-steam-ui.py
python3 tests/host/check-steam-ui-keyboard.py
```

Use an authorized development identity/profile for the exact app/helper IDs.
Verify the linked Mach-O (Debug uses Madeira.debug.dylib), signature, install,
launch and phone behavior separately. A successful compile is not device proof.

## Evidence and remaining acceptance

Build29 showed real authenticated Big Picture, a Hot Roads details/download page,
Unity splash and the actual game's menu. Official Steam log tracks app1819280's
`hr.exe`; its manifest reports installed state4. User explicitly reports game
execution works. These do not establish return-to-Steam, Bluetooth input, or
reliable repeated startups. Build29's read-only fatal probe did not reproduce the
Build28 failure; no causal stability fix is claimed.

Build30 launcher/setup/full-screen/menu integration has local compile and host
policy evidence. Build30 is installed and an ordinary launch was independently confirmed alive
on2026-10-24. Product UI/device acceptance remains pending manual Mac unlock
for Device Hub control. Test: launcher on normal open; setup preservation;
JIT handoff; true full-screen Big Picture; controller and direct touch navigation;
floating menu keyboard/overlay/settings; licensed game play and return; app
restart with saved login/auto-start. Do not mark the whole product complete from
these source or host checks.

## Build45 controls and account switching

The floating button now defaults to the safe top-right corner. Drag it to move;
its normalized position persists and is clamped inside safe bounds after rotation.
The scrolling menu includes Keyboard, Virtual controller, layout, Steam menu,
Exit game → Steam, auto-start and settings. Controller
up/down/A also chooses menu entries. Account switching asks for confirmation then
opens Valve's own `steam://changeuser` UI; iDeck never enters or copies credentials.

A small GPL Windows control helper is built from `build/ideck-control/` into the
app by the resource phase. Set LLVM_MINGW to the toolchain root or put
`x86_64-w64-mingw32-clang` on PATH. It accepts only three fixed local actions, uses
no network and no arbitrary shell command. Steam menu focuses the real Steam
window and sends Ctrl+1. Exit game sends a normal WM_CLOSE, waits for actual
process exit, then opens Big Picture. It never force-kills a game; confirm any
save prompt in the game. Visible standard `steamapps/common` game windows are
recognized; focus the desired game if more than one is present.

The isolated Steam session now exposes its virtual player1 before enumeration,
even while touch controls are hidden, through generic HID and XInput. Ordinary
Madeira game sessions retain their previous controller defaults. If the saved
layout contains only keyboard controls, enabling Virtual controller loads Xbox
controls. Read `IDECK_CONTROL_EVIDENCE.json` for actual checks and limits.
Build45's Windows helper reports XInput connected and one HID gamepad; UI touch
navigation, menu effects, account chooser and game-return require separate real
interface validation. Do not treat dispatch acknowledgement as UI success.


## Build48 launcher account entry

Sign in / Change Steam account lives in the iDeck launcher. It starts the genuine
client with a fixed steam://changeuser request; no credentials appear in command
arguments. Big Picture uses the same Steam prefix/session. Account choice and
Steam Guard remain Steam UI operations performed by the user. The previous HUD
account action was ineffective and has been removed. The first launch after this
upgrade disables auto-start once so the launcher is reachable; its toggle remains
available afterward. Physical account chooser and selected-account continuity
are pending validation, not established by successful compilation/installation.


## Build50 desktop-login-first experiment

Product launch first opens genuine desktop Steam. The explicit account action
also requests Valve's changeuser UI. A bounded local observer ignores earlier
log entries and waits for a new exact `SetLoginState: Success - OK` transition,
then requests genuine Big Picture from the same Steam instance/prefix. No password
or refresh token is read, copied into another client, or placed in arguments.
The observer reads at most16KiB per poll and publishes only a categorical success
marker. Split/truncated/replaced logs and stale historical success are covered by
host checks. A command acknowledgement is not proof the Big Picture UI appeared.

For an isolated on-device discriminator without signing out, launch with
`madeira-steam-login-desktop-experiment`. It uses existing saved Steam state,
waits for success and never requests changeuser. User enters any required Steam
Guard/credentials directly. This flow's actual authentication/transition is still
pending device validation; it is not an established fix for browser hangs.


## Build51 saved-login startup

Normal Launch Steam Big Picture (and auto-start) again starts direct Big Picture
using Steam's saved login. Desktop-login-first remains the explicit account-entry
flow and diagnostic argument. This avoids repeating the known hanging live
transition on every normal reopen. Build50 fresh Steam authentication succeeded,
but live transition did not complete; its JS persona error is not proven causal.
Build51 also isolates current-process PEB32 queries from sibling startup globals.
On-device UI and longer stability remain separate validation gates.

## 64-bit-only installation capability

See [the investigation and reproducible backport](IDECK_64BIT_INSTALL.md) and
[redacted device evidence](IDECK_64BIT_INSTALL_EVIDENCE.json). The unmodified
Valve platform DLL reported Is64BitOS=false on the previous ARM64/Wine setup.
Build58's API/enumeration repair changes that same-device result to true.
Build59 restores/pins the legitimate x86 client after its automatic migration
to a failing 64-bit CEF path, preserving account/game data. A fresh same-prefix
session logs saved-login success and uses the original cef.win7 helper. Actual
Ratatan installation/download acceptance remains pending user/device UI access;
these API and login results alone are not a completed installation test.
