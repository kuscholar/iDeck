# Linux Steam + Madeira on iPad — iPhone Control transport test

A bounded wired test on the selected iPad Air 4 (`iPad13,1`, iPadOS 27.2)
verified iPhone Control screenshot, accessibility readback, and HID touch.
CoreDevice reported an existing pair and a usable compatible developer
image, and separately read back the installed iDeck Linux Lab Build 139
(`com.kuschqin.ideck.freshtest`, version 0.1.3). The Lab was in the
foreground and showed its terminal Steam-exit message.

| Input or artifact | Verified identity |
| --- | --- |
| iDeck experiment source | `6fb0df1b4be5e00609e4ef98c9a2f081e8a76b41` |
| iPhone Control | [v0.5.1](https://github.com/Derrors/iphone-control/releases/tag/v0.5.1), source `d4c72219e7d0aae7b886983ad5c34e9d4fddb757` |
| iPhone Control's idevice dependency | `fb9a4d7b03049ed70e9e5891744d6939a13b5e8f` |
| macOS arm64 release archive SHA-256 | `b9ae358adbefccbbe9c3f6ab8149eb85a5d8c47662562bb1fa02004063fb83e9` |
| Release executable SHA-256 | `614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196` |
| Private test harness SHA-256 | `33d07a42ec25114343db28d2e74f3dc5102d62546ef53b31b3a45e2b8de88d15` |
| Before and final frames SHA-256 | `ed03ce91c7c4b63907f7746b1a5cf018620a91254d542096b0d50f14abe7520e` |
| Frame showing the keyboard SHA-256 | `515931aaa1703ada2265fb5ffa1f824a01951b5955c3da3db14d4ffd4dcbf188` |

The GitHub release digests, Ed25519 manifest signature and executable
signature were checked before execution. A temporary daemon used the
release's iPadOS 27 native backend through a private local socket and
MCP over stdio. A USB relay allowed only the preselected Air to be
discovered or connected, because upstream also probes attached USB
endpoints for device metadata. Existing pairing was used in place via
the operating system. No device-side helper, Wi-Fi enrollment, pairing
change, app upgrade or Steam relaunch occurred. The daemon exited at
the end of the trial. Captures and USB receipts remain private.

The 1180 × 820 initial capture showed “Steam exited unexpectedly.
Existing state was preserved; no automatic retry.” The screenshot's
native keyboard button was tapped. The accessibility response then
reported “Hide keyboard,” whose coordinates were used to dismiss it.
A capture taken around dismissal still showed the keyboard while the
accessibility tree had already lost that key. The settled frame matched
the initial frame byte for byte, and a fresh accessibility read also
showed the keyboard absent. Treat the image immediately after a touch
as potentially delayed, and confirm the state with a settled capture
and accessibility readback where available.

This rules out an inherent lack of wired screenshot or touch support
for this Air on the tested tool version and live USB state. It does
not establish recovery while Apple's RSD path is failing, since
CoreDevice responded during the preflight and the new backend also uses
CoreDevice services. Build 139 stayed on its terminal Steam page. This
test exercised no Ratatan launch, renderer, input or return cycle.
The next discriminating game test can use the verified control path
on the selected Air and bind one genuine Play, runtime result, and
return receipt to the same attempt.

## Build 141 physical upgrade and one Ratatan Play

Rechecked the sealed Build 141 package from source
`f5b592f0126d10e54693a550a3148d8e40c9290e`. All 13 archived artifact
hashes matched. Deep strict verification took 113.68 seconds and passed.
The Lab and JIT Helper each matched the selected Air, their exact app
identities, the existing team and the same signing leaf. Before the
upgrade, iPhone Control showed Build 139's terminal Steam-exit page.
The current owner receipt reported zero guest entries and Linux workers,
and `game_launched=false`. Only that Lab process was ended. CoreDevice
installed Build 141 over Build 139. The old app-container startup
receipt matched byte for byte after install and before starting 141.

The new Lab launch and native startup receipts agreed on Build 141 and
PID 41109. The native log recorded `linux_frontend_selected`; the
physical screen showed the official ARM64 Steam updater. Two health
samples 89.999 seconds apart had identical updater logs ending at
`Extracting package`, with an increase of 156.222 seconds of process
user CPU. X11 v3 returned successful nonwhite center samples (0/64
near white). The updater subsequently completed and Steam automatically
restarted within the same Lab process. The visible Steam startup
animation progressed to populated Big Picture Recent Games with
Ratatan and its prior play history. No additional sign-in was shown.

A physical iPhone Control tap selected the Ratatan tile. Its game detail
page showed the real Play control. The pre-Play health record showed
zero submissions on Build 141. One iPhone Control HID tap of Play led
to Steam's launch overlay and the Lab's diagnostic-only notice. Valve's
game-process log recorded `waitforexitandrun` for AppID 2949320. The
matching native receipt advanced submitted and completed to 1, with
`library=1`, PE machine 34404, `wrapper_result=125`, and
`game_started=0`. The health result independently recorded
`diagnostic_only=true` and `game_launched=false`.

After that diagnostic response, Steam returned on its own to the
Ratatan details. Another touch on the tab row moved the guest viewport
and the matching physical frame showed the page still responsive.
The final health read kept the same Build 141 PID and completed Play
sequence 1. Ratatan's manifest still reported installed state 4, build
27015170 and 1,858,171,002 installed bytes. Its LastPlayed field changed
as part of the diagnostic attempt. Steam Cloud stayed Out of Sync and
no save choice appeared or was made.

Build 141's current compatibility tool validates the one real Play
request and returns a diagnostic result. The actual Windows executable
never started, so there is no gameplay, normal game exit, or verified
post-game return. The next discriminator needs a supported embedded
Madeira launch boundary that can honor the live Linux client's original
Play and retain its account and launch semantics. Another Play on this
unchanged diagnostic build would repeat the same refusal. The device
was left running the same Steam session.

| Exact tested input or private receipt | SHA-256 |
| --- | --- |
| Build 141 signed Lab executable | `67bb4b66e0e0d3966f3dfc1c6a3de251d19c7897d1162e4e5487578b1068bd86` |
| Build 141 signed JIT Helper | `0d1cc8ee4883743872323256cdf2a0bc1cce0078ee1385d5ab2d91b483e8716f` |
| Root filesystem pin | `8afdfb2b9dfa76eef305865ec64994451a7cf953fd1bc2eb3a53fd10d066d84a` |
| Packaged compatibility executable | `683e50f2c96a8a991a7a384e74835788efe4bb22c89d2dfe397e46a2027c03ba` |
| Packaged SDK probe library | `6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508` |
| Packaged X11 v3 observer | `e1af6cc5e597ee90e9dd1d2ceb0f2e84ca91642ba8310d256e149322543d389e` |
| CoreDevice install / launch | `a58fabef616cd823134a3d790abeaadd97f00f7c84ee23e5feda6e1541f09ab3` / `ba66f235d0aecd65b037445365c944ac6d0a888d68a7d50746a464b828e38b1f` |
| Native startup | `af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517` |
| Before Play / after Play / final health | `328ff5b1723273469bd8836af651a9c39d352b46d8dc9f0ac68c70eae15b4f5e` / `0fb098b948ceba195849e4a01b7cf8d5d7c9e188b8d055dfee9a1b7e61633834` / `f8a9aa485320f71a2bd029898c91102d7614f58fb367272ea64ff018024c1069` |
| Big Picture Recent Games / Play diagnostic / responsive Steam frames | `49859a5838fec2582987e5fe57aacafb8fc508b897693f539b479a5821796d3a` / `01a34c8fdd07482118ac09ecb951d8cb57d8458a2eaa207d7bc419219f8fa2fc` / `85b5255b381ffeed4c5efce67549779a819ad9d1f403391aff043db94b343ddb` |

## Build 141 follow-up — Cloud path and live Linux Steamworks

The same paired Air 4 and Build 141 Lab owner (PID 41109) still held the
original Ratatan Play, with exactly one submission and completion.
The durable SDK result for sequence 1 was AppID 2949320, stage 7, and
`init_result=0`. The Build 141 source defines stage 7 as a successful
`SteamAPI_InitFlat` followed by an exact AppID readback via
`ISteamUtils`. This is positive evidence for the genuine Linux-side
Steamworks context during that Play. The same attempt still reports
`diagnostic_only=true` and `game_launched=false`. The native bridge
returns 125 by design and the Windows path has no verified client
factory or callback dispatch bound to that live Linux session.

Steam's Ratatan Cloud log on the original Play recorded three
`WinAppDataLocalLow` resolution failures on entry and again during
exit sync. AutoCloud reported that it watched zero files. Its
sync-complete messages did not establish upload because the same
sequence explicitly skipped the affected paths. The game's shared
library compatdata directory was readable and empty. No matching
directory was returned for the default game library. The separate
Madeira prefix existed with its Wine registries, but its three checked
Windows-profile LocalLow directories had no entries. This result is
limited to the isolated Lab prefix. No Steam choice to upload a verified
local copy was seen, and no cloud or local save was changed.

A physical iPhone Control tap dismissed the Big Picture screensaver.
The viewport settled black with the native Lab overlay. A single
Lab-scoped full-frame refresh advanced RFB decoding from 977 to 978
and completed Metal work from 982 to 983. The same black viewport
remained. A single Steam menu key then drew a white left panel, with
the rest black, and the final physical sample retained that state.
These controls show transport and presentation completed across the
fault and the guest responded to input. They leave the guest-side
rendering cause open. The only 64-pixel X11 center signal in this build
counts near-white pixels, so it cannot distinguish black from color.
No Lab restart or second Play occurred.

Valve documents the Windows save root and the developer's
cross-platform Root Overrides. Ratatan needs a verified Steam-facing
prefix route to the actual Windows profile's LocalLow before sync, and
the upload direction must be explicit. Valve's Proton has its own Wine
client adapter. The cross-runtime endpoint required here is a supported
Madeira Windows Steamworks factory and callback path connected to the
same Linux Play, followed by the game's real Windows terminal result.
The local main branch's Steam focus helper can focus the existing
client after the Windows game exits. A diagnostic exit and a direct
executable start cannot stand in for that lifecycle.
[Steam Auto-Cloud](https://partner.steamgames.com/doc/features/cloud)
[Steamworks API](https://partner.steamgames.com/doc/api/steam_api)
[Valve compatibility adapter](https://github.com/ValveSoftware/Proton/tree/proton_11.0/lsteamclient)

| Private evidence | SHA-256 |
| --- | --- |
| Ratatan Cloud log | `8c5955cb3dd929b9ad170b2496de6f8ce20c5a6063b46a1e47a2c83f08d1e8b0` |
| Final durable health | `f578e296d9b67842be84240a17f201db8849c3d9392271b417f11a6b8601773b` |
| X11 v3 samples | `f86ca439271d8c6afb2ce7f37fa50be5e4217c47ff72bd9361f69a3a1749c7d4` |
| One full-frame refresh receipt | `38de1557b7124e385ea032d5dd46cbaae60480b24b63197425bc4d8b7b282d16` |
| cloud-wake-settled.jpg | `1280a2c3a4e9ba902c3394ad934bfc9418d9c8dc2fb6aa098136cf83b6eac650` |
| cloud-after-refresh.jpg | `c8818be6342e8d198265012f272a60f823633814a61aa5dbb5cc38702190cfb5` |
| cloud-after-menu-settled.jpg | `a615cf7dbaa816b99f46532de3bd31a85c81e144cc83c1bbc2e91a6cac81869e` |
| shared-game-compat.json | `7a4ce0e212bb4e50bfaf4b92d7704b023b1316f43193c6af145bcd7c23941178` |

## Original Play subscription readback and wrapper migration

A fresh iPhone Control frame on the selected Air 4 showed the original
Build 141 Lab's diagnostic notice and partially drawn Steam menu
after idle. No Steam Cloud choice offering a local upload appeared.
The physical session was preserved and no second Play or save operation
was issued.

The exact ARM64 SDK packaged with Build 141 exports
`SteamAPI_SteamApps_v009` and `SteamAPI_ISteamApps_BIsSubscribed`.
The opt-in compatibility observer now queries the current-app
subscription only after initialization and exact AppID readback from
Valve's original Play. Stages 9 and 10 record true and false. Stage 7
continues to record only the matching AppID when the subscription
accessor or context is unavailable. Valve documents limits for
`BIsSubscribed`, including a true result for certain DRM or restart
paths, so this result is observational. The 16-byte receipt format,
attempt binding and diagnostic exit 125 are unchanged. No account ID,
ticket or credentials are added to the receipt. [Valve ISteamApps](https://partner.steamgames.com/doc/api/ISteamApps#BIsSubscribed)

Twelve sanitizer cases exercised the observer's initialization,
unavailable API, exact AppID and subscription branches. Four real
ARM64 ELF runs in a host LinuxRunner fixture checked the native
transaction and durable result with the native append log already
at its cap. The exact pinned SDK without a live Steam client returned
stage 4 and the missing SDK returned stage 2. Two explicitly synthetic
SDK responses tested stages 9 and 10. All runs produced a single capture
and diagnostic exit 125, with no game launch. Seven actual fakefs cases
passed 53 assertions covering upgrade from the Build 141 payload,
republishing an identical pair, refusal of an implicit downgrade or
tampering, and preservation of the existing SDK and unrelated files.
The independent builder and package verifier accepted both pinned
wrappers and rejected an altered one. The ordinary ELF rebuilt
byte-for-byte unchanged.

| Exact host input or output | SHA-256 |
| --- | --- |
| New opt-in ARM64 wrapper, 5,480 bytes | `0bbf7e8f3af35dba2e12afef152f2113513c25fe078396cf7f77979e68795ab3` |
| Paired unmodified ARM64 Steamworks SDK | `6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508` |
| Existing Build 141 wrapper | `683e50f2c96a8a991a7a384e74835788efe4bb22c89d2dfe397e46a2027c03ba` |
| Pinned LLD | `117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa` |
| Pinned ARM64 glibc | `70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13` |
| Ordinary wrapper control output | `5005aec4a9ecd5c70d4f2c2a32a137740a56cb6facb49ba610e59489f1112bd9` |
| Four host LinuxRunner replay receipts | `19de6e4f8295d711d9028914700d6ed3f4aaa1a9160b6d9379b7429a565bbb1c` |

The opt-in ELF uses the source under `experiments/linux-steam/guest`
with the pinned compiler, linker and libc. The reproducible compile
command, with inputs supplied by the private build, is:

```sh
xcrun clang --target=aarch64-linux-gnu --ld-path="$LD_LLD" -nostdlib \
  -fno-stack-protector -ffreestanding -fno-builtin -O2 -Wall -Wextra -Werror \
  -DIDECK_COMPAT_STEAM_SDK_PROBE=1 \
  experiments/linux-steam/guest/compatibility.c \
  experiments/linux-steam/guest/steam-launch-sdk-observer.c \
  experiments/linux-steam/guest/glibc-start.S "$LAB_ARM64_LIBC" \
  -Wl,-e,_start,--dynamic-linker=/lib/ld-linux-aarch64.so.1,--strip-all \
  -o "$PLAY_PROBE_ELF"
```

No new app was installed. The physical Linux SDK success from the prior
Play is still stage 7. The next runtime integration needs a real
Windows Steamworks endpoint able to consume the original Linux Play
without a second login. The save test also needs a valid Steam-facing
prefix and a genuine local save before selecting a local upload.

## Bind the original Steam Play to the game's compatibility prefix

A fresh iPhone Control read on the selected Air 4 showed the same Build 141
window in its idle-rendering fault. The original Lab PID and one Ratatan
Play still matched the durable receipt. The scoped CEF log read found no
matching new fatal renderer event in the latest bounded slice. No save
choice appeared and the Lab was left running.

The existing Play frame carries `STEAM_COMPAT_DATA_PATH`, but the file
adapter previously validated only the executable and its working directory.
The native adapter now opens the existing `pfx` directory through the same
trusted library capability, for the exact AppID and canonical captured
compatdata path. It requires the separate native root for the shared
library, refuses cross-library paths and symbolic links, and never creates a
directory or follows a fallback root. The open descriptor is a runtime
input for future launch admission. During the current diagnostic Play it is
closed after observation. The durable receipt records only the numeric
`compat_prefix_status` with the existing attempt, independently of the
game-file result. A missing prefix therefore remains distinct from a failed
game-file validation. Neither can imply an upload or game execution.
Valve's compatibility tool uses a `pfx` under the compatdata path, and its
Auto-Cloud documentation identifies LocalLow as a Windows profile path.
[Valve prefix convention](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/proton)
[Steam Auto-Cloud](https://partner.steamgames.com/doc/features/cloud)

Four sandboxed LinuxRunner replays drove real ARM64 ELF through the existing
capture device while the native append log was capped. The durable status
was 0 for the matching physical prefix, -2 for the absent directory,
-20 for a symbolic link at the prefix, and -18 for a different AppID.
The positive fixture's marker and the symbolic link were preserved.
The guest tool returned diagnostic exit 125 in all four. Direct host
ASan/UBSan checks also covered both library roots, capability absence,
leading-zero AppID aliases and symbolic links above the prefix. Both
changed prefix/policy translation units compiled for iOS arm64.

This closes the native lookup gap. The existing Air Build 141 was left
installed. No local or cloud save was uploaded, copied or overwritten.
There is still no verified live Windows Steamworks dispatch bound to the
original Linux Play. A subsequent physical run needs both that endpoint
and a validated Wine prefix with the genuine local save before selecting
an upload direction.

| Evidence | SHA-256 |
| --- | --- |
| prefix.patch | `1b5ff8f6860802ca5c9b150990e344498add6b62dd71f7b4e04d65b8452a9b61` |
| prefix-control.c | `30b71d537f0a8e6b74f92cdb666d871426b8658d494169558bf36872e60dbfda` |
| snapshot/evidence.json | `8e624f78a1b9d9ec877c611f6fb67987d65bc0bbeeb30d1238b4f99220aa2c06` |
| ios-prefix.o | `58a1a909e24ac30e683a6d6a1d3f1d3b70aae06af5a5e5412a10cbdf3be72ff5` |
| ios-prefix-policy.o | `048a6dd4ec305c74e2bbe5ef02ef661c8f3d38e7fc7f6d0bd55bca28a5097d37` |

## Preserve the owned Wine control across the Valve updater exit

The selected Air 4 (iPad13,1) still showed the existing iDeck Linux Lab
Build 141. A read-only iPhone Control frame showed the dark guest surface,
the white left panel and the visible Play diagnostic notice. The previous
Play remains the only observed attempt. Build 141 does not contain the
owned Wine control used in this checkpoint. The new frame had no Steam
Cloud conflict choice. No save or app data was changed.

The retained frontend always supplied the normal Steam script on the first
restart, even after the ordinary Valve updater exit 42 that Build 141
observed. That discarded the owned Wine fixture if its one-shot request
was still pending. The Swift worker also required the initial Linux
adapter's `guest-running` stage on the retained wave. The new code passes
the owned script on the first normal updater restart only when that mailbox
is still unused and open, and revalidates the guest fixture before passing
its original arguments. Subsequent eligibility uses the retained frontend
snapshot. An expired, consumed, closed or altered control leaves ordinary
Steam startup available.

Seven macOS fakefs/mailbox controls passed with ASan and UBSan. They covered
a pending request, content change, symbolic link, expired origin, successful
origin with late guest publication, submitted request, and abandoned
request. Seven host Swift checks covered initial startup, a live retained
wave with a stale initial marker, preparation, drain and error. The
retained frontend compiled for iOS arm64 with the owned control enabled.
No Wine or licensed game executed in these controls.

The next discriminating physical test is the owned Windows fixture after
one ordinary updater exit in a fresh signed Lab candidate. It must provide
a matched Wine start and terminal result while the retained Linux UI stays
interactive. This distinguishes runtime coexistence from the missing
licensed-game interface. Valve's Proton adapter calls the actual platform
Steam client from its Unix-side Wine code. A Windows PE in the embedded
Darwin Wine runtime still needs a compatible, supported dispatch to the
live Linux client for this acceptance path. The owned fixture does not
supply or validate that interface. No external client login or local/cloud
save selection was performed. [Valve Wine adapter source](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp)

Source base was `023bb5d27205c5f494fd5c08335640b065382506` with LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. Compiler was Xcode 27.2
(27B52). The bounded evidence and full frame remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source patch | `bc9ba16171054c6ff5708abdd2c55920b4b65fa76ab5e5aa345cbfc6a6c0b0e2` |
| Host control source | `945837567ad2c6a9bfe64ef5d5aa185c47bdafeb70ad73388c6dfd77e9b1b985` |
| Host control binary | `911f649599f912e049674b3f833a8247a7601cc506a970cf5a63d6697ea3cf83` |
| Retained frontend iOS object | `3174796139fd9e46f2b46a986ec97b8bf75bd3495b9dd5ec0c0ee30e86de3b92` |
| Host Swift control source | `755c4815c43c214f048ec686d6f5be39855604bbb175a3c53c46dcdc018b1e82` |
| Host Swift result | `6cd608b14d905bc95682c1a3f8f8566a1d617a951a60bf60449a49c7eeb601da` |
| Host control guest fixture bytes (Build 141 compatibility ELF) | `683e50f2c96a8a991a7a384e74835788efe4bb22c89d2dfe397e46a2027c03ba` |
| Host libish | `dbe9c22a57e4ab266269a0a8d7d51ae19aa68b06568431122084c5a3b7c7c79b` |
| Host libish_emu | `4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4` |
| Host libfakefs | `298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368` |
| Read-only Air frame | `bd77c949c14475ba4d6d03fabc7ec7088dd31fe555a95e5529b556884a433bcb` |

## Build 142 package and current Build 141 owner

Build 142 was assembled from clean source
`1cfa318dac9913e89ef9897807dc91a2ee1a4f6f` with LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`, FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf`, and Wine
`9129e9684daaeae70da9435e7c6060e59392634e`. Existing archived compile
commands still referenced the removed iPhoneOS 27.0 SDK directory. The
private rebuild substituted the current Xcode 27.2 SDK path for that exact
argument and left the archived inputs and original checkout intact. The
iOS arm64 build and package verification succeeded. The package contains
the owned Windows fixture and its isolated dependency path. It is a
runtime control and carries no original licensed Ratatan Play adapter.

CoreDevice verified the paired wired Air 4 and the existing Build 141 Lab
owner. Two health receipts from the same process, 280.002 seconds apart,
showed 428.509 seconds of user CPU and 27.390 seconds of system CPU. Both
samples had 155 tracked guest entries and no game execution. The dark
Steam screen alone did not establish that the Lab was idle. A bounded
Xcode Time Profiler request for that exact confirmed owner returned
`Cannot find process for provided pid` (exit 21), so there is no trace
attributing the CPU use to CEF or another thread. No install, termination,
Play, or local/cloud save operation was performed.

The disposable package was signed with the existing matching Air 4 Lab
and JIT Helper profiles and signing leaf. Deep-strict verification passed.

The next physical discriminator is to run the package's isolated owned
fixture after the existing Lab reaches an idle or terminal boundary.
This would test Wine start and exit across the retained frontend, with
the original logged-in root left alone. Qualification remains zero full
licensed cycles. The game-facing Windows dispatch to the original live
Linux Steam client and the cause of the dark guest viewport remain open.

| Evidence | SHA-256 |
| --- | --- |
| Native runtime assembly | `53cf838f404f089e97f6b721415968612f929338d8768c4e87625e15e749f7a5` |
| App build inputs | `890173c34ad1de72cbbbfc71bd41631c98828ef9b23bea57499f9e78a3cd919c` |
| iOS package verification | `0440032e15b2fbdb66d1222a42637dd7601db465580fec04540731c7abee18c4` |
| First current health sample | `b7b1f9bbd2e5800a4a7d3ce937622942d68c6c30c90250c9cfa43cf146804b5f` |
| Second current health sample | `ae0743a91fdc0a318af662bf28eb1fcf2393493135af337313437be33d36ba22` |
| Bounded profiler result | `2b5c2622375519578e5922eae2db6339805009bed313332cdfaea9b5d509dfb8` |
| Strict signing receipt | `20ba4a4daeef7269134cd83735c8918ae06a6004f45cc51f2726a48b82fd36fc` |
| Signed Lab executable | `d333f89f54747836fe75d0675d59a70b408f68d3ced726790af016972c6c0ea1` |
| Signed JIT Helper executable | `143c2dffb645a8265ba2bd9ab87fb91ffb589a336f2b6b5e94dfc57aaa691984` |
| Bounded signer sample | `70bab7de048c7fa11a3f8d7d2f85c77b045da0d5a566cb8cb62612187afd7cd8` |

## Locate the dark Steam viewport with a versioned X11 sample

A fresh wired iPhone Control frame from the selected iPad Air 4 showed
Build 141's dark Steam viewport and its Play diagnostic notice. The same
CoreDevice owner still had one Ratatan submission and completion and
`game_launched=false`. Across two same-owner health reads, 450.014 seconds
elapsed and user CPU advanced by 688.412 seconds. No termination or upgrade
was admitted while the old guest was still active. A final same-owner read
730.010 seconds later showed another 1,072.245 seconds of user CPU and
155 tracked guest entries.

The guest's existing v3 X11 output had reached its 120-record limit.
Its last 1280x800 sample preceded the latest health record by 1,711.407
seconds and reported zero near-white pixels out of 64. That measurement
cannot separate a near-black viewport from normal color and the sample
is too old to correlate with the new frame. The earlier full refresh
advanced native RFB and Metal counts, which established transport activity
but did not resolve where the dark pixels originated.

The v4 guest observer adds an RGB near-black count for the same 8x8
`GetImage` reply. Each channel must be at most 10. It still captures only
one bounded region per snapshot and writes only numeric counts. The
versioned executable and output names keep the prior files intact. The
observer remains off by default and its sampling limit is unchanged.

The same ARM64 ELF executed against genuine LinuxRunner/Xvfb/Xlib host
controls. Color produced 0/64 near black and 0/64 near white, white
produced 64/64 near white, and a dark fixture produced 64/64 near black.
The ASan/UBSan wire controls and six shell-gate cases passed. Fifty
real fakefs installer checks passed, including preservation of existing
v3 payload and staging bytes. A timed replay using the previously exercised
fixture root initially hit a stale X11 bind and was rerun in a fresh
private clone. The three timed samples were 30.011 and 30.011 seconds apart.
The control sent SIGTERM only to its own watcher and reaped it.

Local `main` still starts one Steam client from the iDeck launcher. Its
Windows game-close helper waits for the game and then focuses the existing
Steam window. The Linux display probe does not yet establish that
Windows Steamworks calls reach the original live Linux Play. No app or
save mutation occurred on Air, and qualification remains zero of two.

The next live display discriminator needs v4 pixels captured within the
same interval as the physical dark frame. Near black inside Xvfb would
direct the follow-up toward the guest render path. Color inside Xvfb
during the physical dark frame would direct it toward capture/decode or
the native viewer. The signed Build 142 still provides the separate
owned Wine runtime control when the normal admission gate opens.

Source base was `256acf615ac866dc4c45081622814d3c3dcf91d9` with
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.
All raw receipts and frames are private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source patch | `d19b7579bd951443a7f20aeaab9ad079da992bd4005a1fab2a8a94d146ecf1bc` |
| Wire control evidence | `e342bc7fae15274913b0c4599e94f4b23e869496a0dc219a9de09a34a0e63484` |
| ARM64 Linux ELF | `13762ecb19db71790890183b5ce59bf4df35ae44b695a25edf6328f146841e30` |
| Shell gates | `92471aeafd62bd04a03cb04e69bae99652d68df7584e417e565b1cdb9cfc3c8b` |
| Host real X11 evidence | `4eedb2688bc98e84ddb5205aeb431fe266e9fabaec6e91bac4e0da481e4b0535` |
| Host installer evidence | `12b6a6fc30a86dda1c6252e3efd9e878db3b72024234825ff3974634ffb5bd00` |
| ARM64 Linux timed ELF | `ea921afead94f97c6e458e49d32e0614aca463c53b4361fe21c7186999c41382` |
| Host timed X11 evidence | `e37b218ee669864db9067011449a3ec4dbeadec4cf3f761da7937c2f8e64452d` |
| Last Air v3 stream | `59310b2f55c3707d9c7a9b05b14a3b355fba75e330f90b6d1a6baaf026786dd9` |
| Air paired frame | `002093978343ee9dd3b658eff30f5e5914fd7738469e430a9916708806b89fd4` |
| Air owner health | `e6c19b7b51e4f02722ae7e50d66fb8d6c31a2341105e9dd854439a18cc5d0d8d` |
| Final Air owner health | `64ee2dcd516a3c57383b18094aab045ad07877ddacb1a2e826d265622bcee455` |
| Host pinned interpreter | `935ea1c9291bd8fe870b9a8da3183226d33e5b5c71da8b493978dbab579750a3` |

## Report the live retained wave after Steam's updater exits

The selected paired Air 4 still had the Build 141 Lab owner. The first
Linux adapter reported phase 8 and `initial_call_returned=true`, as it
had after the normal Valve updater exit. The same owner's later receipt
still counted 155 guest entries and advanced by 112.755 seconds of user
CPU over 80.000 seconds. The first adapter's result could not establish
that the retained wave had finished.

The existing native health file keeps the old fields for compatible
readers. A retained build also includes the current wave, phase, error,
and reaped count from the retained frontend's own snapshot. The raw
Linux wait status is present only once that owner has reached dormant
without an error. A running or draining wave cannot advertise an exit
status, and an unavailable snapshot is explicit. This observation grants
no permission to launch Wine or replace a live application.

Sixteen ASan/UBSan controls passed with the field enabled and disabled.
They include a running second wave while the old adapter reports exit,
a drained updater exit 42, normal exit, a poisoned wave, and unavailable
snapshot. The running-wave receipt remained readable after the append log
capped. The changed writer also compiled as iOS arm64 with Xcode 27.2.
These are serializer and target compilation controls.

With the Lab confirmed foreground and unlocked, one supported Lab Back
action dispatched Escape down/up. The same owner logged action 7 at
navigation sequence 2, two additional local RFB key writes and no write
failure. Matched iPhone Control captures had zero changed RGB pixels
in the central dark viewport crop. The white panel and diagnostic notice
remained visible. This rules out recovery from that single action.
It establishes local delivery to the RFB stream, with Steam's handling
unverified.

The same Build 141 owner kept one Ratatan Play and
`game_launched=false`. Over 370.005 seconds user CPU rose by another
526.599 seconds. No normal Steam exit control was visible, and there
was no new Play, upgrade or save selection. The signed Build 142 remains
available for the isolated Wine runtime test when the old Lab reaches
the normal replacement boundary. Qualification remains zero of two.

Source base `11edf4ec8c1fb3fa1338568cba53e7ed02943f64` uses the existing
LinuxRunner pin `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. The evidence
files and image data remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped patch | `5ec534c5c8c99678e794c033afa7fb6bffd10ec6ba845e9c0e8fb4b73f49beb2` |
| Serializer controls | `da3ed108975d867a96ffb2ee19a3c951efc179645167451767bd9135fe56aca8` |
| iOS native health object | `d245ac68ca4a06e4653dd3b91c07721c316bf388a41dee7effe94588fcb025c5` |
| First owner health | `ec5550c4e3782fef353784d252c164ce7362a251266d112b7708b4be45281d27` |
| Owner health after Back | `2653d3f73cea6e997e50c19c3a800dc0b0de3cd0e110e6abb8318c70bcbc1ec9` |
| Physical frame before Back | `59c194dd7b80cc0df50e947ba018c247e5fa1b61044faa56b8b9a92a2bb3f119` |
| Physical frame after Back | `661ddb4c2113a38aeed25c9de0b11df4a5e85ac1457a534b7199abf4ac81942f` |
| Private decoded-frame comparison | `9ca80ef516019ab49b8dcf5c6de3ae5fe200fe844b4c8b3c6a763ffb1f8aba15` |

## Keep the original Play's physical compatibility prefix through handoff

The original Play already resolved an existing canonical compatibility
directory when one was present. The adapter closed that descriptor
immediately. The retained request later reopened the executable through
its native library capability, but had no way to tell whether a different
directory had taken the same prefix pathname in the interval.

A pending shared-library request now retains the verified prefix
directory descriptor when capture can open it. Revalidation uses the
same original request and native library root and compares the device and
inode of the directory still at its canonical pathname. A removed,
replaced or symlinked prefix cannot pass that recheck. Ordinary writes
inside the same directory remain valid. Native discard releases the
descriptor. A capture without an existing prefix can still produce a
diagnostic receipt and supplies no evidence of a local save.

The actual ARM64 IPC controls passed for the physical Windows library,
the older shared layout and capture disabled. Follow-up native controls
kept bytes written into the original prefix, rejected removal,
replacement and symlink substitution, and accepted a fresh capture of
a new valid prefix. The combined fixture also passed with the existing
uncommitted game-executable identity checks. The changed policy compiled
for iOS arm64. The host controls inspected an owned PE fixture without
executing it.

Valve's Auto-Cloud documentation describes `WinAppDataLocalLow` as a
Windows save root. Pinning the original directory does not establish
how the live Linux Steam client resolves that root for this custom tool,
or provide a Windows Steamworks endpoint for the signed-in Play.
[Steam Auto-Cloud](https://partner.steamgames.com/doc/features/cloud#steam_auto-cloud)

The selected iPad13,1 still had the Build 141 owner. During 140.002
seconds the same process accumulated 194.272 seconds of user CPU. The
original Ratatan request still reported one Play and no game start.
Read-only CoreDevice listing returned zero entries in the shared
Ratatan compatdata directory and each of three checked Lab LocalLow
directories. There was no local save to select from those paths. No
Play, upgrade, app termination or cloud write was issued.

The signed Build 142 remains the owned fixture test when the existing
Lab can be safely replaced. This checkpoint preserves the storage
identity that a later in-app game path needs. No physical licensed
game-and-return cycle has qualified.

Source base was `e3e0f31e13431ca13ddafc9b1c6c3dca9fa3ef82` with
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. Receipts,
Windows fixture, and exact build logs remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source patch | `e0a5c9adeac2c2fc2fb306d63bec33139f45f6e4f1f25374f2ed2731d78c88af` |
| Physical Windows layout host control | `d1ee34298aa7ec921373d607b685447b7d855e648696c2f07d9a3874f15f6620` |
| Legacy shared layout host control | `2b6f9979faca5ab9d4521175acd33208e33d16f0f3c38306cf6c772f3276e3f1` |
| Capture-disabled host control | `83c71d60984921194ec5d1adc5e429aa79d286c9071f7b7863c6a1f531b29407` |
| Combined game and prefix identity controls | `6caa2d2785f59fec8a088b8c7743b141834f71b66f82ba639f79cb646fb444a1` |
| iOS arm64 policy object | `242d4d1974b93201166e3fe39e9717ceb0e82da7c02d4a223b329f0c13c4234d` |
| Air save-directory inventory | `a82ea8537f2ad13932e0f22eaa443e13758fa046388d05f2b3dacbaeeb15afe4` |
| Air exact Lab health | `474475bdc184bd5dbd57ed5d74f13aed5771827e74f24e987f0931daebfc89b2` |
| Host staged libish.a | `dbe9c22a57e4ab266269a0a8d7d51ae19aa68b06568431122084c5a3b7c7c79b` |
| Host staged libish_emu.a | `4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4` |
| Host staged libfakefs.a | `298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368` |

### Original Play Steamworks context lifetime

The opt-in ARM64 compatibility wrapper previously called
`SteamAPI_Shutdown` and unloaded the official library immediately after
reading the original Play's app and subscription status. This ended the
probe's client context before the wrapper received a terminal reply.
The wrapper now retains that context through the wait only after the
original nonzero app ID matches and the SDK reports a subscription. It
releases the context once after reply or failed wait, and immediately
on rejection. The regular wrapper is byte-identical. The binary
request frame and native diagnostic result (125) keep their existing
behavior. Subscription status is an observation. The runtime still
needs a supported Windows Steamworks client interface for the existing
Linux session. [Valve Steamworks API](https://partner.steamgames.com/doc/api/steam_api#SteamAPI_Shutdown)

Nine host sanitizer controls passed. Actual LinuxRunner ARM64 IPC
replays covered the missing SDK, the genuine SDK without a Steam
client, and app match/mismatch with a test fixture. All four ended with
diagnostic 125. In a separate bounded LinuxRunner host control the
owned SDK fixture recorded init before terminal reply and shutdown
afterward for both a delayed reply and a timeout. The game and Wine
were outside these controls.

The selected Air still reported Build 141. Over 420.005 seconds the
same owner accumulated 603.852 seconds of user CPU. The previously
captured Ratatan attempt showed one Play, one completion and no game
launch. The earlier read-only inventory found no local Ratatan save
in the four examined directories. This checkpoint performed no device
input, termination, installation or cloud write. Qualifying physical
game-and-return cycles remain zero.

Build 142 passed deep signature verification with the same matching
app and helper profiles as Build 141. Its in-app owned Wine fixture
can test coexistence after the running owner is cleared. That fixture
and the SDK lifetime checkpoint address separate questions.

Source base `a3402e78ac09434f8f46f6b0986f1ac9508eaab1`,
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. Private
SDK libraries, packages, profile details and raw receipts remain
outside Git.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source patch | `232644747dc87e3c210fdbcbc42d34594743329dff6f6d0cfb0f4ba665d3147a` |
| Nine host sanitizer controls | `46d7e54e342fded102daa234aaa321702fa8eefa784543af8c458d2976d254ee` |
| ARM64 IPC replay report | `a4e6888e86f6c4ded9d46dce954781bc11f6154da667101a0f2cecb8333e22c8` |
| ARM64 SDK wrapper | `7bf2a274bb7923afd8cdd47ed9daaf2c42e9665cc8f6ca9ab0e09cc17bd8ffc6` |
| Ordinary ARM64 wrapper before and after | `5005aec4a9ecd5c70d4f2c2a32a137740a56cb6facb49ba610e59489f1112bd9` |
| Pinned Linux libc | `70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13` |
| Official SDK library used in the replay | `6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508` |
| Timed fixture delayed reply receipt | `5909fe3dfab6974cf4fa3ee38e60512cd8170f8264fa08d9024d7f975744baed` |
| Timed fixture timeout receipt | `9667f0e2b7300b24270863b9ee8cecc8c000312bb53f1df670e71b50612ae0f1` |
| Air Lab health | `d52eea062923e2569e229f3a9a0f835e0b63b6fb6bcae144f1bd41ca93af61cf` |
| Air Lab startup receipt | `af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517` |
| Build 142 signing preflight | `87b62fc294b64b056b2f933783b3ce1e16b3ff4d1de8ddb1f0caa69799f36159` |

### Ratatan's installed Windows Steamworks boundary

The selected wired iPad13,1 still reported Build 141 and the same Lab
owner. The current health receipt matched one captured and completed
Play for AppID 2949320, with `diagnostic_only=true` and
`game_launched=false`. The original Steam launch record names
`Ratatan/game.exe`. The initial read-only inventory looked for
`Ratatan.exe`. The actual installation uses `game.exe` and
`game_Data`; the follow-up inventory used those names and found the
game's x86-64 Steamworks DLL in its Unity plugin directory.

A bounded readback of the two installed files found that the x86-64
`game.exe` directly imports UnityPlayer and KERNEL32. It does not
directly import Steamworks. The game's shipped x86-64
`steam_api64.dll` exports the Steamworks initialization and callback
functions, including `SteamAPI_InitFlat`, `SteamAPI_RunCallbacks`
and `SteamInternal_CreateInterface`. Its strings name
`steamclient64.dll`. These are static observations. They do not show
the DLL was loaded, which exports the game called, or whether an
individual Steamworks failure would prevent it from opening.

The next candidate needs to observe the actual game's SDK loading and
callback path during the original Play in embedded Wine. Build 142's
owned fixture can establish Wine execution and return while the Linux
runtime is retained, independently of Steamworks. The existing
Linux-side SDK readback establishes an AppID context and does not
provide a Windows client implementation. Valve documents the running
client and app context required for initialization. Its open-source
adapter loads the native client library for the surrounding system and
translates callbacks. The source has separate macOS and Linux library
paths. It does not document an iPadOS Madeira endpoint for the live
LinuxRunner client. [Steamworks SDK overview](https://partner.steamgames.com/doc/sdk/api)
[Valve adapter source](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp)

Source base `75b32b39b5a361096bd2e2fce132cf9cbb460aa9`, inspected
with Xcode 27.2's `llvm-objdump -p`. No game file, save, app owner or
cloud state was changed. The binary readbacks and raw receipts remain
private. Physical qualifying cycles remain zero.

| Evidence | SHA-256 |
| --- | --- |
| Fresh matching Lab health receipt | `10da4c180bc7e331cef7b07db4cf414e5b369dcf0cd617b21fecf204d4dc9590` |
| Ratatan game.exe | `2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4` |
| Ratatan steam_api64.dll | `e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d` |
| Launcher PE readback | `4a9e28c53c4110416cf2a8bf0759b598f3bdc6f6e6acfe91c7297ffc724655a3` |
| SDK PE readback | `4b54a2ddf5da0dbd6f2b229ef82272003a329c143fe421abae5ab98a905a19e4` |
| Scoped metadata summary | `cf88c274f6f3e6790a0055825fec8e89a3f706772db13b3a68ebcb036c8d38ad` |

### Ratatan SDK export coverage

A fresh receipt on the paired iPad13,1 still matched Build 141's active
Lab, original captured Play, one completion, and no game start. A
bounded read-only inspection of the installed Ratatan IL2CPP data then
compared the title's own compiled logic to the SDKs. The ordinary
global metadata string table contained none of the selected exact SDK
names. That negative result was resolved by inspecting the same
installation's x86-64 GameAssembly.dll, which contains the
`steam_api64` library name and 53 distinct null-terminated
Steamworks SDK symbol names. These include
`SteamAPI_RestartAppIfNecessary`, `SteamInternal_SteamAPI_Init`,
and all five `SteamAPI_ManualDispatch_*` calls. The compiled
assembly was read without running it and the temporary copy was
removed after analysis.

All 53 names matched exports of the unmodified Steamworks DLL shipped
with this game and exports of the pinned official ARM64 Linux SDK
used in the original-Play experiment. This rules out a
missing flat export among these 53 names for the paired artifacts.
It does not show the title called all 53 names, the call signatures
and callback payloads match across ABIs, or that the actual Windows
client interface can connect to the Linux session. Valve documents
manual dispatch as retrieving callbacks and call results from an
initialized context. The next integration discriminator is a real
Windows request reaching the original live Linux context and a
matching completion reaching the Windows caller. It must preserve
initialization, ownership, and relaunch behavior. Neither a copied
library, a success stub, nor the owned HTTP fixture's synthetic
Windows result establishes that path.
[Valve Manual Callback Dispatch](https://partner.steamgames.com/doc/sdk/api)

The current checkpoint used source base
`12f9f06abfa2a8de3bc2829dac79caddcfbf1a09` and Xcode 27.2 Build
27B52 for PE and ELF inspection. No device input, upgrade, game
launch, or save write occurred. Qualifying physical runs remain
zero. Exact assets, full symbol inventory, and receipts remain
private.

| Evidence | SHA-256 |
| --- | --- |
| Fresh matching current health | `2446bab935072491e32912ae0189d2e87b295b29182ac3682f4aa680ea71bf64` |
| Ratatan global metadata | `573caa29f4b1ef8d4c819df3ea712577d7e2d603fee37419ebc2d9a887aea683` |
| Bounded metadata result | `b197d70649e5b199a628ba541ef685b7a6602882b74ca821bd7e46f3a34b46ee` |
| Ratatan compiled game assembly | `dbaf1548b8b92d148018d0a775bba6cca6d60e6d72b5ad14ccd73d02199b2518` |
| Compiled game assembly result | `ea8d13d457c031c95272e475576cd2eb92c7cf4ce3072e2358797879c4fb1369` |
| Game Windows SDK | `e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d` |
| Official ARM64 Linux SDK | `6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508` |
| Cross-SDK export comparison | `20b0f4b600b9b2e4ebc0f2e2d21e3917338c5af3bcfc3a565b810e36de7d2c33` |

### Wait for the retained Steam viewer before owned Wine takes input

The retained Linux wave can start before its authenticated RFB connection
has delivered a frame to the iDeck viewer. The owned Wine test previously
made one input hold attempt as soon as its fixture and JIT were ready.
At that point a present foreground viewer could still lack an RFB client,
and the test would fail before calling Wine.

The owned Wine coordinator now waits up to five seconds for the same
foreground controller and the same live Linux wave to receive a frame.
Only that pending frame condition is retried. An unavailable or replaced
owner, a refused hold or a failed input release still ends the attempt.
The timer expires without claiming input. When a frame is available,
the existing RFB barrier still releases the original Linux input before
starting Wine. This change affects only the isolated owned Wine path
and supplies no evidence of GPU presentation or delivery of input to a
Windows game.

Seven host cases exercised the actual Swift gating functions with
controlled viewer and timing states, covering a late frame, an ended
wave, a changed controller, timeout, unavailable owner, rejected hold
and failed release. The Objective-C viewer compiled for iOS ARM64 under
the same frontend flags as Build 142. The Swift code type-checked with
the actual iOS Objective-C import. The first compiler pass rejected
a nonexistent CGSize predicate, which was corrected to check the two
dimensions explicitly and recompiled.

The selected paired Air still reported Build 141, the active native Lab
owner and the same original Ratatan attempt. Its latest receipt recorded
one submission, one diagnostic completion and no game launch. Neither
this lifecycle correction nor an owned fixture proves a licensed Play,
the Windows Steamworks live callback route, game rendering, game input
or a return to interactive Steam. The existing Build 141 session and
save/cloud state were preserved.

Source base `111e4cdd8af3761094f11c7fc918e5898be97b05`, previous
owned device package base `1cfa318dac9913e89ef9897807dc91a2ee1a4f6f`,
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`,
Wine `9129e9684daaeae70da9435e7c6060e59392634e`, and
FEX `f59cab95659e8add0c88f0c76ec1cf483c536dbf`.
Xcode 27.2 Build 27B52. Packages and raw receipts remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped readiness patch | `d23367a86015edc115f57076f775299952acac0aa03d73ea06958f8955c5d9b7` |
| Seven host admission controls | `6ff227f171435000219ac42ea9578ca8bc957308c8b74974f6e0946d893d5c00` |
| ARM64 compile and Swift type-check | `8832b5b4b534b7a40e300aa44d604fb0a2d3e339196e234dce7eba680345fd54` |
| iOS ARM64 viewer after the correction | `3afc01d65804ad21d66aaac0ac9ba1fa32c60c6ac68f706e0991ec6946e8bfcb` |
| Scoped frontend archive | `a94981eb6ed6beae9297425098c83fedd857d6de295f236975c6ff74b860d1a7` |
| Latest selected Air health | `a61830420db49bc37af629520f6890b524c241cd9ae86a22719bb49f0acbe88c` |

The unsigned Build 143 package linked both readiness functions and
passed the final scene, bundle, rootfs and ARM64 resource validation.
All seven guest resources matched Build 142 by hash. The first full
build was unable to write Xcode's build metadata under sandboxing.
The retry used a fresh DerivedData directory and the same private
project with signing disabled, and completed successfully. This is
package evidence. The next physical test should prepare the owned
root's pinned dependencies and capture the matched Wine start,
Windows child exit, wineserver join and restored Linux input.

| Package evidence | SHA-256 |
| --- | --- |
| Prepared project and dependency record | `15ca63f0eb7dc60dd39e4767274c08c411fd22d49e033d4ab7e2950b22633bca` |
| Unsigned executable | `92e7ffc5f2d4680e681f1aae5c2f3406cc194a832d8490d63cc2a0fe54cb4653` |
| Final package validation | `0e824a165f7037020d2fa1838ca6f5e6c1d5f56d2fd5eee040d34bf76322df5c` |

Build 143 was then signed in a disposable private copy with the same
verified unexpired Air 4 development profiles and signing certificate
for the Lab and JIT Helper. Deep-strict verification passed. Both ARM64
`__TEXT,__text` sections were unchanged by signing. The final
read-only Air admission check still found Build 141's active owner and
the same completed diagnostic Play. Build 143 was not installed.

| Signed candidate evidence | SHA-256 |
| --- | --- |
| Signed Lab executable | `25bad42e930641d81535e1f6253e29a26dfad207e50beaa6ad583d58fa2d850d` |
| Signed JIT Helper executable | `2d83792ef14287e8699fc56fd227f8e7082cb32656a650ebb273e7fedd30d21b` |
| Signing verification receipt | `1b64925c767971644fe6a16b5cc6107c5f7b5064ddd59000ceb8020d201ce877` |
| Linked code equality receipt | `76ceb8c2dabe9e284f5e0037e83250a8ea828d23e463303750b1558489b71222` |
| Final Air admission health | `59b925eb6f538ce91535f18c5e5e8c3df211e8a779e1705ffa8f257d5e9bd85e` |

### Require an exact native claim for the original Play terminal

The macOS deferred terminal control allowed a joined native initial
thread to publish a result to a waiting ARM64 Linux wrapper that had
never been claimed. It matched the proposed report with the Wine
snapshot, but did not require the slot's sequence, generation and token
to match that same report when the slot was unclaimed. The initial
thread result API now requires the exact prior claim. The separate
test-only injected result remains available to unclaimed controls.
This does not grant permission to start Wine or qualify a game exit.

With the old bridge, the owned negative control's second wrapper got
status 44 from a joined thread despite having no claim. The same four
actual ARM64 wrapper invocations through LinuxRunner now all time out
with 126 in the deliberately unclaimed control. The exact-claim
control retains its expected 126, 125, 44, 125 sequence. This covers
guest close before the late native join, refusal of a competing
request, exact delivery to the later claimed wrapper and abort before
native creation. The ordinary diagnostic path still returns 125 for
all four invocations. The host ran with ASan and UBSan. The iOS
capture object was byte-identical before and after and still rejects
the macOS fixture compile option.

A combined control used the actual ARM64 wrapper and local owned SDK
fixture. That fixture wrote its init marker before a matching native
pthread was created, and the thread verified that the SDK was still
active immediately before reporting normal result zero. The native
join published only to its exact claimed wrapper, which returned zero
and shut down the fixture once. Earlier harness attempts exposed
prerequisites for an empty marker file, a private log directory, and
using zero for the observer's normal-return result. Corrected controls
were run in new private roots. No actual Steam client, Wine process,
game or licensed SDK context participated in these host runs.

A fresh read-back matched the same selected Air 4, active Build 141
Lab owner, one completed Ratatan diagnostic Play and no game launch.
The signed Build 143 package still passed resource readback.
This host-only change does not require rebuilding Build 143.
The next physical test still needs the obsolete owner to clear.
The goal remains zero qualifying full cycles.

Source base `67c491e9fb40c713a6dbfc4f5af22be60b727487`,
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.
Host LLVM linker SHA-256
`117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa`.
Exact source and dependency inventory is bound by the control reports.
Raw logs, the owned SDK fixture and the build remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped terminal owner patch | `3382f1003de20cf453b5df4e7b1777110e93f5958864745d0e53a11e33e7c440` |
| Before/after and regression control report | `80a4b37d73988b4b758781ca8b594adbca9906eec4a9a4de609ac6c5bdb7b30b` |
| ARM64 timed wrapper in the owner control | `84d4c09a3702a4eb2d14ce87ff27064cc856c1df37000c5ab6275f4a19b45996` |
| Before unclaimed result | `963d6bf9b3907aae1c235a11a6626daebc3377e70a3d020c43983635fafdf92e` |
| After unclaimed result | `5e85de1eedf50a2d60bf4f62cd056e697f418e8799ad2426b077875b46d5bda2` |
| After exact-owner result | `185595b5d780a00e14514e829b8e45b5d7dc5cbb8dcec1f15bfa4f1edb324398` |
| After ordinary diagnostic result | `55797dd23538b059f7ab794ed0628382b0dd7bb8da0fe267cdae6a98978e7d6c` |
| Combined claimed native join and SDK lifetime report | `fa6e3111f0c4667c69e793c13bf9307a7783c1f37cc3417ced262b1aff31a51a` |
| Combined claimed native join and SDK lifetime receipt | `7e9b327692d76a29f339aba481e837d1ab99c60f33c42e37e566b2d939d16160` |
| Default iOS ARM64 native bridge before and after | `a1c16f3fc3c6abb997bb772db0f04c74186ee62ceca9f282844ece85de7dadec` |
| Current selected Air health | `bc220a430350ae35a5f21c121da9508e32ce3ef1fdf9e6c5a7bad6fa217ac336` |

### Bracket the stalled Steam image on the selected Air

The selected wired iPad13,1 still presented iDeck Linux Lab Build 141.
The foreground showed the black Steam surface, the white left panel,
a fixed lower-right loading mark, and the Lab status indicating that
the original Play was diagnostic only. No visible Steam Library or
Big Picture control could be selected. The disabled native Restart
Steam button was visible. No touch was issued.

iPhone Control captured one 1180 × 820 frame and three more in a
bounded observation starting 90 seconds later. The three bracket
JPEGs were byte-identical. Decoding the earlier frame and first
bracket frame with macOS `sips` showed 504 changed pixels in the top
32 rows, which included the clock, and zero changed pixels in the
remaining 929,840 pixels. The lower-right loading region was also
identical. The changing system overlay rules out replay of a cached
whole-device screenshot across the two captures.

The paired CoreDevice follow-up still matched PID 41109 and Build 141.
Over a 720.008-second interval the owner accumulated 1,012.682 seconds
of process user CPU and its health sequence advanced to 996. The
frame pool remained at 987 calls, 986 releases and one live slot.
It continued to report zero allocation failures and zero exhausted
slots. This shows no new framebuffer snapshot in that interval despite
the live guest, and gives no evidence of snapshot pool exhaustion.
It does not distinguish Steam/X11 stopping updates from RFB failing
to deliver changed pixels to the snapshot stage.

The existing X11 v3 artifact contained 120 valid center samples.
Its last 1280 × 800 sample was 6,171.465 seconds older than the
current health record. That old sample measured no near-white pixels
at the center and cannot be used as contemporaneous evidence of the
black frame. The next physical discriminator remains a time-matched
v4 X11 near-black sample, RFB and native receipt, and actual device
frame. If the X11 source is also black, investigate guest rendering.
If X11 shows visible content, investigate the capture and decode path.

The original Play still recorded AppID 2949320, Linux SDK stage 7,
one submission, one diagnostic completion and no game start. The
session and saves were preserved. The signed Build 143 package
verification remains available once the obsolete owner can be safely
cleared. No complete game-and-return run qualified.

Source base `9c18dd99d4d1f0713595708899fdab821b0768f4`, iPhone
Control 0.5.1 and unchanged existing wired pairing. Receipts and
screenshots remain private.

| Evidence | SHA-256 |
| --- | --- |
| iPhone Control executable | `614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196` |
| Read-only three-frame capture script | `35a6bade8858648159fb4650731f55eb162d9ca27d9a4eb7035cd2f107779d70` |
| Initial device screenshot | `d08b78e96d5266802c66c2291babfbb24c608a0ab60199d5585522f7d5308017` |
| Each of three later screenshots | `6ce8b2f83a214f7aee12d79019be7089e5e40355f88075c3064c77a13287b354` |
| Decoded region comparison | `457a1c421c33c82afa169d5726cb37aa7468e48751eae0fc0137fa53c4d1e316` |
| Earlier health used for counter deltas | `bc220a430350ae35a5f21c121da9508e32ce3ef1fdf9e6c5a7bad6fa217ac336` |
| Bracket-end health | `7361521d9ff9620dbf7619ac6aec487da4b9a06d4b98db83c615363bb91ccd56` |
| X11 v3 artifact | `59310b2f55c3707d9c7a9b05b14a3b355fba75e330f90b6d1a6baaf026786dd9` |
| X11 timestamp summary | `8bd16a21efc21c9acac7330b7cdd4f3d055c507bb92e24037ce0e449fdbd8c6c` |

### Check the live RFB listener and trigger one X11 sample in a host control

Build 141 still had the same foreground Lab owner and one completed
Ratatan diagnostic Play. Its existing Xvfb log contains a local
Unix-listener startup warning. X11 had previously returned 120 valid
root samples and x11vnc had served the viewer, so that warning alone
does not explain the later freeze. The retained x11vnc log records
the loopback connection and no subsequent client disconnection or
socket read/write error in the captured record.

One USB read-only probe of the exact selected Air's pinned port 5993
received `RFB 003.008`. It closed after reading the initial 12-byte
banner, with zero RFB bytes sent. No authentication, ClientInit or
input was sent. This establishes a responding RFB listener during the
fault. It does not show that the existing RFB client receives changed
pixels, that X11 is painting, or that Steam is interactive. CoreDevice
afterward still reported Build 141, PID 41109, the original completed
diagnostic attempt and identical input counts.

The periodic X11 watch had ended before the frozen screen was read.
A new explicit host control can arm one read-only X11 sample on a
private FIFO inherited as descriptor 3. It checks the descriptor
type, waits at most 120 seconds for one fixed trigger byte, and takes
one bounded X11 snapshot. The existing one-shot and periodic ARM64
executables rebuilt byte-for-byte identically when the new option
was disabled. No packet from the FIFO is interpreted as an X11
command, input event, path or argument.

In a fresh private unauthenticated LinuxRunner root, real ARM64 Xvfb
and Xlib supplied white and black root frames. Neither invocation
emitted a sample before the native trigger. After a trigger, the
white case reported 64 white pixels and the black case 64 black
pixels. A regular file and a wrong trigger byte were refused, with
no X11 receipt. The first sandboxed host trial could not bind the
Xvfb sockets. The successful trial used a new clone and native
Unix sockets. No live Lab files or devices were used for that
software control.

The next physical use of this control requires an explicit Lab
build that arms the guest side and issues its trigger from the same
bounded command that captures the RFB/Metal receipt. Build 141 stays
active and was not upgraded. Ratatan execution, real input and a
return to the same Linux login remain unverified. The qualifying
physical count is zero.

Source base `73beadea1933abcb620ed269f2542fae29d15b83`,
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`,
Xcode 27.2. Exact host package, compiler and fixture hashes are in
the private test report. Raw Air logs and receipts stay private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped trigger patch | `64f200ed48c928c414e093895cc04884341f6574b2b24ee5eac2c6ef050a0ce6` |
| ARM64 LinuxRunner/Xvfb test report | `2a7e88f319f76c7af137287da136790b419b63857d05c535946fc3d2ee5aa334` |
| Explicit trigger ELF | `03bfd86c85981f9166180c494e6944acbf8490f43dbec90374c93c19684aef13` |
| Unchanged non-trigger one-shot ELF | `577714b6b8c6dfd8d0fd3a5d1a49746c9684fba4e2fe5ca21b3f52541d87f3f0` |
| Unchanged timed watcher ELF | `6ec6a7a761cf11f86dab682eec202d4854c153e955a3b7b804acddff31c9b1b5` |
| White triggered snapshot | `0cc6f07ab73582ac5f44b2f05604a050e4fed84dd40ce6e2909f5429bba7f1ae` |
| Black triggered snapshot | `ce1618a36d0740f69af06cd535789fe0a8bac0c36136f55abf590cb288457c8b` |
| Air VNC and Xvfb log summary | `868c0f1fe00bd86108b55d78f6a01441bca65d0ab63550c3dc931fd93175fa66` |
| USB RFB banner readback | `629f4d0cd8a00d51e4ce70b79f63b784e8886994e63c6247090a587e3a4a1fc1` |
| Air health after the readback | `792fc6a72be41e4d042ba2b1981fcec394348e3d5017d6dd3ad03ad48d730af4` |

### Pair an X11 source sample with one retained display refresh

The selected Air 4 still reported the active Build 141 Lab owner and
the same one completed diagnostic Ratatan Play, with no game start.
The previously inspected listener and stalled screen therefore still
needed a fresh source pixel sample during the existing refresh
control. Build 141 was not stopped, upgraded or operated in this
checkpoint.

The paired X11 mode is an explicit Lab build option. Each retained
wave arms one guest observer on a private FIFO in a unique guest
temporary directory. The guest includes the validated directory
basename in its existing display-ready file, published after the
FIFO is created. The native refresh queues its bounded RFB request
as before. Only after a successful local RFB request write does the
same viewer ask the selected guest observer for an X11 snapshot.
The request goes through the Lab root with no-follow opens, an
owner-only regular readiness record and an owner-only FIFO. It
sends one fixed byte, suppresses SIGPIPE on that descriptor and
does not carry X11 commands, text, authentication or game input.

The refresh receipt records the request status, retained wave,
directory basename and monotonic request and final observation
times. The guest output contains its X11 sample time and numeric
pixel counts. Use the reported directory for the sample, verify
its timestamp falls within the native bracket, and compare with
the matching physical screenshot and RFB decoder counters.
The three observations can then distinguish a dark X11 source
from a failure downstream. An RFB write or a dark sample alone
does not qualify Steam input or gameplay.

The actual ARM64 LinuxRunner host control used the App's startup
macro, native request writer and a real Xvfb/Xlib source. The first
wave returned its white center and the next returned its black
center using distinct directories. Both snapshots began within
the measured 40 ms host brackets. Seven native path and FIFO
admission cases passed, including no reader, invalid descriptor
path and symlink rejection. The iOS ARM64 adapter compiled in
both the clean experiment snapshot and the copy with existing
uncommitted changes. Ordinary and periodic X11 ELF builds and
the default shell output remained byte-identical.

Private Build 144 linked and passed the final iPhoneOS package
validation. Its packaged trigger observer's allocated ELF
sections and addresses match the host-tested executable. The
rootfs pin and all seven prior guest resources match Build 143.
The added resource is the single X11 request observer. Build
144 is a display and owned-runtime diagnostic candidate.
The supported Windows Steamworks path from the original live
Linux login and the real licensed game-and-return cycle are
still unverified.

Source base `756d9d8e9e212e9b8bedb74a018f7eaa7f2c4386`,
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`,
Wine `9129e9684daaeae70da9435e7c6060e59392634e`, FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf`, Xcode 27.2.
No game or save data was written. The qualifying physical count
remains zero.

| Evidence | SHA-256 |
| --- | --- |
| Scoped tracked source patch | `b045d0fd5775cd3617ad1a32fe1d7d871f6284c7b376bc3823eed065d9054e62` |
| Scoped working-tree integration patch | `b6912c7c9e0d4f5f0f43298c28af7814effd766163a6a1a9fab98151ce812f58` |
| Paired native request and real Xvfb report | `fc201392d4ec055469b3af4c71488d29b40e04d474bd1bf671ae5fd3241686a2` |
| Seven native path/FIFO cases | `c125daba508672e6c6087285be5bf5cb7eca40ccae6a5d5fe03a3948af7d25ac` |
| Combined snapshot iOS compile record | `1e5f7ec6870cefa3c8e16924625fd395064c794e7c01863b4f4bd0b50f074c77` |
| Default one-shot X11 ELF | `577714b6b8c6dfd8d0fd3a5d1a49746c9684fba4e2fe5ca21b3f52541d87f3f0` |
| Default periodic X11 ELF | `6ec6a7a761cf11f86dab682eec202d4854c153e955a3b7b804acddff31c9b1b5` |
| Selected Air health | `9dab9c6d8a4fa87d6bbdb1f1f05040e822db538c5b56854d50d70d58ac57578f` |
| Build 144 frontend archive | `cbd0c1be7c2648c9cd66bdde4778980d36a552352b33a57e267a6423b82c43ac` |
| Build 144 prepared package record | `bc3e9467e564a2ea68730928518fe1a4b1bcbb3eff9377037235bc969e28b9e9` |
| Build 144 final package validation | `b371e410994d9b7178e56a42ce7aee44cb2f7474905dd270fe24f1b5c183d15b` |
| Build 144 unsigned executable | `20127a876c7c0d67233ca2b5fd2c65c2959419d866b370aa84ef1b5ea11b6a98` |
| Packaged X11 request observer | `5698a971feb2be66468cd65cd1acaabe7e41f7bcc445243b172a8a98fabf61ed` |
| Verified paired X11 allocated sections | `fd894d5af1071dd575957a272c454fbd4bc674e0f7d8aa2eb2fd487534d4b0f1` |

#### Signed candidate and new physical white-frame observation

Build 144 passed deep-strict verification in a disposable private
copy, with the same verified unexpired Air-specific development
profiles and leaf for the Lab and JIT Helper. The ARM64 linked code
of each executable matched its unsigned input. The signed package
retained the verified rootfs and guest resource hashes. It has
not been installed.

At the final admission check, Build 141 still had the same Lab
owner, one diagnostic completion and no game launch. Over
800.010 seconds it accumulated 1,461.277 seconds of process user
CPU, and the native snapshot count rose from 987 to 991. The new
physical screenshot showed an almost entirely white canvas with
the same native diagnostic banner and no visible Library controls.

Because the actual device surface had changed from black to white,
one existing bounded RFB refresh was issued without pointer or key
input. The matched Build 141 receipt advanced from sequence 1 to 2.
It recorded a full refresh write, decoded updates 985 to 986,
completed Metal commands 990 to 991, and 64 near-white pixels
on both sides of that refresh. The display reported no Metal error
and zero pending commands. This places the white pixels in a
decoded frame already available to the viewer. It rules out
permanent lack of decoded frames or a pending Metal command as
the explanation for this observation. It cannot distinguish an X11
source fault from capture or decoding before that sample. The old
v3 guest root log has no matched reading for this event. The new
paired Build 144 is ready to make that distinction during its
future physical run.

| Signed candidate and physical evidence | SHA-256 |
| --- | --- |
| Build 144 signed Lab executable | `b7f94c5999c33c1d019e9274aaab4a9a55788adc8b2eef4fb827b20ecadff1c0` |
| Build 144 signed JIT Helper executable | `38fdf12058143a417cc0ca96ac53e3df6662de162fcff5efd75af6d26890abc0` |
| Exact signing verification receipt | `e9d8c11f44398bfaf21512d0b852f74cadcb0c0e557c5eca004853538b8952c7` |
| ARM64 linked code equality | `115dd6f10bd0492409a2a965d92d741e6293ee74655d7eb57c48dbf617746086` |
| Final Build 141 owner health | `06f81b8f7b97e06bcdfaa489e2a01421a5db7fb82bc68aa86d509eba692c5bac` |
| Physical white canvas screenshot | `dceab6596db3ba77c6508adfe336dffa5d0a905331693de5ae99e8bed64aedd0` |
| New completed Build 141 refresh receipt | `3b0a680423013e3d57fd83cc0cbe5f2fdea5ac334a0d9dac6f29b63c09f07613` |

### 2026-12-15 — Bind the X11 sample to one live refresh

The previous analyzer rejected complete guest records that contained
root-center pixel counts and focus ancestry. The host analyzer now
accepts the original periodic format and the actual newer records.
The paired mode checks the Lab build, process and native log across the
startup, health and refresh receipts. It requires the same retained
frontend wave, the requested sampling directory and one complete
sample within the native monotonic request-to-completion interval.
The report records a local RFB refresh write and paired X11 evidence.
Physical input and gameplay still require device observation.

Python 3.9.6 passed 51 checks, including four existing real Xvfb
fixture records. The analyzer also read 120 earlier physical Build 141
records. Separate real host X11 controls classified 64 of 64 pixels as
white and 64 of 64 as black respectively. Matching native receipt
fields for those two parser controls were synthetic. The actual
Build 141 white-frame refresh was rejected in paired mode because
the older Lab did not issue a matching X11 request. A decoded white
frame remains established. The contemporaneous X11 source is unknown.

The selected Air still reported an active Build 141 Lab and retained
guest with one completed Ratatan diagnostic attempt and no game
launch. No input was sent, no candidate was deployed, and neither
local nor cloud saves were written. The qualifying run count remains
zero. On the next admitted Build 144 run, collect one matched X11
sample, completed refresh, current health receipt and physical screen.
Compare the source pixel counts to the decoded frame before choosing
between an X11-side investigation and the capture/decoder path.

Source base `c7843453b1b7410cf4cca8087042b512ece5c981`. This
checkpoint changes the host parser and its controls and uses the
existing Build 144 signed candidate and guest dependency pins.

| Evidence | SHA-256 |
| --- | --- |
| Scoped parser and control patch | `217b790c87793b315b38f07d8282de535e646354cd4d9705346972b34d182b24` |
| Host analyzer | `7cd718172fc0689ef66ce1b2999dc1b044f2073b3721b71dc979cf2c61fe48ed` |
| Analyzer controls | `77b6a5513ffd377bbb5f352296feacb91eacfea64a382a8206802710e0f7219f` |
| Previous parser's real-fixture rejection | `c1aaf8e7666ca5a546fce9da4537be8ceec95e3d00d7fc2bf17bda5e7ec75468` |
| Parser control results | `35e80a5852cdfd86541d6260cbf539afb780afb4f3d9c05fae1e83360e876d7a` |
| Existing real Xvfb and Air artifact readback | `c433aa259ca6ab519af71fd0e25d95bcc520c798aeeb1ff5fb6e92b9ca4f347e` |
| Current Build 141 health | `fe414047804e5dc62a82cd9a24385ebcf63de3362c8310b3301506803720680e` |
| Matched Build 141 startup | `af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517` |

### 2026-12-15 — Match the X11 and decoded-frame pixel regions

The selected Air 4 still reported Build 141 and the same live Lab
owner. Its fresh health receipt advanced to sequence 1212 and
recorded the original Ratatan Play, one diagnostic completion and
no launch. No input, new Play, installation or save write occurred.

Existing native white-frame counts and guest root-center counts use
different coordinates and brightness thresholds. The native sampler
uses 64 spaced points and white threshold 250. The X11 observer reads
the contiguous central 8 by 8 region with white threshold 245 and
black threshold 10. Numeric differences in those receipts can come
from the sampled area and do not identify a capture or decoder fault.

The paired native refresh now includes counts, dimensions and frame
generation from the decoded framebuffer using the same central 8 by 8
coordinates and thresholds as the guest GetImage. It retains only the
aggregate counts. The existing artifact analyzer checks that decoding
and the view's frame generation both advanced and that the guest and
native dimensions match before comparing those counts. Older receipts
still validate for identity and timing, with the matched-region
comparison reported as unavailable. Counts are sampled in one bounded
window and do not prove exact frame identity, causality or usable UI.

The odd-sized mixed-color fixture exercised placement, alpha
independence and both brightness boundaries. The clean and combined
snapshots passed that fixture and real host Metal completion/drain
controls under address and undefined-behavior sanitizers. The analyzer
passed 62 controls, including four prior actual Xvfb receipts and
rejection of malformed center records and withheld comparisons for
stale frame generations or mismatched geometry. The first iOS compile selected older header search paths
from the reused archive command. The retry used the Build 144 pinned
header snapshot and compiled three ARM64 objects in both the clean
and combined copies. This does not establish an Air frame comparison.

Source base `8ff9b791f5bcd11ce576f956a916d4db0d671283`, Xcode 27.2
Build 27B52, LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.
The native archive reuses the Build 144 Wine/FEX and guest package pins.
The first admitted run needs one matched refresh, a physical screen
and a current health receipt. If the screen goes white again, require
same-region evidence and remaining frame activity before attributing
it to the source or capture path. The original licensed game's real
Steamworks client path and game-and-return qualification remain open.

| Evidence | SHA-256 |
| --- | --- |
| Scoped checkpoint patch | `901ba24740fef10b0d632adf74e01fca2077e44cca49458c24caa428db7b1fd0` |
| Scoped patch tested with existing working changes | `7d86f7cd414001c5cab94107d61d963256eb5764fd71f8c746cf8bfc69e12560` |
| Clean native and Metal control output | `aedd930797e3af779a2aceb66fc8bf1c46ef5eaab9fcde2fa313b508c29302e6` |
| Combined native and Metal control output | `dc78ae7f56f0804e021b5efd70d9c010304178a84d9407aa97818f6641c19f53` |
| Parser control report | `440e6459d2de240239a11adb453127b254025bd23f52c41b4c3655a6d30a5862` |
| Clean iOS ARM64 compile report | `1debffa3140fc540924a7e8b74747110d71ce54871cac59ff4f66a9b77589b52` |
| Combined iOS ARM64 compile report | `4f0b3034997294d7b4ff47f29cb654cbef58af461784fea40eb12e8f221e73fc` |
| Verified archive-member and dependency record | `fbd7496f59b4c720f5e952951d42e60d185ec63af9c970db6b3ece929afad447` |
| Fresh selected-Air Build 141 health | `1f18e3e89f5dd565273901ef2d9964c55716ae42466899e0655b1c1a5a3fffdb` |

Build 145 linked successfully. The rootfs pin and all eight hashed
guest resources matched Build 144. The signed copy passed deep-strict
verification with the same active Air-specific Lab and JIT Helper
development profiles and certificate. The linked ARM64 text stayed
identical across signing for each executable. The linked Lab includes
the new sampler. Build 145 remains private and uninstalled.

A fresh USB screen capture showed the white Lab canvas and the prior
diagnostic-only Play banner. The matching live Build 141 health
advanced to sequence 1277 with unchanged input and Play counts.
There was no in-game rendering or input. Local and cloud saves were
untouched and the qualifying physical run count remains zero.

| Signed candidate and final physical evidence | SHA-256 |
| --- | --- |
| Final Build 145 package readback | `740bc09cc800042ecd4a0c1359dbe82fadd46301c8f4d49c3d915608ab98a777` |
| Build 144/145 rootfs and resource parity | `a687649efee94f5b3a99fd42a3b786699dcf2f3f04bba2eab4dada7102f77d25` |
| Build 145 signed Lab executable | `2548b71429b32a79d941f899cffc23be721bfedf3c1ca51a399b1d58954ccb1c` |
| Build 145 signed JIT Helper executable | `0434d171092331e1481d9663095d4b5d58c66822c5677144d722adfa24d0ed2b` |
| Exact signing receipt | `251d371ac824ac882a861a00ce54dcfc143a325d754773d614c0e67cec22fc88` |
| Matching ARM64 code record | `d9f203be9a5df156f5d369c04b73905a4b952af8215d53ea680b78af5f16f515` |
| Fresh physical screenshot | `ad2cbb566755193929681071130b3d99527eae5a733f174c711108fdc541ce07` |
| Matching live health | `c9b556dcd5a1274c8f89b0f744aa37eb20a21127b7a76641166dd2d73abaaf04` |

### 2026-12-15 — Owned Windows D3D11 readback after the matched callback

The original Ratatan attempt on the selected wired Air still ends at
the diagnostic compatibility reply. Its Build 141 health advanced
from sequence 1285 to 1463 under the same Lab owner, with one Play,
one completion and no game launch or new input. Build 145 remains
signed and uninstalled while the existing Lab runs. No local or cloud
save was changed.

The optional owned Windows child now has a graphics discriminator
after the existing typed callback and report-token validation.
It resolves D3D11 through the ordinary System32 loader after the
callback has matched, asks for feature level 11.0 with a hardware
driver and refuses a software or unverified DXGI adapter. Two
different colors are cleared to a 16 by 16 target. The child copies
each result to a CPU-readable staging resource and checks every
pixel with the actual row pitch. It uses the documented nonblocking
Map flag and bounds retries to 1,500 ms per color. Exit 7 requires
both exact colors. Exit codes 110–116 distinguish unavailable
entry, device refusal, adapter refusal, target failure, readback
failure and the two color mismatches. The original Wine parent
continues to obtain the child status through its existing process
handle and join receipt.
[Windows library loading](https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-loadlibraryexw)
[D3D11 device creation](https://learn.microsoft.com/en-us/windows/win32/api/d3d11/nf-d3d11-d3d11createdevice)
[D3D11 nonblocking map](https://learn.microsoft.com/en-us/windows/win32/api/d3d11/ne-d3d11-d3d11_map_flag)

The private build option requires the existing owned Wine control and
pins the alternate child independently in the packager and the native
stager. The graphics option by itself was rejected before any package creation. The
ordinary variant has identical host machine code and
identical exits on 16 existing callback cases. Seven host mocked
readback cases passed with address and undefined-behavior sanitizers,
including stale colors, insufficient pitch and bounded GPU-busy
handling. The first compiler attempts timed out while processing the
Windows header set. The successful retry used a verified private
MinGW header clone and the smaller COM include set. The resulting
AMD64 PE has the expected loader imports and no eager D3D11 or
Steam DLL import.

The host controls establish the owned executable and bounded
verification logic. An actual on-Air result needs a matching native
Wine child and terminal receipt, plus DXMT module and device evidence.
The previously signed ARM64EC D3D11 resource imports winemetal.dll.
That import is static package evidence. This offscreen control covers graphics command execution independently
of presentation or input. It gives no Windows Steamworks factory for
Ratatan. The original authorized Play, gameplay, normal exit, and
return to the existing Linux login remain to be verified. Qualifying
physical cycles remain zero.

Source base `f200caa801a62ca35ea288d0c08b5e1ec05ced5b`, Xcode 27.2
(27B52), llvm-mingw 20260421 UCRT, public SDK 1.65 header snapshot
`e78e12322b45bb31e95420a98d41e9aa13c2c07f`. LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`, Wine
`9129e9684daaeae70da9435e7c6060e59392634e`, FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf`, and DXMT
`128b297c6e9a00014408dc68b4c2c2373b5813de` use the prior pins.
SDK inputs, the PE and native receipts remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source checkpoint | `dca28a12387d20b8a2b88fc5839b5cf75f455983a8987f2ffef529fd2167043a` |
| Same source changes over the existing working edits | `6f5c4374fb67b31fa77295d408fdb860ccf7c038bbc0dca8f5f17eb497e99678` |
| Public SDK header hashes | `73e2bbd2d6f271f5e2ab669b27f9518e30e92c63efea42b4581a84030844d75c` |
| Compiler command | `d1cfc95982f42da06c9570bf658d9b1d2ea916fecaa0f2830deac203992772af` |
| Owned Windows x64 graphics child | `0cb1758ec14e786b08339473d344daa9ac3e0030ec7c3b58eb3430284c19bf22` |
| PE architecture and loader import verification | `3b2883845a6063221131bc386741392e7564b5db19ca4a33704ec9edf6d377ee` |
| Seven mocked host readback controls | `ff7ec5d422b276609dd52b331958dbcbc1f37a428f857f4373ab53c50e36199b` |
| Rejected graphics option without the owned Wine lane | 86c02a120472d8ec09af751f5a0edf676b92a0f1996a785bc61b510a51af370e |
| Existing default callback controls | `89029320caf634a4e44c5e88a26b0406f4fe922f401f33edc1dff3acfc172d07` |
| Startup receipt for still-live physical Lab | `af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517` |
| Latest physical Build 141 health | `559dd6da3051d44bcf94956f64392f61ef6c4471570b27c6504096cd923ed66c` |

Build 146 linked with the private graphics option and passed the
final package verifier. The rootfs pin and seven other compatibility
resources match Build 145. The exact changed resource is the owned
Windows child. The final ARM64EC D3D11 module is from the pinned Wine
payload. Its runtime selection remains an Air-side observation.

| Final package evidence | SHA-256 |
| --- | --- |
| Build 146 final unsigned package readback | 1a027126ba07c913fa4ee6236c403f590a646beeb125c07df5d273c4511072cb |
| Original and new resource parity | 4f1e545237bff5dd5ddb436ad1985219aa5f70181f150e44e17fb48a85cf0696 |
| Prior signed ARM64EC D3D11 module with winemetal imports | 08e2eccae5a758ed6c15a3e8ca34de0d56266565aa69f1d0e87d07449d318671 |

The first CLI signing attempt matched the existing Air Lab and
helper profiles and certificate. The nested helper was signed, and
the outer bundle still lacked CodeResources after the original
360-second sign operation timed out and its process ended. A second
pass on the isolated copy is running with the same normal signing
path and a longer bounded wait. The unsigned package still verifies.
No device installation was attempted.

#### Build 146 signing retry and Air admission

The bounded retry completed and both executables passed strict
verification with the same Air-specific Lab and JIT Helper profiles
and certificate. The unsigned and signed ARM64 linked text matched
for each executable. The signed package retained the exact owned
child and the seven other hashed compatibility resources. Build 146
is a private candidate for the diagnostic.

A fresh CoreDevice admission check on the exact wired Air found the
same live Build 141 owner. Its health had advanced to sequence 1572.
The original Ratatan Play remains one completed diagnostic attempt
with no game launch and unchanged input counts. The old Lab stayed
active. Build 146 was neither installed nor launched. Qualifying
physical runs remain zero.

| Signing and physical admission evidence | SHA-256 |
| --- | --- |
| Exact Build 146 signing receipt | 47fe410f4bbbf61479690bbe18e169109daaa668a55529acbdc8cca0e1352744 |
| Build 146 signed Lab executable | a06f2328ee956d06cc442a17aa77a9ca06493a17b82afcb191cbed9942ac1b23 |
| Build 146 signed JIT Helper executable | df6339c9d115dc3bd1b3985b6eed92660bfbffc6734356ea44c52d7fb6b5a3ac |
| Linked ARM64 text verification | 7aae0144f771874035cf2c27c822f0966f3b25b23ecf5519bc7ee8893e41674e |
| Fresh selected-Air health | 53e5a9e0f3fd2c0c2f7ef8d58bb16458bfd6316be062128f7845887366a98629 |

### 2026-12-15 — Keep the original Play capture in the paired display candidate

The signed Build 146 preparation and its runtime manifest both set
native launch capture and the Play SDK observer to false. That
candidate exercises the separately gated, signed-out Windows fixture.
The capture runtime explicitly reserves the physical shared library
for the existing Steam installation. Enabling the signed-out fixture
in that capture package would mix distinct runtime paths.

Build 147 uses the physical shared-library capture configuration of the
Air-tested Build 141 with the matched X11/RFB display observer from
Build 145/146. It retains the pinned Linux SDK and selects the ARM64
wrapper that holds the SDK context through the original terminal reply.
The captured Play continues to return diagnostic status 125. The
supported dispatch from the Linux session into the actual game's
Windows Steamworks client still needs to be established.

The installer now accepts the exact retained-context wrapper and
supports an upgrade from the earlier AppID observer shipped on Air or
the later subscribed observer. A repeat install retains the matching
payload. It rejects a tampered payload, an unselected SDK mode and an
implicit downgrade from the retained wrapper. The explicit ordinary
tool selection remains available. Six real LinuxRunner fakefs cases
passed in both the clean and combined source variants with 55
assertions each. They covered the exact original Air and subscription
ELFs, repeat/old payloads, and normal and injected failure publication.
The previous subscription observer was rebuilt byte for byte from
`ee43f6f`. The original SDK file and compatibility manifests stayed
byte-identical in those tests. Two package verifier controls refused
an original-Play package without capture and a mixed signed-out mode.

Eleven iOS ARM64 objects compiled with the capture and shared-library
switches. Their first archive kept 15 other Build 141 objects
byte-identical. The initial link exposed a reference in Build 141's
retained RFB client to its local input-write counters. The standalone
tracked NativeKernelLog lacked that symbol. The controlled retry keeps
the existing counters from the working source in the private assembly.
Those counters establish only local RFB writes. The retry changed
only that object from the first assembled archive.

The latest selected-Air admission read still showed the original
Build 141 Lab owner and one completed diagnostic Play for AppID
2949320. The build did not start a new Play or modify app, account,
game or save data. Build 146 remains signed for the owned D3D11
fixture. The capture candidate needs an admitted physical test of
the existing Library and the matched display/Play receipts. The
qualifying physical count remains zero.

Source base `ae7bc8236d01a6e70e075a2eee448d60e794a24b`, Xcode 27.2
(27B52), LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.
The Windows support payload, Wine
`9129e9684daaeae70da9435e7c6060e59392634e`, and FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf` derive from the pinned
Build 141 source. SDK binaries and raw evidence remain private.

| Evidence | SHA-256 |
| --- | --- |
| Scoped source patch | f37429f3cddfd9aab314ba7cafd90c63cbd33d4fb736ff8d4d387051fb70befe |
| Patch over existing uncommitted changes | e3aaee9055990d7fc71b679e614575c996356f79089c0588d1b117e82604632f |
| Host fakefs migration controls | f06bd913593d88a9ea410ea316f7e96d348d08dfa7385c5d685aae9e5b56d32d |
| Mode verifier controls | f0124c22ccbfff99229222f8e7ae31441102f54c47e1a609ff777464086eef9d |
| Build 141 capture archive | 2b5ee9a6c016b8137fc9366e8cbb64515e6b51aade17df5c36cdd55842b3bd9c |
| First composed native archive and compilation report | 977c3eeff5fa125b8354bc8c2ff71cdb747af83a646819260c1ec2e554d2ed7c |
| Retained-context ARM64 wrapper | 7bf2a274bb7923afd8cdd47ed9daaf2c42e9665cc8f6ca9ab0e09cc17bd8ffc6 |
| Original ARM64 SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Physical Build 141 admission readback | f1641687c920b4368011b964f082243a808ef27202093edce17dc1f0c677585d |

The relink completed after preserving the RFB write counters. The
final bundle verifier matched the Lab identifier, ARM64 ELF,
rootfs pin and exactly five compatibility resources. They are the
retained-context wrapper, the unchanged SDK, the two tool manifests
and the paired X11 observer. The bundle contains no signed-out
Windows fixture resources. Build 147 is a private diagnostic build.

| Final build evidence | SHA-256 |
| --- | --- |
| Recovered archive | cb924cff785b528659544ad25ced791fcfbf2d89b4fb1f3ab539b089d39fa113 |
| RFB counter compatibility and archive-member readback | 0449fef53ff9a0fc4e241aebcae0bc0f9c505b8c57f007c72bbfa3ce1f744204 |
| Build 147 final package verifier result | 9ac0aae206baec9e01c113962e558b04f6b73b1442c544af79fcad26289b17ad |
| Final prepared package record | 96440eed5d06bbfda40ef969dbd10453774b6c33a21415f67f3bee8646c7447f |

#### Build 147 signing and Air admission check

The private Build 147 Lab and JIT Helper passed deep-strict CLI
verification with the existing development profiles and certificate
matched to the selected Air. The linked ARM64 text hashes and the
five compatibility resource hashes matched before and after signing.
The package retains the physical shared-library layout and the
original Play diagnostic. Build 146 remains available as the
separate owned graphics test.

After signature verification, CoreDevice still found the same live
Build 141 Lab on the selected wired iPad13,1. Health advanced to 1663,
with one diagnostic completion, no Ratatan start, and unchanged
input counters. The in-place upgrade was withheld at this admission
check. No save or account state was changed. The two required
full physical cycles remain unverified.

| Signing and physical admission evidence | SHA-256 |
| --- | --- |
| Exact Build 147 strict signing receipt | a5a5ea03d5083718cf5850d8e998305816be5b6c16c5cfa5c7ca968c2ea20c2e |
| Signed Build 147 Lab executable | 59131cfd97c5faf907c0d65fc6282eebe9b31feabdddd53cef69d9069e4e23dc |
| Signed Build 147 JIT Helper executable | e26292f648fcb071b3301896e1129528429a6fd387fa8bdec12d4db99fc0b764 |
| Linked ARM64 text verification | a27e1b2544e7b25a11c0e64a597303833d057d5c5b5c1a7440324b2c78c03747 |
| Signed package validation | 9ac0aae206baec9e01c113962e558b04f6b73b1442c544af79fcad26289b17ad |
| Fresh active Air Lab health | d5c1349446892d22072f1d91cbc95b8dd4312231b0790dc6da7d6b1b662a358e |

#### Bind the SDK observation to the original Play descriptor

Fresh CoreDevice readback found the same live Build 141 owner on the selected
wired Air 4. Its health advanced to sequence 1671 with 151 tracked guest entries,
one diagnostic completion, and no game launch. iPhone Control 0.5.1 read the
unlocked Lab foreground through the existing wired connection. The 04:48 EST
frame was white with the cursor and the diagnostic banner visible, a disabled
Restart Steam control, and no usable Steam Library or Big Picture control.
No new Play, touch, install, or save-sync choice was made. The diagnostic Play
had finished while the Linux guest remained live. Signed Build 147 is still
the uninstalled display discriminator.

The previous policy exposed the latest historical SDK receipt after the
transaction that produced it had already replied or closed. The native bridge
now binds one observation to its exact shared-library capture sequence and
original descriptor. Only an AppID-matched report on that descriptor can
populate it. A zero-byte read leaves the observation available. Starting the
reply or closing the descriptor cancels it, while a close from an older
sequence cannot cancel a newer request. Historical diagnostic reporting is
unchanged. The observation remains a snapshot and grants no runtime lease
or ownership, and the default bridge still returns 125.

The ASan/UBSan descriptor control verified wrong AppID and duplicate refusal,
zero-byte and partial reads, closing without reading, old descriptor close
during a new capture, and unchanged diagnostic 125. The LinuxRunner ARM64 ELF
control observed its exact SDK fixture while awaiting the host terminal reply
and verified history remained after reply and close. The synthetic host Wine
join control returned zero and the fixture marker changed from I to IS. The
same controls passed with the existing working-tree game file identity edits,
which are outside this checkpoint. The two changed C objects compiled for
iOS ARM64 against the existing enabled capture configuration. No new
combined application was signed or tested on Air for this checkpoint.

Valve documents client-context requirements in its
[Steamworks API reference](https://partner.steamgames.com/doc/api/steam_api).
The [Proton lsteamclient source](https://github.com/ValveSoftware/Proton/tree/proton_11.0/lsteamclient)
shows an implementation coupled to a running native Linux client. The
reviewed sources do not establish a supported Windows Steamworks
initialization interface from embedded iOS Madeira to the existing Linux
Steam session. A reported subscription or active descriptor alone cannot
supply that interface.

Source base `a47269fbeff5d0356dca4419d829cbe4c417f01e`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`, and unchanged Build 147 signed
receipt `a5a5ea03d5083718cf5850d8e998305816be5b6c16c5cfa5c7ca968c2ea20c2e`.
The next physical discriminator is the paired X11, RFB and native frame
readback on Build 147 when the obsolete Lab can be safely replaced. The
original-Play implementation still needs a supported runtime boundary that
preserves genuine client ownership, launches the real game, and returns to
the same usable Steam session. Qualified device cycles remain 0 of 2.

| Evidence | SHA-256 |
| --- | --- |
| Clean source GameFilePolicy.c | 260182a61b94806a737ba053af014bf0cabbeb4af7ba6ee1e4ce8d9b87794c15 |
| Clean source GameFilePolicy.h | 357b54a1c3c2c88913b1924f995a4743f0f6fbc56b8f27dff7cb471687a111eb |
| Clean source LabBridge.c | cb3fd3bec2fc73c9b1c4092806428bd22c58f81e473c1cd425133a2ebab9a290 |
| iOS ARM64 object GameFilePolicy.c | fe280a00a95bfc86ca2e3ff84e8b0984665a5ab2feb02aa910d3dd467c109b4e |
| iOS ARM64 object LabBridge.c | 4887aab4afd5a6486ac9ec5fee6e4d12d1a5ab4fe602d2c844e0fae364bf0ee8 |
| LinuxRunner host dependency libish.a | d58170f0d0124d0f740ffb7c60ed802ac462d428d710c3a41e7fccd7b8d7d70c |
| LinuxRunner host dependency libish_emu.a | 4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4 |
| LinuxRunner host dependency libfakefs.a | 298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368 |
| LinuxRunner host dependency ideck-madeira | 9f8098647d0f98a5af9904a499bb8c2aeea01b132e05c3b5b1e7d64ed64a5e45 |
| LinuxRunner host dependency libsteam_api.so | 551ea150cb89f218d441a82caabc5ea278e418cc3b2edc8523c08d85f9969d77 |
| Sanitized host descriptor control | 063787df528356cb008ba3e822207fb6e4fafea6e8476b3ffab9c1f2f24d6509 |
| Sanitized host ARM64 guest control | 55face3f72d9d1a91929148e51ec4e6793c9da1157c5860cf5c2eec6e8212010 |
| Descriptor controller source | c84dc0acb65080f9f7f97c73886407a40e657396898769fe1446d02311b526b2 |
| ARM64 guest controller source | 7e8fa102a26435e4744b3c46f5bde45ac296374ffc0412d722cab2c39ba2b4ea |
| Host descriptor result | 39fda642306df84a86bc0e9bd5033250dd3a32da931ca5682a81aa94634970da |
| Host guest result | 7e9b327692d76a29f339aba481e837d1ab99c60f33c42e37e566b2d939d16160 |
| Private test manifest including working-tree check | bbb29ffa8f560aeae53119cb9adf2c36bd0fb0596a999527590ba0927fb0528c |
| Fresh same-owner Build 141 Air health | 0779a7703986ab62c3b6564a36a392cef57f209a360d0c2a145ae615a874b48a |
| Current Air foreground frame from iPhone Control | eab2da9e376a3f9c42a373a529a70592db9c732dcf0efa7dcff924602bdfb51c |

#### Check cursor overlay and capture lag before interpreting a center mismatch

Fresh CoreDevice receipts identified the same live Build 141 Lab owner on the
wired Air 4. Health sequence 1731 reported 151 tracked guest entries, unchanged
input counters and the one Ratatan diagnostic completion with no game launch.
The signed Build 147 executable still matches its private strict-signing receipt.
There was no new device input, install, Play, game start or save change.

A stopped, unauthenticated LinuxRunner clone ran the exact packaged Build 147
ARM64 X11 observer against real Xvfb, with x11vnc on loopback and the Lab's
native RFB decoder, snapshot pool and center sampler. For the same fixed
8 × 8 scene, X11 measured 27 near-white and 13 near-black pixels. With the
cursor at the center, both decoded RFB samples measured 34 and 17. Moving only
the fixture cursor to the upper-left restored 27 and 13 in both samples.
After changing the source image, with the cursor still out of the sample area,
X11 measured 13 and 27 while the first two decoded RFB samples still had the
previous counts, 27 and 13. Their completed full refresh is an observed
capture lag in this fixture. The exact component retaining those earlier
pixels has not been isolated.

The paired analyzer now also reports whether the RFB center counts changed
after the request, using a comparable baseline when present. A new decoded
update or view generation can still carry the earlier image. Matching center
counts cover only the sampled region. The 62 parser checks passed, with a
separate readback of all three actual X11 and RFB artifact pairs. These are
host controls. They identify two ways to get a difference from a healthy
display chain and do not explain the Air's mostly white display.

Source base `79512283c8373623720f3ed2c61e1d204b015bcf`, LinuxRunner
source pin `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. On the next
admitted Build 147 session, keep the visible pointer clear of the sample,
allow the scene to settle and record a matched X11 sample, completed native
refresh, recent frame and physical screen. Do not assign a fault to the
capture or decoder from one pair whose native counts repeat the baseline.
Full one-login game-and-return cycles remain 0 of 2.

In the additional delayed-refresh control, the changed scene with the cursor
clear of the center started with RFB counts 27 white and
13 black. After the bounded 1.9-second refresh delay on
that connection, its decoded counts matched X11 at 13 white
and 27 black. This is a fixture timing observation and
does not impose a fixed recovery interval on the Air.

| Evidence | SHA-256 |
| --- | --- |
| Same-owner Air 4 startup | af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517 |
| Same-owner Air 4 health sequence 1731 | d32881475006c3644bb4f60c871302f15f95a14a794c8020009c0dc2ec496966 |
| Build 147 strict signing receipt | a5a5ea03d5083718cf5850d8e998305816be5b6c16c5cfa5c7ca968c2ea20c2e |
| Exact packaged Build 147 X11 ELF | 5698a971feb2be66468cd65cd1acaabe7e41f7bcc445243b172a8a98fabf61ed |
| Xvfb in the stopped guest clone | d7e34c84456cb0325bc663121ac9b39d990ecfdab0854d834d4bb56c72118810 |
| x11vnc in the stopped guest clone | c02e72d9360580206ba69e562ed015f3633284e01188a754317e414d19c78bb2 |
| Host LinuxRunner CLI | 935ea1c9291bd8fe870b9a8da3183226d33e5b5c71da8b493978dbab579750a3 |
| Lab center sampler source | 99ac22f31e73604e9dc2bc6d59a982c38a1b7d4c17e4616d11a94f08f8f3e1ba |
| ARM64 Xlib scene source | 16cac24999eea179e12a64b396369cecb14f582c337160cd3754bf1309ba6436 |
| ARM64 Xlib scene executable | ba26aa97ccb2c9c5cfc7d124ade35985568ed2c5ed5d2022b914fd6d51102010 |
| Sanitized native RFB control source | 3c1be24c1ca0012daea109366d68269ad2d139a2cf1a91949ed4a0d4d8056624 |
| Sanitized native RFB fixture | c4167602d9a7c728fb82fb1f3725bb561b26032d04fa7cc56f9764adc7630dc3 |
| Real capture results and raw receipt hashes | fc96f1fae4203356cdc007666523111d3dc97bf66e38324317ff50e7d9671682 |
| Paired analyzer source | 181fdf592dcc02d4f41e08c4d7b8c45cb8bfeb2f565dff224a4ac04a64e71402 |
| Parser control source | fcf1dd747ded8f6be98241c7f4ddb49b1daf23e4617e3fb10f27d015bdc48a65 |
| 62 parser control results | 7e16466eba971a1434c53da7e549456ad1ec079dc8c96b5f11f7fea2bc62b144 |
| Delayed-refresh host evidence | 04e439164c222b18041bc409e9f4b0d3f95e5b5a6831cd9312cacaf6289be357 |

#### Verify the missing Steam Runtime Launch Service independently

This was a read-only check on the exact wired Air 4. CoreDevice and the
owner-bound health receipts identified the same live Build 141 process.
Health advanced from 1797 to 1798. The Play receipt still has one completed
Ratatan diagnostic request and no game launch. No input, upgrade, or save
sync was triggered. Only bounded, named Steam and display logs were read
from the Lab container. The full logs remain in private storage.

The captured Steam startup log reported that the shell could not find
`steam-runtime-launcher-service`. Steam had printed a process identifier
before that exec failure and then reported the launcher process exit.
The same startup has Vulkan extension and XRandR warnings. They precede
the observed Library/Big Picture interaction, so none alone explains the
later stalled surface. The Steam HTML log also mixes many earlier
launches with this owner's records. Only three BrowserReady entries
belong to the current date and startup interval, including one much later
popup, so the lifetime total is not an observed restart loop. The log
recorded registration and removal of the diagnostic Ratatan wrapper PID.
The independent file-policy receipt confirms no game was launched.

The offline comparison root contained an x86-64 launcher-service
entrypoint in its older x64 Steam runtime tree and no matching executable
on the guest PATH. The ARM64 Steam executable stayed unchanged for the
standalone service test. Valve's
[dated ARM64 client runtime snapshot](https://repo.steampowered.com/steamrt3c/images/3c.0.20260824.257593/)
provides an ARM64 counterpart. Its archive matched Valve's published
SHA-256 over HTTPS. The unchanged pressure-vessel 0.20260824.0
entrypoints ran in a new private path outside the Steam installation.

A fresh private D-Bus session established two controls. The client without
a launcher service refused with 125. After starting the exact ARM64
service as `LaunchAlongsideSteam`, the official client launched an owned
Linux child, passed the specified working directory and fixture environment
and returned that child's exit code 37. The service and fixture closed
with exit zero. That is a real Linux IPC and lifecycle control. It did not
run a Steam game, provide Windows Steamworks authorization or sign into
any account.

The first whole-client host attempt used the baseline LinuxRunner CLI
and hit the known Steam controller packet-pipe assertion before launcher
registration. The follow-up used the already verified packet-pipe archive.

The second run passed the previous controller assertion, but the bounded
signed-out run did not observe Steam registering the launcher-service
name on its private session bus. The host control hit its 125-second
limit during cleanup and reported 124. The host test is not yet sufficient to
promote the runtime addition to the signed Air candidate.

The next physical discriminator remains the paired settled X11, RFB and
device-frame readback with the cursor outside the sample once the obsolete
Lab can be safely replaced. The service's effect on the Air white screen
and the original Play-to-Madeira game path remain unverified. Qualified
physical runs remain 0 of 2. No binary was distributed.

Source base `7425432d8a6d345a7dceabf4441036c72bf0793d`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

| Evidence | SHA-256 |
| --- | --- |
| Selected Air 4 health before bounded logs | a6fa9b741da15382db09a6cd59eb3a567faf079033591ce37c8c90f399c87a75 |
| Selected Air 4 health after bounded logs | a8c0b4cf609e6a371af447ac07188017e8ceb9d0d84848eb923320d6f25396e9 |
| Bounded log manifest and private log hashes | 1394d72812dd835ca5849182f3ff1ba333dbdf3c7b2a8cc6c1889f070ba44c3e |
| Air Steam startup log | b9b476d7db49f94d405e0b8904c1e07c1acaa47b7c3251681eefb5db68d4dbfc |
| Air Steam HTML events | 80224b8ae54725ee3835103663d2ae04b8db7ee7fb98f70a8945b92b5bf98738 |
| Air Steam system events | 312444622d8d0f69426585f173ef13b7f0b7e3065e586716b0b1b92337c9e07a |
| Existing signed Build 147 receipt | a5a5ea03d5083718cf5850d8e998305816be5b6c16c5cfa5c7ca968c2ea20c2e |
| Valve snapshot checksum list | 05e0d55508e01c34e6bfb0306587c47babf79cc1fdc375eab5e2c2f27c13c19f |
| Valve verified ARM64 runtime archive | 2f2be461b6a4360828e200e1644e18cd957eedc36a38e5a1e13a39276320b6e2 |
| Host exact launcher ELF and dependency manifest | c296887dcfcd828c70cbc2d39590c85e44ed785246f2214d18ae6ff2bd896fe3 |
| Private D-Bus control source | bdaea7219cce76f463669b19f908d71b1c9cff2b5626f26d8915f71c68e04857 |
| Private D-Bus execution evidence | f9c3a5568421954940f9129aaef14c308c9570285349c72f77c0aaec5dab4751 |
| Existing packet-pipe archive | b08005d5b2a1466e36e86a0a656652abde4652c68b66c541f3e5e09cf8d2680b |
| Packet-pipe host CLI fork | 8c11ced5619daeaac8b797b600df12f940d7ea5cb9852987a9ba182c113d0460 |
| Original signed-out Steam client host diagnostics | 82109868f1e2109faf979fb7e151e4c85453d508f31a682b09c593a14ce19738 |

#### Own the private D-Bus session of a Linux Steam wave

Air 4 still had the same live Build 141 Lab. Its matching health receipt
advanced to 1869 and recorded the same original Ratatan diagnostic Play,
unchanged input totals and no game launch. The read-only Valve manifest
check found an exact byte match between Air and the previous signed-out
host root. Both startup logs report client version 1792618285 with the
same updater build time. This rules out a different installed client
manifest as an explanation for the host and Air launcher-service
difference. Build 147 remains signed and uninstalled.

The [Valve beta notes](https://github.com/ValveSoftware/steam-for-linux/blob/master/README.beta.md)
and [Valve's session-bus guidance](https://github.com/ValveSoftware/steam-for-linux/issues/13767)
describe D-Bus as a client dependency. The Linux Lab shell previously
started Xvfb and Steam without creating a D-Bus session. This change adds
the default-off `--steam-session-bus` option to the isolated runtime build.
Each initial or retained wave uses a new mode-0700 guest runtime directory,
starts Debian's ordinary session daemon on its Unix socket, and checks the
bus with a real `GetId` reply before starting Steam. The frontend shell
holds the daemon PID and reaps it when cleaning up the wave. Steam's
existing arguments, SDK probe behavior and wait status are preserved.
The daemon configuration and package signatures are unchanged. The
runtime and app build receipts identify whether this option was compiled in.

The default and previous launch command bytes match in the clean variant
and in the variant with local edits preserved. The opt-in shell was
exercised twice in a signed-out LinuxRunner clone. Each wave had a distinct
private socket. The official ARM64 launcher service attached on that bus,
ran the harmless Linux child and returned exit 42. The frontend fixture
preserved that status and removed its runtime directory after reaping the
daemon. An injected bind failure returned 69 and cleaned up its private
directory. Both initial and retained iOS ARM64 adapters compiled with the
opt-in for both source variants. These controls did not start a signed-in
Steam client or a game, and no new signed Lab was installed.

The official ARM64 launcher service must still be provided from a verified
runtime when testing Steam's own auto-registration. Keep that change
separate from the existing Build 147 X11/RFB discriminator. The white-screen
cause, real licensed Madeira launch and return to the same Linux Steam
session still require physical proof. Full cycles remain 0 of 2.

Source base `39429ca0933ce40ad8aedda55013fd4b87060804`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

| Evidence | SHA-256 |
| --- | --- |
| Identical Air and host Valve installed manifest | 72e7c569209f4214a5c0082ff44e9e33e38e5f98ee7590a3f2d0559bad3014d3 |
| Exact installed manifest comparison | 7a1c39a673b1e22eca761eedc64221e07c4e6e6904b15a6fba8da866fcb93368 |
| Air 4 matching Build 141 health | 6442f9f6b6662177bd206d1cd0a85025a522db4f7b5b3a7955db5d1651602c88 |
| Baseline Air Steam stdout | b9b476d7db49f94d405e0b8904c1e07c1acaa47b7c3251681eefb5db68d4dbfc |
| Clean patch | e0f47a761a9bf0c1eb7a8934e6ffc607a0546d06985c6f26622715d0376dee9d |
| Scoped working-tree overlay | 65ad775397a6f7893de15dc40b95e9cabd0cb6fe54555b7202ed900f5f79d55b |
| Private exact host control manifest | e94a3b43053466025c9e4bae65865ecfc799e4fd2227b75ccad2955a6f826ff2 |
| Two real cleanup waves and bind-failure result | 6796354c3e4fec89876f2540540d18512b60555ccbba63a536a169a0b200ac2c |
| tools/build-hybrid-linux-runtime.py | 68c18ef5e3557549b26b65189c2713a7d6ce5ba0e550df9369b68c773319f615 |
| tools/build-hybrid-app.py | 5d019714ed397be27efa8a4d848cad2a228eeccc17575565910106a63cc5f447 |
| LinuxSteamSession.h | 424ae58b44f6cbc2b1971673e163d0bbf8abac2aedd5b21f26f8466b49c0aa9f |
| iOS ARM64 LinuxLabRuntime.c | 2d143a35b3bf9eb204515ba3e64cd0d5da13f505c46f23f3387e83156ff7737a |
| iOS ARM64 RetainedFrontend.c | 3581534e91c96d6a111c48a6f3104542a8f950f6e2e8cc504761693af893ff3e |
| Valve Steam ELF | 7faec98260d94ee3c8e801100f1e4af446f70042abafddd351aae7390e6fbc2d |
| Debian D-Bus daemon | 12be1f31e84f9c1dff01fa2652b3d4ce582b894d3faae470f005da5dac7c5207 |
| Debian D-Bus client | 4536ad07d8f9514f4c6f169e5ed25aa4d8d544e446538ca0ad70dfed6234295d |
| LinuxRunner CLI | 935ea1c9291bd8fe870b9a8da3183226d33e5b5c71da8b493978dbab579750a3 |

#### Provision the pinned Valve ARM64 launcher pair in the isolated Lab

Fresh selected-Air receipts matched the same live Build 141 owner and
health sequence 1912, with the existing diagnostic Ratatan attempt and
no game launch. A final admission check found the same owner at health
sequence 1988, so its running Lab was preserved. Build 147 remains the
separate signed display discriminator. No new Air input, launch, install
or save write occurred.

The verified Valve pressure-vessel 0.20260824.0 archive supplies two
ARM64 executables. The real guest loader resolved both against the
existing Debian dependencies. The optional Lab package adds only those
exact executables, with digest checks at packaging, final package
verification and native guest preparation. The LinuxRunner preboot
installer publishes them as two fixed names in an owner-only directory
outside Steam. Existing exact files are reused. A conflict, symlink or stale
installation stage aborts startup without replacing either existing file.
The Lab prepends this directory to its Linux Steam PATH only when the
private D-Bus option is also enabled. No Valve file in the existing Steam
installation is replaced. The public branch contains source and hash
receipts only.

Nine real fakefs installer controls passed for each clean and combined
snapshot. They covered fresh installation, exact reuse, partial recovery,
wrong hashes or order, existing foreign files, stale staging, a symlinked
parent and incorrect directory mode. The final package verifier accepted
the exact pair and rejected tampering, disabled extra resources or missing
D-Bus selection. Four affected iOS ARM64 objects built in both variants.
In a separate stopped, signed-out guest clone, the native installer
published the pair at the intended final path. With the same Linux library
search environment as the Steam frontend, the official D-Bus client
and service launched the Linux control child and returned 37. The
pre-existing Valve Steam ELF hash stayed identical. Only the control child
ran through this path.

Source base `ca9c99eb0fcb9f5205edda82040b3324e0499c87`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

Build 148 links four changed frontend archive members against the private
Build 147 base. All other archive members, the existing resources,
the compiled rootfs pin and original diagnostic Play capture remain
identical to that prepared base. The finished package passed the
isolated Lab identity, scene, rootfs and resource verifier.

The Build 148 signing pass was still running when this source and package checkpoint was recorded. No installation was performed.

The next physical discriminator is still the admitted Build 147 display
sample against the currently stalled surface. A later launcher experiment
needs the actual Steam client to own the alongside-Steam service on the
Air and then a real licensed original Play through Madeira followed by
return to the authorized Linux session. An owned ELF fixture or D-Bus
method reply provides neither evidence. Full accepted game-and-return
cycles remain 0 of 2.

| Evidence | SHA-256 |
| --- | --- |
| Fresh Build 141 health on the selected Air | fcdaa211f4780256c57973a5151cf18e4ccae13aa84b6bb4c955d8bd599f16dc |
| Final admission health for the same owner, sequence 1988 | 2749c1be14721ef12581dd2bbbf955f80029c890fc82215d1b314101f4429866 |
| Current Build 141 startup receipt | af7bb55b2a8c3d6ad0e766174d1acf9d93e87e06dad656b5fddeb23dcf85e517 |
| Scoped clean source patch | e0c2303a300327424dc76097b44435472a55f4efe6d780ba3c41263a8f2e0d6d |
| Separate working tree overlay | 4804c937fbcf18bf1a4c36eef4265d324725371a05a578bda0af3555cd862a1b |
| Exact Valve runtime host dependency readback | 85c1cfb2eaca50c9e74e628eaba6d7045a566a1863e44fc36d63de0ed0fba5e3 |
| Native installer and package control manifest | f689193272bace79709d96bec1560f0a5a0895548aef3cedfd03cbd78981ea91 |
| Relocated native VFS installation | 523293f9e88bcc97311b39ccd00a2f9e4c9d98259f0a601331acacfcda6ea2d8 |
| Actual relocated service/client IPC and exit | 521ada79e2324b54b2c149e8f5700cb106458b2c046c216a239d6b2008d3224f |
| Existing Steam ELF hash in the private clone | 7faec98260d94ee3c8e801100f1e4af446f70042abafddd351aae7390e6fbc2d |
| steam-runtime-launcher-service | 5ac0d6b7ee54a44b91bb759ea13552caac97e084872969f3ab99b47dab307ba6 |
| steam-runtime-launch-client | 50be2d4cc4f7ac171de6fe2ec345764f0e380a218ab9be96cc6f06be541bfb75 |
| ToolInstall.c | f0817beccfae59871ccd66448b779be706c1c5015dfa2387c782a131e5eb74b4 |
| LinuxLabRuntime.c | 421adcfb868894894a84c4e9cb173c8736fc2af34917237eb6857a0c67792663 |
| RetainedFrontend.c | 20254ab560187f78f79ee060cd9104ac47401973920a42187f9ba3b2cafa112d |
| LinuxSteamViewController.m | cde1fc36f4fd47f107c03dab01003326a5ed5c11ac18ad642f75e349196ea20b |
| Build 148 frontend archive | e54a1e540d0640010af43da4afa75cfc2078236358b8d6f9d118bf6f06fffa8d |
| Build 148 exact prepared configuration | 77731f293c0e8505fb952263590d28a98251715a83dd1154755beaeff69d1fd4 |
| Actual Build 148 package verifier | ac91841a0c2ef3283da75c2492ce889f0bb70a1bf866ea5ccc19bb1d51a35834 |

#### Build 148 signing readback

The private Build 148 Lab and JIT Helper passed CLI signing with the
existing development identity and the exact Air-authorized profiles.
Deep-strict verification passed. Both ARM64 text sections and all
packaged compatibility resources retained their pre-signing hashes.
Build 148 remains an uninstalled service-path candidate. Keep the
separately signed Build 147 for the pending X11/RFB display experiment.
The current physical game-and-return evidence remains 0 of 2.

| Evidence | SHA-256 |
| --- | --- |
| Exact existing-profile and deep-strict signing receipt | c4dce95620508e1b1a77988720dbb578bfe86f31555b784b4a82f6c51c7379d5 |
| Signed Build 148 ARM64 Lab executable | a8afa1950d6068e02a9ecfa95a3d9ec82aefad022b1d647cf31f29cff5f4a798 |
| Signed Build 148 ARM64 JIT Helper executable | 43b59cb8bf14f76cb6587753d779fe980fcec512ae097c6a7e2f1645ea0b5f3d |
| Linked ARM64 text comparison | 6c6f337accd983b2b0c815085cd2d2877debfcb347d5e8371e89a73029892c0a |
| Signed Build 148 package verifier | ac91841a0c2ef3283da75c2492ce889f0bb70a1bf866ea5ccc19bb1d51a35834 |

#### Upgrade the idle Air Lab in place and verify the retained Steam root

The exact wired Air 4 was still foregrounded on Build 141 and the
completed diagnostic Ratatan Play. The two device frames from 04:48 and
05:41 EST had zero changed pixels below the system status overlay, which
did change. The input counters were unchanged. Steam's content, cloud and
shader logs had no writes for more than five hours. Native file policy
still recorded one diagnostic completion and no game start. This
identified the obsolete Lab as idle for the standing upgrade
authorization. The matching old experimental owner was sent one TERM.
CoreDevice confirmed that owner was gone before installing Build 147
over the same Lab bundle. No uninstall was requested.

CoreDevice reported Build 147 installed. The old startup pointer
comparison stopped automatic launch because it had changed to a
different Build 141 PID during installation. The cause of that
intermediate process was not established. Both older per-process
receipts remained in the same container, including the original
Ratatan diagnostic state. The real shared-library Ratatan AppID
2949320 install manifest was present. A fresh process list found
neither old nor new owners, so the installed Build 147 was then
launched once. Matching startup and health receipts identified
Build 147 PID 43888.

The real Valve updater displayed on the preserved root, downloaded and
extracted the client update, and Build 147 advanced from guest wave 1
to wave 2 in the same native process. The first post-update screen was
black with a cursor while the Steam log reported installation
verification. Updater and health evidence do not establish
interactive Steam or game execution.

The black startup screen cleared without a display refresh, native app
restart, or additional sign-in. Big Picture Home populated with the
previous library and the Ratatan tile. A scoped command-line USB session
read the physical Air and delivered taps to the visible Steam controls.
The menu rendered after a transient dark side pane. Selecting its
Library row reached the actual Library tabs and the Installed list
with Ratatan as the single installed game. Some intermediate frames
showed dark placeholders while Steam loaded their content. The last
matching readback kept the same native process and retained wave 2.
These observations establish genuine Big Picture and Library response
to physical-device input. They leave online authorization and the
post-Play white-screen mechanism unclassified. The installed build's
native policy reported diagnostic-only, zero submitted requests and
no game launch. No Play was issued in this run.

The useful next discriminator is whether the official alongside-Steam
D-Bus service in the signed Build 148 candidate is owned by the retained
Steam process tree on Air. A real Linux child control already returned
37 in the host fixture. Require a matched service owner before attempting
any game-side Steamworks or lifecycle inference. Keep the current
interactive session available while preparing that read-only observer.

No save conflict was acted upon. There is no verified licensed Windows
game launch or same-login return. Neither of the two required full
cycles qualifies. Build 148 is the private signed service-path candidate.

Source base `e89c30a97a7c3baa67cc83f5a5146781c1228eec`; the signed test
used the unchanged Build 147 artifact with LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. The signed Lab ARM64
executable SHA-256 was
`59131cfd97c5faf907c0d65fc6282eebe9b31feabdddd53cef69d9069e4e23dc`.
The signed helper SHA-256 was
`e26292f648fcb071b3301896e1129528429a6fd387fa8bdec12d4db99fc0b764`.

| Evidence | SHA-256 |
| --- | --- |
| Before retirement, physical Air health | cdd0c197057706c75775cca30bc7b4fb48ce74282a46cdda759408c931a7a738 |
| Physical screenshot and idle classification | 3d61a7dd9bc93ba3372577b03db8eb3275ad1adab7df34d5bd95709b28b4af84 |
| Exact two-frame pixel comparison | aa40c323fd8ac0025d030d99f8cd484fdadd9eb6b6499ba83b5396e39540fa2e |
| CoreDevice positive term delivery | 0e1ba21265ff33ae71b766f51c7d92c125f5c31787ef4f57aea4dc533a370001 |
| CoreDevice in-place install result | 471a06d052606db927b19456e94492741a7971a1f77a8a94cd1ed6a56fab0ee6 |
| Existing signed Build 147 receipt | a5a5ea03d5083718cf5850d8e998305816be5b6c16c5cfa5c7ca968c2ea20c2e |
| Validated preserved container and no matching owner | 7d31a9ded432684984a498093b12595d462175faf7258ca68e4d05ac3e354e77 |
| Post-install Ratatan manifest | 3588b9d3aa8167420be26edcf6d0f16f8cc9c00b433ba4016581a2f1099096bd |
| Exact Build 147 launch receipt | e09ca72d651693cabbec8af30911b751f5d63bf4b1b4e2c92fd149cd2e22cdda |
| Build 147 matched startup | cd63e83e5499473dd41b0f56f9156cecd8aa64c9ac0d4ff990bbd45f63f4231a |
| First Build 147 guest health | f95a1cf4247cbf5dbf8d008ed0743099e464f89db6cc30d0cab5615305e2b9f1 |
| Build 147 updater screenshot | f1c3427ed97499f2f65df7fe4254e75b1d5060d40899d5f1f00c7dbcf21d8b04 |
| First post-update black screen | b213016cc1c41b9fbc5fbc1a19c2a2cdf2cc25feea0f19387de059e44a892fb4 |
| Owner-bounded Steam update readback 1 | e9e76a0e663afa603cba360f8cee81de8982744c6da8ff5c348c4e0df2b41acd |
| Owner-bounded Steam update readback 2 | 26c7a7fd7e0dbbfa0f59b140a407a9e5b18de667a50b66db9a26c917b9fd096e |
| Latest matched physical health | 71ea591d094faaff51ff089382fb254fad28d7d2f39615aab5388fd7c4c51644 |
| post-verify.jpg | c5fe7aa88062f38b3a71d71d77daf8fc210dbed5045968637b22936e1a3054a0 |
| after-init.jpg | 72fd3b5bcbbf2da96c8fa6de5899262a6464534feeca61e19cf03cbd98e77cc9 |
| before-real-input.jpg | f22f04b53e6a9be7f69f46925301027f36d1cce73967a16e750bbec2d1f62e28 |
| menu-labels.jpg | 970ad2f6b6357155c587d9a033b939356492011093dfe671efd0971079dd8c1f |
| library-final.jpg | cb35facb4abf44208567be739cacaf682a6580480f74ba3694d9449e5c6c4e45 |
| installed-tile.jpg | 618fa978d15c7bc735d6dc656b1ea70537f56034f20c2ee208519d1bc11efcfc |
| ratatan-ready.jpg | c6ebaa2d83fc103af09a95889a4c78730db7d4fb91055cb0543c0d4af7c13237 |

#### Check the Linux launcher owner in an isolated guest

The observer takes the D-Bus unique owner and the guest PID reported by
the bus. It checks the expected executable and compares the process
ancestry to the supplied root. It samples the owner and the ancestry
twice to reject an observed change. It reads the runtime socket and
process metadata only. The D-Bus service's method reply does not confer
Steam game ownership. [D-Bus method reference](https://dbus.freedesktop.org/doc/dbus-specification.html)

The host fixture ran the exact official ARM64 service in a disposable
copy of the stopped signed-out LinuxRunner root. The observer returned
3 before the service started, accepted the service under its actual
parent, and returned 6 for the same service with a different expected
ancestor. The next observer revision distinguished the ordinary
NameHasNoOwner response from an unreachable session bus.

A signed-out official Steam host control reached installation
verification and had no launcher owner within the first 60 samples.
The ELF hash was unchanged. The second run sampled 140 times and
returned 3.
The longer run never observed the alongside-Steam owner during its bounded
window. The Steam log advanced past verification and initialized logging. The filtered client log
did not record the service startup marker.

This leaves the selected Air's running Build 147 and data undisturbed.
Build 148 remains uninstalled. No test here authenticates Ratatan
through the active Linux Steam login or reaches Wine gameplay. Keep
the Windows Steamworks initialization and callback boundary separate
from Linux launcher provenance. There are still zero qualifying full
physical cycles. Recheck that the candidate actually starts the pinned
service on Air with a process-bound observer before using it as a launch
prerequisite.

Source base `d6ccd7022696a7f34c5d0514fbbcf13e9410a08f`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

| Evidence | SHA-256 |
| --- | --- |
| Host LinuxRunner executable | 8c11ced5619daeaac8b797b600df12f940d7ea5cb9852987a9ba182c113d0460 |
| Official ARM64 Steam ELF in the signed-out host root | 7faec98260d94ee3c8e801100f1e4af446f70042abafddd351aae7390e6fbc2d |
| Official ARM64 launcher-service ELF in the host root | 5ac0d6b7ee54a44b91bb759ea13552caac97e084872969f3ab99b47dab307ba6 |
| Initial read-only owner observer | c0509a25028325d94191e51feda9c0f33d7063c3fecf13ae8d29147ba58bc571 |
| Revised observer with explicit D-Bus transport errors | d9ab94965ebd562f52f301bf61b374445c20d5b2affd653375fe7166ac4a30eb |
| Three-way official service fixture | f48712422b635c1f63fc17d039dfe2cfddb516e82f58349ec8df523ed61b3da9 |
| Fixture terminal evidence | f3936a2bf9f916045f1d2ab2a27f4171ef9a8c2e695c5c043c605761f3105584 |
| 60-sample official Steam host control | 79b8b9a47cd932b9bd72f2d3d776f9df41a1dba362869e684b1eee6d3e88bf40 |
| 60-sample official Steam host receipt | d0b7879ebaaef877434caeabf23181a39b58ec37f694e44dc5c7fe3cd1fc6131 |
| Extended official Steam host control | a604ec3a073194dee9f1ce578aece468c7a545cdf5a3cbed2214c96b3d5ee844 |
| Extended official Steam host receipt | c2c13c3de21415b304ebe256d14e6f3badc859180d29dc1d60648da0d52a0bb1 |

#### Correct the backing-file mode for a bounded X11 sample

A read-only Air screenshot after the host control showed a dark guest
area, with the cursor outside the sampled center. The same Build 147
PID 43888 was on retained wave 2 and still recorded zero Play
submissions. One display-only request completed and the native viewer
decoded two updates. The X11 request returned -22. The guest readiness
marker contained the expected directory name and the matching observer
output and error files were both empty. The refresh did not produce an
attributable X11/RFB pair. This result does not classify the dark
surface or establish what caused the earlier post-Play white screen.

A disposable LinuxRunner fixture reproduced the -22. With host umask
022, the guest reported 0600 for the readiness marker and FIFO while
the actual host files were 0644. The unchanged native checker rejected
that combination. It still rejected both mixed cases with one file
left at 0644. With host umask 077 both backing files were 0600 and the
same checker sent the single request byte. The observed Air errno and
marker contents reach the same checking code. Direct mode readback
on Air is still unavailable.

The fix checks the owned single-link regular file and FIFO by their
open descriptors and restricts the exact 0644 backing mode to 0600
before the diagnostic can use them. It also requires an owned request
directory without group or world write access. No process-wide umask
change is needed. Ten native checks verified the existing 0600 path,
all combinations of 0600/0644 fixture modes, malformed marker data,
group-writable files or directory and hard-linked files. No rejected
case sent a request byte. The full source compiled as an iOS ARM64
object. The first compile command referenced a historical header
snapshot that lacked the request declarations. The successful
compile used the current header for the full translation unit.

The Air is still on Build 147. The fixed source has not been tested
on physical hardware. The next bounded device test must verify the
signed diagnostic build before using one settled sample on a fresh
retained wave. This change repairs the observer path and does not
launch a game or supply Steamworks authorization. No save conflict
was acted upon.

Source base `5ceaf926f13e8014fee90b31c844b2a9cb30c80b`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

| Evidence | SHA-256 |
| --- | --- |
| Physical dark screenshot before the single refresh | 56b1d188477fe68c96fc55a1877fb0455edcbfee08f182ef3ec13a78e7169138 |
| CoreDevice matched Build 147 refresh receipt | 28d09a394e2013081a4ad6b416271cf35f7a12018fcafa0947541b0eea35edff |
| Readback of the Air guest readiness marker | 95ba8827bc19b00543c1bf074245fa47ebd69244d9574c7044123cc2c430fa00 |
| Host fakefs permission reproduction | a2590647081381fabf0e0eb22827059d858b320d41c43fa76447fb73f4835eca |
| Host guest reproduction shell | 0d39a900c6711cf5f99e65caa57ad9219a58cc18589d35a30f619bb2118e18a9 |
| Before fix source | 5e2389b3f8f9e0f3e06a97c002af0a0073d0787808bc659191919718911980ee |
| Fixed app source | 1670dfa55a367bc9266040553298ef29a91f70daa60ba03c15daae2eb6c0107b |
| Native mode and refusal control | 043c4655a149eeb6253dfda5c9c11b125606b57be6eb0f483590b919d804d2e2 |
| iOS ARM64 object | 4541de54a235a56e13fc6f4ccd79d23ed255e89ae748d90239acbed90ef62fa5 |
| iOS compile receipt | 6e07b827b29aba381619aa55ea7b1d8ebc020a9a1f9768b0fdc38ccf80ad1b60 |

#### Verify the Air backing mode and sign the correction

CoreDevice metadata directly confirmed mode 0644 on the selected
Air's Build 147 readiness marker and sample FIFO. The marker size
and shape matched the correct request. This confirms the physical
source of the X11 diagnostic rejection recorded above. The two
later physical screenshots showed the account's Away state and
rotating Steam idle artwork. This establishes that the dark idle
frame was followed by normal artwork. The record still lacks a
matched sample at the instant the dark screen was displayed.

Build 149 recompiled only the X11 installation/request object
against the private Build 148 diagnostic archive. The other archive
members and all packaged resources matched Build 148. The isolated
Lab and JIT Helper were signed with the exact existing development
profiles. Deep-strict verification, package validation and text
comparison passed on the signed copy. No game execution path changed.

The previous Lab showed Steam's idle artwork, with no changed
input counts, Play submissions, game execution, content activity
or cloud activity. The exact retired owner was Build 147 PID 43888.

The Ratatan installation manifest was identical before and after
the in-place upgrade.

CoreDevice and app launch/health receipts matched Build 149 PID 44428.

The first physical screenshot after the verified upgrade displayed
Valve's actual update and extraction dialog. Both the Build 147 and
Build 149 initial updater logs had the same upstream manifest version,
1792618285, and reported installed version 0. This observation does
not tell us why the updater treated this specific container as needing
installation again. The preserved game manifest is independent
evidence of retaining the existing app container.

The same process advanced to retained wave 2. Its Steam log reported
starting the ARM64 runtime helper as guest PID 247, followed by that
helper's announcement of the expected LaunchAlongsideSteam name. This
is positive physical startup evidence for the launcher candidate. The
guest log does not independently attribute ownership of the D-Bus name
to the reported process or prove that the service is still present
later. It did not grant any Windows Steamworks authorization.

The physical Valve Big Picture frontend accepted scoped USB touches
on Recommended, the Steam menu and Library. The installed Ratatan
tile loaded and the original Library appeared without a sign-in
prompt. The Air was left in this Library. No Play button was pressed
during this diagnostic cycle.

With the cursor outside the center, one corrected native request on
Build 149 PID 44428 and retained wave 2 returned status zero. The one
X11 sample fell within the native refresh bracket. X11 and the RFB
observation each counted zero near-white and zero near-black pixels
in the 64-pixel center sample. One new RFB update was decoded. The
center count was unchanged in RFB. This confirms the corrected
sample path in a living Steam Library and does not establish
whole-frame correspondence or explain an earlier white frame.
Post-request device metadata confirmed mode 0600 on the same marker
and FIFO. The health receipt still recorded zero submitted Play
requests and no game execution.

Main at c969c9a4 uses the genuine client inside the Wine session, which
owns login and Play. Its return helper checks focus of the existing
responsive Big Picture window. The corresponding experiment still
needs a supported Windows Steamworks initialization and callback route
from the original licensed Linux Play to embedded Madeira. Preserve
the working Linux UI while validating that boundary. The ARM64 service
announcement and a diagnostic sample are independent of it.

No cloud conflict was acted on. No qualifying game-and-return cycle
was observed. The build remains diagnostic-only for Windows Play.

| Evidence | SHA-256 |
| --- | --- |
| Build 147 Air metadata for the marker and FIFO | d2bdd737b56531191eb1df405c5c3b25a0274ddc615f7933876cd72d0b51370d |
| Build 149 package preparation | 3fd53abbaa8f9a077afef3588825d3b7075b7cb0ff5c3f55eaf0111d5df85d6a |
| Build 149 unsigned package validation | 13cb5aa6c151678f2025cc9d08f6e3c54c7124c17f126058b62d660d33c31824 |
| Build 149 strict signing receipt | 35dbf38a40ffb71cb1f202628b7a615410a38f1597ec5e4a8cd64398c5adeb12 |
| Build 149 matching unsigned and signed ARM64 text sections | 7d0fddef11c65f181fc2f5858f8afb64bc4fa5532394e5112194cb70a6a708b0 |
| Build 149 signed package validation | 13cb5aa6c151678f2025cc9d08f6e3c54c7124c17f126058b62d660d33c31824 |
| Exact obsolete Build 147 retirement receipt | 4fc3556e7867b06e663fd9ae253ca38780b8a8d51af2d4e9dc891474b1af9c02 |
| Bounded inactive Lab evidence | 1d642034a63ace6fc9207113851f78fda58c13a49e1480680e2d71c19543eea1 |
| CoreDevice Build 149 installation operation | 49cb78cffcd35f0a3490d9e4c006453362f63b2b36882d5419aadac6efa5b44c |
| Ratatan manifest before and after in-place installation | 3588b9d3aa8167420be26edcf6d0f16f8cc9c00b433ba4016581a2f1099096bd |
| CoreDevice Build 149 launch operation | d50c35da3dcab3353e6bb766de7d5a6d4cfbc2c1ef18eb18bce155f64f3073c1 |
| Exact Build 149 startup receipt | 7ae662a039ee3ffb1c1bf97faf7ac05b4c6af2ccead8dda7ff307c0215904eb7 |
| Matched Build 149 health receipt | e052ec6f2b140925e87f066204028debfdad5e5e53168cd35a7fd9c07a1f4e2b |
| Corrected Build 149 Air permissions and unchanged Play policy | e8eb3da7f32ad2d8a0cb753d1c04acf12084606fb79959099e7a13f4fc6790b3 |
| Build 149 matched X11/RFB readback | e85e319693b5546345e7b7d6cf2ffdbf159da1e4ba39797d8bbfd5beedd7cd9d |
| Matched Air Steam and launcher self-report | 9633fe2d64c74f9760465cd21c83ea109f42897af22d146a281a88e1f4590a39 |
| Bounded retained Steam monitor 1797333785 | 94b3825e7d0a29c829cb488efa211c8445bba5d8bec49f62f96f909529c97420 |
| Bounded retained Steam monitor 1797333871 | 1417ad4cfad29f0de8e20677626bc469cce61c4e4c0c846461deb6b7603375ce |
| Bounded retained Steam monitor 1797333972 | ecd2f41dc7b05b103a41f038b9e2dcb29794b3f65aa670053dbdc2ba341c5f93 |
| after-pair-library-149.jpg | dcac810ea16dc4d29e8133db09deb831dd9d00883dfd5fee80799f17aba3b29d |
| first-149.jpg | ea2fb1b36c6aee954846055bfe94b65436f275289025a1b77c6e30aabde113f2 |
| library-149.jpg | a5d19b470ed3bcab4bacd34b56e1eb8bcac4df49db853074cddcc5116d284261 |
| menu-final-149.jpg | 6b5da9ccbb231d3b75ebdacc6e00ed6c184cb09286a06ab3d6504d51201f4741 |
| menu-labels-149.jpg | 009472bc3d3c9e3ee3396c84f36df09443026e354730a02f17a5e0828ec73206 |
| pre-pair-149.jpg | c714c45e119baa15a433ff28d443b2b6ec50bd1e5a68e665d160a7b8a49695e7 |
| scoped-away-pointer.jpg | eaf9d93003d00cdde2db20c901db13ea4c3a799a7d2c8bba55766f922728ec34 |
| settled-library-149.jpg | 8c48d0b9fb23e3d4f44fc0b308b8d8b561d57ffa158c4a0b7ac0f4cc4cb48bc3 |
| steam-149-menu.jpg | cb33a76780affa106a1c273176f4122fcd920e65776d4e81ebb9e8d057db8fa0 |
| steam-149-readback.jpg | 062e46c9fa776859b8886f9c68848b51d5f0887ee280a12fd19b4178f810e676 |
| steam-149-settling.jpg | 3381606106792f0b9844e1557db20a78818001c11766e5fae84b288e46d13ae1 |
| wave-two-149.jpg | 4f225e15dea4f5050e9adfb19cbac5deb4dddc4085a10d9e80bfe0b9b7da5b3a |

#### Verify the Linux account subscription on the original Ratatan Play

Build 149 stayed on the selected wired Air, native PID 44428 and
retained wave 2. The first matching readback reported zero Play
submissions. On the actual Installed tab, a scoped USB tap on
Ratatan and one bounded Enter targeted the tile. The visible page
changed slowly. The Select footer and Steam menu were used during
navigation. The later menu readback showed the Ratatan detail page
under the menu, but no unobscured Play button was observed before
the request arrived. The exact queued input responsible for Play
cannot be isolated. A proposed full display refresh stopped before
posting when its zero-submission guard found the first and only
request. No further input was sent.

The corresponding Steam log recorded AppID 2949320 and
`waitforexitandrun` at 11:42:01 UTC. The same native launch
recorded one submitted, completed diagnostic wrapper and a matching
Linux SDK observation for sequence 1. `init_result=0` and stage 9
mean the genuine Linux SDK initialized, returned the same AppID
and reported a subscription through its SteamApps interface.
The exact signed wrapper references `SteamAPI_SteamApps_v009` and
`SteamAPI_ISteamApps_BIsSubscribed`, both present in the pinned ELF.
This establishes the original Linux account subscription in that
attempt. The installed bridge returned its diagnostic response.
The later physical image showed Big Picture Home and the app's
Play-captured notice. No Windows child started, and this is not a
post-game return. [Valve Steamworks API](https://partner.steamgames.com/doc/sdk/api)

The launch file validated in the shared library as x86-64 PE.
Prefix validation returned -2. CoreDevice metadata listed the
matching shared `compatdata/2949320` directory with zero entries,
including no `pfx`. The isolated Madeira prefix separately had both
Wine registries and its drive_c. The three checked LocalLow
directories were empty. The filtered original Play Cloud-log
window contained six Windows LocalLow resolution failures and no
upload-file record. No conflict choice or save upload was performed.

A macOS ASan/UBSan control used the unchanged Madeira extractor and
the exact prefix template from the signed Build 149 package. In a
disposable host library, the original native resolver rejected the
missing pfx. The normal template supplied both registries and drive_c.
Exclusive publication at the canonical AppID path preserved the
directory's device and inode, which the unchanged resolver reopened.
A competing publication refused to replace the existing pfx.
The existing Windows launch map produced
`C:\SteamLibrary\steamapps\common\Ratatan\game.exe`.
The fresh seeded prefix had no corresponding C-drive SteamLibrary
directory. A supported shared-library binding for this new prefix
and a genuine Windows Steamworks initialization/callback path remain
separate prerequisites. The host control prepared and validated
storage only and never executed a game or touched the Air's data.

Source base `43c6938`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`. Build 149 is still
running. All raw files remain private. Full physical cycles remain
zero of two.

| Evidence | SHA-256 |
| --- | --- |
| Fresh zero-submission Air baseline | 20b522fb09a027293c920418e9be906f158c5044f27a136019ee7b1c2e528893 |
| Single physical Ratatan Play and Linux subscription readback | 536fe6743f5638f649899d597b208dba71af900b375dd282c8db71837adcce8e |
| Original guest game-process log readback | d9e14b30393dd8ac6809c67797d90389dd08e81197539abbedbc98217d98f0e3 |
| Post-diagnostic physical Steam Home screenshot | 5d6f2049d017e23ad6a4540471fbd92e5958aca67d5420733675921098d6301e |
| Verified Air compatibility directory and LocalLow metadata | ffd7e03811df22f8dcb4b7f7c1810ce4ef8df9a663c03abe7cd0eb73812629ef |
| Matched original Play Cloud log filtering | 6e4cb4a31b871fd9324859d021e54407c9417ece6deddc007edf1840eb509f7e |
| Existing strict signed Build 149 receipt | 35dbf38a40ffb71cb1f202628b7a615410a38f1597ec5e4a8cd64398c5adeb12 |
| Exact ARM64 original-Play wrapper | 7bf2a274bb7923afd8cdd47ed9daaf2c42e9665cc8f6ca9ab0e09cc17bd8ffc6 |
| Exact official ARM64 Steamworks SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed-bundle Madeira prefix template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Existing bundled-prefix extractor source | 93f2b742a2f7dd65e45ae511eab6f1b01909bb05c684deff0fd2c6e29a6af5a0 |
| Existing canonical prefix check source | aa70cc70fcee6572de93e8cd289d58c0ec6fa53f6d59fe948646c1b344c4ebef |
| Existing Windows launch map source | 5e2895e3a0e2e85d78c547717110deee81268676ce626688d50701167c11699e |
| Native template test C source | 1ae8304a8bbd4db1190f7f844f1fd05b5e029ec8ceae3e743f3e97efaff98f7f |
| Native template test executable | cb88f2640ce8d565535220f06bef52238f22c6c94d69951675b58754e74f744b |
| Native template control result | ce3c3f2640a6c90061cae94148132913b7d62960d7775d89f0d8a9b43fdeeb9e |

#### Bind a seeded Wine prefix to only the original shared-library title

The new binding accepts native directory capabilities and the verified
files for the original shared-library `waitforexitandrun` capture.
It verifies the seeded Wine registries and prepares one title link
inside the unpublished prefix's C-drive view. The relative link points
to that title under the same SteamLibrary and continues to work when
the app container moves. The original game stays in place. Exclusive
publication refuses an existing `pfx`. After publication, the binder
reopens the canonical AppID prefix through the original no-symlink
resolver and compares the executable and working-directory inodes
against the native capture. A failed check supplies no Wine launch
decision. The caller must still serialize prefix and game writers.

The private control used the exact signed Build 149 prefix template
and a new owned x86-64 Windows PE. The sanitizer run rejected an
unseeded directory, a symlink in place of staging, another AppID,
the non-waiting launch verb, an existing prefix and substituted
prefix, title link or executable. The owned executable and working
directory matched through the C-drive path and the sibling title
was absent from that view. This used both the clean baseline in the
standalone fixture and the experiment worktree with its existing
unstaged file-identity and Windows path changes.

The LinuxRunner host test mounted the prepared library with the
same physical-layout realfs adapter used by the Lab. A genuine
ARM64 guest ELF read identical PE bytes through the shared library
and the bound C-drive path, read the seeded registry and the owned
working-directory marker, and verified the sibling was absent.
The captured PE hash did not change. The binding compiled to an
iPhoneOS ARM64 object. The owned Windows readback compiled with a
KERNEL32-only import table and can check the actual Win32 module
path, initial CWD and file visibility. No Windows process was run
in these controls. Build 149 does not contain the binding.

The paired Air 4 still held Build 149, native PID 44428, retained
wave 2 and the one completed Ratatan diagnostic Play with SDK stage
9. The later physical capture showed the Steam Away artwork and
the recorded diagnostic notice. No new Play, prefix publication,
save transfer, upgrade or termination occurred on Air. The next
runtime admission needs a Windows readback with the bound prefix
on the device and the genuine Steamworks callback path attached to
the original Linux Play. Complete physical game-and-return cycles
remain zero of two.

Source base `c406033`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.

| Evidence | SHA-256 |
| --- | --- |
| Verified Air stage-9 readback before isolated storage test | 91770168250599d6eea2a889ec28f5f1624803b8f2734dcc924f68693f2df125 |
| Physical Air read-only capture after storage test | a3c937d302233b446a5ec0389b904191c98f8294a460c7589e52a3282ca33232 |
| Current-worktree binding and guest evidence | 8ec9c4267fee5dde8e02c27631d3d46b4d84914bcb67fd431e1d27763206f21a |
| Native guarded control results | 89894a3ce8687353469c2a48b1702bfe1a149686ebadfa9b55c9a3c8e6a362cb |
| Guest LinuxRunner ARM64 result | c7297f396272b789d49b4a14a17d0cb0d41068f870f89fc550e9074d987369e2 |
| Written guest-only readback in scratch fakefs | b6dd2d3f6ab53d06e903bd3e2e2eb40607f9c4fdb8f47ce902d4b745516fe6b8 |
| Exact built owned Windows PE | 92e13c2ada5e4bda7174a3ce6bea41b70026342591dd1793feb2d80540db56a1 |
| Native prefix binding iPhoneOS object | dccd8a6b145fbb51da6b813ffd0b7b4b0b44d958f7357d5b0204367d297cd3f0 |
| Prepared LinuxRunner host libish.a | dbe9c22a57e4ab266269a0a8d7d51ae19aa68b06568431122084c5a3b7c7c79b |
| Prepared LinuxRunner host libish_emu.a | 4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4 |
| Prepared LinuxRunner host libfakefs.a | 298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368 |

#### Exercise the isolated title path inside embedded Madeira

Build 149 on the paired wired Air still matched native PID 44428,
retained wave 2 and the single completed Ratatan Play. The original
Linux SDK confirmed a matching subscription, and Steam stopped
tracking that attempt's wrapper. The wrapper remained diagnostic,
the compatibility prefix was absent, and the game did not start.
The physical screen showed rotating Steam Away artwork with the
diagnostic banner. The existing Ratatan cloud and save observations
did not give a local save and matching conflict to resolve.

Build 150 adds an explicit opt-in owned executable control to a
private copy of the Build 149 package. Its default launch still
uses the existing Linux Steam path and the original diagnostic
Play behavior. The new control creates a private scratch library
and a seeded prefix with only the owned title mapped into the
C-drive library. The Windows fixture checks its original module
path, distinct working directory, relative marker and the absence
of the sibling from that C-drive view. It creates a result marker
only after those tests pass. Host receipt qualification requires
the marker together with the matching Wine initial-thread and
server joins. Steam input can only be reopened for the same
retained wave after a known-safe outcome.

The native control passed ASan/UBSan on the Mac with the exact
signed Build 149 template and the final x86-64 PE. It refused a
second publication and a non-private scratch root. The owned PE
imports only KERNEL32. The iPhoneOS ARM64 package linked the
control with Xcode 27.2 (27B52). Its Linux rootfs pin and existing
compatibility resources verify against Build 149's evidence. Licensed gameplay also requires the original Play context and
a supported runtime and client path. The Windows Steamworks client
initialization and callback path from embedded Madeira to the live
Linux login remain unverified. The fixture never reads credentials
or licenses and does not qualify as gameplay. [Steamworks API overview](https://partner.steamgames.com/doc/sdk/api)

Source base `5d346dd67e4604501d9674a444c265577c585a3f`.
LinuxRunner `d1419782da2e299fe22f1ddb85c70ae3d1e276b1`.
Build and raw evidence remain private.

| Evidence | SHA-256 |
| --- | --- |
| Matched Air Build 149 Play and health readback | 8bcebb5cc74ed522e77cc7f5313ef14536c5ca18156b1b60de003d62663f014f |
| Owned scratch prefix preparation source | 51357d22eadc1f5aeeff1eba9373b18afd97ff2144fb596a453ee0597b19a10f |
| Owned Windows marker source | 20190e17f81cb97754b371bb856e2ac0690dba41dfe9673c8cb0c2540f5fd75d |
| Exact owned Windows x86-64 PE | 355b09fa86b6cd68af8e45e4eab280e3a6ad6adbefa88b204d426e49e73e2052 |
| Existing signed-bundle prefix template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Unchanged Build 149 Linux frontend archive | 46754028d60983451105130d76421d174c753e70c7ef5d4b9056a98834fab782 |
| Build 150 prepared dependency and source receipt | ef13e188f98094837d2083dc77b7bd2a68a6aec72ef7227d024ed06ba9ba276f |
| Build 150 unsigned package validation | 77ee7c4c2cd5ee42cba520566edaba897bd3f90044495a8a1dfd169631d839c3 |

The source preparation was reproduced from the experiment inputs. The
first reconstruction copied modified headers from the active worktree.
The recipe now pins unchanged dependencies and adaptation scripts to the
verified commit, and its preparation receipt is byte-identical.

Build 150's Lab and JIT Helper were signed using the existing matching
Air profiles and certificate. Both executables retained their ARM64
linked code hashes after signing. The initial admission preflight
refused a changed Ratatan manifest. A read-only comparison showed that
only Steam's LastPlayed field changed after the original Play. The
rerun checked the entire manifest except that field against the old
snapshot, then required exact bytes across the actual upgrade.

| Signing and admission evidence | SHA-256 |
| --- | --- |
| Strict Lab and JIT Helper signing receipt | 74fd0e7965bff57b0885ba305d55e940690d030c1ae1a234a88a61e762e715d2 |
| Matching linked ARM64 code across signing | 43cb2faaede9959503d654047411133074714aaec343f8723502664ecd22f364 |
| Build 150 signed Lab executable | 666cee4c33387f13624e765542ca770125f746fc293ddcc7e50fec468cf1efb1 |
| Build 150 signed JIT Helper executable | bab3ce7ded8521334b4042f3cc93d9917eac444d9cd9e22cf8fd736f96ea6009 |
| Ratatan manifest after Build 149's original Play | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

The Air installation replaced only the positively identified, idle Lab
after fresh screen, owner, input and log checks. The app remained
`com.kuschqin.ideck.freshtest`. CoreDevice and the in-app startup
receipt matched Build 150 PID 45183. Ratatan's full manifest was byte
identical immediately before and after installation. The OS-level screen
read showed the genuine Steam updater extracting its package. No device
input or second Ratatan Play was issued in this run.

The owned path control entered retained wave 1 and returned
`prefix_refused` with `-EPERM` before Wine or JIT admission. The
private scratch directory was owned by UID 501 with mode `0700` and
contained only the result receipt. The empty scratch tree localizes the refusal to the first checks. One
plausible cause was the lexical comparison of Foundation and POSIX path
spellings. On Darwin the exact Build 150 code reproduced this refusal
when Foundation supplied `/var/` and POSIX returned `/private/var/`
for the same directory. An isolated correction admitted that one alias,
resolved to the same directory identity, prepared and reopened the real
seeded prefix, and refused an unrelated symlink. The next physical
candidate adds a preparation receipt to identify the exact stage and
whether the Air used this system alias. No game, Windows rendering,
input, return cycle or cloud override was observed. Complete qualifying
physical cycles remain zero of two.

| Physical Build 150 evidence | SHA-256 |
| --- | --- |
| Old-owner and installation admission | f154217f7807021749427ca59909ea894b5d6767ac2652055f7a3d379a15cf98 |
| CoreDevice install operation | abe91958c263b34063feed4a73d2f27176a1cd900ebb70cc597e75cdd960ed6c |
| CoreDevice launch operation | 4d332066bc1d06c6010fc068fbd075995a0d63a9946a34f0fb069bb6c8ef9b93 |
| Matched startup receipt | db862eae23ac29209815118801a624bae57bf90230c49854ca9e93ee212a6662 |
| Matched wave-one health | c089ebcf5c0ff66c3bd478cfa0f71d0d52801c8d5cc2ae14c8a11273e4327fd2 |
| Owned path control prefix refusal | aa3c6943cc6a8815985a62d5c1e2729d489de6e6213df4005dbf8987ed6cfc1a |
| Ratatan installation manifest before and after upgrade | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

#### Preserve the native scratch prefix across Darwin's /var alias

The Build 150 test reached the private prefix preparation on Air and
returned before JIT or Wine. The subsequent Linux frontend resumed its
normal updater restart into retained wave 2. The physical Big Picture
Home showed Ratatan in Recent Games without a credential prompt. Two
scoped USB taps reached the viewer as four pointer writes. The first
readback showed the cursor move. The requested menu selection had no
confirmed response and a later frame showed the X cursor over black.
The native owner, wave and guest were still running with zero Play
submissions. A later read-only capture showed the rotating Steam Away
artwork after the black frame, with no intervening input.

The sanitized host replay tested the actual Darwin path spellings
against the identical fixture and template. The previous code returned
`-EPERM` for a private directory reached through `/var` while
`realpath` supplied `/private/var`. The correction accepts only that
system alias, opens the canonical path with no-follow, compares the
supplied and opened directory inodes, and retains the private ownership
and mode checks. It published the seeded mapped prefix and continued
to reject an arbitrary directory alias. Build 151 records the precise
preparation stage and alias use before it offers JIT. The Windows PE,
Valve resources and existing Linux archive are the same as Build 150.

Valve's documented existing-user method requires a valid Steam pipe.
Valve's compatibility adapter obtains that client interface and its
callback functions from a native Steam client library in the surrounding
runtime. Neither the ownership observation on the Linux side nor the
owned title path fixture supplies a supported Windows factory, pipe and
callback route from embedded Madeira into that running client.
[ISteamClient](https://partner.steamgames.com/doc/api/ISteamClient)
[Valve compatibility adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp)

| Source, test and package evidence | SHA-256 |
| --- | --- |
| Old and corrected sandboxed Darwin path outcomes | d756e98db0f33658be53fda3ffa901eca45e9f985809c73e34b5318d13b60934 |
| iPhoneOS ARM64 prefix preparation object | 585216ea70a35d0c91fac3b70c84a71a02e814fc2e5167747571a813c4d8116f |
| Build 151 prepared source and dependency hashes | b7a7d5e0eb2c6b75ee5ed0d20d94ea804f2813dd1e66c5a5b18e404fc206c548 |
| Build 151 unsigned package validation | dcf6dfd5e32041597d173095d4485864f341507650f4b58ac973e0cb28c26474 |
| Build 150 wave-two health after scoped input | a7989f91487812e2aae74f10c3bc4019436399d82eae76747c897e982fcd0dbf |
| Build 150 later Steam Away capture | abb03b256c9d09dc279cecba6b129bc19b584116d4182e777aebd30110de41dc |

The existing development profiles and signing leaf were reverified for
both bundles. The matching signed Build 151 was installed in place on
the selected Air after the Build 150 path test became terminal and
the physical Steam view was idle. The Ratatan installation manifest
remained byte identical across the upgrade. CoreDevice and the Lab's
own startup receipt agreed on Build 151 PID 45560.

The physical Air prefix receipt reported stage 6, status 0 and
`system_var_alias=true`. This confirms the system alias on the
device, which reproduced the failure in the previous build. I pressed
the Lab's Enable JIT test button once through USB on the confirmed Lab
screen. The bundled x86-64 Windows fixture ran inside the embedded
Madeira process, saw its expected Win32 module and working directory,
read its relative marker, rejected access to the sibling title within
its mapped library and wrote a fresh Win32-only marker. It exited zero.
The matched native result qualified the initial Wine pthread and
wineserver joins and reopened the Linux viewer's input in the same
retained wave 1. The Steam updater continued in that process.

The private fixture did not run Ratatan or exercise Steamworks.
Licensed Ratatan execution, game rendering and input, and a return
from that game to the same login remain unverified. There was no
Ratatan cloud conflict to resolve in the fixture. Full qualifying
cycles remain zero of two.

| Signed and physical evidence | SHA-256 |
| --- | --- |
| Build 151 verified signature and profiles | 739fb472591d8ee5876d81ac0409f26b32b24c9089d7c0048e4d23fef72caec6 |
| Build 151 linked ARM64 text across signing | 75d184e7fbcbad96afcc5c05ff78475454033e9f088c772239f281034040bbf5 |
| Build 151 signed Lab executable | e8f98d652df73545969ac684f98e5ac47a4fbaf620834dfb5fb5e9374a16691b |
| Build 151 signed JIT Helper executable | 0aa396722b46a3feb2cd54b49c7ea9c161cfb4f1fec56e3641b2c63a1944f080 |
| Fresh Air idle and install admission | 1c19016a014e8b440dd651f07e826a88af7f12e530536d462b805e3bff839c68 |
| CoreDevice Build 151 install | 80b2b8fdbd96984eac9cf1a83a2c894609ef4f1f7d58b21b84d35a3b44257386 |
| CoreDevice Build 151 launch | 2543f271d04e10607693848777c9abe12e389114c967759d614c243e017fbdcc |
| Identified Build 151 startup | f5bb1d12e77fe76750fc677a276d3de4f816d02b5e124886f2da848b31b1d2d9 |
| Source-matched Build 151 retained wave 1 health | 81951a610e1cb6caa65d5bf3e571ac1a2a6118da0e27cac82c0edfa4b2cc2857 |
| Physical pre-JIT prefix preparation | 154e8be1c0cf29b4d47ceee4f3499b76f0a199f801ff47268c06dd496ec91b84 |
| Physical matched Windows terminal receipt | 4dab4e9bb1269151d34a7dd20423eb82adfde10f0aa51387ef4fd8293e7b8d1d |
| Exact marker created by owned Windows fixture | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| Physical same-attempt verification summary | 4d229108a7515bfc85d056cf54998fa36508a3d92dcd4b444a99b543364bc545 |
| Ratatan manifest before and after upgrade | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

#### Verify the termination and restore the Linux-only control

The Build 151 process that successfully executed the Windows fixture
later stopped. Steam had logged completion of its update. The retained
frontend's last receipt still showed wave 1 preparing, with five
guest entries and input previously reopened after the Windows join.
The selected Air's matching process report identifies PID 45560 and
`EXC_BREAKPOINT/SIGTRAP`. The faulting guest worker reached
`sqlite3_mutex_enter` in `db_begin_read` via `fakefs_readlink`
during `fstatat64`. The system's lock diagnostic reports corruption
or owner exit. This localizes the failure to the fakefs mount's
SQLite mutex. The evidence leaves the origin of the invalid mutex
state unresolved. The runtime failure occurred after the owned
fixture's joined terminal and during the retained updater transition.

After confirming that the terminated process had no current owner,
the same signed Build 151 was launched in its ordinary Linux-only
mode. Native PID 45671 kept the same Ratatan installation manifest.
This control reached Steam logging and the ARM64 launch service. The
physical Big Picture Home and existing library appeared without
credential entry. Scoped USB touches opened the Steam menu, then
Library. The final frame showed Installed 1 and the Ratatan tile.
No Play was issued. The control separates successful pure Linux
startup from the earlier combined lifetime failure. The next runtime
discriminator is to admit the owned Wine test only after the physical
Steam Library is responsive, keeping the same guest owner across the
test and reading both readers' lifetime evidence afterward. Licensed
Ratatan execution and its return cycle remain outstanding. No save
conflict was resolved during either control.

| Termination and Linux-only control evidence | SHA-256 |
| --- | --- |
| Matching Build 151 process crash report | bb2ad3773dff138d786c01f9546bdcd188bf06cd2229ebbeba2f8f8851cc48ce |
| Build 151 termination summary | 8270387e12acd7a4789eee28378de82399adabee72cc4ece8a6444ceaa643f24 |
| Last combined process lifetime summary | ff16400da238bf6ba5e31cd056aecd864052498121a81bc0a75351048e183391 |
| Exact Linux-only startup and data continuity | 3b2addeeb074b222cdc5b2fd97508534e1f4f126184414ad8d20c75dfdc5a1a1 |
| Physical Big Picture Home | 8c0fbe4cd06a6c699e7a84e2b570341a1b1bbaa4887efac3924a158ef0302e41 |
| Physical menu after scoped USB input | 2f8a9c84846925cbc3e8bbc463522fa6912e6ce8180d58ec03f016f60d44ad58 |
| Physical Installed library with Ratatan | 29e80ba7cce9bf7994e9f521f31d6fcab7f2db6db283937110e5ae524b950ea1 |

A scoped readback of the running Linux-only installation's
`Steam/linuxarm64/steamclient.so` found the 46,358,128-byte ARM64 ELF
with SHA-256
`33ae8d62d122d1fb6a653598259beed34117d09ca4ce87a1d6e31a9af3eb170e`.
It exports the client factory and all six additional entry points
loaded by Valve's native compatibility adapter, including the callback
and async result operations. This was a static check of the installed
binary under the matched physical owner. The remaining interface gap
is calling that Linux-native factory and its real callback interfaces
from the Windows side of embedded Madeira in the original Steam Play.
The binary and ownership data were kept private. The export-check
receipt SHA-256 is
`21ba8c92239a17933711dc00fc5f2a28a80e527d355f2272d327d8f4a7406277`.
[Valve compatibility adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp)
