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

#### Separate Steam startup from Wine admission on the settled Air

Build 152 kept the same native prefix, Windows fixture and Linux
frontend resources. Its opt-in App control deferred the Wine test
until the operator verified the real Steam Library. Existing Air
profiles signed the Lab and helper. CoreDevice matched native PID
46004 after an in-place upgrade, and the Ratatan installation manifest
was byte-identical across the upgrade.

Steam completed the updater and entered retained wave 2. Scoped USB
touches opened Big Picture's Steam menu and the Installed Library.
Ratatan was visible, and the user did not have to sign in again.
The deferred control ran from that Library. Prefix preparation recorded
stage 6 and the same Darwin system alias. The App's JIT log confirms
that the genuine helper attached and CS_DEBUGGED was set. The stock
allocator found that the requested 896 MiB pool needed to shrink to
592 MiB. The RX allocation succeeded. The normal writable alias,
the retry above the RX mapping and the kernel-placement retry did not
find the required address range. XNU names return code 3
`KERN_NO_SPACE`. Wine startup therefore remained refused at preflight.
[Apple XNU return codes](https://raw.githubusercontent.com/apple-oss-distributions/xnu/main/osfmk/mach/kern_return.h)

The exact build reopened the viewer's input in wave 2. The same Lab
remained alive. After the Steam Away rotation, a scoped USB touch
returned to the Installed Library. This validates live Steam input
after refusal. The earlier Build 151 Wine receipt remains separate
because its owned x86-64 test ran during the updater, with a working
JIT pool, and the App later trapped in the fakefs path. Build 153 is
the next address-layout discriminator. It uses the existing default
128 MiB request for that small owned fixture and retains all stock
checks. Preserving the original Play authorization through Windows
Steamworks, actual game rendering and a complete game-and-return cycle
remain outstanding.

| Build 152 physical and code evidence | SHA-256 |
| --- | --- |
| Deferred test Swift source | 038cc1bacc62acb2f02b74b6e745c96a8e060db121dd1943d4f6763925016bf3 |
| Preparation and dependency receipt | 72b6816a8e5871765866ec4c695190d3b04f0fcc4bbc0a1c203096c4d8fd7a31 |
| Unsigned package validation | bf186f6d0e31cc81cfa0bcf21757ed4792c9e38b843ad079f1dd0a3f450bcef4 |
| Strict signed Lab and helper validation | d2aa8c357ec6f068bd50ca955bb916717e7ab6d96376e6e7e2353cdecea6f2bc |
| ARM64 linked-text comparison across signing | e5d1d2c0570474e9c98e0626d0a057180d3d3e7f0c1e6be472c3be2f9b787ea8 |
| CoreDevice install | 15343b931b83dc4e1537fc03ea9dcbd597d2c43e5241d0ec5ba81055b65e7b02 |
| CoreDevice launch | 69677c6eedd036c1ea500080e31d0bdd3a8822cbae6ea1c935c913393e1210fc |
| Installed Library before the Windows request | 53f25e6723b5702ba0d2f4cd31a836ac248cfa27cdecd3fd9d805e381ddec57b |
| Bound preparation and terminal summary | 0a799a1d41037a9b42fdf8876a87dad41a93739b87a6421d7d0b67f9c7ab49ba |
| Exact JIT helper and alias failure log | f84aceb37cbc67cb6f640c1a955a59264555e1cde7dcd0fa4e2bb79a92853c4b |
| Previous JIT log from the Build 151 owned execution | 1555021d5f14e2f0dbecb40d38e03012260445c25ceca67a9e7c7283eafa41ca |
| Physical Library after waking the live viewer | 0a128d1177b50ceef0e168856626b2b466d471e621e6848ba4f94ed6a70ebddb |

#### Build 153 — distinguish JIT mapping from emulator arena admission

Build 153 made one change to the deferred owned Windows fixture. It
requested the stock 128 MiB JIT pool instead of 896 MiB. It used the same
Build 149 Linux frontend archive, signed prefix template, bundled owned
Windows fixture, App identity and Air-authorized profiles. The in-place
upgrade preserved the Ratatan manifest. Native startup and CoreDevice
matched the same Build 153 PID `46333`. Physical USB input opened the
real Big Picture menu and Installed Library with Ratatan before the
Windows control. The existing Linux Steam login was still usable.

The prefix guard accepted the Darwin system alias at stage 6. Both
128 MiB JIT mappings succeeded. Wine then reached its independent FEX
arena reservation. All nine native allocation candidates, including the
2 GiB fallback, returned Mach `KERN_NO_SPACE`. Wine published no arena.
FEX's subsequent selector also found no permitted band. Its first host
allocation returned null and a write to low address `0x770` faulted.
The subsequent exception dispatch and unwind hit the stack floor, and
Wine exited `0xC00000FD`. This sequence rejects JIT alias failure and
the stack size as explanations for the initial fault in this run. The
Build 151 startup-window control had reserved and handed over a 4 GiB
arena in a high band after mapping JIT. The cause of the earlier-to-later
change in the task map remains unproven. Total free address bytes alone
cannot establish that a contiguous interval is usable.

The native receipt recorded both initial Wine thread and wineserver
joins and restored the Steam input lease in retained wave 2. The owned
Windows executable did not publish its marker. Scoped USB input woke
Steam Away to the Installed Library in the same logged-in App. The All
Games touch changed the Library grid to loading placeholders. This
establishes a visible response and does not establish that every cover
finished loading. This control made no licensed Play request and made
no changes to local or cloud saves. Full licensed game cycles remain
zero.

The generic stock allocator's task-lifetime arena can be adopted by FEX
at the existing Wine startup boundary. Its implementation assumes Wine
VM initialization and does not provide an independent early generic Lab
entry with a bounded hold and checked transfer. The existing early
CEF64 holds are bound to the separate Windows Steam prefix. They cannot
establish a hybrid layout or supply Steam authorization. The next runtime
discriminator is an early generic contiguous hold that the unchanged
Wine/FEX registration can actually adopt after Linux reaches the
interactive Library. This needs matched physical timing, reservation
ownership and a responsive return. Ratatan separately needs a supported
Windows Steamclient interface to the authenticated Linux client after the
original Play. The installed Linux client exports a Linux factory, and
the pinned iOS Wine unix-call registry has no mapped adapter for that
Windows factory, user/pipe and callbacks. The original Play subscription
check cannot satisfy that interface on its own.

| Build 153 physical and code evidence | SHA-256 |
| --- | --- |
| Swift source requesting the 128 MiB pool | c0ddd6b52af93403ffcb02c6059d6ea6bd7f593a9c8214be27bc83958381f265 |
| Source and dependency preparation receipt | a30e2e9bb2d8c53e6d7ad01b650924693b3130b3690336caee1df8df4cdfecaa |
| Retained Linux frontend archive | 46754028d60983451105130d76421d174c753e70c7ef5d4b9056a98834fab782 |
| Wine prefix template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Owned Windows executable | 355b09fa86b6cd68af8e45e4eab280e3a6ad6adbefa88b204d426e49e73e2052 |
| Unsigned package validation | a8761b9089b868b276c70e81057593d41782d2424997b36cae89a6e0fa0eed14 |
| Strict signed application and helper validation | bbef4f4d2a9d465963ebf6de800e2f22bc577fcdb86e1d000aa54988e13fc528 |
| Signed Lab executable | c5e3f2ccba9d133b25d081764ee679231686e52111a710b6e6bc6268a0dd7a25 |
| Signed JIT Helper executable | c3baab9fa512610bcc66b692c5a9ee9c357086c7d10f3bf32891fafe32f57c05 |
| CoreDevice install | 6174c5657abc8e4a5d2730031f48895dbafa54df832bdca4117f0622d95f1e1b |
| CoreDevice launch | 03934abe86856c8d88694bb3317760c4af2616583e77e1c590452e232fa1d3d3 |
| Matched native startup | 517d6031dd946e9ee02b5434cf9ec23bdaccfa46d3f7d14595bbded5ebee65df |
| Ratatan manifest before and after install | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Preparation receipt on Air | e9cdc5a453a247fcfa5d0b8e2f03097d421254971f8fc19414c4f576d0f8c44c |
| Terminal receipt on Air | 6850d603d85233db6d22b8110555755e2166042f0fdb7868ad18db815f167865 |
| Matched native terminal health | b92861eb6e676d23839c9ef3727762a865929026d9fadce77ffb709ce237391f |
| Parsed physical readback | da8b0123763d6ffcba88f42acadbf8034aeb460df11ec633bdd2489dfd80e8cd |
| JIT, arena and termination log | d9c9c3e4888ef1ab99e172f7e283c28be4c11435c9018730fc86e3d86d758ccd |
| Live Steam Library after waking | 9a002604c3851a2bf6f32f2510c5606925c118d27a4ac7250d8914db5117d93d |
| Library grid response to USB input | 9a54f7caece08a953d4998dd39b942318c207dd523ce45a7977c28059e28a46a |

A bounded CoreDevice follow-up retained PID `46333`, wave 2 and zero
Play submissions across nine matched observations through 369 seconds.
The final receipt showed an unreaped guest, ten forwarded pointer jobs
and zero input failures. This exceeds the interval in which the earlier
combined control trapped, for the observed Build 153 session only.
Private evidence summary SHA-256
`22d99166ef07b91d23948b47387cec915dc93ec2825b96527f122b0b23bbfb17`.

#### Build 154 — hold the Wine arena before starting Linux

An additional physical Build 153 frame shows the All Games grid populated
with title covers after the earlier loading placeholders. The old Linux
session was interactive. CoreDevice accepted an initial SIGTERM request,
but the exact old Lab owner remained present. Before installing Build 154,
scoped USB input selected Steam's own Exit Steam and confirmed the normal
exit for this upgrade. The retained wave 2 logged exit status zero with
ten reaped children and zero Play submissions. CoreDevice then ended only
the remaining Lab shell. This maintenance exit served the upgrade.

Build 154 adds one opt-in native 4 GiB address hold before launching
Linux. The hold uses the pinned Wine allocator's existing Mach mapping
permissions and its unchanged FEX registration and handover. The new
Wine code verifies exact range, protection, task ceiling, configured
arena cap and the known CoreAnimation range before it can register the
hold during ordinary Wine startup. The Steam64 profile remains excluded.
The original path still runs if the optional hold or adoption is refused.
The in-place build retains the same signed device identity, Linux archive,
owned executable, template and Steam resources. The shipped ARM64EC
`xtajit64.dll` bytes match Build 153.

The private build started from pinned Wine commit
`9129e9684daaeae70da9435e7c6060e59392634e`. Current Xcode 27.2 (`27B52`)
and the pinned build dependencies reproduced the original `virtual.o`
ARM64 text exactly. Only that member and the regenerated symbol index
differ in the rebuilt Wine archive. The app's startup hook is limited to
the isolated debug Lab's explicit retained frontend, owned fixture and
early arena arguments. This run does not test a packaged distribution or
change existing game/authentication components.

The exact Air acknowledged in-place install without changing the Ratatan
manifest. After launch, PID `46871` published `status=0 bytes=4294967296`
before Linux. The signed app and hold are verified on hardware. The
initial retained wave was still preparing when the hold was read back.

| Build 154 evidence | SHA-256 |
| --- | --- |
| Build 153 fully populated Library after Wine terminal | 566a2e4291c96ccd0d48796ae539f4293ee38e78a56251e774b3aeae4dadde90 |
| Build 153 orderly exit, matched terminal health | 885625242cbb533ac9984a83dccbaf114e4aa9028ef6a560c98004a497fadf70 |
| Early arena source patch | 1c3354eab98166d1a6b81bd190d1588768210d994be23ff192bf2094c703dda8 |
| Original and rebuilt stock Wine ARM64 text | 2f713666475be28ff8d0ad198173d553e78d7f2844bc63937f6c92291ddef321 |
| Patched Wine object | caff9ec3054e77d9ba7e44739c00de104db2d57f46c974950bd36c63857d4327 |
| Patched Wine archive | 8033ea3178116b934426675c896c32bdcbd50a026d869358e077920959904545 |
| Unchanged bundled `xtajit64.dll` | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Source and dependency preparation receipt | ba351953b22d34046cdc0df029736b6c147dfc21e56dca85893cf0210d70e925 |
| Unsigned package validation | f3d91f5fd02d8f54a149a3d538fbd1b0f9bf6259502154cf053fb045924cbfc0 |
| Strict signed package validation | 8a27ae55204d403906eb1f57df8d19d182b14e9a121e32011f497f000bd7624d |
| Signed Lab | 890be7e3166dc3ce4091cdde35c68be015575329ad96244871a8f3216a1a2980 |
| Signed JIT Helper | b7f181961d9b49cdf2d0f5b966a344ae35b6e4df317180bce79cdb7cec9b348d |
| CoreDevice install | 0ce97d0d5b141a54bc13e9ba6e5aee838f898a4adcbe2ea21897cfcdb86a7d0b |
| CoreDevice launch | 248eb802c77459ee4df1cd4c44064f210d20ea1ccc993d9e081a30fb5e71534b |
| Matched native startup | 5abd48c63e7fb6ae53b2444432b80f40138f5356b71c5fe085cdd74206052b01 |
| Native log with the early hold | 36b342a5b44c1bcc503140fbe38f41b41ad2f2790bdc0c1120d2eebaac1d1014 |

#### Build 154 outcome — separate the CEF fault from the Lab abort

The hold run reached retained wave 2 in `46871` and then returned to
iPadOS Home. No input was sent and Wine never started. The screen reader
stopped at its foreground guard. CoreDevice confirmed the matching Lab
process had exited and reported `EXC_CRASH` / `SIGABRT` for Build 154.
The full stack rules in a secondary abort from the diagnostic path.
`runtime_report_guest_fault` called `fault_mapping`, whose optional
`fault_symbol` read reopened a mapping identity. The reopen called
`fakefs_open` and `path_get_inode`. The last native line was SQLite code
7 (`SQLITE_NOMEM`) and `db_check_error` aborted the entire Lab. This
was before Wine could attempt to adopt the early hold.

The original guest fault was separate. A Steam webhelper subprocess
returned Linux `-ENOMEM` from the file backend for a `220493720`-byte
mapping. The next relevant fault record was a `steamwebhelper` `SIGABRT`.
The recorded App physical footprint was about 422 MiB, with about
2.39 GiB of memory headroom reported. These observations support investigating the file
backing and contiguous address layout. They do not identify the exact
failing internal allocator or prove all of the change came from the
4 GiB hold. This run rejects treating early reservation alone as an
admitted hybrid configuration.

A same-package Linux-only control omitted the early arena and Windows
fixture flags. It launched fresh PID `46962`, preserved the Ratatan
manifest and reached retained wave 2. No early arena marker appeared.
The next private Build 155 source candidate changes only LinuxRunner's
fault reporter. It keeps guest signal handling, cached mapped path,
file offset and raw fault metadata, and skips synchronous ELF file
reopen for mapping-identity descriptors. The normal file and database
operations still do their existing checks. Current Xcode reproduced the
stock LinuxRunner ARM64 text byte-for-byte and compiled the guard against
the same namespaced configuration. This targets containment of the
secondary abort. It does not supply the original CEF mapping or the
missing Steamworks bridge.

| Build 154 failure and recovery evidence | SHA-256 |
| --- | --- |
| Bounded early-hold frontend observer | b05a0d8b19b5c2d7ad90c228fac8e2a7c8173fba00da2fdabf5d6552d2202eeb |
| Exact Build 154 crash report | 9703e2d39c03df3993f4a58fbb25a4e077e6e4988b011db0838b6a279705891d |
| Native guest fault and SQLite terminal log | 1ad46bb25d5658e3c21b4dfc60fb6842462ac4bc610ca51db2709b2d5be0a8b1 |
| Linux-only restore startup | baa9bb7d482a0c25585ee7d822c6f65fca59f4a8556e8044408d4648b4678b2a |
| Linux-only restore wave observer | 733c28b9f35a8e3568bb80cbe1278d0fec0583d517071dfb150b56ee2a704821 |
| Original and rebuilt LinuxRunner ARM64 text | 53f62595a874d553233ed63923d87a70fdcf562a1b0152d92daf2d37668bf2e6 |
| Compiled LinuxRunner guard object | 0fbb3cf096cc404b5661e7ce7b55978d016e70b9316c6747ebbf95085cee9aea |

#### Build 155 — isolate fault reporting with the same early hold

Build 155 leaves the 4 GiB experiment and 128 MiB JIT request intact and
replaces only `kernel_calls.c.o` in the LinuxRunner archive. The
fault-report guard skips synchronous reopen for cached mapping identities.
The patch preserves the existing raw signal, path and file-offset
reports for offline symbolization. The package reuses the same rootfs
pin, all seven Linux resources, example executable, prefix and Air
signing profiles. The Linux-only Build 154 recovery reached the user's Big
Picture and responded to USB taps into Library and the Power menu. It
exited normally for the upgrade, with zero Play submissions.

The verified install initially presented an existing post-install Lab
process `47261` with the old app receipt still on disk. The normal
CoreDevice activation brought that same process forward and it published
`route=missing_retained_argument`, wave zero, zero guest entries and zero
Linux workers. The physical screen confirmed this was the no-runtime
screen. Only that inert Lab shell was retired. A qualified CLI launch
created PID `47308` and a matching Build 155 startup receipt. The Ratatan
installation manifest before and after remained byte-identical.

| Build 155 physical and code evidence | SHA-256 |
| --- | --- |
| Guard source patch | fe0447e62bdbf89bb37142d7689833ca45d1cf3c06bda08e3cc6b3a490a96cac |
| Guard object | 0fbb3cf096cc404b5661e7ce7b55978d016e70b9316c6747ebbf95085cee9aea |
| LinuxRunner archive with one changed object | 27b6531305b79089c478d8e9d070c604b81abb31a6b34bfa8123337db24af8c4 |
| Preparation receipt | 6effc449e15c242734444cd766b8a163cb1fa3d447ffa0f73cf0e9a2999a0fdc |
| Package validation | 72a73d0161693f38b6e5913cb79c309fc5ba4044370192d0cddcd7ab09c11226 |
| Strict signature validation | 1acea338c845467996a6e603153f3090225375af497c616aedfbe865e74f2afb |
| Signed Lab | a2490c9ebc034333030ec8cf5cb4fdee55b7def9b79fea5a583f97aea5cb769e |
| Signed JIT Helper | 410b5f517c5ff4d3d0454daee4df410597d62281613446740526e039a5ba17b7 |
| Old Build 154 ordinary restore's observed Library | 8fee63060dfb013827494b81c1ab851da519272642d6d1547d81c69828ec7d95 |
| CoreDevice install | e9741b245c7c0df7b855ecd19780ce58efefb97be114fd7bf8d478922cdcfd94 |
| No-runtime startup screen | 42bce7d8ce02b50b7a6868d718cb2abde67455c6e85d0eb92f30baaa3511ccf4 |
| Launch with requested arguments | 6bec8bd31e56594080dd8d48ce0c49bc03dc8ca26fe2990e88fe134e2afeff07 |
| Matched startup of PID 47308 | 2dd43a7b6ae7f7350efef03c1b7cbb4b54a1af71101ab0e5a0052c98e93bf485 |

Build 155 again held 4294967296 bytes before Linux. After the updater,
the same `220493720`-byte file mapping returned Linux `-ENOMEM`. Other
file mappings also failed, and `steamwebhelper` raised guest signals.
The fault reporter retained forty raw map lines with no SQLite terminal
error in the matched log. The native Lab remained alive and showed its
Steam-exited state. Its terminal receipt reports wave 2, phase 4, seven
reaped children and guest wait status 35072. This verifies containment of
the prior host abort under a repeated CEF failure. It does not establish
a working 4 GiB coexistence layout. The Linux result occurred in the file
backend and recorded native errno zero, so the precise failed allocator
within that path remains open. The optional Wine path test was never
selected in this hold run.

After the terminal readback the harness retired only that test shell.
The normal mode launched PID `47364` with the same signed package and
unchanged Ratatan installation manifest. No save conflict was presented
by these runs. The harness initiated no local or cloud save changes. A qualifying licensed
Ratatan launch still needs the Windows game-facing Steamworks factory,
user/pipe and callback boundary preserving its original Linux Steam Play.
The documented Valve API requires an active client for those interfaces.
[Valve Steamworks API overview](https://partner.steamgames.com/doc/sdk/api)

| Build 155 exact run and recovery evidence | SHA-256 |
| --- | --- |
| Wave 2 startup observer | 7e87463de8ea13cf968e65b57273f37c06d8f04675e39e1d92751273162ac26d |
| Repeated CEF failures and retained Lab log | ceaff19689f3efcddec0ae9b19fdccfe06b0afbd2ab46665dbdae773199f8125 |
| Filtered fault report with surviving Lab owner | 6ba1a1456baf821886cac0076f252a9aba9208e0f07a02988a05d686ef875987 |
| Terminal retained guest and surviving Lab | 2eadb4b4f170175536350afe73638c5a0b72a091ecd0de7dfacf42c7ee09fb1b |
| Ordinary restore startup | 1ff3bbb5efcc5397bea58c4c9fe7ed03f447b40bbb5e3aebd73c16793acf1dc4 |
| Ordinary restore's first native health receipt | 10b92cba9c66158f6af5d47a5c2f5b767da3a2670508aba5de3ce13176e638d3 |
| Physical Lab error state after the original guest fault | cf43e94b45da02dbc443303890552e7e41d01d8929c6e82ad3975e5a7f90ca8c |
| Ordinary restore and unchanged manifest readback | e5b0bfb13264eb9913486fe58b0132b9f396e4c0ee182b8724395fff2d23b179 |

#### Build 155 ordinary mode readback

PID `47364` reached Valve's genuine Big Picture homepage with the
saved Linux Steam login. USB input opened the visible Steam menu and
selected Library. The next verified scene showed the All Games,
Installed, Non-Steam and Soundtracks tabs on the Library grid. Some
covers were still loading. The matched health receipt had retained wave
2 live, four pointer jobs, zero input failures and zero Play submissions
at the first input readback. The live ordinary session was kept on the
Air. This is recovery from the experiment, with zero qualified licensed
Play/game/return cycles.

The next allocation discriminator is to distinguish the host-private
anonymous mapping for the segment that extends past EOF from the later
guest page-table installation. The existing `native_errno=0` backend
receipt identifies neither one. A larger generic file reserve would not
answer the question. The currently linked 16 MiB fallback admits only
bounded writable shared file-backed mappings, while the observed CEF
request was private and read-only. Repeat the early-hold experiment only
with a discriminator that can distinguish the failing allocation and
preserves the ordinary recovery. The supported interface for live Linux
Steam authorization into the Windows title remains a separate gate.

| Build 155 ordinary UI readback | SHA-256 |
| --- | --- |
| Linux-only wave observer | 33578f56333e93624c36a58f4ae2c2d8f6b82b30cea5e1ecdbabcce43c10be0f |
| Big Picture home with Ratatan in Recent Games | 1626d7cd84d58ad23ad967fe7cb179cab8bc568bfcde050b54308b2e8d95d398 |
| USB input response in the Steam menu | 39ae702f1c6f35a31070dd50cd7a8426ed7d0518e364c7d3670870b17ad859cf |
| USB selection of the real Library grid | 11c2717ff0fd2a776e8042290363c6b2b691d0155a9a7fe8852d028502eb686f |
| Same live Lab health with RFB input forwarded | 7787523b4f756f9cdb94a84616955531811073d0ccf3a00d40be05d8896330d6 |

#### Build 156 — localize private end-of-file mapping failure

Build 155 ordinary mode still identified native PID 47364 and retained
wave 2. The physical Installed Library displayed the Ratatan cover.
The matched receipt showed six forwarded pointer events, zero input
failures and zero Play submissions.

The exact linked LinuxRunner fs_real.c.o came from the generated
shared-file-reserve source over d1419782da2e299fe22f1ddb85c70ae3d1e276b1.
The prior failure reported file_backend with native errno zero. Build 156
adds failure-only receipts to realfs_mmap for private mappings extending
beyond end of file. private_eof_host_backing records the saved host mmap
errno. private_eof_guest_pte records a page-table installation failure
after native backing existed. The existing host mapping, backing
cleanup, error returns and LinuxRunner fault containment remain in use.

An ASan and UBSan host control exercised the exact function with distinct
injections at native backing and PTE installation. Each produced one
stage-specific receipt and preserved errno. The native failure never
called the page-table installer. The PTE failure ran backing cleanup.
The success control preserved file bytes, zero-filled tail and caller
ownership with no failure receipt. The stock ARM64 object reproduced the
linked text exactly. Build 156 replaces one LinuxRunner archive member
and retains all seven pinned app resources.

| Build 156 code and comparison evidence | SHA-256 |
| --- | --- |
| Build 155 physical Installed Library | 35ec3ab43723d26f9c1881af8ade6800a8e4c75c5f45eabd79406ab7ef6a5626 |
| Build 155 live health | a3c2c792214cb254166fec17df889e6a9b402995bdd400ef2ee8e622a7c9715a |
| Stock generated realfs source | 29a4ae0ee26ae5499de57ff64b4e6f2fea0d808928dcf9d54c42e5e96f1656d9 |
| Stage-specific receipt patch | 9ee62dbd9cb43b0b90f4f9a7a179dc6386d48b5f408f770291e99235f496f0d2 |
| ASan and UBSan host control executable | 2a829685f385124522874c1580e53a248c39da9cc8261aa7b69dc69a3a8ff061 |
| Stock linked and rebuilt ARM64 text | 4ca44e32aa833b9e24ce59bf694fa9af2658ad0f1e605378d572229e73f21b71 |
| New ARM64 realfs object | 99d34627952a0d71d431a5f316d0b2ffd9567061b7dd464eb86c2497e72bb26c |
| Single-object LinuxRunner archive | 823f5dfe5514627a906e629115d2da986d3aeb734c1e5fc18f7a7c1ec019fb8c |
| Preparation receipt | 26fdd472cc9782a0b4b3ac13df507a11f63f470375687b4d08017c845a29e132 |
| Package validation | 328dee2fc5cf95fec7eaa2c0ac7385d5e577aa837fcccaa4205a0011d2469ec5 |

The Lab and helper passed exact-profile matching and deep-strict
verification. Both linked ARM64 text hashes matched across signing.
Build 155 exited through the physical Steam menu with guest wait
status zero and ten reaped children. Only the terminal Lab shell
was retired. The in-place install kept the Ratatan manifest SHA-256
d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1.
CoreDevice and the native receipt matched Build 156 PID 47797.

| Exact Build 156 deployment evidence | SHA-256 |
| --- | --- |
| Strict CLI signature receipt | e5433cb3815455bea1e61a39ecc981c3c22c900fc693b0c5849f0d7e59f3d049 |
| Signed Lab executable | f5000629b4431e5cbd04be8f3d6dac50c5cadcec1acdffea79d7be17703a0b2b |
| Signed helper executable | 2275c883e3e6d7e050ab014dcb773693328cca8160f91e9df830e5c727117b8a |
| ARM64 text comparison | 2262587779d482b78c10e038015ddb375a7fd9a63a7c7960cdd2408f58517459 |
| Build 155 terminal health | 3c5a1c78ebfdfe93645d9a029be41176cb23d94acd033307d8581f4078b40c84 |
| CoreDevice install | bf3afaec9ef10daa5fa94ff35a10486eac4c89e7d4af8fc7058045143555ca83 |
| CoreDevice launch | ea4244ef0cbeb14e4678ce76c546515598ec7230f4d707472ed6c8238a119d21 |
| Native startup | 94705a825b82de3ac27f11dae3fed1c22d5d78b6898260ee0bc45f3d41157f5e |

The hold run again reserved 4294967296 bytes before Linux and reached wave 2.
The physical screen showed Steam had exited unexpectedly while the Lab
remained present. Its matched health showed six reaped children and
guest wait status 35072. Across the exact terminal log, both new
receipts, the original file_backend ENOMEM records and SQLite terminal
errors had zero matches. The CEF network-service guest (tid 200) recorded
wait status 9 about 5 ms after exec. The Steam guest (tid 117) then
recorded status 9 one millisecond later. The app remained alive. This
run therefore did not reproduce the earlier CEF mapping failure and
does not identify which stage failed in Builds 154 and 155.

The LinuxRunner interrupt handler has an INT_OOM path that terminates the
affected guest process group with SIGKILL on translated-data allocation
failure. A wait status of 9 alone cannot identify that path or its
allocator. The next candidate adds a bounded numeric receipt at that
handler, preserving the termination behavior. Its patched ARM64 object
compiled against the reproduced Build 156 fault-reporter object. The
initial compile used an unavailable macro. The corrected source uses
the same cpu->pc field as the existing ARM64 diagnostics.

After the confirmed terminal receipt, the test shell was retired and
ordinary mode launched PID 47859. The candidate's own install and restore
both read back the unchanged Ratatan manifest. No Play was submitted
and no save conflict occurred.

| Build 156 negative result and ordinary recovery | SHA-256 |
| --- | --- |
| Wave 2 observer | 16d220b1b005ed9e06edb5e6447c0a6a629ac9dba092a30ab52b40cf4f823285 |
| Native terminal log with ordered guest exits | f50cb4596579edc4f5c21711a39e4948fc9e4d6988796e2cbeef820ab2ba0ac3 |
| Filtered comparison with zero matching mapping errors | 97829c908973f2a726035c0d3c8462a87c30ad5aed89bf4ec855a28b38afe822 |
| Observed terminal wave and surviving Lab health | f3a2de439bed818cfa0dab94ef80135bc1b9bee06050e86c788098a5c7a0f0a3 |
| Next translated-data allocation receipt patch | ce4865bc4d31b863194ece0c5c3ea78ca3c868b7b9246b038e4c47d1484889ba |
| Next compiled ARM64 receipt object | f02fbf01105beba06856005e5f6710140e698c2188fa5f1fbd0ffb64f8f0a002 |
| Ordinary restored startup | 0358f60c51f1fdc72fcec2ec8cc7c37f7b4db00d33b522b61330edb89ce4eb90 |

#### Build 156 ordinary restore and isolated next candidate

The ordinary PID 47859 returned to the saved Linux Steam Big Picture
account. Physical USB input opened the main menu and selected Library.
The Installed grid showed Ratatan with its cover. The matched native
receipt had retained wave 2, four pointer inputs and zero failed
inputs or Play submissions. This accounts for the restored session
after the experiment. Licensed Ratatan gameplay and normal return
remain zero of two.

Build 157 changes only the namespaced LinuxRunner kernel_calls.c.o
member to log the numeric INT_OOM receipt before the existing guest
termination. It retains both Build 156 private EOF stage receipts, the
original guest signal semantics, and the same app resources. This
candidate does not change the installed session. The quoted Build 156
guest wait status proves the exit and cannot establish its sender or
allocation cause. The Windows game-facing Steamworks interface to the
original Linux Play remains unsupported by the tested Madeira runtime.

| Live recovery and Build 157 preparation | SHA-256 |
| --- | --- |
| Ordinary wave observer | 2f6071d1d3b81eb37c669b8cb5a2d692a67d4848811626e2410ef57c747330ed |
| Build 156 retained terminal error screen | dc20859e9cf30dd0cc68c4ff5a73322812ad8bc8f3afb0a866c8b70e62589872 |
| Ordinary physical Big Picture home | 14fab67aaf35b995817653582e3cddbf3e0733b5116106139c566edc0caab010 |
| Physical USB menu response | 6fa68c2ade6835d349cc1f17eaff773629c795ca64d8e6eaffde7f5509f813ee |
| Physical Installed Library and Ratatan cover | 6e3639db878559b1a64dd98d58d5ef4cb742bb98521b21298e03c27517e893af |
| Live ordinary health with forwarded USB input | 734b9b974b663c8903afa23b9e09a2366afaa51fdfb69e939641567efc32f236 |
| Build 157 preparation | 6a81e828cc86cf2c06872ce009f6420fc7d178637eb8194579f6b81255033cdc |
| Build 157 LinuxRunner archive | 177d912fc0ce18aa5e0a31d27f740dbfa814f2c61024f83e083926959745ff68 |
| Build 157 package validation | 0daf0cc56a5f19e81caf1bc09fa1d5027b6243bed9b1420f1f627095bb61cdde |

Build 157 signing was pending at the last checked process sample. The
matching Lab and helper profiles and signing identity were confirmed.
The single signer's main thread was in Security resource hashing and
blocked in the kernel read call against its private copy on easystore.
This sample does not give the underlying storage failure or a completed
signature. No new device installation was attempted. Private filtered
process sample SHA-256 is
beaeadeb55d37261004343ad16aec15b29e889b4efaf7e5d735a4f4acc14e3d2.

The existing signing process later completed successfully. Its independent
deep-strict check passed, and both linked ARM64 text hashes matched
across signing. This is an eligible diagnostic package. The installed
Build 156 ordinary session remained in use, so Build 157 has no device
receipt. Its next test can distinguish an observed INT_OOM termination
from another status 9 exit if the failure reproduces.

| Build 157 signing evidence | SHA-256 |
| --- | --- |
| Strict CLI signature receipt | 082817d13c2e2ba68923960eec7dfd35dcc30af2652018f352d66d586985cb1e |
| Signed Lab executable | 112232dfc8fc7ceaa2b2455887e08e64c80be4ae859ba073746dfd63276a6725 |
| Signed helper executable | fcf4b43fc85e108346a79a01c4e1bb02e937e0d17b5734bef668ba886554b82a |
| Linked ARM64 text comparison | 38a6f0bb658eb5dffd7fd0458c2f6ed9fc67323d40b57c7eaf14bfde3fdeda55 |

#### Build 156 idle black frame and Build 157's first install timeout on Air

The same ordinary Build 156 PID 47859 was still on retained wave 2 in
phase 2, with zero Play submissions. The physical foreground showed
rotating Steam Away artwork. One HID tap advanced the pointer count
from four to six without input errors and left a black Steam surface.
A subsequent frame remained black. Native Lab controls were visible.

The scoped USB observer's first two attempts ended before returning a
frame. One MCP request timed out and one reply still showed device
preparation. A longer bounded readiness window reached the unlocked
selected Air and native screen service. A later run also observed an
MCP status request before the daemon socket existed. The revised local
observer waits for a real Unix socket before starting MCP and keeps
the existing foreground Lab gate. The USB device remained paired.

One display-only refresh reached the current X11 observer and advanced
the RFB started and decoded counters by one. The current startup,
health and native refresh matched the single guest sample. X11 sampled
64 of 64 center points near black. The decoded RFB sample also reported
64 of 64 near black, both before and after the refresh. The physical
frame stayed black. This locates the sampled black content at or before
the guest X11 surface. The refresh did not establish why Steam's window
became black, and the one menu notification produced no forwarded key
in the bounded health samples. The native append log was already capped.

The first Build 157 admission matched the signed unchanged app and
helper to the prior profiles. The obsolete Build 156 session showed
no Play, cloud, content, or input activity across the idle checks.
Its process exited following the scoped OS termination request. A
normal Steam GUI exit was not observed in this case. CoreDevice's
install command timed out after 180 seconds and was terminal. The
result contained no signing, trust, or validation refusal and did not
identify the timed-out stage. The subsequent wired query still showed
Build 156 and the byte-identical Ratatan manifest. A fresh native
start bound its new PID 48286 to wave 0 with zero Linux guest entries,
no Play and no retained launch argument. The physical foreground
status then showed SpringBoard. No input was sent in that state.

Worktree head `8e452dd90d6bd4f46ef4f74c2754719635bf9bdb`, Build 157
packaging source `5d346dd67e4604501d9674a444c265577c585a3f`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1` and Wine
`9129e9684daaeae70da9435e7c6060e59392634e`. The source artifact, signed
bundle and dependency hashes are recorded above. No game ran and no
save conflict occurred in this observation.

| Bound Build 156 observations and first Build 157 admission | SHA-256 |
| --- | --- |
| Physical Steam Away artwork | 2bfcdaae9c4445b50505382a10e0cdc83b0a3436a009aba74f2eeb3c4d042082 |
| Matching black frames after USB touch | 6e8b9cbabff23a45382d561feb583e1657b84650040e68ff38f27182c662848e |
| Physical black frame after full refresh | a7d8a4c4b980295c886604c9bcb9802a2f8bc1820bec8cec649bcf01ac27c8b1 |
| Matching decoded RFB refresh | aa25fa8a4f0df7975466627bd4c6afab749a9598d18aa2809d6e90dcf60ceee6 |
| One paired X11 sample | 01020379be8d73f1cb5ca705c4a618cee81dcda10b1239bf5517134e5537e33b |
| Paired analysis | c77142a81a51cb7dfed7d751fd97e2e6d51d646cf9eb9c7811fe81b51757562c |
| Last health after fixed menu event | 17b6709c089c901ff7fd1df920c83567ad8e4db52b14bf8a8585b785343c1d03 |
| Black screen at admission | b915b3475addd8bc8fafd1329e6e66091d5842f463cf5dc49d14704cb8b3267c |
| Idle and manifest admission | 99dbdbbfe30dadbdabe29725ba023568006f67c23a0eb24ccd076ab980e83648 |
| Last matched Build 156 idle health | ad26cbf4427164f061f25ef252909a7d563a8076915c45000106705ea9e8ec81 |
| CoreDevice first install timeout | 31a39e05c74bbd2017df11afdb92a3b15971f0e28f14bd6df8ad708df1c8ea71 |
| Post-timeout unchanged Ratatan manifest | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Post-timeout idle native startup | c1a9c541a481e8437de63bea208161b80f808775dcbec1f5484056fb7ae9056b |
| Post-timeout wave-zero health | 765bd2b589fb1bb17649476b414136ff0037dbe6d3c1a43efd68c0fe7fa940e9 |
| SpringBoard foreground status | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |

#### Build 157 on Air: two translation OOM exits, native private backing failures

The one traced retry admitted only the new zero-guest Build 156 Lab
owner on the Air with SpringBoard in front. CoreDevice reported a
successful Build 157 install in 249.226 seconds with a 420-second
bound. The first attempt's 180-second bound was shorter than this
observed successful install. The verbose trace showed the tunnel
acquired and then eventual success. A bounded sample of the awaiting
CLI showed the Swift async main run loop waiting on a Mach port.
The trace and sample do not localize the time within transfer,
verification or device-side install coordination. The Ratatan
manifest remained byte-identical after the in-place upgrade. The
signed Lab/helper and package hashes are unchanged from the previous
section's artifact receipt.

The single early-arena invocation started Build 157 PID 48461. The
native log recorded the 4,294,967,296-byte hold and wave 2. After
network service tid 201 committed exec, six private EOF host backing
calls failed with native errno 12. The first failure was for a host
mapping of 220,495,872 bytes backing the 220,493,720-byte guest file
request. The other five were 17,309,696-byte host requests. Each
failure matched a file backend Linux ENOMEM. There were zero guest-PTE
private EOF failures and zero SQLite terminal errors. This run
therefore localizes the reproduced mmap failure to the anonymous host
backing allocation, before guest PTE installation. It does not
identify the host allocation limit or establish that any particular
address-space measurement applies to a different build.

The new receipt recorded `INT_OOM` for guest group 157 and for thread
199 in Steam guest group 118. Both group leaders subsequently
recorded status 9. This identifies LinuxRunner's allocation failure
termination path for those two groups on Build 157. It does not
prove that the `mmap` failures caused both translation failures or
that Build 156's status 9 had the same source. The exact generated
translator has separate exits for per-thread frame allocation and
block compilation failure and a distinct single-step allocator path.
The current receipt is at the common handler. The existing 16 MiB
shared-file reserve is scoped to writable shared file mappings and
cannot serve these 17–220 MB private EOF requests.

The physical display stayed black with the diagnostic Wine test
button visible. The native Lab retained state remained wave 2,
phase 2 with two guest entries and zero Linux workers after the
observed child exits. There was no top-level guest wait status yet.
No Play, Wine path test or cloud conflict was submitted. The idle
failed diagnostic shell was ended and the same installed Build 157
was launched once with ordinary Linux arguments, PID 48547. The
ordinary launch and unchanged Ratatan manifest were independently
read back. The early 4 GiB hold has no evidence of viable coexistence
and is not an acceptance candidate. The ordinary Linux path and the
existing authorized Linux session remain the route to verify while
the supported Windows Steamworks client boundary is addressed.

| Build 157 retry, failed diagnostic, and ordinary start | SHA-256 |
| --- | --- |
| Scoped retry admission | 088cd076fc2db529db6f2b3346dbd5f07985e1347888bb67d777f0a6b663c10c |
| Waiting CoreDevice command host sample | 7cdc70c99a296da87af1cf65f8f36d342c7e1fd93662f5f110acb9e570900ee3 |
| CoreDevice successful install | 4b25e2c78507a5b652b2ea1ee75c11eb0972c99bc9a594c1362db982faa271ad |
| CoreDevice verbose install trace | 62039f257c514d819e85035a25700d60ac315973e4a3c86128032dee3d86a5d2 |
| Diagnostic launch startup | dc243b22e3418f14c42176da12a026d224aab89f5f61f5c835495e7174d3d859 |
| Diagnostic wave observer | 4d6e0c40f632a827f9ae5fcdeb68f96ef5b4efb872f75e15b27e4bf0731d23e1 |
| Native log with OOM and backing events | 2e9cf217c6c7e27a48c755cfffc5c48063f15507cb864afe72ef706a19e57883 |
| Bound stage counts | e3e7f1a01a28a216da36869da9e0f876e778e6141c2e261fe221097386525479 |
| Physical black Build 157 diagnostic screen | e2aab7b9b38c06c2bb5cbdeb2530eb3adabfc262964b146a351b4362f98ed6b2 |
| Post-OOM retained health with no Play | 00b622f4f5a5b274dd8757b0897c5f1f130673ae0238ee21ce6b4de7d045ccb2 |
| Ordinary restore receipt | d34348e63a0e8fb7305898c76c40cf2ce0010f53898618f109a2c88a5f4acfb7 |
| Ordinary native startup | 9e59968c41286b4c3b61e3c8bca6fbc083c4513919796c197867b1d463b57837 |

The ordinary Build 157 start reached wave 2 and returned to genuine
Linux Steam with the existing saved account. Two physical HID touches
opened Big Picture's menu and selected Library. The settled Installed
view rendered the Ratatan cover. The matched live receipt recorded
four pointer jobs and zero failed jobs or Play submissions. The native
log had not hit its cap and contained zero early-hold markers, zero
translation OOM markers, and zero host/private EOF or guest-PTE stage
markers during this interval. Same signed bits with ordinary launch
therefore produced a usable client over the observed window. It does
not establish stable long-term sleep/wake, gameplay or return after
Wine. The session was left running with the Installed Library visible.
Licensed gameplay and same-account normal return remain zero of two.

| Ordinary Build 157 physical recovery | SHA-256 |
| --- | --- |
| USB observer with bounded socket and readiness gates | a6db5f751b32eead3e915321b3d1d012a5fefca6ed5db30b12b1b6dc254b8d89 |
| Ordinary wave observer | 23a3adc42b0f4e1bfd85dace566894849afeaf41a37ed51baaccdde6a85a13fd |
| Physical Big Picture menu response | c86fc412f297819bd3209bc83491287dfdeff559eb38a2aa82ffc37814093e82 |
| Physical settled Installed Library | 3ea34558e0ac3015a5fd1984538cbed76e9a8518aca27e2f3c8d103e2dc3803e |
| Live post-touch ordinary health | 9d6ab1e68114dbc6c26810250f896519925dd823e1801d259be4cfa4485d611b |
| Uncapped ordinary native log | cb2a8d467c6acf203a006b14929f8f4921ad65dfa410b1dbd2f2904b1fd57556 |

#### The stock 2 GiB Wine fallback and Mach's split reservation entries

The selected wired Air still had the ordinary Build 157 owner PID
48547 on retained wave 2, phase 2. A first USB pull for the exact
health filename failed and the subsequent read-only recheck recovered
the matching file. Startup SHA-256 was
`9e59968c41286b4c3b61e3c8bca6fbc083c4513919796c197867b1d463b57837`. The
current health sequence 74 had four pointer jobs, no failed input and
zero Play. No UI input or installation accompanied this readback.
Another CoreDevice process explicitly targeted a different device and
was left to its owner.

The 4 GiB early hold now has a direct physical negative control in
Build 157. Pinned Wine's allocator already lists a bounded 2 GiB
fallback. That makes the smaller early hold a discriminating option
for Linux coexistence on this hardware. It gives no account approval
or evidence that Wine or Ratatan can use the interval. Valve's
Windows client adapter initializes a Wine Unix call table, and its
Unix side loads the platform Steam client and handles callback
conversion. The existing Linux Steam account path and proprietary
Steamworks game boundary remain required in this experiment.
[Valve Wine-side adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/steamclient_main.c)
[Valve Unix-side adapter](https://raw.githubusercontent.com/ValveSoftware/Proton/proton_11.0/lsteamclient/unixlib.cpp)

An initial two-literal size change reproduced the stock Wine object's
ARM64 text before producing a private replacement object. The exact
allocation and adoption functions were exercised as host code. The
initial fixture lacked the system mapping header and treated an
existing signed/unsigned warning as fatal. After correcting the
fixture, both the sanitized and plain controls reserved successfully
and rejected their own region at the old exact-size check. The plain
Mach query returned the exact start and a 128 MiB first `PROT_NONE`
entry, against the requested 2 GiB. The measurement reflects the macOS host. The unsigned Build 158 packaging was stopped
with a scoped interrupt and termination after the host rejection. Its
terminal build result was -15. No signed or installed Build 158 exists.

Build 159 tags the early Mach mapping and checks the entire held
interval in a bounded region walk before Wine can register it. Each
entry must start exactly where the previous entry ended and match the
app-specific tag, protection, maximum protection and inheritance.
Unknown, external, incomplete, overlong or unexpectedly protected
mappings are not adopted or deallocated by the failed check. Wine's
existing capacity cap, task ceiling, LayerKit overlap, Steam64/CEF64
layout exclusions and FEX-owned registration all remain in the
admission path. Build 159 reuses the pinned FEX binary. The option remains
limited to the isolated Lab's explicit owned control.

The macOS fixture used real Mach mapping and enumeration with mocked
registration and publication, and passed twelve sanitizer-backed
checks. It refused wrong caps, the excluded Windows Steam layouts,
probe mode, repeat allocation, overlap, registration refusal, gaps,
changed protections, and a differently tagged region. Accepted bytes
were exactly 2,147,483,648. The first packaging script trial refused
its own accidentally substituted mount UUID before writing a build.
The actual UUID was reverified and the literal corrected. The build
then reproduced the exact original Build 157 Wine object text and
replaced only `virtual.o`. The Linux archive stayed byte identical.

Source base `5d346dd67e4604501d9674a444c265577c585a3f` over experiment
head `8e452dd90d6bd4f46ef4f74c2754719635bf9bdb`. LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`, Wine
`9129e9684daaeae70da9435e7c6060e59392634e`, FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf`, Xcode 27.2 (27B52).
There was no save conflict and zero qualifying licensed cycles during
these controls.

| Scope and artifact | SHA-256 |
| --- | --- |
| Current Build 157 no-Play health | 4d130188211d5cd9fad6beec5ae6e8d5aeb4ba73df5b7c320d7414abf9c9ff40 |
| Initial size-only patch | bdd3fb04e9d80fccc56aacc7709751ab42e51303b8edf2d4837cc24ad942d2de |
| Plain host refusal after the 128 MiB first entry | 531e2ffd342e9cc220048c040e5913cf268c1f190bab4fbad23933e9b91ab2d8 |
| Superseded host package terminal result | 8d0abb5e69ee1f5086dbbd8eb69b07ed78478a2931af454fc9d7c22563ac569b |
| Tagged 2 GiB Build 159 source patch | 54b0deee0d6aa7ca8384e9472b8aeee3bd5941ee1356426ba5ed9ab5a3b29c96 |
| Host sanitizer test source | 13ab832134ebd67de0cc5a8f2fbd9924e3f04775fc541fe5135ecfd3b0f39d68 |
| Host sanitizer result | 0b3f4aa833416ef3f60b25b0fcc56fde92ec9c4b90a7a2d84f3def0ccd7bcbdf |
| Reproduced Build 157 Wine object ARM64 text | 98b6a3b9260fe656fb34707291b2452c9ce5d153722eaa3b13fa25ff82e96494 |
| Build 159 Wine object | 84a81e9323c3cb66db65873d5ea5797855399c6b50621eb81ac6b3edacc4389e |
| Build 159 Wine archive | f575d86c35019d6a98b76a151c973b73a637339df23959cdbb4a6bdf6ade0322 |
| Retained Linux archive | 177d912fc0ce18aa5e0a31d27f740dbfa814f2c61024f83e083926959745ff68 |
| Build 159 preparation | 5260f0fe2929dcb3a37e454b5ac385b655e3578b348f941fc059180789e0fd49 |

The private Build 159 Xcode package completed successfully. The first
verification invocation supplied the hybrid build receipt where the
verifier requires the original rootfs preparation evidence. The
corrected invocation verified the prior record by its pinned SHA-256,
then checked the actual final bundle using that record. This retained
all seven Linux resources and the FEX module, prefix template and owned
PE byte for byte. The existing signed Air app and helper profiles and
signing leaf passed preflight. The single CLI signer entered its
resource hash stage. A bounded sample was in a file read under
Security's resource builder. The unsigned Lab input read successfully
with SHA-256 `d030d100c5b8eea01d63dc7da83a173746e1b760c8710feeb44e8b479a4f463b`.
This sample identifies a wait stage, without explaining its duration.
During signing a fresh physical frame showed Build 157's existing
Steam idle artwork. No input was sent. The candidate remains untested
on Air until strict signing verification and fresh device admission.

| Build 159 packaging and signing observation | SHA-256 |
| --- | --- |
| Successful private iOS build result | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Final unsigned package verification | 85ee2a4be1a1dbd6958752cb3d6a6864b9de077c9111bf2cabb17a09270d1caa |
| Input rootfs/build evidence | 3fd53abbaa8f9a077afef3588825d3b7075b7cb0ff5c3f55eaf0111d5df85d6a |
| Unchanged FEX `xtajit64.dll` | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Unchanged Wine prefix template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Unchanged owned Windows PE | 355b09fa86b6cd68af8e45e4eab280e3a6ad6adbefa88b204d426e49e73e2052 |
| Pending signer host stack sample | d76bd4c85a168421072766a67ce9af46d30870a7b6ab8429c1a35eccf1ea9e02 |
| Build 157 current physical idle frame | 3ceb3781498998bda63291a498dfb6ead80c4fb3ba2a1b922f99888ced7b579f |

The first signature wrapper reached its 900-second deadline in the
resource hash pass. The matching wrapper and `codesign` PIDs were
absent at the following process check. Its partial copy contained no
main CodeResources and no verified signature receipt. Private signing
log SHA-256 is `006aa7b88f8393823f92cc024842fb5c430d621b785d4ebc4c51b2baa00a5a95`. The unsigned Xcode package was retained and
held byte-for-byte by the preceding validation. One sequential retry
uses the prior matching profiles with a separate ordinary-file copy
and a longer bounded signing window. The timeout copy remains private.
No install or Play was sent while waiting for the retry's actual receipt.

The second signing attempt materialized the private payload with a
normal recursive copy on easystore. The original app and expired
clone were retained. The new copy passed strict signature checks with
the existing exact Air profiles and leaf. Both ARM64 linked text
hashes matched across signing. This resolves the signing gate for the
candidate. The relative completion times do not establish an APFS
fault in the earlier clone. A fresh USB frame showed the same Build
157 Lab in the idle Steam artwork, with no input sent during capture.

| Bound signature and new device admission frame | SHA-256 |
| --- | --- |
| Build 159 exact-profile signature receipt | cf1fa29c2ed6ef77926f30652c1ac6b3145e6c663d3d582100e72490eaf02a30 |
| Build 159 signed Lab executable | 7b55853026547e3ca6f4dc61840a7a7df5be04ed443e5281bc21e8615193acd5 |
| Build 159 signed JIT Helper executable | eeb9104cebbb8a086dfda5a5709149474cba7ed917b191a3a554f8aed344dd92 |
| ARM64 linked code comparison | c01176b5f212d628b7b89e4351adceae674f3ce1ffc68afdee898ae81be226a2 |
| Last physical Build 157 idle frame | 5f06f15c586fc51fbb06aaeedcb1cbbc7b66ab92e31b4e16b2f45d05689129cc |

Fresh readback of Build 157 showed the idle screensaver and four
unchanged pointer jobs. The exact owner and Steam activity metadata
were rechecked twice before the one SIGTERM of PID 48547. No manual
Steam exit occurred. The new signed Build 159 package installed in
place in 32.026 seconds through CoreDevice. The Ratatan manifest
remained byte-identical. CoreDevice and the native startup receipt
matched Build 159 PID 49207. The startup wave recorded a successful
2,147,483,648-byte hold before Linux. No adoption, Windows application
execution, user input or game launch is inferred from that hold.

| Build 159 initial physical evidence | SHA-256 |
| --- | --- |
| Old exact idle state and upgrade admission | 208faac05f1d9289b88750b13d30020d79c6188cc960af34edc484a7458216b2 |
| CoreDevice in-place install | 34401212941beb1e8dc3b3ccd4d9bb50ceb4178240b244df6a75b39ed0993974 |
| CoreDevice launch | 39de54eb3ba9e03798bee984c23be76b0a0bc44ea4b4d33ddbe327749d55a61e |
| Fresh native startup | 9f280576b2bc992bad77d90e3f02248439b1421325bd40fe473a07a1f8ace53d |
| First on-Air health | 0bf87c3c8493e6c6c8a9217a998d4892bd84dff74a2eed6793e573ac16f0af72 |
| Native exact 2 GiB hold summary | a10b87b8b16973804021746fc720cfda55ae319d49e43d4a7ee0508a39c6717d |
| Unchanged Ratatan installation manifest | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

The 2 GiB run reached retained wave 2 after 200 seconds. A matching
early wave-two sample had no translation OOM or private EOF mapper
failure. The later physical frame showed Steam's unexpected-exit
message, and matched native health had phase 4, nine reaped children
and guest wait status `35072`. The uncapped terminal log recorded
12 anonymous host-backing failures, each 36,921,344 bytes with
native errno 12, and zero private EOF guest-PTE failures. Three
`GUEST_TRANSLATION_OOM` records covered guest groups 120 and 288;
both leaders recorded status 9. The branch therefore still fails
even at the stock 2 GiB fallback size on this Air. The consumer's
registration/adoption check was never reached. Minting a smaller
unvalidated hold would not establish a viable runtime path.

No Wine fixture, Ratatan Play, or save conflict occurred. After
matching the terminal frame and receipt, only the terminal diagnostic
Lab shell was retired. Ordinary Linux mode started under the same
installed Build 159 as PID 49303. The game manifest matched again.
Further work needs a different Linux/Wine lifetime strategy that
keeps the original authorized Steam context and a supported Windows
Steamworks dispatch to it. Do not repeat either measured failing
early hold as a qualifying device run.

| Build 159 coexistence result and ordinary restart | SHA-256 |
| --- | --- |
| Early-hold wave observer | 298ba9d87f576b9daa9c442888fcf21e8d240ff40289ecdca5e3895a702fc892 |
| Physical Steam unexpected-exit frame | ebaa63f707458d7b35b378fb34f6639b0e7a271f8ecdbc1327b8414c87477285 |
| Matching terminal Build 159 native log | 5b6007b6f71311f39b3f4efe95b19d1ba5bdbc2c9058f82052fd7f325cd624ab |
| Terminal allocator and lifecycle counts | dfca2d1841217721b73489ed06b233325ff573f32e1195a96fb0cda935269c21 |
| Terminal matched health before restore | 67d355e005b1bccbec01ac73e4c5612c0c4f187ac4a217e9ed2efe3241cd8d8f |
| Fresh ordinary mode receipt | 950462ba1f7f9d7180abbde9ce0db4ba56938f03fa9b408a6d4645a833d6f931 |
| Ordinary mode startup | 2acd12237bbef04ede63a29f9e2de2d60eadde8dd98e450f84f893afb6469762 |

Ordinary Build 159 PID 49303 reached wave 2 at 199 seconds. On the
physical Air, two USB touches opened the real Big Picture menu and
Installed Library. Ratatan rendered under the existing account without
a login prompt. This launch's uncapped log reported zero early holds,
zero translation OOM events and zero private EOF host or guest-PTE
failures at readback. The matched health showed four pointer jobs,
zero failed input and zero Play. The active Lab was left in this
Library. The full licensed gameplay and return count remains 0 of 2.

An independent read of the exact retained LinuxRunner source and the
signed Build 159 symbol table found the existing translated-code cache
pressure generation and idle, cap and pressure flush counters. The
source wraps invalidation in its normal run-slice and jetsam-lock
lifecycle and supports `ISH_CODE_CAP_MB` and `ISH_CODE_IDLE_FLUSH_S`.
This gives a concrete next discriminator for reducing measurable Linux
translation memory while keeping Steam alive. It gives no Wine address
interval yet. Measure both translation memory and usable contiguous
layout before attempting a late reserve, and keep the missing
Windows Steamworks dispatch separately gated on the original Play.
Neither knob was changed on Air in this run.

| Ordinary Build 159 recovery and scoped next source | SHA-256 |
| --- | --- |
| Ordinary frontend lifecycle observer | 155cc74a29492114d096d8469072bccde1e7f5c58135ec849eb85100a53999d1 |
| Physical Big Picture menu | f5cc58553b4e309e506bcdf811dfd398cafe219bf2cdf35f616bbf56eed90a6b |
| Physical Installed Library | e64c24849333d53f5d306be8a8b761ac746cb55d82e8f8c8b84ec5ec94aad62f |
| Matching live health after input | 700fe7d8c6564c03b3f2b0fdaed1b82c77ba3e73a0ba3470b6037ed2872c383e |
| Matching uncapped ordinary native log | c953e7901abbb6cc338277bf59deb69285ec9fa304cbdf990609f1eb7f44d9d5 |
| Exact translated-code memory policy source | 67e502f222b5839a886f97a25f9c9dea4d7fb0d2c2183a6dd9cc753a1fc9b79b |

#### Measure retained translation cache reclamation and the late native address probe

The prior run made concrete progress by installing Build 159 and
rejecting its 2 GiB early hold on Air. A fresh readback found the same
ordinary Build 159 PID 49303 at retained wave 2, phase 2, four
forwarded pointer jobs and zero Play. Its current uncapped log had zero
private EOF failures. The baseline retained 438 matched one-second
native/guest memory samples. A naturally occurring code-cap flush
coincided with 49,908,160 fewer translated bytes and 78,659,584 fewer
footprint bytes, while total virtual bytes rose by 6,307,840. These
traces give three distinct metrics and no causal or contiguous-range
measurement. The baseline scope is the exact original login and an
idle game attempt count.

Build 160 adds one opt-in button in the isolated ordinary retained
frontend. Admission requires the active same Lab, a ready viewer,
wave 2, a clean backend and zero recorded Play/capture. The control
reads task size and translated-block counters, attempts one transient
2 GiB aligned `PROT_NONE` placement using Wine's stock low hint and
immediately releases any successful placement. It requests one
cache-pressure generation using LinuxRunner's existing run-slice
invalidation, then samples again after four seconds only if the same
retained viewer remains ready. It writes a process-bound summary with
counts and status only. The probe leaves all Wine registration,
configured cap, LayerKit overlap and Steamworks admission independent.
A successful kernel probe can only establish that this temporary range
was obtained and released, including whether it landed inside the
requested band. A failed first release prevents the second probe.
[Apple Mach VM interface](https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/mach/mach_vm.defs)
[Apple task VM counters](https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/mach/task_info.h)

The standalone first iOS compile refused `mach_vm.h`, which the iPhoneOS
SDK excludes. The final code uses the SDK-declared `vm_map` and
`vm_deallocate` with a 64-bit address, the same length, alignment and
requested protections as the Wine fallback. Host ASan/UBSan checked
range boundaries and obtained and released two real 2 GiB mappings.
The host placement was outside the requested hint band and within
the task ceiling. The final Objective-C source compiled for iPhoneOS
ARM64. Its cache symbols exist in the signed Build 159 executable.
The private Build 160 input keeps the exact LinuxRunner and Wine
archives, FEX assets, rootfs and existing app profile policy.

| Cache admission inputs and controls | SHA-256 |
| --- | --- |
| Fresh Air 4 Build 159 health | 9e2f49b896dc6e95d0cb0a2d84674b898947af1e17b3c08635eb9872b3c661ac |
| Bounded uncapped native log from the same Air owner | e9c6268484780bc198a8d064923a89d3952c09fe1033e867301347829bf82bdb |
| Joined historical cache and memory observations | f57e0b60f4d28e42297139a02394569a7947d8fdfe66168ba6876d36147749a7 |
| Build 160 source patch | 2cfda09cb1b33fd68b683ae1871e956c0300c693ab71b24045d336b1b79b91b7 |
| iOS ARM64 controlled compile | a7a934d560949b0fd714c1da4c94a7e825281ff9534d5c4b88eb05a1a2c7ab19 |
| Sanitized host test source | 8c4b188930b02afdcc951cf018cf5151de317388570a7f2299d37ddb2b87afeb |
| Sanitized host mapping result | 4689b25aa5f13eab0387d4230e5397dd759ba9a84226986cac5ac188bffb18b1 |

#### Build 160 signing and scoped Air test

Xcode finished the Build 160 package with exit code zero. The Lab and
JIT Helper were signed on a disposable copy with the existing Air
profiles and signer. Deep-strict verification and the linked ARM64
text comparison passed. The package retained the exact Build 159 Wine
and LinuxRunner archives, Linux resources, prefix template and FEX DLL.

The first admission read stopped before termination because its script
required zero tracked native Linux workers at the screensaver. The
counter includes the Linux timer, profiling, TTY and forwarding classes.
A later matched receipt from the same Build 159 owner had zero workers.
The script now checks that the census is valid and unchanged across
both observations, alongside unchanged input, Play, frontend and
content/activity receipts. A fresh physical Steam Away frame caught
the idle rotation. Both new observations matched the old Lab PID and
startup hash. CoreDevice retired only that Lab PID.

| Build 160 signed package and preceding readback | SHA-256 |
| --- | --- |
| Preparation and dependency receipt | a6285f5e1de7bb8b732becc86c594da2dbca8b9e544b27ec51c0e5cd81f4f64d |
| LinuxRunner archive | 177d912fc0ce18aa5e0a31d27f740dbfa814f2c61024f83e083926959745ff68 |
| Wine archive | f575d86c35019d6a98b76a151c973b73a637339df23959cdbb4a6bdf6ade0322 |
| Unsigned package validation | 095206e7ab719d65e512d2591e72fe285e14c622d9d143debd7330860b6e9414 |
| Signed Build 160 Lab | a59e9a0bb56e13b6392f8c3915cbb3984ed217fce5561ce5c67e627c2100b578 |
| Signed Build 160 JIT Helper | e6069c186e413dd2ab03fa514ac97a8f468e4e5b318cd02eabfd29a4a84288ef |
| Strict signing receipt | db542a9e7a553c3c3f967bc540150ada1236258d234f081ca90bcdf1e32b8b45 |
| First physical health read, one tracked worker | 1c3cf2f97bdd748f43e08d87a94c748ebcec73d86be9be75dcc56cdd124e69f5 |
| Subsequent physical health, zero tracked workers | ccba45ed08bbbb8bbedc0570f25b5f931778b3919cf8fe443c1c6ca211034f82 |
| Exact idle Air admission | c6719fd356f72d106ca8892fb6c47c3840e5864ad1b144144344acc620945d58 |
| CoreDevice in-place installation | 130a54cc8424ffcc5bac0dd10432eac0fc1db765736d901e3a862d86e01c53fb |
| CoreDevice launch | 28a40422934984bae88467012076a0d7aac5a795c0533f522eaee0c74b6c8f85 |
| Ratatan appmanifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Exact Build 160 startup in PID 49832 | a05fbfcc365232554b4b2c52a455e40e9ad6c0e1ed32d42f4a3967c023b9794c |
| Fresh matching Build 160 startup health | a980c67320d23edaf81bb4de2282cb7fd764e78e7ef22b96d2b31190ed59de73 |

Wave 2 was recorded 198 seconds into the bounded observer. The
physical Big Picture Home rendered Ratatan and restored the existing
Steam login. Scoped USB touches opened the genuine Steam menu and
Installed Library. One touch on the native diagnostic obtained both
samples in the same process. The Installed Library still showed its
Ratatan tile afterward, and a new touch visibly switched to All Games.
Eight local pointer jobs and zero failed jobs matched the live wave.
The capture after the final Installed touch still showed All Games.
The evidence supports the visible Installed-to-All Games transition.

The matching receipt reports 4.139 seconds between samples and one
cache-pressure generation with seven guest cache flushes. Live
translated bytes fell from 169,292,296 to 34,049,296 and task footprint
fell from 1,991,006,320 to 1,677,875,312 bytes. Region count changed from
36,846 to 36,836 and the reported task ceiling stayed at 487,478,788,096
bytes. Both actual aligned `vm_map` calls returned `KERN_NO_SPACE`.
This rejects cache reclamation alone as sufficient for the attempted
late 2 GiB mapping in this live session. The return code can reflect
size limits, the kernel's effective range or the absence of a fitting
interval. The samples do not distinguish those causes. The next
control enumerates bounded top-level holes, reads `RLIMIT_AS`, and
compares a kernel-selected mapping with a non-overwriting fixed call
inside a measured candidate. Keep the existing Wine admission checks.
[Apple map search and size checks](https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/vm/vm_map.c)

No Play, Wine generation or cloud conflict occurred in this control.
A separate gate remains the original live Linux account's Windows-side
Steamworks factory and callbacks. Valve's adapter has distinct Linux
ELF and Darwin library loaders. The tested Madeira runtime has no
cross-runtime implementation of the required path. Full physical
Ratatan and return cycles are still 0 of 2.
[Valve Steam client adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp)

| Build 160 physical cache and input evidence | SHA-256 |
| --- | --- |
| Bounded frontend observer | 3180ec828f13c58ec4219428eb541daed1e27a15da3a58eba647b42005882221 |
| Physical Steam menu | c6b47556dd887a04fa31753aa3caf81ab48aaf8ef2634bebf60c083a078cc42b |
| Installed Library before measurement | 447a2ac6d149cc66dfd3c89030bf0bcd70f9348f66342b3a32f44c0c5440b0dc |
| Installed Library after measurement | f892cf2f4ff135f44678af09380f92b5c8d2225617cbad13c2de0d9e946af95f |
| All Games after the USB tab touch | 65229ec74a81003a73eb20f99b927215989ef8462ef55babb52581f98353bf46 |
| Matching cache receipt | f21181ad6212a9c81230f9f1aa40bebd99ad39a5bb08c596ec82af1675b34fe2 |
| Live health after interaction | 33601ca89c7be42003c520d3b42604dc557d4140000a382bdf35b20f1e46a3cb |
| Bound device result summary | a1624dfea544b2cb77b667b92cf2a48437c9e445b5244382f184f0ba33d496ad |

#### Distinguish visible address gaps from the kernel's selected range

Build 161 replaces the cache-pressure experiment with a bounded map
census in the retained Steam wave. The probe tallies aligned top-level
holes at or above Wine's 8 GiB hint and separately within its low
candidate band. It reads the task virtual size and host `RLIMIT_AS`.
The walk skips entire submaps, checks monotonic progress, and stops at
98,304 entries or its soft 1.5-second deadline. A visible hole can be
outside the kernel's effective range. The experiment tries the stock
size and placement hint first. On failure with a sufficient visible
hole, it tries one exact mapping without overwrite and immediately
releases any mapping it obtained. It rechecks the live, idle, same
frontend before either mapping and records only counts and statuses.
Wine registration, JIT, licensing and Steamworks dispatch remain
outside this test. Apple's published XNU separates the address range
search, allocation size checks and the explicit fixed-placement check.
[Apple map placement implementation](https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/vm/vm_map.c)

The first host compile exposed a missing constant for protections. The
maps now use Mach's declared `VM_PROT_NONE`. The sanitizer-backed host
fixture walked 5,181 entries and 14 submaps, released a real 2 GiB
kernel-selected range and a fixed range at the expected address, and
preserved a sentinel in a deliberately occupied range when the fixed
call was rejected. The same new Objective-C translation unit compiled
for ARM64 iPhoneOS. The three compile warnings came from existing
`UIScreen.mainScreen` uses in the base translation unit.

| Build 161 implementation and host evidence | SHA-256 |
| --- | --- |
| Address-layout patch against Build 160 | 7ac360156bb562c585ef7125aed1285d3a420e5d382d432e6242ade1d9c9f38a |
| Bounded map census and mapping control | aa1208b31ab36a722a2f6a0a9507718f8948ca412f39302938556d1afc13d3ba |
| Process-bound native observer | 73d5473f409aa04dd3ed3d065180598e21bd8b9c600aa0c54259d5db7f389bf3 |
| Host safety and real-map control source | 8d88783e4a2bb9d0f71fc0d0d25d8388044f9f33f4f9935b5d4870ec13678d67 |
| Sanitizer-backed host observation | b6404f2360328e0be5469e8d5ff505ef0ecdbf72a4fde25e2abb045e9dcbef76 |
| ARM64 iPhoneOS compile object | 365e7906f25a595d26ada23eb03ed735a97fb66dcc210e34d973b983c77409af |
| Build 161 preparation and pinned dependencies | 4235d119e86010da6b77eef083b1fc3bbbf3b52b585221af297078da1cb9d357 |
| Build 161 package validation | c689427ab025c4dfc9e5b585589951b8de5624f17cd152f7267ef60b55ac8f2d |
| Signed Build 161 Lab executable | 610d305acb9916eb819a46039599c6441c70e4939ba778ab24909d47bc7a581b |
| Signed Build 161 JIT Helper executable | 07f12ef8c7bc93cb98aeb5fb7a2087063414588394856c62d73154e4328f9a34 |
| ARM64 linked text comparison across signing | d64b2e31e9eb50eee0a8b65351a8fc7ee5c130307f77e210e7606e4ddbcfa4bc |
| Deep-strict signing on the exact Air profiles | d29fabf7fbfde028d2074199475c26b5455883b74893fdb38dfffb3b9ab8a622 |

The exact Lab and helper profiles passed deep-strict signing, and the
new ARM64 text matched its unsigned bundle in both components. A fresh
physical Big Picture Away frame and two matching readbacks showed the
finished Build 160 control idle with no new pointer input or Play. Only
Lab PID 49832 was retired. Build 161 installed in place and preserved
Ratatan's appmanifest. The new Lab PID 50147 matched CoreDevice and the
fresh startup and health receipts.

| Build 161 Air admission and startup | SHA-256 |
| --- | --- |
| Fresh idle Build 160 physical frame | c41fc822650c74d4763a59681cc22c8906254dc321bfb762f3efa6848407e31b |
| Matched idle admission | e5b408c67fce6d47bc022ef8eaed01b42ca0d29e4c92095ea20b337367533e46 |
| In-place CoreDevice install | 2a9e92e717989fc228fe33d9cac722f38749b561b604ac2434fc293874ea8087 |
| Ratatan appmanifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| CoreDevice launch | 98207435873745ef3ffe28f710627b2dc93af83eb3b51ab448c10d9b7386142b |
| Fresh native startup in PID 50147 | 65dfd0c4ff37eb7f10e55cdb30a1f0907426e04675672b69278b33c8d240d438 |
| Matching initial native health | df8303888e378d3303c84cb6ec39a5a94f40fc1c2a14281cf3047725f4fa0ab6 |

The bounded observer first recorded retained wave 2 at 237 seconds.
Physical wired input opened the genuine Big Picture menu and Installed
Library under the existing sign-in. One touch recorded the layout in
that library. The saved frame showed Ratatan and a subsequent wired
touch switched to All Games. The confirmed All Games frame came from
a fresh read after the first USB control window closed. The matching
health showed six pointer jobs, zero failed jobs and zero Play.

The complete census reported 34,481 top-level entries, including 12
submaps, and a largest aligned visible gap of 310,837,248 bytes
(296.4375 MiB). In the stock 8-to-63 GiB candidate band it found zero
visible gap bytes. The task ceiling was 487,478,788,096 bytes, and the
reported virtual size was 482,721,103,872 bytes. `RLIMIT_AS` was
unlimited. The kernel-selected aligned 2 GiB probe returned
`KERN_NO_SPACE`. There was no visible fitting gap for the fixed probe,
so it was skipped. This confirms that top-level fragmentation in the
measured, retained process obstructs this late arena request. The
census deliberately excludes submap interiors and says nothing about
which mappings could be changed. Prior Build 117 measurements already
showed restricted capacity before Linux. The next useful comparison is
layout ownership by Mach mapping tag and protection, using process-
bound samples before Linux and in the settled Steam wave. This can
separate preexisting platform reservations from app-owned backing.
Keep the current live Lab available while preparing that comparison.

There was no Play or cloud conflict. The Windows Steamworks boundary
still requires a real Windows consumer under the Linux session's
original Play. No licensed game start or return qualifies, 0 of 2.

| Build 161 physical layout and interaction | SHA-256 |
| --- | --- |
| Bounded frontend observer | e04705dafd82a846e411b203a3da4b957dbb65f990e5e06fcc5d28ddbdb5ba3a |
| Physical Steam menu | 251f41eb703ef3e9e6de32552db4898fea9d51aa5ea81e65ba5d9be7bb7c746c |
| Physical Ratatan Installed tile after measurement | a7eb7f50f743f4a46c68066fe78e98a34ea0b215a61bd159344b30205dda5987 |
| Physical All Games after measurement and actual tab touch | 01164d3cc0e6b93de3c56566f573fd65a52913bdafacdf500319a7b67ef2bdac |
| Process-bound address layout result | 87a13bdc25174aa16c322bc7613461667a5b98b2fa5f07f58f981fdde2887acc |
| Matching live health after touch | a6453310a1b5a21e20f89c07ca5be1ea0bbbc5fec64d1475281a1a828bee9f1d |
| Bound device result summary | 5a6a405d174bbd580bfa32949be5252871ea54ac293934bc23b0dabcedb47d36 |

A subsequent USB readback matched the same Build 161 owner, startup,
layout receipt and live guest. The earliest native log accounting
preceded scene connection. It recorded 475,534,655,488 virtual bytes
(442.88 GiB) in 96 regions, while footprint was 6,751,952 bytes.
The later measured Library had 482,721,103,872 virtual bytes and
34,481 top-level entries. The virtual byte delta was 7,186,448,384
(6.69 GiB). The accounting instruments differ for early automatic
region count and settled top-level census. The record establishes a
large preexisting address reservation and later growth without yet
attributing either to specific mappings. The scoped log contains
730 resource samples. The native log SHA-256 is
`47d16c76180f5877e118d8ce73c84d53018df1cab89602d10324fb08d4aa32bf`.
The bound comparison SHA-256 is
`e1a1ebea6a9d0f6b151c2e67289f60774506aa3eac82126bf9356dbbc0d1118c`.

#### Attribute startup and live address occupancy by mapping tag

Read-only checks of the same Build 161 signed App and its matching Air
profile found the public increased-memory-limit capability present in
both. The extended virtual addressing capability was absent from both.
This describes the authorized package. Platform eligibility for an
alternate capability was not tested.
[Apple extended virtual addressing](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.extended-virtual-addressing)
[Apple increased memory limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit)

Build 162 samples the current Mach task before constructing the Linux
frontend and again only when the native test button is tapped in its
idle, interactive retained Steam wave. Both stages are bound to the
same startup and do not map, unmap or touch any measured pages. They
count top-level mapped bytes by public Mach tag, current protection
and submap status. The receipt also tracks aggregate bytes in the
low, middle and upper bands, plus the largest upper gap. It records no
per-mapping addresses, contents or account details. A tag identifies a
kernel reporting category and may still require attribution to an app
allocation site. The host fixture passed clipping, tag-boundary and
counter checks and observed a real bounded census of 5,226 entries
across 19 submaps under AddressSanitizer and UndefinedBehaviorSanitizer.
The ARM64 iPhoneOS unit compiled with only the preexisting UIKit
screen warnings. A first launcher-generation assertion preceded any
build invocation. The generator input was corrected before staging.

| Build 162 source and controls | SHA-256 |
| --- | --- |
| Mapping ownership patch against Build 161 | c6741340a0ec11ff95af2103e9ac09343169707a7b18398931a8781915f69b11 |
| Host clipping and real census control | 8a17acc903c16c6278a52d42cfaa04232620b9a31423a1f71735e90cad806d0d |
| Sanitizer-backed host observation | 23e7e034e36ca5c97f175ae783975c9040954ca0a516153ed2d280bc19bb7d15 |
| ARM64 iPhoneOS controlled compile object | c2273968cea930ccd7cb0823425de78c214a6b4fd813ef32d6ecd61014d1413e |
| Build 162 preparation and dependency pins | b29cff82e65582ccf86bd72d4271f9c499567a1d6653eaa48731a12d0bb6ce80 |
| Unsigned Build 162 package validation | c145b54308a89df4618424621f62f2b11e9b18f58d093ec22cc877d58ff8fadf |
| Signed Build 162 Lab | de3f8713fa6f31c330ca54d7daaa622cd986804868133017bc7cbffd52d7d060 |
| Signed Build 162 JIT Helper | e25ec326c6f2daabc03e13a7590396c192f4fb925949c4fd88d309120e1319fb |
| ARM64 linked text before and after signing | 7be7c062ba978df8e77752480c4369fc055f2972a10174d28f6c1c1a610052e3 |
| Strict signing and exact prior-profile receipt | fe6060102d34296e8d59d8af4b3f652e5093540faf455e32290ac41ba1f96c20 |

The first device preflight read the real Ratatan manifest and stopped
before signaling the Lab. A private admission script had mistakenly
changed one digit of the expected hash during a build-number update.
The fetched manifest and the previous byte-identical install receipts
confirmed the original hash. The script was corrected at the source
and the full idle and profile admission was rerun.

Build 162 was installed in place after a fresh physical Away frame and
two unchanged Build 161 idle readbacks. Only the old experimental Lab
PID 50147 was retired. CoreDevice returned Build 162 PID 50553 with
matching native startup and health. Ratatan's manifest digest remained
byte-identical across the upgrade.

| Build 162 physical admission and launch | SHA-256 |
| --- | --- |
| Physical Build 161 idle frame | 7d6ac49f53d7e5624966a14ca7e7c942ba681dfefffef0bacb282466f619755c |
| Profile and idle admission receipt | 81de0e918cb4b81c4e18c9725ad98b5a023b940c12aa73e2ceef226ad47cc34d |
| Ratatan appmanifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| CoreDevice install | b5b3193893c835ec5a762fd433a358af2b485dfb7cdfc4a499e659e7ac4e236f |
| CoreDevice launch | ea5717959799b78df13aceef8bd18d3d252b6618e51c746f8bbac93d95283d42 |
| Fresh Build 162 startup at PID 50553 | 3d490a169405d3713b9fdccba56b966d4b991040926cd8efc3fa0a0a7b732f46 |
| Initial bound Build 162 health | a5529538e0ee56295d310d3ad01597a36dc3a0f69b4842e7724ac60f4e740402 |

The bounded observer first recorded wave 2 at 239 seconds. In the
existing signed-in session, wired input opened the real Big Picture
menu and All Games. One tap saved the paired mapping snapshots; a
subsequent tap changed the view to Installed with the Ratatan tile.
Both censuses completed in the same Lab. Six pointer jobs, zero failed
jobs, and zero recorded Play matched the continuing Steam wave.

The 64–448 GiB band was occupied by exactly 412,316,860,416 bytes in
both samples. A single 384 GiB no-access entry in the early sample
has Mach tag 31 (`VM_MEMORY_GUARD`). The total early tag-31 occupancy
was 413,390,602,240 bytes. Six tag-32 (`VM_MEMORY_SHARED_PMAP`)
submaps totaled 60,465,086,464 bytes in the early view. The 448–454
GiB interval began with all 6 GiB visibly free. With Steam's Library
running it had 6,093,324,288 bytes mapped, leaving 349,126,656 visible
free bytes in total and a largest gap of 279,756,800 bytes (266.797
MiB). Thus even a complete coalescing of the existing free fragments
within the upper interval would be insufficient for a live 2 GiB
arena. It would take at least 1,798,356,992 fewer mapped bytes in that
interval before contiguity, JIT aliases, registration or game headroom
could be considered.

The total growth was 7,250,575,360 bytes. Untagged mappings grew by
6,174,261,248 bytes across 35,693 additional entries. Mach small
malloc tag 2 grew by 901,775,360 bytes. The untagged class identifies
where to instrument and gives no allocation owner by itself. The
platform guard remains intact. The next discriminator is a bounded
allocation-site accounting pass in the pinned LinuxRunner host
backing paths. Compare live bytes for normal anonymous backing,
private-file fallback, shared/file mappings and CoW before changing
any allocator. Existing translated-code and Cow backing counters
cover smaller components and cannot account for the untagged growth.

The authentic Windows Steamworks boundary under the original Linux
Play remains open. No game or save conflict was triggered, and the
full licensed game plus return count remains 0 of 2. Build 162 was
left running on the physical Air.

| Build 162 physical result | SHA-256 |
| --- | --- |
| Bounded frontend observer | be8c648d63600c150bfbe545adee6b2f87681e794acb0f19f09ccf28513be082 |
| Physical Big Picture menu | 9ad7110f481dbec39d1fedf0b23a1610773adfa042e64f28390650056f6e8c67 |
| Genuine Library before measurement | 83afd576bc59fcf892fdfbbd806572e6ed83f51ca47849e3153780aef438d0ff |
| Physical indication that the report was saved | 59597d855e1ec72ba9eed437c6180984fec4703d5dddd0202fd125454f8411e8 |
| Physical Installed Library after touch, Ratatan visible | a277d78504bf4e3abb4ab373b34cca0c94d3094761cdd42fc0115c0677389eed |
| Matched pre-Linux and live Steam tag receipt | e7bd17e2b40bdd4ee9e525b80a494b1c96da5e76121080fe1908e9424bc3b170 |
| Matching live health after touch | c55cf789f0078758b2294cbb02847e9abc4e5cafdc0d513402a747df720e7c4f |
| Bound device result summary | 161cffa950bf6d75449d578807a8a4708b35599603d5320e9e8ece2dd0fc8d66 |

#### Attribute the live upper band to LinuxRunner host mapping call sites

The exact LinuxRunner archive used by Builds 160–162 has five members
that directly import host `mmap` and `munmap`. Build 163 redirects only
those references to app-owned diagnostics for the Linux memory, real
file, IPC, DRM and CoW objects. The five members retain their original
ARM64 instruction bytes and the other 75 object members are byte-
identical. Apple archive members add newline padding at the next
eight-byte boundary. The first strict byte comparison rejected that
padding; the rerun checks unchanged member bytes, exact changed object
payloads and archive padding separately. Wine, FEX, game files and
Linux payload resources retain their prior hashes.

The observer is enabled only in the isolated Build 163 Lab's explicit
control, before Linux starts. It forwards actual host system calls
with the original flags and preserves return values and `errno`.
Tracking is bounded to 98,304 intervals. It retains the origin of
known ranges across fixed replacement and separately counts unknown
fixed bytes and untracked successful releases. It records only aggregate
counts and live bytes by site. While enabled, tracking serializes the
observed native map calls to keep transitions consistent. It can change
scheduling, so a change in outcome alone cannot establish a fix.
The macOS control under AddressSanitizer and UndefinedBehaviorSanitizer
completed actual partial unmaps, explicit replacement of its own
mapping, error propagation and 4,096 concurrent mapping/unmapping
pairs. The iPhoneOS build linked the five attribution entry points and
the bounded receipt reader.

| Build 163 preparation and controls | SHA-256 |
| --- | --- |
| Mapping attribution patch | 22439830f7a130f4f09a672fe3ab3364e24e8f3a292ff730189436e762469ec2 |
| Final attribution source | ce08fb8e47eaaf16b1a00ae6ae4cd58ec84d5a7f469be571b658d4d4b71b0860 |
| Sanitizer-backed host result | bcd7f8ac149b9e55418da96878909b84181586bf6a3ee5ca58f173c473e9e5b1 |
| ARM64 archive verification with five call-site redirects | 448e4b78dfc729da11e16a45ff0a92b42f04a2710faac34092ba9da1131bf3b1 |
| Instrumented Linux archive | 3379b7f2dae4c0a039f9714398a47ef8b13260d6d3808f83228c569307dcfdfa |
| iPhoneOS preparation and exact pins | 280a1d975c58079411cf4205b106e47960bca14ff898fd7544662e79d12f3e71 |
| Linked signed-candidate inputs and resource validation | 0d3b5c4911c577bbf87f09d2d22bf72e94f99f5f97ae1cb0adb66d1aa8568212 |
| Signed Build 163 Lab executable | af379b4379191b594b50245746edb8d97644312a6647a51514289bad877bea03 |
| Signed Build 163 JIT Helper executable | 5d214956c602c00e8fb545ff0bdd7b01a4df1fff0370ab04d48f2ae9f3d984fb |
| ARM64 text comparison across signing | 9765326ffdc16f453f50996955503327e9ebb2903215e616db51e44300d27b9c |
| Air-profile signing receipt | 43e5b49789b05b2fc5ca44caaeff6429cc52801e6eac26a7e3a8f9348cc7df33 |

The fresh physical Away frame, exact installed owner, two unchanged
idle readbacks and signature matched before the Build 163 in-place
upgrade. Only the finished experimental Build 162 PID 50553 was
retired. The Ratatan appmanifest digest stayed byte-identical. The
new Build 163 started as PID 50947 with matching CoreDevice and native
startup and health receipts.

| Build 163 physical startup | SHA-256 |
| --- | --- |
| Fresh idle frame with the previous Lab | 99b61ed98247ce04ad7e19a1b6dc7f9cd39637fa1a5daa782380a4887a4d1a84 |
| Exact idle and profile admission | f86940d6f6e3c43ab3ab565107b1aed64a73e95ff6dc7b4b087e487955af3e9f |
| Ratatan manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| CoreDevice installation | 68c78dece652eb8c188bcd4b68e8ecd3ef5d5e3a04ea7a4f86b2c24fd4b0af44 |
| CoreDevice startup | c0c19b0c118ec1ba6cd77fb63361cda5f2ce723e692b813d0caf0013763f49ca |
| Matching native startup for Build 163 PID 50947 | 034cb9f4b954866a1f3b4e21563362fc5a51c28ab78cf17c2e018ef0fc236af6 |
| Matching initial health | 5da07d4d3914515d7afed6f75cf8470150b274419cba4abf31aad05004913e7c |

Build 163 reported retained wave 2 at 198 seconds. The original Steam
session restored the real Big Picture menu and Installed Ratatan tile
through two wired touches. One native touch wrote the paired receipt.
The next touch switched the live Library to All Games, whose grid was
still loading in the immediate frame. Matching health had six pointer
jobs, zero failed jobs and zero recorded Play.

Both top-level censuses and the backing interval accounting completed
and stayed valid. Before Linux all five counters were zero. In the
settled Library, the five paths accounted for 5,117,493,248 of
5,975,490,560 upper-band mapped bytes, about 85.6%. Successful unmaps
had zero untracked-release bytes, and fixed replacements had zero
uncovered bytes. The guest real-file path was largest at 3,216,326,656
upper bytes and 3,727,163,392 live bytes across all bands. Guest memory
accounted for 1,844,543,488 upper bytes and the CoW broker for
56,623,104. DRM and IPC counts were zero. The mapping count ledger had
34,731 live intervals. The largest upper hole was 342,278,144 bytes.
The untouched 384 GiB guard was still present. Even a packed 2 GiB
space in the upper band would require reducing mapped bytes by at
least 1,680,523,264 before accounting for further Wine and game
requirements.

The exact archive proves `fs_real.c.o` as the largest measured source,
including its native private-file EOF fallback. It does not yet split
direct file maps from anonymous backing or count duplicate backed
ranges. The next useful optimization candidate is deduplication of
eligible private read-only file-backed intervals. First measure the
eligible live overlap by real file identity, range and flags. Against
that result, prove that later `mprotect`, private writes, fork, file
identity changes, EOF, backing release and guest coherence preserve
Linux semantics. No component mappings or platform guards can be
released on the category result alone.

The licensed Windows Steamworks path and game/return remain open.
There was no Play, new game execution or cloud conflict. The active
Steam Lab was left running. Qualifying full cycles remain 0 of 2.

| Build 163 physical backing-site evidence | SHA-256 |
| --- | --- |
| Bounded frontend observer | 23233960ac405fd643517d6e3901b87f3e7af9198cfa9d39981355b85a06deb3 |
| Genuine Big Picture menu after wire touch | 5e095cae1dc1608ecad4ff4ea7fbeb97a52cf69da41db41720da169552846787 |
| Ratatan Installed Library before samples | 268e157bc61c062bde2348e97351d0d41c16561a667e6121e10c9436a1518cc5 |
| Physical indication that the backing report was saved | d1e41fa7811212b23758a29bf38aa3a41f240047b526be2215f47e2f333519e6 |
| Physical All Games selection after the sample | 7b77f1d1d01367f37576a77d8acea12aefa18038f28b89b866a5cdd73c5af37e |
| Paired backing-site receipt | a13b71dafd84f2c4236ff423bc323f1d49d4bf0ed53efdef41b08f6bb85a6c0f |
| Matching live health after touch | ebee13cdec2b1ca3aab95b9ce28033fc219aa756538cf44ccb47d0ccdb6f0062 |
| Physical result summary | 3b729fae335d136ac270bf30e74a038e814b2061462115bde7c502883d9e1b38 |

#### Bound the address-space value of equivalent private read-only file ranges

Build 164 extends the same five-site observer. It distinguishes the
real-file path's initial anonymous backing, direct private file maps
and direct shared maps. For a successful direct private mapping, only
an exact host-aligned, read-only regular-file interval within current
EOF can enter the comparison. Groups match device/inode metadata,
file size, write/change timestamps, offset and length. Partial release
and fixed overlay invalidate the original equality candidate. Metadata
and ranges stay in process; the receipt emits counts and aggregate byte
estimates. The experiment neither aliases mappings nor introduces a new
memory allocator. The duplicate-byte value is a sizing upper bound for
this candidate, since a runtime fix would also need to preserve private
writes, protections, file lifecycle and the placement of any survivor.

The host sanitizer controls used an actual temporary file. Two equal
read-only private slices were counted as one duplicate while their host
addresses stayed distinct. Writable and shared maps, a differing file
offset, a range crossing EOF, and a partial unmap did not inflate the
duplicate count. The existing real map, errno and concurrent release
controls also passed. The ARM64 observer archive and the packaged link
retained the same five observed system call sites and unchanged Wine,
FEX and Linux payload resources.

| Build 164 implementation and host evidence | SHA-256 |
| --- | --- |
| File-overlap patch against Build 163 | 4944bdbf66f9b2c5306e9aef620d9bc24ff4bdabd0958af8e04bb18b602888b5 |
| Observer C++ source | 3e3b27df6131e90f2e413f53cf543ae2faad342266d83aad7a7934d35102402b |
| Real-file host control source | 134de544baba1f6c8517a9c2d16540b6be2568ca1afb52961b059fc9009b522b |
| Sanitizer-backed host observation | b0232e18f2bea81abeb88b04c17eec56c23ee2e5c832522ace34ff4bafede17f |
| Five-site ARM64 archive verification | 03018128589078362ba9d63724a988d441de87485210fa4dbe8fecd9098588e8 |
| Checked Linux archive | 638284e7f956f9c903458e7a3295a9201bc483938b0fbb828dbae4abbe67bf06 |
| Build 164 preparation and inputs | 5bfa063d4e5cd8f9a4d1357ada35035cefbfadd03f0da28a41d07f428ecc5776 |
| Linked package validation | bf1063a729796fff2a9085b2d18ea8091fb5330d9b5af037ec9b7906a3533f7e |
| Signed Build 164 Lab executable | 2da892dcf3e59a9f25eee5fea9ff905e2c1392ee769329ef9c81722872b85a9f |
| Signed Build 164 JIT Helper executable | d372beea1931e2626871d9579fc21d7302761bcb6ee87f2c9f34b371815eec83 |
| ARM64 linked text comparison across signing | 412b8af5f2cfb3738e911809a2f1456bdbc16c2e2a49f71d4b48f9a2eb9096f3 |
| Strict signing receipt for the exact Air profiles | e2a68a412981213303f092cbac42fec20447a9ce3d3ddfa84c94bd0b19a3b499 |

The exact Build 163 Lab was physically idle in Steam's Away rotation.
Two matching idle and input readbacks preceded retirement of that
experimental process alone. Build 164 installed in place and started
as PID 51219. The Ratatan manifest was byte-identical across the
upgrade, and the startup and health identifiers matched CoreDevice.

| Build 164 installation and startup | SHA-256 |
| --- | --- |
| Fresh physical idle frame for Build 163 | c91dfbc2275c1fc820029b7a7668773d1ab166914f78756740824cca098b3ddc |
| Exact idle admission | 1e42d3d1a9635d01d0202a85c8a1c50419f705a6ca47ed71d993b57e2b69e99b |
| CoreDevice install | 10159cde79e4cb91ced9beb0b9f77cd847897aab540da00d1abd746858739a0c |
| Ratatan manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| CoreDevice launch | 80e9c55f5a375d82717a66183d6882312c5cb7796a8973d9c0dddaee83e60b38 |
| Matching Build 164 startup for PID 51219 | 1bebca0e58dfdda8bf3b49ef758d7d65ff9c3db28a3d897862141cca1ded12bd |
| Matching initial health | 9ab5310b4dde2014309e4038eb44acbba33ad7b9a4d3089c721835e46916ab1c |

The retained wave-2 observation was first recorded at 237 seconds.
The genuine Big Picture menu, All Games selection and eventual
Installed Ratatan tile restored with the existing sign-in. Steam took
longer than in the previous run to load menu labels and artwork. The
first USB observer was closed after opening the menu; the second
observed and controlled the same live Lab. An earlier in-progress
Home frame displayed the placeholder Current Game heading, then
resolved to Recent Games. No Play, running game or Cloud conflict was
recorded. The diagnostic click completed and an actual click on
Installed changed the Library tab and displayed Ratatan. Health read
six forwarded pointer jobs and zero failures.

The two process-bound snapshots completed and the interval and
comparison ledgers were valid. The real-file path occupied
3,332,800,512 bytes of the upper 448–454 GiB interval. Initial anonymous
real-file grants accounted for 1,792,049,152, direct private maps for
998,883,328 and direct shared maps for 541,868,032. Thirty-six
conservatively equivalent-shape candidates covered 931,790,848 upper
bytes in total. Four exact duplicate groups could theoretically save
735,150,080 upper bytes (701.094 MiB) if implementation and placement
allowed the best survivor in each group. That is an estimated upper
bound for these exact equivalence classes. No aliases were shared.

The actual upper band held 6,184,337,408 bytes. Its largest contiguous
hole was 256,786,432 bytes (244.891 MiB). A packed 2 GiB free range
would take at least 1,889,370,112 fewer mapped bytes before accounting
for JIT, Wine registration or other use. Even the ideal exact-match
reuse would leave at least 1,154,220,032 bytes to remove. Therefore
exact private read-only reuse alone is ruled out as the 2 GiB fix in
this live configuration. This result also puts the entire measured
direct-private upper class below the size needed. The useful target is
the larger initially anonymous file-backed route. First distinguish
its fixed file overlays and actual copied/zero-filled tails. Do not
assume its entire reserved size is a safely reclaimable tail. Preserve
Linux visibility, file lifecycle and Wine preflight.

Build 164 remains running. The licensed game and same-login return
still qualify 0 of 2. The separate Windows Steamworks boundary is
required even if the virtual-address constraint is fixed.

| Build 164 physical file-overlap evidence | SHA-256 |
| --- | --- |
| Bounded frontend observer | 2ab781b00aeb3ec337ab5e71c2afb5151e03792f4c8dda5deba6dcb78037ef77 |
| Genuine menu after physical touch | fc7ecc649f55672328699e8fc76905d4065a5eb3b0250e16f9cca97fa9dfca2c |
| Selected All Games on the existing session | aee03d99679a10607130bfa349de49aa183457ac483bb326e76fef5ab501a9e3 |
| Physical indication that the file-overlap report saved | 8473882d057a51c63e9b3ca2bf487f42d40f7372ae1f0be96c1208b0344ef353 |
| Actual Installed tab after touch, Ratatan visible | 7d4a07fed530768084c1b7376cb4afee29065eb23f4c659254460b8ea78ec85d |
| Matched physical file-overlap receipt | e0d861e1ee9c0e2b028822b3ec58f0b6ded6f9e6498f05c285ceafa3e4c913de |
| Live health after interaction | 6e4727dc694bd8ff0cb21d926695bfeda3691dc1240002f726247f107c3a57c3 |
| Bound physical result summary | 496b871c31f1b9f233dcf9f945ede9ebaeb682f041275dde202ea261787ba36b |

#### Separate anonymous file reservations from their fixed file prefixes

Build 165 measures the next actionable subdivision of the real-file
route. It records the observed file-backed prefix when the real-file
unit successfully overlays the start of one of its own anonymous
reservations. It distinguishes the remaining mapped tail from initial
anonymous ranges with no observed prefix. Changes or partial releases
invalidate the original equality candidate. The estimate includes
exact equivalent read-only backed prefixes across the direct and
initially anonymous paths. It exports only aggregate counts. A tail
can contain copied file bytes or zero storage, and this instrumentation
does not determine which of its guest pages were accessed. The
experiment leaves allocation, page protections and file visibility
unchanged.

The sanitizer-backed host control mapped an actual file into an owned
anonymous prefix and verified its content and a zero tail. The
separate direct mapping had a different address. Equivalent read-only
prefixes qualified for comparison. A writable replacement and a
partial release invalidated the earlier eligible ranges, without
changing the real system call behavior. The revised signed-package
inputs keep the verified dependency, Wine and game resource hashes.

| Build 165 implementation and host evidence | SHA-256 |
| --- | --- |
| Prefix attribution patch against Build 164 | 0fe6fc3bb943fbe50e7f769ada9c0ec63c3cb9d54b1085a291a84f7e4b5f44b9 |
| Exact C++ attribution observer | 3bb1b57203d78bc8a0a46ec78ff5e4d365a0d944555bf4dcb88484cc8bb63ce3 |
| Host real-file overlay and lifetime control source | 4dd364954efb37350e2a095d0103708cc09cb414e292c57e250679b02aff99e1 |
| Sanitizer-backed host observation | b4f5643eaf818548ca3162b02f4d5103a2881b9c43ef586b2eda621b5854625c |
| ARM64 exact archive verification | 9f09ab3fb6db086b088de74481717844b3940c01d4557073c71a8d93f92d1df8 |
| Opt-in Linux observer archive | 5bfad021029a4ae6db7b68d4dbda9d8e559563722c08551613029b988e8897ae |
| Exact staged input receipt | c4f4cfbac56d8024605cdca6a25e9109e224675f1e9cefc723cd9d4a14ce86d6 |
| Build 165 package validation | f18bcf282672bf82548b343a97e599ea97bd8eceb90840d964ec836dd4135476 |
| Signed Build 165 Lab | 0bbe66565abe772799ecb44d0ccb18086254a8d27cb11b3b2117c94e2910b2f4 |
| Signed Build 165 JIT Helper | 4af775a2030b58a62b7f84b9e6fe9b5f2a93c34fb3555a3c7c274469d070b43b |
| ARM64 text comparison across signing | 8f4302ecf2fe700b679187c6f0f8385a62fa79d635a5057ff9ec9d220ec3d3a5 |
| Deep-strict exact-Air signing receipt | ea4026bc17925fdec1f39d61a9eb4c74c9c47ebf4203c6768ab11a2b52bdb8ac |

The selected Air was running the positively identified idle Build 164.
The verified upgrade ended only that obsolete Lab and installed Build 165
in place. Before and after installation the Ratatan manifest had the
same digest. CoreDevice and the app agreed on native PID 51642. The
recorded startup comparison crossed from updater wave 1 to retained
wave 2 at 237 seconds. Its first screenshot over USB still showed a
black guest frame with a cursor and spinner.

| Build 165 exact-Air startup evidence | SHA-256 |
| --- | --- |
| Fresh idle and scoped upgrade admission | 506dda76a56b9e251e6bdb4b61b3d6dc23ee7ab078270f79b6f97cf6c04d08b0 |
| In-place CoreDevice install | c708b05a82950568414ddcdd24a505b2a6e2afbc67e61e252bd00645b3080169 |
| Matching CoreDevice launch | 6647ee6a4c0f7282c54a6e0621040f7e481d6b2268726575b2b55409cc08696c |
| On-device startup | 8ef1cc173185e30469b5bd5fe3c68a4e762469b2e8041ef2eeefbe08898f3666 |
| First on-device health | bfacfd15b156198ce66d89fa6beea94fe0a19a569bcf62a26134104917c41301 |
| Ratatan installation manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Bounded retained-wave startup observation | a3113290ad20f792349fd8806d8d58a4e9dc9d7a46f5dddd8e485203a49b5bd2 |

`iphone-control` used the existing paired USB endpoint. A physical
Steam menu tap opened Big Picture's actual menu. The separate Library
tap opened Installed and Ratatan's artwork painted without credential
entry. One press of the Lab's diagnostic button saved a before/live
report. A subsequent physical tap switched to All Games and the real
library grid rendered. The matched health receipt recorded six pointer
writes, zero failed input jobs and zero Play submissions in the same
retained wave. The USB client closed while the Lab remained running.

The completed live census recorded 6,108,381,184 mapped bytes in the
448–454 GiB band and a largest gap of 99,106,816 bytes. The total
initially anonymous file class had 1,817,886,720 bytes in that band.
Of these, 1,763,655,680 bytes were verified fixed file prefixes,
54,198,272 were tail and 32,768 had no retained observed prefix. The
three categories sum to the entire class. This rules out reclaiming
anonymous tails alone as the principal fix for the observed pressure.

Across direct and overlaid initially read-only private file ranges,
134 exact version/range groups give an ideal upper-band saving of
2,113,159,168 bytes. Direct ranges alone account for 735,150,080 bytes.
A packed 2 GiB arena requires at least 1,813,413,888 fewer bytes in this
sample. The theoretical difference is 299,745,280 bytes. The estimate
assumes an optimal surviving mapping for each file interval. The call
site ledger records successful mappings and their initial protections,
so it cannot assert current COW state or later guest mprotect behavior.
No aliases were shared. Real placement, native JIT overhead and the
meaningful game workload still have to be validated.

The next runtime discriminator is whether shared read-only host
backing can deliver the saving while preserving per-guest writable COW,
real file visibility, independent mapping identity, private tails and
final-release ownership. Ratatan's Windows Steamworks initialization
and callbacks still need to work against the original Linux Play. No
Ratatan child, cloud conflict or full game and return cycle occurred.

| Build 165 physical navigation and allocation evidence | SHA-256 |
| --- | --- |
| Real Big Picture menu after wired touch | 20a280fe3aea89e7db5f6f32f8a97c68323d3c5564243a5e949658d748f128dd |
| Installed Ratatan before the one diagnostic press | 050e363ffd7fe7844c74ecad596252d56cdbd289873928ba3732cce49da82039 |
| Physical file-prefix report saved state | 31606d912202713e5ee137895daddc9682bb914b4d854c551f8de73e8349e87c |
| Settled All Games grid rendered after wired touch | d1f7691f414f790d8a8cdbeff2b13ecd92eb753f7f52a37f6dde5166e3a86a40 |
| Same-process physical health after input | 45c54b6f5e94e23ed442591ac4c207456d88c3ff33a97c14ca8a1fb8db814732 |
| Raw private before/live file-prefix receipt | a872ef5a7c691bfe680899019545b6d43fc6a6b45eaf04e5b24838f9810a0a36 |
| Matched physical host readback | 561e8d88782f5be19eb3e98e787534180bbd307b75528c612eb41cb5526645ee |

#### Reuse real private file backing while retaining guest copy-on-write

Build 166 stages an opt-in shared read-only native backing path from
Build 165's measured exact file-range candidates. The pool keys the
regular file version, host-aligned file offset and exact native span.
Writable or shared mappings and unsupported ranges use the existing
LinuxRunner path. Independent guest PTEs retain the usual private CoW
flag. Guest mprotect can grant a write only to the guest mapping, while
the common host range stays read-only until the existing guest write
fault creates a private page. The copied or zero-filled EOF tail has
its own allocation and file identity. A single PTE preflight covers
both spans before the pair transfers ownership.

The sanitizer-backed native fixture verified exact coalescing, ranges
with distinct identities, version changes, private detach, release
ownership and 4,096 concurrent borrow/release pairs. The first Linux
control reused allocator injection switches from its baseline build
recipe and could not link. After removing those test switches, the
fixture's first visibility assertion assumed every concurrent
MAP_SHARED write appeared in a MAP_PRIVATE view. The corrected
fixture synchronizes the temporary file and compares against a real
ordinary MAP_PRIVATE mapping under the same conditions.

The corrected host integration calls the actual pinned LinuxRunner
`sys_mmap64`, `sys_mprotect`, guest memory read/write, fork CoW, fd close,
partial and final unmap. The direct range and two real EOF mappings
share one native virtual range and keep separate tails. The test
confirmed that writes affect only the guest CoW or private tail, that
live file visibility matches macOS native MAP_PRIVATE behavior,
and that the inherited last mapping releases the backing. The prefix
and page table changes also compile in the actual ARM64 iOS context.
This is the host memory path, without a Valve process or Windows game.

Build 166 substitutes two LinuxRunner objects and adds one module.
The other 78 base archive members, FEX, Wine archive, Valve-related
resources, prefix template and owned PE match the prior verified
inputs. Its explicit Lab launch argument enables pool reuse. The
native diagnostic reuses the bounded real Mach 2 GiB reservation
control with immediate release. It does not touch the Wine checks.

| Build 166 staged and host evidence | SHA-256 |
| --- | --- |
| Exact checked staging and dependency record | da536522cd7f237346c041a7f4100b270bc7ca131528257de0c30dcb88a18c00 |
| ARM64 iOS realfs and page-table compilation | 14eadcffb93c6ec2c0040f2edb2ec4122f4fecef23fdccf3bd5d3ed46479002e |
| Actual LinuxRunner syscall and PTE control | 59fd0c86b56cdb2d53e10c8c3bfcc6a5416af25c1057197690a61e4e9412d8b5 |
| Staged exact experiment archive | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Unchanged Wine archive | f575d86c35019d6a98b76a151c973b73a637339df23959cdbb4a6bdf6ade0322 |
| Package validation | f7007b3bd223f1c7c06f67c680af781d2565d0e69d0fb1e34be534050a2cf2d3 |
| Signed Build 166 Lab executable | 0605749ce5c2b15ce254b1b8851c001360879f22c4e6fa866c10aaf1d76d753d |
| Signed Build 166 JIT Helper executable | 3dcdca74943c2a137a625ca77003cf0fd28d03227d38526857b81ef80f37f613 |
| ARM64 code comparison across signing | dc1b29a2389e8cf20e6ba1b9fbcfb68921217116d26073da1a8552359fa354f4 |
| Strict exact-Air signing | c1e9ddcc9ad4f344db56d75ab215b921c85c2369c455a78c83b7425d6812e95e |

The Build 165 admission summary used stale labels for its old and new
build fields. The selected device's installed-app snapshot, installed
candidate executable, launch and startup receipts establish the
164-to-165 transition. The private raw record was retained unchanged.
The Build 166 admission script records 165-to-166 in those fields.

A separate freestanding ARM64 ELF reached Linux syscalls and executed
ordinary AArch64 guest stores through this same host LinuxRunner path.
The ELF exercised private prefix and tail writes after mprotect, forked
and wrote through the child alias, checked the parent's independent
bytes after wait, closed the descriptor and released each mapping. The
host matched an explicit terminal marker and unchanged source file.
The last prefix reference released, leaving zero pool mappings. The
receipt SHA-256 is `4c7c949bafc1c77a22f24e0d0764cc0e9ad217f8e2c57b526dc29ec6b5f5ed6e`.

The selected Air's physical Steam Away frame and two matching live
receipts established that the obsolete Build 165 Lab was idle. The
verified in-place upgrade installed Build 166 with the same app identity,
kept the game installation manifest byte-identical, and matched fresh
Lab PID 52042 in CoreDevice and the native startup receipt.

| Build 166 exact-Air install and launch | SHA-256 |
| --- | --- |
| Fresh Steam Away physical frame | 473afaa1ba73210fa00a4c5a45656a3ab5255ec8636e9c4d4a866e32fb87ab68 |
| Scoped idle, activity and identity admission | 8c0a19dd6cca83d0b204e4f0475bdd18243ccc44668d96e396e9561aad9b3e29 |
| Successful CoreDevice in-place install | e1b58ce27ddf04aab35a80684812e140a5525ed49f6a5762ab5c0e36c999d681 |
| CoreDevice launch | 00e9f1653606729ef60f66575b216758c2be38d062890fdde3bbf3ec7896d7d6 |
| Matching native startup | a016393b78ec299cb0d7e601a43784583dfccf08782ae46a05df6ff0a7df2244 |
| Matching initial native health | 6c4aeafeaac508993b0713153e8fb9e4b7ce24f9e91c45e8e26a5df57b854533 |
| Ratatan installation manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

The source baseline is experiment HEAD
`8e452dd90d6bd4f46ef4f74c2754719635bf9bdb`, LinuxRunner
`d1419782da2e299fe22f1ddb85c70ae3d1e276b1`, Wine
`9129e9684daaeae70da9435e7c6060e59392634e` and FEX
`f59cab95659e8add0c88f0c76ec1cf483c536dbf`. Xcode 27.2 (27B52) built
this candidate. The matching PID 52042 completed the updater-to-retained
wave transition at 237 seconds in the read-only observer. Its receipt
SHA-256 is `ada145f140c8b961deefb2e7276b41039a2c009bcae39f2e8abfe97bcf66a5de`.

On Air, physical wired touches opened Big Picture's menu and Library,
switched from All Games to Installed, and showed Ratatan using the
retained sign-in. One explicit native diagnostic press sampled the
same live wave. The pool held 195 ranges (897,564,672 mapped bytes) with
573 additional references and 2,206,384,128 bytes of live reuse.
The completed census found a largest visible interval of 2,417,295,360
bytes. Its measured low Wine band still had zero visible gap.
The existing 2,147,483,648-byte `VM_FLAGS_ANYWHERE` request returned
`KERN_SUCCESS` with a kernel-selected address and released successfully.
The fixed fallback was unnecessary. This demonstrates the required
capacity for the ordinary Mach request in this sample. Wine itself
and its JIT aliases remain the subsequent test.

A separate physical touch switched back to All Games after the
allocation and release. The grid painted, and the matching readback
recorded the same PID and retained wave, eight pointer jobs, zero
failed jobs and zero Play requests. The current Lab stays running.
No Windows game or cloud conflict occurred. The physical title and
return requirement remains zero of two qualifying cycles.

| Build 166 measured physical behavior | SHA-256 |
| --- | --- |
| Genuine Steam Big Picture menu | bc63290d5211a314b46301312812a8ef17ffb612fc560e137806928bf4530733 |
| Installed and Ratatan before measuring | 08fa89c5a0428d4c00b3fb0d5629427a33bbd0495845b7b8df2924bd89b9240a |
| On-device saved layout result | c110b35e191dbd33965c84becca6a657bc3d5372e57a200f8ef042abeb3a9f8f |
| Genuine All Games grid after release | 5ade762c05bd538654e97f498e40f589abf9fc2fce552448f31981790f7985da |
| Matching health after the post-probe input | e43902c09d4e7d6bdbb08c61d569f13b4c49c79e32db5df70cdcbfe5f6f3d8d9 |
| Private exact native allocation receipt | 8ad96f7c1814294c06c01a97de3f00e507c82d73acb42c1e4d24bdf828dba563 |
| Validated same-process readback | d03288297bd8aff104592a1015d8828c054095b728630fa36835e8220f4519fd |

#### Attempt the embedded Wine control with shared backing and the live Library

Build 167 uses the byte-identical Build 166 LinuxRunner archive and the
existing Wine, FEX and JIT code. It permits the scoped private file
backing control alongside the existing owned Windows path fixture,
requiring retained wave 2 before the fixture will enter JIT or Wine.
The mapping diagnostic is hidden in this dedicated run to keep a single
in-flight action. The bundled PE and prefix template, compatibility
resources, existing signing profiles and isolated bundle ID match.

| Build 167 prepared and signed evidence | SHA-256 |
| --- | --- |
| Build 166 verified address-space comparison | d03288297bd8aff104592a1015d8828c054095b728630fa36835e8220f4519fd |
| Build 167 staged inputs | f4c978c76500410433e5826a1248053e2d053da17a48ad3b4b1ee191bff4c1d7 |
| Package verification | 6da3f633cabce48dd29c26e9351f970706a2593c69cc195f7fd19cfc9886be73 |
| Signed Lab executable | a4380f9a8d9fb51b21adb6314f8aec20c36aa425bd803abda15050793f06ec5a |
| Signed JIT Helper executable | f780b55a05b8974449a1c7719008ca9b9b0bbd1e57ed29b31c1506eaf0273367 |
| ARM64 linked text across signing | 66147f07eeedead6eb94ef2be2ee774ba7797795a588342a8cf498dfbae142e1 |
| Strict verification of exact existing profiles | c0f48b00453f92479881957c760dde3a2f70b09dc7975313aec2b151f3320830 |

The exact Air Build 166 process was at Steam Away with no new input,
Play or content activity. After matching the physical frame and both
live samples, the scoped upgrade ended only that obsolete Lab.
CoreDevice installed Build 167 in place. Native startup and CoreDevice
matched PID 52372. Ratatan's installation manifest stayed byte-identical.

| Build 167 exact-Air install and launch | SHA-256 |
| --- | --- |
| Fresh Steam Away frame | bc44fd752bea39c6882a4e0c67f43229d36449eb609c4da43cae857134dcdd78 |
| Matched idle and upgrade admission | 7ad658d9fb63cc1c96842c94ffd2db0efc06989b7b0a3a67fdc00f08d1f14e62 |
| CoreDevice in-place install | c56426c504f3ec5a20d423c71d082fa97acc44d9a667325c085456ad87caf2a6 |
| CoreDevice launch | 4af0be14fe2e39cb056d0c90075b222544bae39574bbb47a519ab3feb167cd12 |
| Matched native startup | 0b4057f95ae6f22d9d74232a3142837ab36490d7fe93f17355eba89fe5d1ef44 |
| First matched native health | e9d587d9785a920a70fc855c0873bc1a03afb7265693a63fc6c13a1f2ef3401d |
| Ratatan manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

The matched native and CoreDevice owner was PID 52372 throughout. The
updater transitioned into retained wave 2 at 237 seconds. The original
Steam account opened the Big Picture menu and the real All Games grid
through wired input. The first bounded screenshot session expired
before the native test press. The second session revalidated the
same on-screen button and delivered one press. Its in-app owned test
requested JIT via the existing signed helper. The diagnostic then ran
from the ready Steam Library without changing the active account.

The actual Wine log rejected 16, 8 and 4 GiB candidates with Mach code
3 and reserved its pinned 2,147,483,648-byte fallback. The Windows PE
verified the expected mapped module and working directory, checked the
relative marker and isolated library, and wrote its exact unique
Win32 receipt. The native terminal confirms a normal body exit with
status zero, a matching initial Wine thread and wineserver join, and
reopened Steam input. The before and after retained wave was 2. One
physical tap after that terminal changed the original All Games grid
to Installed, which rendered Ratatan. The last matching health sample
recorded the same native owner, six pointer jobs, zero failed input and
zero Steam Play submissions.

This is real Wine/FEX execution and Steam responsiveness after a
Windows fixture in the same process. The fixture does not use
Steamworks, a visible game renderer or Ratatan files. The actual
Ratatan Play still needs the genuine Linux-client-backed Windows
Steamworks path and one matched per-game lifetime. No Cloud conflict
appeared. The Lab remains running and full qualifying cycles remain
0 of 2.

| Build 167 physical Wine and Steam evidence | SHA-256 |
| --- | --- |
| Bounded wave transition readback | ea43381609a2143337ce697c83005cb045dd209b4413be56e5ab998ee0915601 |
| Actual Big Picture menu after wired touch | 80d3fd5792df5c24d3a177779640aa2f0b4ad8efc0b2ce2f6b282c97f4a68928 |
| Responsive library before the Wine fixture | 0c209e4a9ab6ee3994c6d454a96ac64ddc0565d0be94198f2a94a3840b94aa1b |
| Owned diagnostic JIT action | db25373159ce05d7df1fe46c6ea51c2d29f5818a8b349410614010a215c536d7 |
| Bound prefix preparation | 0b70f348a239737acc2ed3ecdec87ad8b3051309f4e83eb1e51383f10f6ff854 |
| Matched normal Wine and wineserver terminal | 624bcc343e83af6d475f57e870350fbbe6bb2cb312901f7859e9a6cfa61dbf4e |
| Fresh actual Win32 marker | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| Actual Installed Ratatan after Wine exit and wired touch | c53b8504dda5699e624bb67779d9d4a4990a2e40aa8d23b1d85cecd11ca24334 |
| Matching health after the post-exit library touch | 3e39d462d528bd6e89717d74977bed47c652e204ad34315037e193417a82819d |
| Bound private Wine/native log | 016de8e916660c23996586f12bec5ea37cac0afffaa9b876e129161c0c7062f8 |
| Validated physical summary | 9a05e1bc70d34fc1d26b420082c841c4b33697ead68510e08906c03e66a2c374 |

#### Build 167 later terminates at the same fakefs lock as Build 151

The signed Build 168 D3D11 candidate passed package verification with
its own x86-64 PE and the existing iPhoneOS Wine, FEX, DXMT, rootfs and
signing inputs. Before installation, the exact paired Air showed
SpringBoard. CoreDevice no longer listed the tested Build 167 PID
52372 and listed a different Build 167 PID 52685 at the same bundle
executable. The Lab startup and health files still belonged to the
old PID, with the latest health sequence 105. The unmatched process
was preserved. Build 168 stayed signed and uninstalled.

The exact old native process crash occurred at 15:19:45 EST, after the
Wine fixture joined and after the physically verified return to
Installed. The report matches the Lab bundle, Build 167 and PID 52372.
`EXC_BREAKPOINT`/`SIGTRAP` occurred in `steamwebhel-288` at
`_os_unfair_lock_corruption_abort`, via `db_begin_write`,
`fakefs_inode_orphaned`, `inode_release`, `fd_close`, and guest
`sys_close`. Two other Linux workers were in fakefs read waits on the
same observed native lock and owner value. The first Build 151 failure
had occurred in the corresponding fakefs read path. Apple's libplatform
enters this abort from the wait path when the kernel reports
`EOWNERDEAD`. This establishes the immediate abort mechanism. It leaves
open which thread or path invalidated the recorded owner while it held
that lock. [Apple libplatform lock wait](https://github.com/apple-oss-distributions/libplatform/blob/main/src/os/lock.c)

The matched old native log was uncapped and had no recorded Linux
forced-exit safety valve, guest translation OOM or SQLite error.
The bounded crash query produced no matching Jetsam report.
These negative results do not establish the upstream origin of the
invalid owner. The address-layout fix and the owned Wine terminal
remain valid for the earlier interval, while this later termination
fails continued stability. Attribute fakefs transaction ownership
and thread exit before using the graphics candidate on Air. Preserve
live user tests and retain genuine authorization and game saves.

| Bound late physical result and held candidate | SHA-256 |
| --- | --- |
| Exact Build 167 crash report | d02e21dfbe9fe0d60f3b6c3be43c905d8f89e7a8af3dbd1ed28855ed3b8fc132 |
| Matched termination summary | c7d712f26994aeb47bdeddfda96eb889ce9fe531bb6c28f91ea967f1607e4867 |
| Uncapped terminal native log | 15531d52e81e3e2484fad6a58959c876b888140b9cfa152e205597458173b4e9 |
| Terminal log classifier receipt | 2272f207713ba1e44521fba2b2acd8637446e512f9b7352bc3ce5cefe07c7c71 |
| Build 168 staged source and dependency record | 5553f46ed9d5ed20b1e614b80613943ea7057c02c45b41928265c22d2f4a2343 |
| Build 168 private D3D11 fixture | 700c6250f8e6a3ae14b38270c3de1cb88a81ba15a6c3cd0c9c8fae7820bdd753 |
| Build 168 AMD64 imports | bb6d92b383bbf707efd1ff6555f03026ca98aa93c9c1bde9dee9ddd95597d30d |
| Build 168 verified package | df71de12443c0638933ca799ed3669e55a651780966f608330cc45fd28415b21 |
| Signed Build 168 Lab executable | 2991e6bbfb0e60409ce5defb4f462dff324df038e896052e1169459165fc066a |
| Signed Build 168 JIT Helper executable | 7a00debaf261a2626062b10ad64f6a46f56b3b948243997e33df721a1db1f098 |
| ARM64 linked text across signing | dd78b1f3b820e805478674493220011a3f6215e28b09f5fe454ce3da52a089f6 |
| Strict exact-Air signing result | 5b91371a2e720411529b6d67a2464d04530723137fd8398b41d971cee56662ec |

#### Build 169 tracks fakefs mutex owners through host thread exit

This candidate keeps the exact Build 167 private file backing, Wine,
FEX, owned Windows fixture and launch checks. It enables an independent
fakefs exit audit only with the retained Steam and owned Wine controls
on the existing Lab bundle. The fakefs call sites track waiting,
acquired and releasing around the existing SQLite transaction lock.
Opt-in per-thread state emits a bounded process-private event when a
normal pthread destructor observes an outstanding transaction. Its
thread ID and borrowed Mach port name allow correlation to a subsequent
crash report. The sink appends directly to an exclusive private file
without acquiring the logger or SQLite lock. Abrupt thread termination
that bypasses pthread destructors may produce no audit event.

The host ASan/UBSan control used 4,096 actual SQLite fast-mutex
acquire/release pairs under eight concurrent workers. It emitted no
unmatched exit. A separate synthetic worker test emitted the correct
waiting, owned, or releasing phase for each intentional exit. The
host control did not induce a real database abort. The iOS compiler
reproduced the linked fakefs baseline ARM64 text before replacing only
the fake-db object and adding the audit helper. Other fakefs members,
LinuxRunner, Wine, FEX and the owned PE remain the same.

The candidate passed exact-profile CLI signature and executable text
verification. A fresh read-only selected-Air check still found installed
Build 167 process 52685 while the startup file belonged to terminated
process 52372. Since the new process has no matching idle or terminal
receipt, it was preserved. Build 169 and the previously signed graphics
Build 168 remain private, uninstalled candidates. Full licensed game
and return cycles are still 0 of 2, with no Cloud choice made.

| Build 169 exact local evidence | SHA-256 |
| --- | --- |
| Sanitized host mutex/exit tracking control | e0bf28305d3827dcba05681275acd6c44d00c280bd6539221e9df1304f736a90 |
| ARM64 fakefs baseline and replacement object evidence | 2d1e77f398787aa1f13b8954099fd86d7251179527e54b89f0dc2b60e8710869 |
| Exact staged and dependency receipt | 004e9cb5fc2b32225d71cbad06cc76d21849c088a5671d328d491715a73f74b2 |
| Build 169 verified package | 489978a6f1850b34be20a262178b4bd1d08dda183acd7e657bd83f5ff6e1dab2 |
| Signed Lab executable | 99e1b66c9f49fb383fd7fcbadd60b46c4d9d41848d761a6522e1fce9d26c8f8e |
| Signed JIT Helper executable | 792d7fc7c7909cc5114acc6b0fbf3c59c5532cd930fee756c52948dc309d9f01 |
| ARM64 linked text across signing | b282fa1a71f4e92a84d91092d0d230829e41acbeba91e38cdc2816899b65d751 |
| Strict exact-Air signing | fa48d6fb5b44f94e466b8c07d03b836be4321203a0c329e7ef79f1ac14ba685b |
| Fresh unmatched replacement owner readback | e68dd52f64cbc2931380d0bb5d0f8f05641da42940c9020fd8355290bfe72647 |

#### Activate the replacement owner and run the matched Build 169 audit

The fresh read on the paired Air still saw Build 167 PID 52685 while
the most recent app receipt belonged to crashed PID 52372. The
wired frontend reported SpringBoard and the Air unlocked. A normal
CoreDevice activation returned the same PID 52685. It published a
new receipt and displayed the existing missing-retained-argument
startup refusal. The matched receipt and native log showed no
guest, Linux worker, frontend wave, game request or launched game.
The observed old process was idle before the guest started.

The authorized in-place upgrade retired only that old Lab. Build
169 used the existing matched signing profiles and package. It
retained the exact Ratatan manifest and published a native startup
receipt with the scoped audit filename under new PID 52916.

| Selected-Air admission and launch | SHA-256 |
| --- | --- |
| Ordinary foreground activation | 7307f0c4746b76eeb69e385187466f828fe6acccaf3156240ff730bfd388351e |
| Exact idle startup receipt | f5eaa032df77d48d4549ba307052dd99a27ab9c97075a29de68adaa3557c2caf |
| Physical pre-guest startup refusal | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Scoped idle and upgrade admission | f5544a43adce98d99f8a66c0c2ad9ce2cf0b94592168f36d1cf6671b959da4ad |
| Build 169 installation | fa00f151d4972b7d2c2fe219b3b8e62f0906174ed3e62524ee1dcbd19a2e664f |
| Build 169 launch | 2389404eb3b6928ee7eb07ce82796da0ee98d26e3f70bc35d5ca1c7a2daa71b7 |
| Bound native audit startup | 2b04bc772096722cebe92a8f5336233588c2d1c81689ba7bb2593f5a0109d150 |
| Initial matched health | a9b2bc864cf1e6676f49a571fe0cd213bf9000969e76820b0d681bdd04dfdbe5 |
| Ratatan manifest before and after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |

#### A fakefs writer exits with the lock on Air 4

Build 169 launched at 15:37:55 EST. The matching startup and wave
samples reached wave 2. Wired touches opened the genuine Big Picture
menu and the Library. Installed showed Ratatan. The app's separate
owned x64 Wine fixture used the existing 2 GiB reservation, wrote the
expected Win32 marker and returned status 0 with input resumed in
wave 2. A subsequent touch switched Installed to All Games and the
40-game Library rendered covers. The health receipt counted six
pointer jobs and zero failures. The live test made zero Play requests
and saw no Cloud conflict. No save choice or upload was issued.

The intended 540-second observer retained only three samples through
66 seconds. A later read recovered the independent audit file from
the original startup receipt and the exact Build 169 PID 52916
incident at 16:12:25 EST, about 34 minutes 30 seconds after launch.
The last health sequence was 207 with the native log capped.
The current process reported by CoreDevice was PID 53350, while
the last published receipt still matched the crashed PID. The Air
was on SpringBoard. A subsequent normal foreground activation returned that same
replacement PID. Its newly matched screen, receipt and native log
showed a missing argument before Linux startup.

One pthread destructor reported an outstanding acquired fakefs
write lock. Its thread ID was absent from the subsequent crash
thread list. Darwin clears bit zero of the owner for contention.
Restoring that bit in the recorded abort cause reproduces the writer
port exactly. The reader in SteamService trapped in
`db_begin_read` through `fakefs_readlink` with two other readers
waiting. This identifies the writer exit as the immediate problem
and explains why a reader can be the crashing thread. It leaves the
writer's originating call and exit mechanism open. No matching
Jetsam record appeared in the bounded query.
[Apple lock implementation](https://github.com/apple-oss-distributions/libplatform/blob/main/src/os/lock.c#L534-L552)
and [iSH fakefs transactions](https://github.com/ish-app/ish/blob/master/fs/fake-db.c).

A macOS ASan/UBSan control used the same audit code with an isolated
in-memory SQLite database per case. Cancel during an open write
reproduced an owned exit. Deferring cancellation through commit or
rollback left one or zero rows respectively and a new reader took
the lock. Explicit pthread exit still abandoned ownership despite
cancellation deferral. The abandoned cases ended in their own test
processes without touching the dead lock again. Forcing unlock on
another thread has undefined behavior. Check the original writer's
call site and stack before choosing a fix. Cancellation protection
must cover any enclosing lock scope as well. A deliberate thread
exit needs to move past the normal transaction cleanup and release.
[SQLite mutex contract](https://www.sqlite.org/c3ref/mutex_alloc.html)
and [Darwin cancellation states](https://developer.apple.com/library/archive/documentation/System/Conceptual/ManPages_iPhoneOS/man3/pthread_setcancelstate.3.html).

#### One Play and the cross-runtime Steamworks boundary

The earlier Build 149 Play reached Linux SDK stage 9 on AppID
2949320 and found a missing shared prefix. The wrapper opens
`/dev/ideck-madeira`, submits the real request, initializes the SDK
in that context and closes it after reading the reply. The iOS
handler in `LabBridge.c` still supplies diagnostic 125. Deferred
terminal handling in this source is a host control. No Windows game
is created by that reply. A real play path needs the original
request held through the Windows process lifetime and a verified
game-side connection to the running Linux client. The main branch
uses a single running Steam client and verifies foreground return
after the game. Its Windows window-focus helper cannot directly
target the Linux X11 window.

The closest public split-runtime example runs a glibc ARM64 helper
beside Steam and uses per-method calls from a Wine-side proxy. The
project reports gameplay with No More Room in Hell on Android.
Its public PE build targets i686. Its SteamClient023 entry and
default User, Apps and Utils handlers do not demonstrate the exact
x64 Ratatan layouts. A fresh Air read matched the earlier DLL hash and confirmed the
x64 image, Client017/023, User023, Apps009, Utils011 and all five
manual-dispatch literals. Actual version requests
require a runtime observation. The community projects establish
design precedents only. Do not install an Android runtime or inject
anything into Valve's client.
[Termux bridge](https://github.com/moio9/steam-arm64-termux/tree/main/steam-bridge),
[server](https://github.com/moio9/steam-arm64-termux/blob/main/steam-bridge/server.cpp#L129-L150),
[PE build](https://github.com/moio9/steam-arm64-termux/blob/main/public-source/lsteamclient/build-bionic-lsteamclient.sh#L126),
[macOS community discussion](https://www.reddit.com/r/macgaming/comments/1wns82a/introducing_not_proton_the_linux_steam_play/).

An owned AArch64 ELF in a disposable host LinuxRunner root resolved
all ten C exports required by the Termux server in the previously
Air-sourced ARM64 steamclient.so. The absent library exited 3 and
libc resolved zero, exit 4. No export was invoked, GUI started or
account queried in this test. The upstream Unix adapter chooses a
Darwin library on Apple and an ELF library on Linux. The practical
experiment is to keep the original guest SDK scope and use the
existing bounded Lab channel for one typed Windows x64 read-only
round trip, then prove callback dispatch, ownership and release
before any game qualification. Confirm wrong-attempt refusal and
closed-client behavior. The published interfaces do not document
this custom iOS transport. Avoid credential transfer and retain
ordinary license checks and all distribution gates.
[Valve Unix adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L670-L730),
[Valve client API](https://partner.steamgames.com/doc/api/ISteamClient),
[Steamworks.NET callback dispatcher](https://github.com/rlabrecque/Steamworks.NET/blob/master/com.rlabrecque.steamworks.net/Runtime/CallbackDispatcher.cs).

The private Build 170 probe records the write acquisition caller
and attempts a bounded stack capture on owner exit only. Its host
control captured both induced exit paths and passed 4,096 ordinary
SQLite mutex pairs. The four cancellation controls above also passed
with this probe. No transaction policy change was made. The physical
game and return count remains 0 of 2.

#### Build 170 physical admission on the selected Air

The isolated candidate used the verified Air profiles. Both signed
executables retained their linked ARM64 text. The normal foreground
activation of Build 169 produced the missing-retained-argument route
with no guest, worker or Play activity. Only idle PID 53350 was
retired. The in-place upgrade preserved the exact Ratatan manifest,
and the new startup receipt under PID 55322 selected the private
owner stack audit. This instrumentation tests where a fakefs writer
exits. Steam Play remains a capture-only route in this candidate.

The Valve upstream tree contains the matching generated adapters
for Client023 factory methods, User023 BLoggedOn, Apps009
BIsSubscribed and Utils011 GetAppID. Those are candidates for
checking typed layouts and validating a first minimal call chain.
The game DLL's literals alone cannot show the calls it will make.
[Client023](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/cppISteamClient_SteamClient023.cpp),
[User023](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/cppISteamUser_SteamUser023.cpp),
[Apps009](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/cppISteamApps_STEAMAPPS_INTERFACE_VERSION009.cpp)
and [Utils011](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/cppISteamUtils_SteamUtils011.cpp).

This pass keeps the Linux client live with no Windows start. The
frontend reached wave 2. Wired touches on the Big Picture menu and
Library produced the side menu and a long blurred transition. The
same PID's health advanced from sequence 42 to 70, with four local
pointer jobs, no failed jobs, zero Play submissions and an empty
owner-exit audit at that sample. The guest clock on the transitional
frame lagged the observed wall clock. One Lab full-frame refresh
sent no additional Steam input. The receipt reported 159 to 160
decoded updates in the 2,086 ms observation. The following physical
frame showed All Games selected, 40 games, Installed 1, and loaded
covers. A delayed guest update during that interval remains possible.
This is a display recovery observation only. No long-run stability
claim follows. On another stale transition compare the same native
frame with an independently timed guest X11 observation before
requesting the refresh. Preserve this live client and bind any new
writer-exit evidence to the exact launch and incident image.

| Physical run and controls | SHA-256 |
| --- | --- |
| Build 169 preparation | 004e9cb5fc2b32225d71cbad06cc76d21849c088a5671d328d491715a73f74b2 |
| Signed package receipt | fa48d6fb5b44f94e466b8c07d03b836be4321203a0c329e7ef79f1ac14ba685b |
| Frontend wave samples | 7707fb0bb25c328a133d78c17edf6b5a2c50064eeff10dc4afe8520e2f224062 |
| Owned readback | 64a1388dc6320b654cea9bfc61091cf4648c4795b219ea82c6e57163efe3454a |
| Prefix and Windows terminal | d5f27a0f9ff4f362742b5190bf3b21b6546f97f2cc54796a1f6005b681dd439f |
| Win32 marker | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| Partial watch | 14d5d75c470b6c9513522153bf005afba14b48a5926c90eabe34b1e1a042ed2b |
| Final health | 422987fc8f4f09105c4561c94c15a22624e5ab7ae4e20e2f894544a09651222c |
| Capped native log | 3692ea0913c7af5f1aa7e57257207c6e35389131c68ea120a35d6cfcc8c4986c |
| Owner exit audit | 26ea64f6f1fdbc6d04a29f57a9fe97338c8b6192b90d50ebdcd3bdbdd55908ed |
| Matched incident | 283acd69069c725b397f04fe971047d7ec3aea7a1ea781244e22f8dc8d677368 |
| Terminal readback | a238bcaf03cc14dbfdd08f528c1006a4360e90aafc4d52413b70f1461c51519d |
| Owner audit implementation | 10430a8146ce5df63f35bcd836c10831ec498068b7008342a19a7c786cb41709 |
| Owner audit header | ae5b35b76d9a348effffa0f49a62fa2505c50c0d74c38b311421d7090d7496a4 |
| Host cancellation control | a050125d0619c71d0e226b573f5add66c8ab047d198b3e33329bbd826e39c588 |
| Host cancellation binary | e9ffffb943b2102c6576422755238dc263771e0ada953d3499cbf460a366c14f |
| Host cancellation result | 1a18c2eb516210e6da37332609ce0c67033ad4f8e82d74e8a141b80049235beb |
| Guest wrapper | 0888c954553815b6a069c397f45371a551479c9a7f44eed43087ddbe879405d4 |
| Guest SDK observer | e82e34e4edecfc374921c7eedf1898a201a6474f060eb51f8e819ec44c275de8 |
| Native handler | cb3fd3bec2fc73c9b1c4092806428bd22c58f81e473c1cd425133a2ebab9a290 |
| Termux symbol comparison | e04ed0f0d5cafe58483b18529b6e9027b7e026cf0d514cb73e0c631f18ed579e |
| Build 170 tracking source | ead1eed7e3f822cd227f5449223fa372db9ff51eb7999825a27d62cc5b6bfc4d |
| Build 170 tracker header | 16dce11dc7b8c411fdd80f25a2b7e1cd09dcb6fa7e2e74fa5e5d21b76f053888 |
| Build 170 exit sink | 1373532f23a2e9c6993801316edd9861fd66f71d012e67621d2f15a1e7b68383 |
| Build 170 staged object receipt | 9901eed71863db9a4510305733221b969caa189d96406bb6421051ac0f096174 |
| Build 170 host test | 28994cc9a5576034262f77a6768b9adfd9d88b51f8fdc5ae58f783616a5d381c |
| Build 170 host test binary | 5a07ff2ebeefed87df7c708aa091074c0417f24ded82ad44fef858f90c412efc |
| Build 170 host results | 79d3eacd0450e876719ccfade0588ae9e640c0dcf2e3ab5b22d830c2da60d336 |
| Air frame footer | c174e48e34a34fddcf54d3975f953cfbf677a0e9057c814590f280c9962eec77 |
| Air frame menu-ready | 3e648a6808a64f54932abfba3069a19f9c763ecdbb85db47a07daf862faf7379 |
| Air frame library | 692f7b9750d7393f7e498a33fb701ffa46f743c11e7806cf8034e77d48c7e229 |
| Air frame owned-prompt | 167c0a8b19fff9dfa1c4edd4b6478696c2f4b9f92dca5d4d785246ad05121aa1 |
| Air frame resumed | 7c4e7f10969daae015b93ba874ac650f0cdcaad28b8d11f5f571b6ccb6e838f5 |
| Air frame all-games-ready | 2f69baf6aac103ebf350bec97e680bbe074db18363b2d12065892c2a58d34f04 |
| Build 170 preparation.json | f31b5300f8a33ea978aabc2af94b966d11d19f3c59fccb65860f5c33b336d41f |
| Build 170 build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build 170 package-validation.json | 9c28da13fdb458e36a1afdf2b0ca2f290c4e657c66ad26a2d99a4222ab6029fb |
| Build 170 signed-owned-control/receipt.json | be1e443a3f885add6eb32e9196c4ac3bc6938d6dd59280889a1a3ed6c188e6b3 |
| Build 170 linked-text.private.json | 05abab7d6a59dbb927c650183596276c5b6931deb17ded642cad1d69121cdb5f |
| Air 170 admission.json | aed998e8efb609076f2137747d7863f4c2e404d3c0dc834bd3f56996aec6c4f3 |
| Air 170 before-startup.json | 66bd6dfcc938e07420a7dd1052c3bd3c334b4b7b2a9e7d803889e5968225995a |
| Air 170 install-170.json | 71d01beb9d1139449ddfb4c9b60d5f844ae311d9c677c108bb63904c463a65de |
| Air 170 launch-170.json | c4adf4e639664512dd3d1bec7fc91cee90ec91197e46c1629ba366b3d1c639ed |
| Air 170 start-0-startup.json | 87213548f692015a7de8351d0fba4b5f3ad23102e7ba8f41975769dbc9b0ac9b |
| Air 170 start-0-health.json | 0da869ddd1d05764f8441af9574586027bdb3de3c3fa1e3d88d5be05efa522e1 |
| Foreground confirmation | 298766d6e50f758f53d99b99c899e3f26cb9bce9c43d78590f21a982f920bc96 |
| Air 170 startup phases | d6f3317404396519fe347b015a528b251ffd073f69b12a9fefb31da0ccb410e8 |
| Air 170 one full refresh | 64424ab26645afa6096c50c79af57d12b39b1fb189de2600d3cc0455668c6263 |
| Air 170 actual Library frame | 37f936959003276631b7f4fde49d679baf77db820c884a03472be96212f045a8 |
| Air 170 after two touches | 7bc3079cae5c6f82b064efa4e37c8129ec8b0c69d2313bd89c4e0abe1d063341 |
| Air 170 pre-input check | f7d169b1d1a19b709b9228c447b0683b450b11e4666e590828a77c36dd6b11b6 |
| Air frame b170-library-readback | 7d91ed54a0f547fe18b9bde328a0db6d61deb0b6ebc0d87c14960a4da662c571 |
| Air frame b170-nav-ready | 0c88079bed254fd641f328ed2b51074c50b893265ddbf69d5b7e7bfd6ecbb564 |
| Air frame b170-menu-late | 8e38ef8c7fc6c1ff6c48e901b23507841022353407b7c21fe79f9934e0fb2f30 |
| Air frame b170-library-final | 4a328afe7b88012055c8894308d8804e53789d17ee6d8cf9a82617a0e91b56ad |
| Air frame b170-cards-readback | 8408b055fba6142a474a9786bd9b463cb09d20bf9016ef9d227061ff7796decf |
| Air frame b170-menu-footer | 491537313fa273096e322b0fc25406db0d396b6dd9df02f2b43d6c1f4b5bed55 |
| Air frame b170-ready | 65b3aa0902c2bd5e8e62bc712ec4da110a4cf5ffb72b26ea6dddb6ba59c79d02 |
| Air frame b170-home | 239dab5e166ad3c8fbcc8bf704d77fd988aa03b1877546bb9e966fd3d684c9ec |
| Air frame b170-load | beb7654ef02b27a7877f105c0f0a70043359c8bc165a31696dc83efe7dbd054e |
| Air frame b170-bpm | 3ca6d30db00d730933de14846cdd0d9893e8933a61ecb3ce8291eba1f091661e |
| Air frame b170-menu | 68bfe00158c3503dbc6a224505ef6134bec1ec3612b6093ee250f9589ef30584 |
| Air frame b170-library | 4a328afe7b88012055c8894308d8804e53789d17ee6d8cf9a82617a0e91b56ad |
| Air frame b170-installed | df678f716eced29771ae25bd49508b3e74642c444b22e2700dc44e495f2fa1ae |
| Air frame b170-home-final | b96d918f5c930b150d54e64a5351a272a3172c13709ff23478eb419b3f4f1294 |
| Fresh Air Ratatan SDK static check | 6e3e220ad8dda9d256ce4c33e9eb7270997d0738fd83b02b34a6ce7d7d433f75 |
| Ratatan x64 Steamworks DLL | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |

#### Air 4 Build 170 late Wine reservation failure

Build 170 retained the original Linux frontend on the selected Air
for approximately 80 minutes before the single owned Wine attempt.
One wired touch dismissed Steam Away and revealed All Games.
The exact signed fixture passed prefix stage 6. All nine native Wine
arena requests failed with Mach status 3, including the existing 2 GiB
fallback. The terminal reported 0xc00000fd with input resumed.
A subsequent physical tap on Installed painted Ratatan in the same
Steam session. The bounded follow-up covered 198 seconds with
zero unmatched thread exits. This interval cannot exclude a late lock
failure. The earlier successful on-demand reservations on Builds 167
and 169 therefore did not establish repeatable admission. The next
control combines the existing tagged 2 GiB pre-reservation with
Build 166 private file sharing, which Build 159 lacked. No Play or
save conflict occurred. Licensed game and return remain 0 of 2.

| Evidence | SHA-256 |
| --- | --- |
| Signed build | be1e443a3f885add6eb32e9196c4ac3bc6938d6dd59280889a1a3ed6c188e6b3 |
| Preparation and dependencies | f31b5300f8a33ea978aabc2af94b966d11d19f3c59fccb65860f5c33b336d41f |
| Linux-only readback | 701394f6319523a8f343c10ea412250485d38c5d7dfcd54c2ad9c6336256b530 |
| Native receipt | 87213548f692015a7de8351d0fba4b5f3ad23102e7ba8f41975769dbc9b0ac9b |
| Health after Wine | 5f5669cb14e967347c8fec5c21d1da24284e5b1fa251d6b2d6b22ce8baac759a |
| Matched terminal | ff907aa0ed91c435bf2592b36601a68bc50af28523779db80d45aced20adb7c6 |
| Wine log | c5e4d385517daf6f94c42b1855ff97d7a741b5598bc825b5c1050512ea38e0f5 |
| Result | a06f0e1a5c1475a5afa18a8928e335b88a133b3172722176296a753c770b2310 |
| Retention | e8c83290cc33fb020e6a221c385aaad0f06da821f88c1cb8c70e81371f7c2abb |
| resume-wine | ceaa5eb3cb8f6d912dc994818764eae9bc060c6ce01f4cc9b49aa60731707087 |
| awake | 9414e4ff26077b98579f5d3d429e762e1e8ba693f78893d8fbc8445d9e58076d |
| owned-confirm | 6a27e5e17af01bcb3fa741d06eb62768d745bcd3b811c434895e8382af219e01 |
| post-owned | 5f1c4c1fe5601581650e862a01a2f56181eede342af18cded7f49cb9ea2a9b5f |
| owned-result | ceea79f75de1437301f59d7a2697ff5714e205cb806655faac3be83db2ea8ef8 |

#### Identify the Build 170 writer exit and isolate process-name lifetime

The Build 170 reader trapped after the 198 s watch ended. Its last
health sequence was 525 with zero Play requests. The incident UUID
matched the signed executable. The dead lock owner matched the one
thread-exit event. The owner was doing fakefs_rename, path_rename,
sqlite3_step when an invalid read occurred. The fault handler on a
thread with no Wine TEB faulted again, then the repeat-fault breaker
diverted that thread to abort_thread and pthread_exit. A subsequent
fakefs_readlink reader detected the abandoned lock. Suppressing the
reader or unlocking on another thread would leave an unfinished write.

The first bad read was a seven-byte comparison against the first daemon
name in the matching iPadOS SQLite image. The fault address was 0xc6d
below the earlier Wine thread TSD base. Subtracting the 51-byte directory
prefix gives a 16-byte-aligned address. WineProcessBridge supplies
stack-local exe_path. The linked env.o calls setprogname on the basename.
[Darwin retains the pointer](https://developer.apple.com/library/archive/documentation/System/Conceptual/ManPages_iPhoneOS/man3/setprogname.3.html).
The original argument address was not recorded at entry. Its identity
is a strong inference. A Darwin worker control reproduced the borrowed
pointer after join. It restored the original name before any SQL operation.

Build 171 was signed and held back to isolate this finding. Build 172
keeps Build 170 address timing and fakefs audit. Only env.o changed
in the Wine archive. Set IDECK_LAB_RETAINED_FRONTEND=1 when compiling
the experimental ntdll archive. The default ARM64 text still matches
the linked baseline. The retained version removes the host rename,
preserves the original pointer across join and passes a SQLite update.
Next, run the same embedded x64 control and keep the original Steam
owner responsive beyond the late failure interval. This is independent
of Wine address admission and the licensed Play interface.

| Evidence | SHA-256 |
| --- | --- |
| Incident | 1aa089fd48f18260a8a33130412ba3c5ba03662d46c2b286d5b1ecae102cd20a |
| Matched writer exit | 4b290105c553b8babb73918b10d5fb55315d435c0b7fb97a6d5bd396f092a333 |
| Writer decoder | 1f6cc10c12cf4d0f3ef217db46e4ff4fe18bb62a889e198631a50d4e3452271a |
| Last health | a97cfcfaa60efe7e39ef8650b8b43581189d3ff2140efda4d20723e17d22ea65 |
| Wine log after failure | 4a70c228e3a13ec7175c95ea3a15e0827b52bcc85ea1c496063f003a88347305 |
| Native log | 5f0289f289fbd03dfc17b4f0d93c4cb56932362ccf908c8648687d0561200d8a |
| Device support SQLite | 361037ef5d5b43eb97a15928beb804b09b9a45220f06aacc876aad10bc553c23 |
| Original env source | bf419fd8bfcffc2fd5e3c187bb94761b0c101fbfdbd07ec35e9e42bbd9ed22f8 |
| Wine launch | b0cab62ecf51076da696c7f680008cf2a178e79b921a54a8bd8cc5429fdb6d54 |
| Signal handling | eda949b14df7a297c8ecc1bbd5b09edbed8e0c20af5cb9cce97693e8187f5929 |
| Thread exit | 0b9c8762e7f849bf9cf189b1af0ff4752f76920651c6892cb9fc966abf59512c |
| 171 signed only | 2512280612c4d035da3445ed20f8b5d38143e35711b6e1b688c8bd27f1c101cb |
| 172 recipe | 56633865e287328d8fee816d2864d7a930c05a2c63a41e30de9c8282a1a68a70 |
| 172 inputs | 14c7576b0959b3cb78270d4d9bacdac383a1d94e43eddbcda6a5eafaf2b23000 |
| 172 package | 8fcef0d602b1d69fbec46c77cd565decec0fb6442f41f5bc1148779b511de966 |
| 172 signed | 9c172feb68e4e94e3dd68056feaa9da9aac25e504a82fc2e2e9ae253fbbd478f |
| 172 env source | 24678e99b39e78c273908c922e63269442d1c7e55616f9d7151268043574a2d9 |
| Wine archive | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Host regression | 4943a313187663a29e49d33bdb46da35dd57425a89b43a1c07ac4a6169ef0341 |
| Host results | b97f61c91981eb2a1efc109590e06e393d637c101dca68dc640cbe980168b1a1 |

#### Check a single read-only Play query on both sides of a host loopback

The opt-in SDK diagnostic keeps the observed AppID in the original
subscribed Play scope. The Linux owner can service one bounded query
on the same thread before shutdown. It rechecks the live client and
calls [ISteamUtils::GetAppID](https://partner.steamgames.com/doc/api/ISteamUtils#GetAppID).
The 24-byte little-endian message carries a generation, sequence,
operation and AppID. No client handles or account data cross the boundary.
The Windows caller is an owned test object. No Valve or game DLL changed.

Twelve host sanitizer cases covered matching and stale requests,
replays, closed or changed client, missing exports, absent view and
inactive scopes. Six paired controls rejected malformed replies and
accepted the sole matching reply. The nine wrapper lifetime cases
still passed. Both AArch64 Linux ELF and x64 Windows COFF objects
compiled. All execution in these tests was native host loopback with
fixture calls. Build 172 predates this work. No request crossed a
device runtime boundary. This probe supplies no launch authorization.
Next bind the channel's independent generation and sequence to the
original descriptor and verify transport and teardown in an owned
test before evaluating any game integration.

| Evidence | SHA-256 |
| --- | --- |
| guest/SteamPlaySDK.h | ce16ce38d3836b4eae4670eeb27ccacdde4ed5dd32c0a12f85a4d84365c80a06 |
| guest/PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| tests/play-query-control.c | 2e7e39e951bbdea94818819b2b8b5883fdd4c53e503aec2bbec69d36e5f7374b |
| tests/owned-x64-query.c | f2c0e7f089cb5338ae5980a1ea9af7a0e0722d3b1b7f07a04a21be142cf45a4f |
| tools/test-play-query.sh | f3773a00594fb1f3d7532e2440d59db8ccf99790520fe39aa4c44859000b7c91 |
| results.txt | 38841da793f8fe7ff936abfd4f7ae7a5b8829f7812734adf53c01de8c944c38f |
| lifetime/evidence.json | 1f10f91a4622f59aea58c7a995ed2974afb6b765e4a97596fcee016152a694bc |
| windows-query.o | 7879c4f7ae1873461f433a13d5ca61651eab8a9a9af5a0f03b770dcde9b68c1d |
| linux-query.o | 17f6c40d0059c1ab0a77c9cbbb930ed2bac122cd0e82cc38e77735bb919ef0f3 |
| check | b384bd8604834c520bfcc503b0698de6253677810cba7b1efcbbd88037236693 |

#### Exercise the original descriptor under LinuxRunner on the host

The macOS terminal control now carries one 24-byte diagnostic
query over the original descriptor with a live SDK waiter. The
native claim checks the launch sequence, generation, owner and
subscription observation. The request is delivered only over its
bound descriptor. Replies use an independent operation code and must
match the active claim. Terminal reads remain 16 bytes.

The LinuxRunner host executed the ARM64 ELF with a controlled SDK.
An owned host caller exercised the x64 caller source. A stale claim,
wrong sequence and duplicate delivery were rejected. The matched
request returned before the terminal result and the wrapper exited
zero. A second run without a claimant exited 126 under the bounded
wait. Both traced one init and one shutdown. The compositor was absent
in this fixture. A first build lacked the compositor fixture and the
private log directory needed 0700. Both were corrected in the harness.
The default freestanding wrapper compared byte-for-byte equal when
compiled with matching source basenames.

This path requires IDECK_LAB_HOST_PLAY_QUERY and the existing macOS
terminal control, with IDECK_COMPAT_HOST_PLAY_QUERY and a test waiter
in the ELF. It is absent from the installed Lab. No x64 instructions,
Valve SDK, authorization, GPU rendering or game were tested in the two
descriptor runs. Next connect an owned x64 caller in the embedded
runtime with bounded failure before considering a live game.

| Evidence | SHA-256 |
| --- | --- |
| Bridge | a2155709c7f387c6f7b3963bb3a258cda0bfd14d45fed67e77124a720a2e8ba6 |
| Wrapper | 833d8187a904819222bb2ae42da7a6535889d7e79f2e34f2d8e0b45824e32a35 |
| Default wrapper | 5005aec4a9ecd5c70d4f2c2a32a137740a56cb6facb49ba610e59489f1112bd9 |
| Test recipe | 4c98b71436813c1bcd8a9b2c00c93949617b077998cac869fcfe83e50ffdf5a3 |
| Default comparison | d632c150351806457652305e427e711ca43f72f45eb909462f71d6c659810970 |
| Release inputs | 065e0170d1f5992adf05e9118b8f69cb119a0aad0f79f563a05eb34403b31b50 |
| Release result | c386341f0bdae0e48acdb20d8351b1a8f184bebc8b388894f44ba1a3a3379736 |
| Release ideck-madeira | a6ecb3ddeff52f1943f614f82f00f1f7f468a7d99fceef2d4ac1e6f8a4b0ac5a |
| Release libsteam_api.so | 2775dae52f5720252c6ccebeb16b022a22781744ab144789d25d5dace048ea1a |
| Release libish.a | d58170f0d0124d0f740ffb7c60ed802ac462d428d710c3a41e7fccd7b8d7d70c |
| Release libish_emu.a | 4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4 |
| Release libfakefs.a | 298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368 |
| Release host | df4b7f8cbce1891936f75915bf44f9056eb3f40dc584a5a31432e0b0b7e2ab0b |
| Release libc.so.6 | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Timeout inputs | fea57dc725c3713f1791a4b7fea3ea54c20aae377580707b2cf301a4cb702610 |
| Timeout result | 9667f0e2b7300b24270863b9ee8cecc8c000312bb53f1df670e71b50612ae0f1 |
| Timeout ideck-madeira | a6ecb3ddeff52f1943f614f82f00f1f7f468a7d99fceef2d4ac1e6f8a4b0ac5a |
| Timeout libsteam_api.so | 2775dae52f5720252c6ccebeb16b022a22781744ab144789d25d5dace048ea1a |
| Timeout libish.a | d58170f0d0124d0f740ffb7c60ed802ac462d428d710c3a41e7fccd7b8d7d70c |
| Timeout libish_emu.a | 4ba32ea5751e5889271f9c399e553d74b05e630d9223a93d4ff94d9c376584a4 |
| Timeout libfakefs.a | 298c320dcc988023629b04c713129afa9591393186e007965ccde7cc723f7368 |
| Timeout host | 0a1f701530ab287faff7b70d7771be4fe9b18b2d926baf87746f7763dfc8dab7 |
| Timeout libc.so.6 | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |

#### Air Build 172 retains interactive Steam after an owned x64 exit

The selected Air's replacement Build 170 shell displayed the
missing argument message. Both live snapshots were idle with zero
guest workers and requests. The existing Lab and helper identity
matched. Build 172 upgraded in place with the same Ratatan manifest.
Fresh health reached wave 2 at the 198-second sample. A full RFB
refresh at the spinner increased decoded updates from 81 to 82.
Its paired X11 center had 64 near-white samples, the viewer had 57.
Immediate before and after physical frames matched. The Steam home
page arrived later. This does not isolate the source of the lag.

Wired taps opened Big Picture's menu and Installed Library with Ratatan.
The separate Lab-owned Wine control ran once with Linux retained.
Eight larger allocations failed. The on-demand 2 GiB fallback succeeded.
The owned x64 executable returned zero and produced the exact Windows
file marker. Linux stayed on wave 2. A physical All Games tap produced
the selected 40-title grid with covers. Eight subsequent samples over
231 seconds all showed the same owner and zero thread exits in the
audit. After the earlier 338-second failure interval, a physical tap
dismissed Steam Away. Further taps selected Installed and opened
Ratatan with a green Play button. No new login was requested. The
late health sample reached sequence 141 with
14 local pointer jobs, zero failed jobs,
zero Play submissions and no owner exits. The UI took tens of seconds
to respond on some transitions. One successful control cannot show
that the exact failed SQLite operation repeated or guarantee stability.

Steam showed Unable to Sync with Retry Sync and Cancel. Six LocalLow
resolution failures and six skipped downloads were recorded for
Ratatan. The shared compatdata directory and three Lab LocalLow
directories listed zero entries. Three additional probes failed to
list and are inconclusive. No selectable local version was present.
No upload, conflict choice or save overwrite was performed.
[Valve Auto-Cloud](https://partner.steamgames.com/doc/features/cloud)
maps this root under the Windows user profile. The upstream
[tool verbs](https://github.com/ValveSoftware/Proton/blob/proton_11.0/proton#L2015-L2023)
include path conversions. Whether this particular client requests
them has not been established. Observe the verb category before
implementing any mapping. Preserve the current guest and the real
prefix. The installed handler still returns diagnostic 125.
The immediate execution gap is the owned x64 caller and live Linux SDK
exchange on the Air. Neither host descriptor controls nor the file
marker demonstrate licensed execution. Full cycles remain 0 of 2.

| Evidence | SHA-256 |
| --- | --- |
| Build inputs | 14c7576b0959b3cb78270d4d9bacdac383a1d94e43eddbcda6a5eafaf2b23000 |
| Signed executable receipts | 9c172feb68e4e94e3dd68056feaa9da9aac25e504a82fc2e2e9ae253fbbd478f |
| Lab | 5b91a00907319b93932882843e1b9ddf1538b9534c800be72faff172b8176ff9 |
| Exact installation | 473089e08bdff37c9ae7c7c95b751afff1b1e65ffc2f6894affde9a9d7ea17c6 |
| Ratatan manifest | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Upgrade | 986ea4625a84d4355b7628806d7b7a10357f55e0f0c13b41b2a4bf2ee8098040 |
| Launch | 5809a2da29f1db48509e7df57abb3cb17760dec8150ccf2648a823f1edb8ff35 |
| Native startup | 5e84760f26ad0194e0e5d2d22f765227d23b07d79dcb97b3ab2f57a2d1b2e3ab |
| Wave readings | 151223cefd119c8e1fc71f7334ca74d7e22cd73877fa1f3d9a012c9f61267d7b |
| RFB refresh | 1b871dfea23be0567cfe5aa7d1c490e7eed90f34d1a584dd55df69bb014ae431 |
| X11 sample | 62e22d4e2e5932d654992b902bd8ed2b677e6f023e5acaf925444249c2d9fc87 |
| Result | 8b02fa76f8074f31478dddbbcd0b03f649e10a18be3b02e2439a91802e63f9f5 |
| Wine log | 1294ca4198545757d3e23c77ecbeca52c64a77bb1b3d2a99a19bae2516f3d5e9 |
| Terminal | 8d9cff8773c4ad48833dcf2775b73d3200106eb347ccf23d1dcfbd5e80407f0a |
| Windows marker | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| Retention | a3373d9b2bf9fcf9693b11698022cd17146ee9c7fbeb86887dbae50ad1ed29a7 |
| Late readback | 5bdf7b2258f0ebc8bd1e659a1ef4c33fab1a5eb0b8ebce73ba81b047d92ec457 |
| ready2 | b34d916bbbf513693964875d021efa767ba0fbf42e22c13dda45cf33bdc9440e |
| redrawn | b34d916bbbf513693964875d021efa767ba0fbf42e22c13dda45cf33bdc9440e |
| redrawn2 | c29fb08e35fdfd63321356171afe759f2d2b61d5f103a618702e641e7c13e4f4 |
| menu4 | b2bb1fffa75163aa2d78ed9aad823a6ce8b28c32d6e55adebb45d872495b64b1 |
| library3 | abeea641bcef6cbb2926beb6dc8fc2665ddba9a09df00fb0e864fc4e9a2f23f3 |
| owned | 43b7ad666d53ea5e8acc6ef28c535b53e53a4c1cb45466bd08a00941b893b32d |
| wine-terminal | c21e0da970f69b227fe192ede62b66545c841e6df155ad2567413f133a5a6886 |
| all4 | e804d9008129f5d62c8836493660e85c4d00a5e73be7e6167d5e7837bfb54247 |
| late | 418208c0a1be7ac1171c9e0ff47238559035938825759c82ff677e812eca80f2 |
| awake4 | bc056177f05886b2ab44b27282f92284e985203f17d1b53836e68425a670342d |
| final-installed | 4c86e3801b5cd4544d9291785f3729d60ff409163f39669791b4d57487431e48 |
| cancelled | c5295bd31a68bd49918093e37efc2bfa0177ae1b92c9060a84a4172ab249d663 |
| Cloud log | 8a7609cf8ecec0489c901a806a279f22e187801620aa94ef03e7718323370301 |
| Cloud dialog | 2ab15f267c24525cb998bbe0be9d47796c4a5e4d1ffcc6ac0b253f70f5928f72 |
| Ratatan page | 4fa926eef1de94c8082cf2fe45f32951e31bc72edffee8cfabf8943e13a99f9f |

#### Recheck the declared host interface

The same two host descriptor controls passed after moving the declarations
into the guarded host header. The matched ARM64 fixture returned zero
and the no-claimant control returned 126. Neither test invoked the Air.

| Recheck | SHA-256 |
| --- | --- |
| Host interface | fce5f8ffe0ea6e9c8a818fc1e774a97a678d1d2b4aa4de3907c76e166b7ba661 |
| Release inputs | 1152369a5d3d13c1dcf899b74ac8fb23a6bb3179a49c9e9bb652bf69c06cc94d |
| Timeout inputs | 4ed36d8cb76599b2d34982199e2e513edb4ac808533b54532bcbc58e98ad4aec |
| Recheck driver | 89f8258e9ffc41211687183b75fb38524a5ecbe507b7b77991f5e9ffeab6e245 |

#### Build 173 single Play query admission and host controls

Base 0f3695ad5a5fc4825070851780f3edaaacfb5f8b. The installed 172 owner was idle on the Steam Away
screen with no Play and no abandoned transaction. The next single test
keeps the original ARM64 SDK scope open for a bounded x64 AppID query.
The Linux wrapper uses its existing descriptor. Only the first shared
x64 Ratatan capture with matching Linux client AppID, successful SDK
initialization and subscription observation can bind the armed test.
The native Lab keeps the Wine preflight, its own signed fixture and
one fresh private prefix. Only fixed 24-byte frames cross this channel.
No SDK handle, account data or game file is transported. The guest
wait ends on close, native completion or a 120-second limit.

The macOS LinuxRunner harness ran the same wrapper with a controlled
SDK and synthetic host fixture ID. Its native caller exercised a good
exchange, wrong sequence and unarmed path. The controlled SDK recorded
one init and shutdown per case. All wrappers returned diagnostic 125.
An independent sanitizer test checked close and foreign descriptor
refusal. A stale test variable initially failed the warnings-as-errors
build and was removed. The checks do not execute a Windows game.

For this experiment only, select tests/LabAirPlayQuery.swift in place
of LabOwnedTitlePath.swift and import AirPlayQuery.h. Compile the
bridge with IDECK_LAB_AIR_PLAY_QUERY, the owned PE with
IDECK_OWNED_APP_QUERY and the linked owned-x64-query.c, and the ARM64
wrapper with IDECK_COMPAT_STEAM_SDK_PROBE, IDECK_COMPAT_PLAY_QUERY
and IDECK_COMPAT_AIR_PLAY_QUERY. Preserve all pinned dependencies.
A successful response would establish a read of
[the current process AppID](https://partner.steamgames.com/doc/api/ISteamUtils#GetAppID)
by the retained Linux SDK. Windows game authorization, callbacks,
rendering and reliable game return still require independent evidence.

| Evidence | SHA-256 |
| --- | --- |
| Build recipe | ce5e23a71a159616e9f6cb2a4e5544148da508097533e8f0132e78f21701884d |
| Target recipes | d8834bee59406cb865d36d4b8ea89c813a2b389d97a051452c61605fa81c01d8 |
| Preparation | 9ffd422a136a2aae26e37d0b446372b62dddc5bfb4aa5d226b7d05364fa8a38f |
| Package | 16ce16af436fa44d70cb5fa238df9e26d1a5d9518219c7071c68c0be8d0d2fcf |
| Signed receipts | 69cce674f4b7749ff6fa024c0ac5ed5544e3c276980b475096a7d314ede0f974 |
| Signed Lab | e439faf374f33d32168b3ed077b6e38c8c285013f1ccb9538ac56a955b55a62d |
| Signed helper | 23ca3af158eebb20f7c331bdcbd604f58279dbf1efcbfdddd11bb8947258b196 |
| Frontend | 09655393bc98fd1b9ac56c242e8ff4ef7aa4d6f775020dd0d87276839d78fce8 |
| LinuxRunner core | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Embedded Wine | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| x64 test | c5fea8208e15180c56dc6997abb8f462a7001de8e8983ba5e8977fc4eb686550 |
| ARM64 wrapper | 4ce69343f03d68f79cff52ddc3859d0ae2112fa6873d939630befdd9af8570b0 |
| SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Guest libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Probe controller | e9591d794b6443cf582624b095c822512dfbdfe703783a5ab224f4d7153c2839 |
| Independent close | a59a1ba7da3e6ff2d3063122bdb3922a51399d6c3143fc70bf57a5efff14d864 |
| Close binary | 0c8593f357dc2615946101af33a12e2f857a80fc531ac9866157d0901d6d9224 |
| AirPlayQuery.inc | ff41507a6a45659b4694065120fe8dbf1d9e7773ff82e7c93c15a639ccdbf905 |
| AirPlayQuery.h | 72dad332d79aadaf680c7d2e58a726740ec79bccfade00e837fe11c28f084199 |
| GameFilePolicy.c | c9ba04165bdea7232603d8bbfc66256f17b1859d3a928d48156993bc9c3ddc50 |
| GameFiles.c | e4a70a64800d2846215d2278189f9b6be8e315b9eb23fbdfd8c3557b643019cf |
| LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| ToolInstall.c | 4afbfc18818bc471897d637d9a4d207b274bb38d6850bc9f3ecac1a2c1f80edf |
| compatibility.c | cf5e659bc97cd282f246e07d57ce9220a0c2df376ab207138a13d6501506f49d |
| steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| SteamPlaySDK.h | ce16ce38d3836b4eae4670eeb27ccacdde4ed5dd32c0a12f85a4d84365c80a06 |
| windows-title-prefix-readback.c | 541f3010ad351bf8295cd26a608f83ab8df1401eb209bd9f876c0649da455dad |
| Windows caller | f2c0e7f089cb5338ae5980a1ea9af7a0e0722d3b1b7f07a04a21be142cf45a4f |
| Native control | 18de22bfdda297eab6b6cec0c6c2effefc999a15fa8e8b9867c4ba8f6071f7d6 |
| match result | 955fad4021085b9e08e4884c73591cec87c87b0569b6c485a7ce4ac1b51cd1b5 |
| match host | 2da857879f3b04ebcacaa12896b65e7407442ccd814203d86751b239895b5576 |
| stale result | 5fc13a5c248fe7abcbcd638c14f796ca3427f4424f82339d6a1e560dc31d0589 |
| stale host | 698e27f40c59cf94ca27180ae11e347d659ff1fe8287672ae68ab51d190ff682 |
| unarmed result | 538aac4dd9d978f61915b2c0e00b4eac36f11176bccbb70719f8f4a9ef18d740 |
| unarmed host | 69d8fbfafa5f8be404afb18cff8f97c5d944d215797feaebf4e1ef166a02e4c8 |

#### Build 173 on Air verified a Windows x64 to Linux SDK AppID round trip

Source checkpoint 3a8e68f2649013e20c89c150f39ff639be9388a4 with the
preceding package's exact inputs. The identified idle 172 Lab was retired
after a graceful signal did not end it. The signed Lab and helper were
upgraded in place. Ratatan's manifest matched across installation.
The selected Air started 173 under PID 57186. The installed guest
wrapper and SDK matched their pins. Wired input navigated Big Picture
Home, Library, Installed and Ratatan, armed the bundled x64 test and
enabled JIT in the Lab. Prefix stage 6 succeeded with zero Play requests.

One green Play tap produced one tracked waitforexitandrun at 04:34:29 UTC
on Dec 16. Cloud showed Out of Sync. No conflict chooser was observed
and no save was manually selected. Steam removed the tracked launch
at 04:34:34 with tracked process exit codes -1 and 0. The marker and
native test receipt are independent of those Steam log codes. The
real SDK reached stage 9, matching subscription and AppID 2949320.
The shared PE observation was 0x8664 with status 0. The separate
compatibility prefix check remained -2. The Wine log recorded a 2 GiB
reservation after larger attempts failed. The owned Windows test
returned status 0 with query phase 7 and sequence 1. The first go-ios
AFC read of the reply failed with error 1. CoreDevice copy from the
same prefix retrieved both original 24-byte frames. Both matched the
expected little-endian fields and the prior terminal receipt was
identical. No second launch or permission change was needed.

Wave 2 remained live. Taps switched to Game Info and back to Activity.
Pointer jobs rose from 6 to 8 to 12 without a failure. Late health
sequence 84 still showed one capture and one SDK observation.
The test supplies an owned executable and reads GetAppID once.
The game was never started. Its Windows API initialization, callback
delivery, rendering and exit are unverified. Next discriminate whether
an asynchronous call issued inside the original Linux SDK context
can deliver a typed result to the waiting x64 caller without sending
client handles or user data. No qualification or scheduler change.

| Evidence | SHA-256 |
| --- | --- |
| Signed package | 69cce674f4b7749ff6fa024c0ac5ed5544e3c276980b475096a7d314ede0f974 |
| Admission | 9607d005b37e4e6bc81cb23467c7c86f786812727988f2bb2166c2a13d2bdcbe |
| Manifest before | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Manifest after | d0355937df61e40466800edbc4ee39162027eed0dc320cb84f2161e39224a6b1 |
| Startup | b039c764a57e811d28532b3a67498caa1998892d2c1a9841d841298a19296dc5 |
| Installed wrapper | 4ce69343f03d68f79cff52ddc3859d0ae2112fa6873d939630befdd9af8570b0 |
| Installed SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Armed health | 15a2360be65204deaccab95c5f9d907530c2c524a6a556d67499f1febd9afa60 |
| Prefix | 806d828d4acec09dd802b306d46a6db636a5d3c17a9ad0076b3438a1a7df43a6 |
| AFC error | 11e409a141d4f4ab72c1a78ab6dc179c69833c5129a5845e967c69d3cc4e30b7 |
| Readback procedure | 7f8b19dbf358193c9a22fcea4aef8cc0672793841a0e7fc3a9305436becf0107 |
| Post-input health | ffcd096942d8443f3a55a00a34804c17560768fe91cf6b4291ee2adad5c3e3e8 |
| Steam process log | b39b6f7f83737a0f5457db267e17ed9a25a6a184fa76a6aa40652e905dfc94da |
| Late kernel log | dec341ce2b7fb8fa38de5183770d5b838095a08ee5eba323bcc75615725166be |
| Final observation | 6a622ecef364adf4943c8fd26a0a30b679c69c029c83b97203ea89991debca90 |
| owned-terminal.json | 02a98dc5b2b2509a9627e6c1f2657c58bb7fef6c86d2355d99f1c1325fd4ad29 |
| verified-marker.bin | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| x64-query.bin | afca69c11979efc039e0beb054296ce48871c9a981ca2a90260c95f58a6b79e3 |
| linux-reply.bin | 4ef4d317f88dc5ac3626c37c5fabe6d58c1b54c075164cb07acea3405d90c7ec |
| readback.json | 42cafed9a209949ceca83289618c1a6870752348ed623b3a735d2f15238c8c9d |
| owned-health.json | 6057cb183ce1215f8695423f8a960e6e875c4963b11cc0aa6beedcab42037f6f |
| jit.private.log | 67d13d263ec393734ec86edc081134649d09ea3926cec4e49d7dc0a9428b1d65 |
| Screen current | f67231457b06c9ffa9ec9c9efd679834d9f2e128a495e02bc94e6a1bb5ed9ab9 |
| Screen menu3 | 2e9b31498d14415b00402f7e34bfec1ee659dea15d426fafecc04acad60106dc |
| Screen grid2 | 08ca9add408e0dba39d07612c480fe6651aa0a1f6720a33ab4eb441157b58e0c |
| Screen page | 1bc957cfb56a95afaf885b2c5db059dba3d9cf6974863a908fefe3fc2224d08c |
| Screen prearm | fe44a4707bc4e0ca251255b4458697549f0847a984bec784f457ba9e8c5e4be1 |
| Screen armed | 99a3b446f81f9cdfa128e93b8634e4a1e6986af01763ae886016a212ac07d107 |
| Screen play | e785923215597eea52a66487a90db3aebedd9948f6576b7005d7518541cac43b |
| Screen launch | 3c7ab066e938cf010d46bd922f490df0e5b553d65fb570a91133f0c9c3933392 |
| Screen advisory | c3146fb6ecbb66ccc29786fd66c0d501bf27de833291854223a3a0ae5bc01065 |
| Screen gameinfo | 68d13d5e552ba37633b39b680806bde116bc41d064f0f5e2230a981d8dc095c0 |
| Screen activity | 07d48eeacc26ac791855b0d968fe3f2e963b6d73e2a92fab9b7f65c5f1ef129d |

#### Build 174 bounded manual dispatch and negative controls

Base 8b890e532aca31b77d87367c128df08684604d02. Build 173 health advanced to sequence 138 with
one Play, unchanged input and no frontend error. A comparison of
the installed game manifest before and after the diagnostic found
only LastPlayed changed to 04:34:34 UTC, the same second Steam removed
the tracked processes. This is no evidence of gameplay or a save upload.
CoreDevice listed zero entries in the selected title's shared
compatdata/2949320 directory for this same Lab owner. The missing
pfx explains the separate ENOENT on the canonical prefix. The
owned control uses its own private test prefix. This observation
does not establish what caused sync to fail.

Build 174 uses a separate instrumented version of the owned x64 test.
Compile the Linux wrapper and Lab bridge as in 173 with the additional
IDECK_LAB_AIR_DISPATCH definition. Use tests/owned-x64-players.c
for the x64 caller and tests/LabAirDispatch.swift for the Lab control.
The existing one-message ABI now has distinct request, success and
failure tags. The Linux thread rechecks the original SDK AppID before
requesting [the aggregate player count](https://partner.steamgames.com/doc/api/ISteamUserStats#GetNumberOfCurrentPlayers).
It pumps [manual dispatch](https://partner.steamgames.com/doc/sdk/api)
for up to 300 frames over a 15 second polling budget with at most 32
messages each, pairing each acquired message with one release. Only
a completion for the original 64-bit call, correct callback 1107, size
and successful result may send a count. Handles stay local. The
[SDK definitions](https://github.com/ValveSoftware/Proton/tree/proton_11.0/lsteamclient/steamworks_sdk_163)
were used as an ABI reference. No Proton runtime was installed.

The private build recipe initially expected an earlier installer
anchor. Correcting that anchor preserved exact 173 to 174 hash checks.
The same ARM64 executable ran in four isolated sanitizer host controls.
The controlled SDK returned an unrelated low-32-bit match first, then
the actual completion. The caller accepted count 37 only on the valid
path. A wrong callback type produced error 7. Stale and unarmed tests
published no reply. All four shut down with wrapper result 125.
These controls do not test a physical SDK callback or Ratatan itself.
Next read both frames from one original Air Play and verify input after
terminal publication. The Windows game-facing client remains unproven.

| Evidence | SHA-256 |
| --- | --- |
| Build | 26bd110466b48f1f4d4266ab2c9346cdc54783331027f8066a20655dafb3aded |
| Target preparation | 4c1466eadc41992b9f8a05161fa2f5bd1dae257ba97d073731a8df0130d95b57 |
| Prep | 4c5fd08f776a15e03a0225cbe22bba8b58addb46ac313aa5de04fcd5d06f441e |
| Package | 049fb585324940e7a688af89cb591ec2109ff3893fa366b86d3cd1c23b2a08ff |
| Signature | 3e0d0a1a035b3d6fe97ad96a9b75d8dfdd2ea81eafca8cbe46403041904eefa1 |
| Signed Lab | 4139d76df9cace5aa6570ff24bb3d5d95bb6b00ab1dd33ba0675f9bc114b5738 |
| Helper | 5fd6aac4ca13a6f4c5406f453c15a254d7b7daa73dfb779b6b15ac6d450359c0 |
| Frontend | 598e3d3086c5b9d504c2101f118a9dd5c96cfaf3b9d77e5838c7e2722380f004 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Embedded Wine | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Linux SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Swift caller | 9fd29de5649daed8cfd0d521c2338e56aeb58e056ed6ab8f339131e0f34cd464 |
| LastPlayed | 9ce75b5d6be692539b528874d288bfbff2462cd54894ac2cd557f8029a34c63d |
| Retained 173 | 286dff389d8d636035bf19b8a3c51d4ce8e48797646f4d38cc2d91df124ea66c |
| Matched prefix health | 3fee3e03389c1f940fde74a9b1a8bd477cb22583c8bb0257ccf190b341c1a6f4 |
| Compatibility listing | 1cdf1b91408b452eae429d844158482199bfcab33f627a3a72671af23618c8ba |
| Prefix observation | 49ca129cbd0dda09e6f47783f4b8ab70c6c0cf8ea3ac402093560687a2cd6517 |
| AirPlayQuery.inc | 933fce224696c2e6f8681759bfb34743ab6d31f79271253aa78f576037db2d12 |
| GameFilePolicy.c | c9ba04165bdea7232603d8bbfc66256f17b1859d3a928d48156993bc9c3ddc50 |
| GameFiles.c | e4a70a64800d2846215d2278189f9b6be8e315b9eb23fbdfd8c3557b643019cf |
| LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| ToolInstall.c | e595ebc3e64d1d64752c8e0d126a61589d817fe858aed49b7e5c6d8ff90a8347 |
| compatibility.c | 867281142181928637e50ba77f60e11649f1f3fc4611f01224cf7d5b70fb809c |
| steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| PlayDispatch.h | 51e7c5b7c7feae0e04bf75649b8e35bbd77f90b7c68507ed83d328c4ab9eb906 |
| PlayDispatch.inc | 00df3d2648d96fa73090c5a737573a8675babe289e16874866762570babec40a |
| SteamPlaySDK.h | ce16ce38d3836b4eae4670eeb27ccacdde4ed5dd32c0a12f85a4d84365c80a06 |
| windows-title-prefix-readback.c | 541f3010ad351bf8295cd26a608f83ab8df1401eb209bd9f876c0649da455dad |
| owned-x64-players.c | 5b02ba5b63a1057e31c239917cdc2892fb6d5e0726baf09d348d91c4785c70d0 |
| owned-title-path.exe | 1870b9e491a2bb935470c35ccfa90404579824bf8ed6d874e939b0502f4b26fb |
| ideck-madeira | 548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c |
| host-controller.c | 163d763f38d7065a0ac29eda1a72b35d3af867624e5a16b817d4773a66ec4832 |
| sdk-control.c | 0172cda06d5c562aa523f5b3589626eda7451ac205d5b8fa524bfdfc5f94c0ea |
| control.py | 18a503584dfe4e665c5ce11c3efecc976353fde497defcb5ea13dbed29b2d68e |
| check.py | 9410ebb2a11bb3c3c741e7d22108ab27d2a35fbf02182b5ca78bfbc0db222d30 |
| match control | ba2f1a9a775d947dda732ed188f3991219c15b333fbd9715b8de5469e0966afd |
| match SDK fixture | 51eabeb5278a92786afbe3152856288fb7e7696f81e4c81856eab51f26797451 |
| match log | 955fad4021085b9e08e4884c73591cec87c87b0569b6c485a7ce4ac1b51cd1b5 |
| match response | ea02c09677084b44e1828c65bb4cbb136f90aafbc8227f58e65efda46d79e92c |
| wrong type control | fe0d4c8c4736c55f42fa300a6d61260cc71ced10f435ff536e035b70ccf4008b |
| wrong type SDK fixture | 756e1674ccaca7130f58348e50ce3896371ca48fafe9dcef191a2d868711901f |
| wrong type log | 838b7a180998550c8353da76bafaf78512e90c5f42145fc6f8ff42606fe9407c |
| wrong type response | 6d186d982841edda7800bb50eda6e0f00bf648355287130b0018ab769234cf58 |
| stale control | 047fb15e02df98b0d7361d2fbed68642c863a33981f54034159a843bfaff60c9 |
| stale SDK fixture | 51eabeb5278a92786afbe3152856288fb7e7696f81e4c81856eab51f26797451 |
| stale log | 5fc13a5c248fe7abcbcd638c14f796ca3427f4424f82339d6a1e560dc31d0589 |
| unarmed control | 859c0bdf1f207e2b0c669aee0aaaa96d725e5324f2bf297f3683b87913cce038 |
| unarmed SDK fixture | 51eabeb5278a92786afbe3152856288fb7e7696f81e4c81856eab51f26797451 |
| unarmed log | 538aac4dd9d978f61915b2c0e00b4eac36f11176bccbb70719f8f4a9ef18d740 |

#### Build 174 Air manual dispatch reached the x64 caller and Steam remained interactive

Implementation 1e011a126f383c48735a838b29617ef2c7995eda with the prior
package's pinned build inputs. The Lab and helper passed strict signing
and matched their unsigned ARM64 code hashes. The idle 173 owner did
not end on the first termination signal. After a new Away screen,
two matching activity and input checks and identity verification, only
the old Lab process was ended. CoreDevice installed 174 in place.
The post-173 Ratatan manifest matched across upgrade. The selected Air
started Lab PID 57793. At observer elapsed 198 seconds, health was at
wave 2. Both installed guest resources matched the signed package.

Wired input navigated Steam Big Picture Home, Library, Installed and
Ratatan. One screenshot connection closed during native setup. Reading
again showed the callback dialog, so the tap was not repeated. The
Lab prepared its independent Windows fixture prefix through stage 6.
JIT readiness and the arm receipt preceded Play with zero submissions.
One tap produced one waitforexitandrun at 05:08:45 UTC on Dec 16 and
one capture. Steam stopped tracking both processes at 05:08:50,
logging exit codes -1 and 0. Cloud was Out of Sync. No save picker
was seen, and no save was manually uploaded or replaced.

On the same attempt the SDK reported subscription and matching AppID
at stage 9. The validated PE was x86-64. The embedded Wine log recorded
a 2 GiB reservation. CoreDevice returned both 24-byte frames with
generation and sequence 1. The request carried 2949320 and the
successful aggregate player reply carried 29. The pinned wrapper
only emits that tag after the matching type 1107 call result. The
host fixture's separate count was 37. The Windows marker matched and
the native terminal reported owned_x64_callback_verified at phase 7
and status 0. The same wave 2 stayed up. Following Game Info, the
first Back scrolled up and the second returned to Installed showing
Ratatan. Pointer counts rose 6 to 8 to 14 with no failed jobs. Health
sequence 80 retained one Play, one SDK observation and no guest exit.

These are two distinct communication experiments across 173 and 174.
Neither executed game.exe. The 174 canonical prefix still returned
-2, and a new physical listing showed an empty compatdata/2949320.
The current publisher is called only for the isolated test layout.
Next connect title-scoped prefix preparation to the original request
under exclusive storage ownership. The unmodified Windows SDK still
needs its client factory, pipe, user and actual callbacks linked to
the original Linux Steam. A private aggregate query provides none
of those Windows interfaces. No real game return has been verified.

| Evidence | SHA-256 |
| --- | --- |
| Signed package | 3e0d0a1a035b3d6fe97ad96a9b75d8dfdd2ea81eafca8cbe46403041904eefa1 |
| Admission | f90f2af7fc062f5322f0305cdda67530d4060ffb7b3feca7b7d1e06b153bbc0f |
| Manifest before | 9ce75b5d6be692539b528874d288bfbff2462cd54894ac2cd557f8029a34c63d |
| Manifest after | 9ce75b5d6be692539b528874d288bfbff2462cd54894ac2cd557f8029a34c63d |
| Startup | 35652e801cdfb32746dffe27becb4cfcdbd74328c381c5c2a3cf25b4c56cb4ab |
| Installed wrapper | 548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c |
| Installed SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Armed health | 98a77c5de4631002f73692b5e6b59f8ecc77bdce9f116a453353d749ce68adde |
| Prefix | 5269432dce84b443fe0156173420ff6f2956b85495efd5560b8792c35ce72d06 |
| Startup progression | 9caf6bc6e4882e4da1f3646d3fcd2b226b20ea97088507629c36d45f62a1cbb2 |
| Compatibility directory | bbd5ccdfa1792e59ec97fe402d472b880e5273cac9976630c84612331a8bd302 |
| Prefix health | 580689b05ddb115b19e33b8873415644bb3f5f1dc2f7973fd735e8bc9a27e352 |
| Prefix summary | b467254bce9c23aa5634317f79f42a2c5af2d0b4ee1e1e16b67535e4a0e84aaa |
| Readback procedure | 4abfbe9ff0196228c5a5225902a56de2a4880e6514dcc79073c630948089a041 |
| Post-input health | 392eb8c9c817ddf206afc0c1a9cd1da44dc68b282fa8f7552c25893d285329d3 |
| Steam process log | 62df8dd83e69758a5d32ebb24ee7834ed91ae8fadc70495af3b0776bd9ef7d35 |
| Late kernel log | 5807831214603657535015340a088c5f89fdd3f3978e7c121c16968d0996c597 |
| Final observation | ecb5f41cd5b99f1c2d1a2850e940be50f6536d951a4aa9780ca689c6fce8c957 |
| owned-terminal.json | cef97db0e77f88caeffb86fb07194f9273f5aa42cb0380dd694eac1f69150e1b |
| verified-marker.bin | bce1cfbe3b7c78ea7cca13f52220f329eb4e3d0d6330d3f17ce9e10d13f9d9b4 |
| x64-query.bin | dbda3f3efdda24086312411073abeebffd8ccfab555e75e88154beedf0530ab9 |
| linux-reply.bin | 83c6352ef485f710192041d149aabbf653dd644db68b4bb0a4d42d00fcb4e94b |
| readback.json | d9f0ce92c006ebe79dbbb6d9388e180851b679f134918e7000917395c428a064 |
| owned-health.json | 15a0259a3319bd932dd7ce2fceda729d4c7f4d58d21cabbb7311d0462a737ae9 |
| jit.private.log | 4cebd6df1f3b0018c63cbc7bf0ad3d25f7dfc79729a9af41e3b113b10855a919 |
| Screen 173-again | 9bd215d1b64d8153788229f6a9520fdfbdce1f1cd32665aa8b1870548380d5ce |
| Screen front | 58f3a49cb56ed3c2e0d7e8f1b47b96920f3c5203e4abee5739aa47dd076ca458 |
| Screen boots1 | 6ddcac37a90b0ca4c5bc8564d666d80e2ea4b47a34d8ee3c02685a4ebf0e0c95 |
| Screen menuready | 7d86ab4a2fd320cc0f28112d491aadd1d38e6faa448ed085bd47e8599c26f43f |
| Screen cover | 4ef9e818ab45c446ab14190857ea6163184e330bc93cbb9f2e8e4d6f95d654d2 |
| Screen full0 | 5d60978725a4e66b81b3dc6541941efa850019ffbbc0f09b5b86527748f3a3d7 |
| Screen prompt2 | dc492d3447119202cb0b73e004de659827fc86c06384b2a3d3ed3f49a70a403b |
| Screen armed | 9c2e73843a437258d1406277c2c24e1a28dc38ca6cf9c1bd8c1e816622d2073f |
| Screen play | 59659a43cc14341bc0bab00d54a8dda1a0bccd4de5c76c941a131e073ba98186 |
| Screen launch | a1d2f32697c7b948b38fc7a3183452aef759bd58c86c4f6753ef48d93a3892c5 |
| Screen post | f77bc1a1dbabd2257eec233cfcd1da0e3dfc8db0cfadf7aa5ed7ec09256eec9e |
| Screen back | efedb259e51c0987a0d1c4cb0bb275b951ebec2e0fadabe2da53b15e38913d19 |
| Screen gameinfo | dc234f3765266e10d5adfbad766ed676f5f75c38f098cac8e3d63f9bb70acce5 |
| Screen library | e792cff954836708220c2b2c7248693bd4c69e3543f6313136197e744eec1aec |
| Screen installed | ce1fa78763e7715b5bf095c67f3ba1f110e02c59e53810d68cee8590db30cf48 |

#### Bind an original shared Play capture to a canonical prefix under exclusive storage ownership

Base 1e011a126f383c48735a838b29617ef2c7995eda. The two physical
-2 observations identify a missing pfx. The existing native binder
only had a caller in the isolated owned test. An optional native
IDECK_LAB_PLAY_PREFIX API now retains the actual shared title handles
at capture and serializes the final prefix check and publication with
SDK receipt retirement and discard. It requires a matching x64
waitforexitandrun capture, sequence, AppID and matching subscription
observation. It accepts an already extracted private template from
the embedding. Publication uses the existing no-replace binder.
Reopening verifies the pinned prefix, title, executable and working
directory. The caller must still exclude external writers. This code
does not start Wine or establish Windows SDK authorization.

The clean branch and current working sources both passed the host
sanitizer test with the exact 174 template and a self-owned PE under
a synthetic request. The test covers missing or retired observations,
unsubscribed context, mismatched sequence and AppID, competing prefix,
removed executable, canonical publication, reuse and prefix substitution.
The policy compiled for iOS arm64 in both configurations. The initial
legacy concurrency test wrongly enabled single capture, so a pending
slot prevented its 513-inspection assertion. Its normal capture-off
recipe passed all 48 checks on each source set with the new prefix
option both off and on. No Air data was changed in this control.
The installed 174 app does not include this later code. Before device
publication, establish exclusive access to the target prefix while
the original Steam Play remains live. Check the unchanged game's
Windows client initialization and callback path separately.

| Evidence | SHA-256 |
| --- | --- |
| Template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Owned PE | 1870b9e491a2bb935470c35ccfa90404579824bf8ed6d874e939b0502f4b26fb |
| Prefix test | 428e997f50ef46c7a45ea43cfa87e0cba546d13124d43bc83dd8b7bf5149a00a |
| Host build | b3b0fbc5403dfe2d86e638aa0a513ff5cb766b96eca16c335c287f005f045856 |
| Regression recipe | 783911fe399d49fc4091282654e7d4bd4dd4cbf8cc64827b194f4e5df6f09150 |
| Incorrect mode trial | bed3ca60e909024773c65e6932e88c21ed52a82e990195f7823a8f0f082307cf |
| clean TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| clean GameFilePolicy.c | 3da9745da0e6b55d7f40085406b2b00ab27be50905fea2cf0c752d328163f72c |
| clean LaunchProtocol.c | 7a4bf62c2031f2344b18b4f1f527c0b05d34ff7c8c8a77d408c96de0ff0abd3b |
| clean WindowsLaunchMap.c | 5e2895e3a0e2e85d78c547717110deee81268676ce626688d50701167c11699e |
| clean GameFiles.c | aa70cc70fcee6572de93e8cd289d58c0ec6fa53f6d59fe948646c1b344c4ebef |
| clean WindowsLaunchMap.h | 6fdc9264be177f8c68f091b2fe2b79a2abe545177e255e8fcc3e3f446b9f7cb4 |
| clean GameFiles.h | 9d834338f2bb58a4e3fb8f98397ba17cadd231886b0968f0343e369a3bea9a0e |
| clean TitlePrefixBinding.h | c3531e8aa47ba40ee4e82509d4d0cee028f23202f6639a360360d651f2a1267d |
| clean LaunchProtocol.h | ef521fd8073150e7f5f1b48adcfef46cebcc946095a7c5808544ba2c1c90a601 |
| clean GameFilePolicy.h | 388b09a7b06a445ba273eca1c555b429d45d1872486e30ed928f650873b1293d |
| clean host | fcfbfbde67399d22172c265bb6768810ad4b0f61596fad02d7d41e1dfd5b2c65 |
| clean host.result | 130cc32772e1d7a82ac01f3003b74006bcd4134b4f9d745a558ebb052837e70c |
| clean GameFilePolicy.o | 328d1771321e79ef14c8fb637681ba79afc5da151037a437fd654259606591dd |
| clean regression test.c | c3c0a42b1a6c4e063002fe193e75ecc3e0975fd299d9d6d78060768089854f46 |
| clean regression output0 | b4633e6d4f66f79875a325cfae9e69808c15b9f3f7a753adb876a05486b07440 |
| clean regression policy0 | 3d1deaa77a357f3a52394979cabeebfa2b91368c735e18225cec0d01ea3eb0dd |
| clean regression output1 | b4633e6d4f66f79875a325cfae9e69808c15b9f3f7a753adb876a05486b07440 |
| clean regression policy1 | c88c71fa1ac0176b29baf8d103db2e7761a2294e001ae943a01a74077b22f235 |
| working TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| working GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| working LaunchProtocol.c | 7a4bf62c2031f2344b18b4f1f527c0b05d34ff7c8c8a77d408c96de0ff0abd3b |
| working WindowsLaunchMap.c | 39bdbb8203d1f86d2b0692d5fe4bd0761d8401eb211ddb03a919c3e9c43910cf |
| working GameFiles.c | e4a70a64800d2846215d2278189f9b6be8e315b9eb23fbdfd8c3557b643019cf |
| working WindowsLaunchMap.h | f44c2f1c57a3ed5d731b866dad12847743ed1cc4591ad92a1367c038391dbb92 |
| working GameFiles.h | ab2f9cae907ab01da0c6aa0056865a7976b09dd1fc9abb66e66701f1614f9756 |
| working TitlePrefixBinding.h | c3531e8aa47ba40ee4e82509d4d0cee028f23202f6639a360360d651f2a1267d |
| working LaunchProtocol.h | ef521fd8073150e7f5f1b48adcfef46cebcc946095a7c5808544ba2c1c90a601 |
| working GameFilePolicy.h | 388b09a7b06a445ba273eca1c555b429d45d1872486e30ed928f650873b1293d |
| working host | aef7cf3dbb03e84ff05e08fedac28ae5275b6c8fc6e147611378bf99fdb3e50e |
| working host.result | 130cc32772e1d7a82ac01f3003b74006bcd4134b4f9d745a558ebb052837e70c |
| working GameFilePolicy.o | bc3beae38e5484f25d51aaa579b78dbc4ee6e104f0b45305fa7d875f11dda0f9 |
| working regression test.c | c3c0a42b1a6c4e063002fe193e75ecc3e0975fd299d9d6d78060768089854f46 |
| working regression output0 | b4633e6d4f66f79875a325cfae9e69808c15b9f3f7a753adb876a05486b07440 |
| working regression policy0 | 2b70df9b14aa8fa6cedfc75987e2b29287f2a41cb0cb96ee7a397ac9c57d0bde |
| working regression output1 | b4633e6d4f66f79875a325cfae9e69808c15b9f3f7a753adb876a05486b07440 |
| working regression policy1 | e840bbb80169aac0b838063b1f88b3ea7fbf94a6e260e679233d78b59c5381c2 |

#### Build 174 retained health after the callback test

A later read on the same physical Build 174 launch retained PID 57793
and the matching startup hash. Health advanced from sequence 80 to
116 and frame pool calls from 226 to 365. The frontend remained at
wave 2 with no recorded exit or error. The Ratatan process log hash
did not change. Input remained at 14 pointer jobs and zero failed jobs.
These counters add a retention sample only. The last direct interaction
was the return to Installed after the x64 callback fixture. Keep that
owner intact for inspection. The host prefix changes in 3e25272
are absent from this installed build. The next device trial needs
exclusive title storage and a verified Windows-facing interface to
the original Linux client, with no second login.

| Evidence | SHA-256 |
| --- | --- |
| now-startup.json | 35652e801cdfb32746dffe27becb4cfcdbd74328c381c5c2a3cf25b4c56cb4ab |
| now-health.json | 6521f54464ec9b2f3017b1f8d8a7896c84711cee5b6212edab937a20865455e0 |
| process.private | 62df8dd83e69758a5d32ebb24ee7834ed91ae8fadc70495af3b0776bd9ef7d35 |
| kernel.private | 9851e3d2990c4118dcd84e47fcaa24aad39d9c975948d614216bbd681b405629 |
| summary.json | 81f7f1781fa9f981a7f451f533f63db2f495c06fcfc19160ec5f2422211bfad4 |

#### Build 175 scoped writer exclusion and original Windows SDK admission

Base 35fe40a4e482417118904757bcb29ad231712327. The wired Air still ran 174 with startup PID 57793,
health sequence 249 and one previous diagnostic. The physical prefix
directory was empty. The actual game and its x64 plugin were read from
the shared library. Neither is bundled with the new Lab or changed.

This build tests one question. Can the unmodified Windows SDK initialize
during the original Linux Play when embedded Wine has the real title
mapping and a newly seeded prefix? The ARM64 wrapper and genuine SDK are
unchanged. Use IDECK_LAB_TITLE_STORAGE on SharedSteamLibrary and
IDECK_LAB_PLAY_PREFIX on GameFilePolicy. Select the LabTitleClient
C and Swift tests in place of the owned path test, with TitleClient.inc
and the owned windows-client-check.c PE. In this isolated build the
guest mount restricts modifications to the title and prefix from the
first mount, including ancestor rename. It leaves Steam's manifest and
other ordinary locations writable. This is scoped writer coordination,
not a general sandbox. A nonblocking native lock on the fresh private
prefix stays on the same inode through exclusive publication and
until Lab process exit. The publisher refuses a pre-existing prefix.
No untested prefix is silently reused. The guard also restricts guest
Cloud writes to this prefix for this Lab run. No upload is inferred.

Two temporary LinuxRunner mounts ran the same ARM64 guest control with
the clean and working source. Read and unrelated create succeeded.
Truncation, creation, deletion, directory creation, parent rename and
title update returned read-only errors. Initial host linking omitted
the native kernel logger. Adding that existing dependency resolved it.
A separate sanitized host test using the signed-template input checked
contention before and after publication, matching title inode,
retirement, and refusal before the SDK observation. It consumed a
synthetic event with a self-owned PE. Xcode warned that library objects
target iOS 26 while the project links for 17. The selected Air runs
27.2. Older OS compatibility is untested.

The PE calls the installed Ratatan plugin through its absolute Wine
path using the documented flat SDK initialization and checks pipe,
user, AppID, login and subscription if initialization succeeds.
It reports numeric stages only. It does not relaunch a second client,
supply a ticket, modify a Valve DLL or start game.exe. The real title
will still require a supported Windows client connection, rendering
and input, and a normal exit to the same interactive Linux client.
[Valve initialization](https://partner.steamgames.com/doc/sdk/api)
and [SDK result codes](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/steam_api.h).

| Evidence | SHA-256 |
| --- | --- |
| Earlier active Lab | 20468e45cf77fc4bbf58a1b8f8a0e0d49fba66175dd68950567af4ef96cf7ca8 |
| Existing SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Installed executable | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Old manifest | c667e4864bdbc6905318fc5b152dab658431d601e1a55a62ba6758f27730f513 |
| Old prefix listing | 0dab63d36b290df54648d43e90ad08840aa78d79e4921614c86d3833a89ab052 |
| Preparation | 89de6fe2a130b7ef2257938421411ab87c359aaf3d5d3844f10c4874752a6002 |
| Archive inputs | 81e597d88bb2d5531b8c6bee6ea1042fbd40f87c21d9dc68cfe2c83adfe67e8f |
| Package | 4b3f534a9fac7e392790baf18d63d2ab818af73a371a73a753c10ba341f5913c |
| Strict signature | cbf8107ff6ac9ba8cfb1fb5dca89ef86fada4f5e309e49e85af0891539ae3ab2 |
| Linked code | a9b8d9cccde361e28a1cd2da0fd006e01e611c4eba35219d3d23ef45346b89cc |
| Signed Lab | 3867ebfda93bdab0fada47fa7ce7a5313050cef4b3ca624ec5e94518d829f593 |
| Signed JIT helper | 102ae197bb226d44ee3407a04cb9039c88c16b2fb58b1c1bfa1791aafda8f4b7 |
| Frontend | 96814e22528594db8ed20e21194784a1d835d099a020fa8e59f9389ec284093e |
| Wine | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| FEX | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Guest SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Wrapper | 548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c |
| Windows caller | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| Wine bridge | b0cab62ecf51076da696c7f680008cf2a178e79b921a54a8bd8cc5429fdb6d54 |
| Binder | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| Template extractor | 93f2b742a2f7dd65e45ae511eab6f1b01909bb05c684deff0fd2c6e29a6af5a0 |
| Mounted source | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Policy | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| File identity | e4a70a64800d2846215d2278189f9b6be8e315b9eb23fbdfd8c3557b643019cf |
| Shared bridge | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Host mount controller | fc3b5def16f9ad60ac57a6ca27b242af91d4bb768c1da62c8a9dae84b4573388 |
| build.py | 54254d4f9c7a5b0e24fd74e6ddc11c63ee34acdc130e0bc6f664a18fba226c5b |
| compile.py | 0141067ab1bad8a549dadc37a39975a5d87fa1b5991fff25146ef8679850117b |
| storage.py | aef865868af9e6cfe7ada11355699428fe98e1bd4baef01a364cf20343ba0692 |
| adapt.py | cf4da1e36e2735637aa22816a62188dae102ea281dd1970b52a95eda865d10ad |
| TitleClient.inc | 34c84ff119c5901cf9bdb9452829462accc7ce419dc00135bf9bb5a8013ab424 |
| TitleStorage.inc | 6e72e66c87a9c0d6fd4526fecb44e250593a6133817008bfbcea5d0eac42ba1e |
| LabTitleClient.swift | 7900f9bb976451208bbd6825c59ff2f178aa59627a7ab20bab43336f64f55487 |
| LabTitleClient.c | fbbaba678e60e200db2e118f94adc8df2b8c4531f6663b5aa878a365a2cc375b |
| windows-client-check.c | 6bb3f062d9ff46ed32a936a479098538486c448bbbc8ee44da5f13bdef22a9e7 |
| client-control.c | 09688b4dc8cf79a0e49a6f0fd605eb3f991081a003e5023180cb0557a12dbf33 |
| guard.c | bdfe21bdee7c8fbdb14564284f77e81ae395e2c846151fc3a6a5dbca7ef3d6f6 |
| testclient.py | 4555d601d546dbd2bcff88d4ffcd5d04bb9b3f7f6f61b600014d96c8c8fbf467 |
| test.py | 9f8dad5a5cac6d80f05cd1c706004c837320196a99410eb04fe1c224b93b12f9 |
| testclean.py | c9a34995e8fb07c9a50bb1382cca03cd64d9f07e55021a1d8a93b027d0f7327b |
| clean-mount.c | 33efb72cd45161273ab2821f93255969a3981a81d1a826adc2163645e41951aa |
| Clean mount probe | 61b704bbe2c3fd3f79f8f615fc218c572f4547e19d38290e47cc76f66fb3c61d |
| Clean mount host | 30959e60c8d2f3bec9c39bbd7f42016d4f0a22dc002a499d0054e00386c106dc |
| Clean mount result | d8e3e9bfe545f46e8f066f3e9866881b16e7b70a3fa16a1a8b65e877f9e3a0e0 |
| Working mount probe | 61b704bbe2c3fd3f79f8f615fc218c572f4547e19d38290e47cc76f66fb3c61d |
| Working mount host | cc7f491e5dce3f77b13385d63c98e902de154a9b9c75fc8d30ab4198b73e29d7 |
| Working mount result | d8e3e9bfe545f46e8f066f3e9866881b16e7b70a3fa16a1a8b65e877f9e3a0e0 |
| Publication host | ca797557c551753e1a9cce515b9eb35b20120db7a47b0fa156cb005993cfb56d |
| Publication test.log | 61d8c0901d87433343677444393ea738f107d9165add094163b0c3c375e359ed |

#### Build 175 Air original Windows SDK returned GenericFail in the retained title prefix

Source a6e4464af4142cb28db48849a168580fe3e817ae with the pinned
working inputs recorded above. The first signal did not retire idle
174. Rechecked the screen and receipts before ending only the old
Lab PID. CoreDevice upgraded in place, preserving the Ratatan manifest.
The selected wired Air started 175 under PID 58658. The guest reached
wave 2 and both installed guest resources matched. Big Picture Home,
Library, Installed and Ratatan were operated with wired input. The Lab
preparation reached stage 6 before the only Play. Pointer jobs advanced
from 6 to 8 without input errors. Cloud showed Out of Sync with no
save chooser. No manual save transfer occurred.

At 06:10:48 UTC on Dec 16 one waitforexitandrun reached the wrapper.
The original Linux SDK reported stage 9, init 0 and matching subscription
on sequence 1. The capture saw no pfx initially. The native lease and
publication then returned 0 and the mount reported zero rejected writes.
This demonstrates binding, without an observed live competing writer.
A separate physical listing returned 1,647 entries, both registries, the
title mapping and the expected diagnostic PE. The game executable and
original SDK hashes were identical before and after. Only LastPlayed
changed in the manifest.

The 24-byte Windows receipt reached stage 4, loader error 0 and status
41. The pinned caller verified SteamAppId, SteamGameId, executable and
DLL locations and required exports. The game's unmodified InitFlat
returned 1, GenericFail. This excludes a failure to load steam_api64.dll
itself. It does not identify a client lookup failure or a license denial.
The SDK text was cleared in memory. No user, pipe or AppID result was
obtained on Windows. See [Valve result values](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/steam_api.h#L54-L57).

NtTerminateProcess recorded 0x29, then process detach started. Repeated
guest profiles put all sampled running addresses in one bucket. The
second private log had 233,984 CB_SUMMARY lines. Wine had no verified
join within 90 seconds. The host recorded wine_terminal_unconfirmed and
kept input held. Steam stopped tracking both processes at 06:12:19 UTC
with codes -1 and 0. That removal and the visible Steam screen do not
establish return. Health at sequence 85 still showed one capture, one
Linux SDK observation and no guest exit. The idle screensaver, stable
input, unchanged transaction log metadata and no game launch were
confirmed before retiring this spinning diagnostic via SIGTERM. The
Lab owner was then absent. No second sign-in, game or successful cycle.

Next distinguish installer discovery, module load, pipe creation and user
connection with a numeric category only. Check whether explicit release
of the owned caller's DLL reference allows Wine to join. Reopen only
the matching locked prefix, keeping prior files intact.

| Evidence | SHA-256 |
| --- | --- |
| Linked inputs | 89de6fe2a130b7ef2257938421411ab87c359aaf3d5d3844f10c4874752a6002 |
| Strict signatures | cbf8107ff6ac9ba8cfb1fb5dca89ef86fada4f5e309e49e85af0891539ae3ab2 |
| Signed Lab | 3867ebfda93bdab0fada47fa7ce7a5313050cef4b3ca624ec5e94518d829f593 |
| Signed helper | 102ae197bb226d44ee3407a04cb9039c88c16b2fb58b1c1bfa1791aafda8f4b7 |
| Admission | 46a5a4b8be2c4697bfc5b4009f1bbd2d6d42f44871141b40362f3a0494ebc795 |
| Install | a886009a2772e70e3e5c030ddd84c34c5f2597e3cf781fb9634760bc53fb98ad |
| Manifest before | c667e4864bdbc6905318fc5b152dab658431d601e1a55a62ba6758f27730f513 |
| Manifest after | c667e4864bdbc6905318fc5b152dab658431d601e1a55a62ba6758f27730f513 |
| Startup | bc7d1f3f5e165f6bc5ad033f7784ed3fc0244ff8dffb36e67c40ef380bbb252c |
| Progression | 07641e11fc561323e3414949863fe690ebd0166e055c92c50cbc267ff1eb11fb |
| Wrapper | 548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c |
| SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Arm receipt | e4d2c0b2c418ea0c4503bcef2bb02a6c54a15eca4fc04b058b73902598e7c19d |
| Prefix and game verification | 9abf3efdc92aba2dfc4d3f04981b245e4b9df257546e07c9f3dc6e0f8a8fe8d5 |
| Game | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Game SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Prefix listing | 3a5441ca086cb50ed41b78254d3bbd0a78724b899872595fa46f15fca202ebf2 |
| Updated manifest | 57610a800c17a27622b78887e6f43ea2840cd473a1f3292799706e0b653da142 |
| Wine first | 8c8796715267c505bad0e2d995e16ef2d0a9ba4fd736cbafdf56f2698349744b |
| Process tracking | 2238a97cdc425df73dd7fff65dd120d211693b325d0bf1506a96cc3c6374bda4 |
| Health counts | c66bdadc8836e712a576872e7fc59abf4fb1415c7eb0547f3a84d6745718cc35 |
| Native log | f2fe8099406da6c55d2dc7e784377ed0d3f2729cc40385d1a5b43c766d52f8c3 |
| Read procedure | 21c5b12f07616349d464429d4882c5fa6a950bf6094295ca10992a5c15e7e941 |
| Observer | 9fd19a36cdfec9b655c4f38b5f785176c91a6670551a31f21309300c062fefdc |
| Terminal check | 689b640666c0768c3871cebd1768f05b8f89b61c4d3e031f2e9297a8fd4ca01b |
| Termination | dc3eb909e9208e1663a4c3db2b1fb00e58361ec501e799ff467da5dc540e20b9 |
| Post termination | 9c0e1c030673b42664d711cd1d9902914c4a5c895f92084f7627d3bfcc871297 |
| sdk175.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| client175.exe | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| summary.json | 0f639f10321a1d89b69313c6445798934b76aa8e3bc52ab6eb612e9f0a79f207 |
| owned-terminal.json | d235f39d7afa9e939d925adc0792724dedc944fa2fee5d299fe1b656d1c40e91 |
| readback.json | b12c381eeb3cc59285cfae6102b702d8eea2b3eca3a36aa34a1016a181df4892 |
| owned-health.json | 399355ddaa7fbb547e5182ef197dba7e357de94bb6c70635e38ce4dd74f43ae8 |
| jit.private.log | 5a4b5997151057655a8f0bb2d49a0c629ece49c8238fb83d5abcabdbe14b7270 |
| Screen b175-174-idle | 795922a1124ff8e865ff6e9b01ab42647983a2557ce245109749583ef852366d |
| Screen b175-174-recheck | a5b0c05a03997adff8c788673acc4d541795696672af88a15f358986cf02a5be |
| Screen b175-after | 6fa67b9e4c811e2581035e7c51cdabd8d2cf7da73d5d113443b6bebe8ca88608 |
| Screen b175-armed | 996f346444d7fa732d3e516197e5cd654397b169e45f971f1ca13a2a741c67b5 |
| Screen b175-front | 498846ad3cacc48dc95de14e481ad5758b46fe73b76e15478a703f1ed5b68a80 |
| Screen b175-grid | 7535137b095e73b78534029304ff7340af0e26a384cc62880c5d7333c628ad19 |
| Screen b175-home0 | a7f56aaf7bbca9292e444f442437bac7203ec326511839cb62ff115cda71a69a |
| Screen b175-home1 | fa8f34ce3c69672efeafb1b9831bf2f0d7b43c29c693f6f85254e39a47a9b46f |
| Screen b175-home2 | 92abca19992c421e08166edec684aa439d7f665b0be8c4d7ef6aeeefc53a4967 |
| Screen b175-hung | 15b6eb6907c72dac6b041dce8791fc49e6db2babf03f9df60f45afedf1266668 |
| Screen b175-menu | d0abd35bf5f9856d46334ac6e3ee18b28135921a7b254f5e87671828bcafc837 |
| Screen b175-play | bd1ea6074a2fa0f9839492cb82707681c3a9271af86dc918e4baaffb78762038 |
| Screen b175-prior | b56bc4e1c987cd4ccea16e91a65f46c4b93f663bf507059e96687762d77e7c57 |
| Screen b175-prompt | 2378fa9a6b7a1d5d15b8789d44a30fb09b3ca50c96e16bd80467099688feff6d |
| Screen b175-ratatan | 4c142e5873f72be0beaedcdd5af9e6648853d80099878764dd1d14e24f4f2c31 |

#### Build 176 existing prefix lock and explicit SDK unload control

Parent a6e4464af4142cb28db48849a168580fe3e817ae. Identical 26 frontend
archive members (different archive hash), guest SDK and original Play lifetime as 175. Select the existing
prefix entry ideck_title_client_reopen in the Lab bridging header.
Check the former fixture, lock the directory, revalidate the captured
inode, registries, mapping, SDK waiter and title files, then exclusively
create a new owned caller. No template extraction or replacement of
existing prefix files is permitted on this path.

Build 174 reached the second NtTerminateProcess and exit_process.
Build 175 reached the first call and the translator module's detach
callbacks with no subsequent process exit in the captured interval.
The hypothesis is that releasing the owned DLL reference before
ExitProcess will permit normal shutdown. Classify the real SDK failure
locally into a bounded numeric category before release, and append a
release result after FreeLibrary returns. No SDK messages are retained.
A first freestanding link required memset. Using SecureZeroMemory for
the initial buffer resolved it. An initial host reuse test invoked the
fresh publication function before checking the waiter. Directing that
case to the existing prefix entry enabled all three invocations to pass
under address and undefined behavior sanitizers. The earlier executable
remained present and a conflicting lock and repeat write were rejected.
The classifier passed five categories and malformed or absent inputs.
An initial preparation referred to the prior storage scripts under the
new staging directory. Corrected the hash sources before compilation.
This is a signed diagnostic. It does not supply a Windows client adapter
or execute the game. A successful join still requires an input check.

| Evidence | SHA-256 |
| --- | --- |
| App | 2b36cd3f91ff83e77d35adb831dfe59f79b8042ac88fec3ed9198fffe2e37747 |
| JIT helper | 8684068d30b2f0b06f1dfee7679539d2827f96b389438d6f88ebc6320daf9375 |
| Signature | ece1c01e87ee29cabe781cae6786419f1ca3e1558fc7a60b8357dea9075821dd |
| Build manifest | 60d72c71bd232601ae005102464c44405ab32db96350fa06e55a1253e4c1f532 |
| Input archive | a4328cf152ed942aac04967b9b61783fcf81e073404b55991ab0c2bce4f434ba |
| Linked code | 736c0bdc9ec6eb9b0d1dae4d1b637c5a17d612a0e655420e01e0ecc8835e8eb4 |
| Package | 554ec6d779e06555186e1c7cc45b4809b26eb747c765e2a6a60e6f48a7ce376b |
| Wrapper | 548235bd29a91cd52a7b43c8f9046c3f960501695bffb3133896f5a454cac60c |
| ARM64 SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Archive | f948b260a960ed1c4bd815788b2a780d8e2cd6c6711f5bd7084b21322c8da864 |
| Wine | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Runtime | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Policy | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Mount | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Prefix validator | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| App header | 4a8d5d92df4b91a775427c91737181086f51ff4096172d883b1c0731edce2ea9 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Host sanitizer | 5f7942c82c86d9962e6b59c29233d167a0ebdb11b99269f1fd4b0e8b0085bfeb |
| Publication tests | 14d39a0dbd8a0843b1bbf0530f95cabe3519e3a49ae74c736faace512578f661 |
| Classifier | 0a7e42bcd730c4ab4ed48e17018117f8c25a7f94d339ed177485c8122d052159 |
| Classifier tests | 0eb52d99497167628d7077cac81eca072afe603deb02ece34f74085bbcd1d86b |
| windows-client-check.c | 852d1bf41564fd24df4f914caed99ef93a90609c1f8842d7c13b4bfdac417a0f |
| client-control.c | 36e0f33c10f3c0a6be991af17a9eb8eae08c5aee18f1ad7dc9a555e8744ac22e |
| LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| LabTitleClient.swift | a4ad9dff01bd4f85231d6496f3b690d3a041a6f0e51384e810ba64d9951d355c |
| TitleClient.inc | 0d92ba4cdea9c8950757e1c91df303adf63a6d14fdc1a0c141664af633b72fe5 |
| testclient.py | b242f81aa6aa29ed0bb39e94b5d1a9aeaeba765aa90d9f070f231dbd8b5cd8aa |
| build.py | e05e740a6a8c9676fa2de23565801d92528e0fe9d8bec84bdcca4e2ca8a7cbcc |
| derive.py | a99652e750217d269a74502f7f54b32167d38677fcddeb73c4084a0bf02f08d0 |
| check.py | 177d8dfedf3db3018665d6c2042d3847e492571979de0c4fc85faff72408eb59 |
| owned-title-path.exe | 1d27d46d1000e5d4f30c1e15851caa269babb030b69ddc5dd628afa27613f8b8 |

#### Build 176 Air locked prefix reuse and Windows client discovery failure

Source 4f600bf4b04fbe37f13ec173a47f32570130aa9e and pinned inputs
above. Admission initially refused an unexpected background Lab PID.
Foreground activation without launch arguments showed the missing
frontend flag. Its fresh startup matched PID 58995 and zero guest
workers, input, Play or game activity. The first manifest comparison
also stopped admission. LastPlayed alone had moved to 06:12:19 UTC
when 175 stopped tracking. Revalidated against that exact final hash.
Only the idle shell was retired. The in-place upgrade preserved both
old diagnostic files and the game manifest. The wired Air started PID
59170, wave 2 by observation 237 seconds. Both guest hashes matched.

Real Big Picture Home, Library and Installed led to Ratatan without
another login. The Lab checked the previous file and armed with JIT
before Play. The only tap at (109,385) led to one waitforexitandrun
at 06:37:15 UTC on December 16. The original guest SDK reached stage
9 and the original prefix was present at capture. Reopen and binding
returned 0. The subsequent listing had 1,665 entries, both registries,
title mapping, new caller and SDK result. No Windows Steam client DLL
or executable was present in that listing. Game and plugin hashes
were unchanged. No Cloud chooser appeared. The only final manifest
change was LastPlayed at 06:38:49 when Steam removed both tracked
processes with codes -1 and 0.

The original DLL returned InitFlat 1 again. Category 1 identifies
failure to determine the Steam client installation directory. It is
earlier than access to a Windows pipe or user. The release word was
1, so FreeLibrary returned success. The DLL detach preceded the first
NtTerminateProcess(0,41). Two exception records during that routine
referenced the former SDK base. The log then reached translator TLS
detach and 69,846 callback summary lines in this sample. No second
termination call or exit_process was seen. Build 175 also stalled
without explicit unload. This rejects a retained DLL reference as
a sufficient explanation. A sampled hot guest address alone cannot
identify the faulting source line. Do not change FEX or treat an
early shutdown signal as a join.

The 90-second receipt recorded wine_terminal_unconfirmed at query
phase 3 with no input resume. The visible Activity page does not
prove interactive return. Eight pointer jobs, one request, no game,
unchanged transaction log metadata and terminal receipt were verified
before ending only the idle diagnostic via SIGTERM. A stale 175
reader had refused the version before sending any signal. Next ask
the real Linux client for versioned interfaces on the existing SDK
thread from the retained Wine prefix. This tests the Linux side of
the interface gap without launching another Steam client.

| Evidence | SHA-256 |
| --- | --- |
| Candidate inputs | 60d72c71bd232601ae005102464c44405ab32db96350fa06e55a1253e4c1f532 |
| Signatures | ece1c01e87ee29cabe781cae6786419f1ca3e1558fc7a60b8357dea9075821dd |
| Former shell | 81dc6e749f4963d9e9607c578d8000034f99cdfe59407a2d23da33a406b957aa |
| Admission | a5262b0ae87c48434b0980b18182aef1ac62de19133f829429569679f6d0cf3d |
| Waves | 6eeabff6944e6a3041318c5789a700ca0aca2eaa638af524ab5bb457dc33ec0f |
| Installed SDK and wrapper | 704c2f02052a5c4c0b1633954f95a5e98e2f15cc6219821b5ac950c8dffe202e |
| Arm check | cef5748482b8d475b22b658bb4ee633064650b39ec26f2f5f70cb05a28a8518b |
| Before terminal | d4d91ae2bab59abd9596f8d344385e668e3a440e710ec42cbc176a5702a1dedb |
| Wine observation | b848ca4a2cc647e3330689cc6252801f24de7682dd866f811e45f5ed7d7c90fa |
| Native log | 9318ce79c36faf7131c69100138868cc9db0fce2134e6f9d3b6063cbcf4dcec4 |
| Terminal | 0c9bcc774f056ef405bf78ec4a2416a4115ba148c31738031558e133f22a4ddd |
| Last health | 8b05d82ae57c17e95e61a9d50cc41c3218368213cddce06c2681e3ef8df30906 |
| Last observation | d21c2c7516e8004a5bd1a0861fc199fded8b2073fec6bb56961e458765239f1b |
| Process tracking | 2dc4cea1baa19e5de2006e74d9f19ac8b5b097184e94b83207bd2694024061bb |
| Last live health | 8d8e4f0f235c6a14d6fb502eb1c8c29367eadd61474b9948e97bf0b10a86b458 |
| Post Play | ad62db04e731859b2a514780b76b002c6947919edc34ad72b23b0defabab48e9 |
| Post Play manifest | 1553b040a9b7abe7446bdc701420867a18fd50ce91f22115115848b12834c24f |
| Final manifest | b2b3ded60b1b47ad48541cca260e9f892086873e09fe4097cfb6ac4642e3e899 |
| Prefix listing | f23c168a59f6524bf7f60b15047ef6765324cdb26a85c29cbcb86d5638230e97 |
| Game | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Terminal sample | 3d11010115da19385ddfdbe0f231a11b0f5ea0a615692742862dedbbfc4312c3 |
| Retirement | 778c7e91027395b37f39d2e7e6e0cdc55340cacbabf1c70f8b974d5fe5f0e382 |
| Owner check | 9a36a8628d6a2a66ce8b9a529a085969f6dd146a127e3a5d3b80c4cec802e8cf |
| Comparison | 21aec2d347395be6dd4bc0ddd84e5f5eec9c37507f56a89e26a0810a47854dd0 |
| Comparator | 9623a517153b75d67daa1597240f4d14ebae20071c2630d67cf1a2ff44aea2d6 |
| SDK reader | dcc7d17c47f9934edbf5383b3434d1291d2af0b8602e413f9333c55f0878f40e |
| ratatan-before.acf | 8d864f8c6b37b039ae6415ce249ca6b52e51872de79134b59bf9d78e8aaae92c |
| ratatan-after.acf | 8d864f8c6b37b039ae6415ce249ca6b52e51872de79134b59bf9d78e8aaae92c |
| start-0-startup.json | 0188692181ae588e65bab3473cf8c518130ff012da1e21b7000251c6a78a7826 |
| install-176.json | b86d50e85a94b5e9ca47e711243a9d97203ea2b5b1c06ef4b734cf3f267f0e30 |
| beforeclient175.exe | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| afterclient175.exe | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| beforesdk175.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| aftersdk175.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| sdk176.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| reason176.bin | e014b873eeeb48ae5bb5f624428dfcd5ab2db262c94bb9b9db1c82f5db7de54f |
| client176.exe | 1d27d46d1000e5d4f30c1e15851caa269babb030b69ddc5dd628afa27613f8b8 |
| summary.json | 5610bb7c476e033437015ce4172ed56f24c1fa4ebb6571d5cb4d83a612990574 |
| Screen b176-armed | 54f8abdb1ccb3629332f115d648e868831bda046c226f21c5c773312abb07895 |
| Screen b176-foreground | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Screen b176-front | 988bcc002bc81ce7af677234ed0d91e23ecbf7d535b245d60fb515164ed4cfef |
| Screen b176-grid | e8f87dfc493518e07b25d89e06f4460a3025392df87894b2da08b83746ad17c2 |
| Screen b176-home0 | 8f2747fa44f872fdd8e47edf58015ad834a95c219a3c526a40cafdb61fd80b6d |
| Screen b176-home1 | 0af1b1898d1cb4817554c0b632bae1111c08d449168775215544d57b56f396c7 |
| Screen b176-hung | bf72125747967200d602efe7a4d96fb2e2b56dae9e95efe0324c8d099ad28d6f |
| Screen b176-menu | f75b6cffb6bc3f365a700e35400475336b78215378fca894fd0b5b0d70bf891f |
| Screen b176-menu2 | 88de2867c906b735a0907048837b5a327cc59d678042fd1a34f0ad17323d6df4 |
| Screen b176-play | 922195ef6a77ee05a931ea102d9b6bc70e0b7999815dc470eeec3b54d28b519f |
| Screen b176-prompt | 6cf64c1089e13cc0c3cd1aa8d7b10f873da179d5c4388fea6ffae807bc6bac88 |
| Screen b176-ratatan | e7b36acf104a8c8da3062a2bcbc1d01d37182ce3904927a5c06ebbbc7dce5043 |

#### Build 177 versioned client views and physical admission

Base 4f600bf4b04fbe37f13ec173a47f32570130aa9e with pinned working
inputs. IDECK_LAB_CLIENT_VIEWS selects a dedicated one-shot operation
in the ARM64 wrapper and native transport. The existing SDK waiter,
matching subscription and Play owner remain required. An owned x64 PE
asks for client availability on this request only. The original Linux
SDK thread borrows SteamClient, GetHSteamPipe and GetHSteamUser and
checks SteamUtils011, STEAMAPPS_INTERFACE_VERSION009 and SteamUser023.
The Linux result contains only the matched AppID or an error category.
No pipe, user, credential or account data crosses into Wine. The
guest retains shutdown responsibility. The SDK export and interface
names are present in the pinned Linux redistributable.
[Valve ISteamClient](https://partner.steamgames.com/doc/api/ISteamClient)
and [the SDK flat declarations](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/steam_api_flat.h#L15-L31)
describe the underlying calls. This custom transport is experimental.

The Windows caller has no client exports and does not load the game
or its SDK. The [upstream Windows factory](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L362-L369)
uses a [native library loader](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L680-L705)
which selects a Darwin dylib on Apple or a Linux ELF on ARM64 Linux.
This Lab has its real ARM64 client in a Linux guest. The guest's
address space and Unix loader are not directly available to that
Darwin loader. The control tests a prerequisite for a Windows adapter.
It cannot establish that a game can use that adapter.

A private preparation script initially shadowed its compilation recipe.
Recovered the original recipe before compiling both modified objects.
Address and undefined behavior sanitizer tests checked success and
nine failures, refused wrong sequence, wrong AppID, replay and stale
reply. A separate lease control covered contention, reopening and
no overwrite. These tests do not measure device login. Prior uncommitted
working files remain outside the scoped checkpoint.

Strict signed app and helper, retained ARM64 code and the Air-specific
profiles passed. A background 176 PID was activated without terminating
it. Its no-guest screen and matching startup under PID 59465, zero
workers, input and submissions verified an idle shell. Only that PID
was retired. CoreDevice upgraded in place. The Ratatan manifest and
five existing diagnostic files matched across the update. Fresh startup
was PID 59593. Check installed resources before one original Play.

| Evidence | SHA-256 |
| --- | --- |
| Preparation | 5db19ec3561657ed936023e19145d9c48d7a1880304e499e0c20d496081b11db |
| Inputs | 6ea2291245e8c7db537afafcfece39520a0d4b04392479d1523d13d7342d913e |
| Link record | e261a134394bd7036144af9f27e81386e1b5ef3c6285286f36f0b2555dde4f64 |
| Package | 8a690e693f8989728ea66f5b47220ca298f8c5cb593ed5832f8a2eb88ceb53ba |
| Strict signature | 28650a548088e9a9f14fa1e1c1efd4ec05dcedde42ee4e450bdef3e7f7e8b127 |
| Signed Lab | 6461cb899f2e9b0620f283c2e8ae2897943fb073e02e02b667111ae73be20f53 |
| JIT Helper | fbf0060ad1cf9b9d2448d5a845e109d60a09206b9cbd93f25412dd3151ed70bf |
| Wine | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Runtime | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Shared library | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Activation | 5ecc3ac86fe3f9ed8bc5b515a3142736d06e998fce3d8d977e235c3c2da608ef |
| Idle screen | 76fb1b1c860eb2b795191bab4208e8b3c2cb925f24b8047f085871473a1f9d73 |
| Admission | a55305b8f31109b4b744e4a7acc0ba0cdc82d233c1a12b14bd6323d634e13f63 |
| Wrapper | f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf |
| Guest SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Frontend | 0107c324fd2d4a0658c10d8b7b828633f4cecb93ab2f9b21cc91ba0071c17a5b |
| Policy | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Client control | 77b2971b672733ed0c33eb690594bf81f8f04ff0bd0ba6e12e3e9a682daa2af9 |
| Test binary | 8033dba5eb170b47d85561770ee2046aa1f38f658573cf215520b1882e08acd8 |
| Lease tests | 6a598f7073df4e231ffe60287fba34d380f5a42aeab0ec35c94bca3430c47519 |
| Lease binary | bae203d0cd6baadb60c10661e2b992a48767e51b7455b8ef36ef3ff5c58d84a1 |
| owned-title-path.exe | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| app/AirPlayQuery.inc | d73fdf1c0a8514874b67b45cc8a5703e79dbc7f63cb45065922231c7cd699004 |
| app/ToolInstall.c | 93afaf099175568d971347c22c630fe9a294eda73634a3bbd2fa2af0dd7b323b |
| guest/PlayClientViews.h | 7315494c157aca477cf3e0c85e71389d517a441c8d0d1b0d0219568fec19e1d2 |
| guest/PlayClientViews.inc | 88bcdc0a1f758e0001eae1f18aaa49077855e2899c8f6fa1cb07ea3621f0fc28 |
| guest/compatibility.c | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| guest/windows-client-views.c | 97560d1a14f9ce0bebf60d5f9721c728a9406567ecb3ee75a78cabca89841523 |
| TitleClient.inc | 09b1baefdf4ce0b07424ea4d72eea81d26b6d339a5f66f82309c5107f190a05f |
| LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| LabTitleClient.swift | f0366d7f412f1a1c60a958653699bf55ef31f2f761c41d6408215db698040a80 |
| client-control.c | 5b466808f11ac5040d8654806baab0688bc7991851ece60c9f63661594957e6b |
| client-views-control.c | cabb4f1c3b7cb0e460d3f0cbac93516589825f4733a74dbde77355c4ec970fb7 |
| build.py | ff590306c492d41a2c26f327df4bbbe3f6b2a25d1c83a642b887c69ab7be023f |
| gen.py | 57c56d0efaf1a6bc7523a06fd40fbbff569d56ccfbbcf405d8dcd0c6e52187ff |
| assemble.py | f746bd31e06ee4d799ddcc0025d118aa95f053969ac64bf254a498d5257c321f |
| preflight.py | db5ea8083d0ec4f3aad1f8ae1ada75be846f05113660f8a1f93184c4df0f72ac |
| verify-hybrid-package.py | 4f579fcf0be6bf90281780d2bc869645cc1b9af378177e2263592fdb69a5f925 |
| pins.diff | 077e69c89f231ee1cffd16e096a2cfe15e903d675fb68c94f95d9b0e782b7ebe |
| ratatan-before.acf | b2b3ded60b1b47ad48541cca260e9f892086873e09fe4097cfb6ac4642e3e899 |
| ratatan-after.acf | b2b3ded60b1b47ad48541cca260e9f892086873e09fe4097cfb6ac4642e3e899 |
| install-177.json | 7a4b6f9ab044d3ce110ff8762da78843d44e0d7946c21ceeca37b747ec6d3e2f |
| start-0-startup.json | c008275ac7b1e832fabe610f6dbf67025cb8cf458a193224d0afa0095dca647a |
| start-0-health.json | 11a2d95e8bc151a3d2f9689dc30d8e03e543f8a3dd0cd599a262b3359e92fd4c |
| Before and after sdk175.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| Before and after client175.exe | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| Before and after sdk176.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| Before and after reason176.bin | e014b873eeeb48ae5bb5f624428dfcd5ab2db262c94bb9b9db1c82f5db7de54f |
| Before and after client176.exe | 1d27d46d1000e5d4f30c1e15851caa269babb030b69ddc5dd628afa27613f8b8 |

#### Build 177 Air returned the Linux client result to Wine and faulted during detach

Source 066d770ea48f5199b5ef80caeb62ca3991d3debf with the recorded
working inputs. The selected Air retained PID 59593 and wave 2 from
the sample at 198 seconds through post-input health sequence 109.
The installed guest wrapper and SDK hashes matched the new build.
Big Picture took tens of seconds to finish some Library transitions
before Wine started. Installed showed Ratatan. After JIT readiness,
arming verified the existing prefix with zero submissions and six
pointer jobs. One tap at (110,386) produced a single original
waitforexitandrun at 07:01:27 UTC. The initial health snapshot lagged
the native capture. The matched later record confirmed one request,
stage 9, Linux InitFlat 0, title prefix status and binding both 0.

CoreDevice returned the expected diagnostic PE and two 24-byte frames.
Both used generation 1 and sequence 1. Tag 0x33515149 requested the
views and 0x33525149 carried AppID 2949320. The pinned Linux path only
returns that tag after the existing SDK pipe and user, versioned
utils, apps and user views, matching AppID, subscription and online
checks succeed. This is a single experiment in the real prefix. It is
not a Windows client factory. The game DLL was checked by hash only.

The first NtTerminateProcess requested status 0. During process detach
the log reached translator TLS callbacks, then recorded a read at 0xf0
in ntdll at RVA 0x5635c. A further 1,646 access exceptions at translator
RVA 0x1015d4 accompanied a stack overflow in ntdll at 0x6898c. Wine's
captured exit was 1. The terminal result remained owned_client_views_incomplete
at phase 7. The joined host and server allowed input release. Steam
stopped tracking at 07:01:32 with codes -1 and 0. The Wine failure
must not be replaced with either Steam status or the intended PE exit.

The transition showed Steam launch artwork and Cloud Checking, then
Out of Sync. No save chooser appeared. Game Info responded, the first
Back scrolled up and the next returned to Installed without a further
login or Play. Pointer jobs advanced 6 to 8 to 14 without a failed job.
The final listing contained 1,684 entries. The game and original SDK
were unchanged, and only LastPlayed changed in the manifest. No game
process, gameplay, normal game exit or qualifying return was verified.
Keep this Steam session intact. The fixed output names reject replay.
The next diagnostic must use fresh exclusive per-attempt outputs.

A later receipt at sequence 135 showed frame pool calls advancing
from 248 to 305, the same Steam process log hash, one Play and 14
pointer jobs. The live owner remained in place. There was no further
input or additional gameplay check in that interval.

The pre-existing FLS trace library did not match the deployed code.
Rebuilt an unstripped ARM64EC Wine ntdll separately at pinned commit
9129e9684daaeae70da9435e7c6060e59392634e. Configuration warned of
missing GnuTLS. Only the PE target was built for symbols and nothing
from it was installed. Full text hashes differ. A 96-byte window
around each Wine location matches uniquely at the same RVA. Wider
512-byte windows do not. These local matches support attribution of
the initial read to arm64x_check_call and the later overflow to the
RtlWakeAddressAll path. The actual first instruction reads through
x11, which contained 0xf0, also the reported fault address. The
origin of that invalid call target remains open. This evidence
does not justify attributing the first fault to the later stack
overflow, changing FEX, disabling a check or reclassifying the exit.

The primary remaining gap is an actual Wine-facing client factory
with object lifetime, callbacks and release backed by the guest
in the original Play, including the game's own SteamAPI initialization.
The deployed prefix has no such module. The current one-shot operation
does not implement this ABI and consumes its sole request. The next
independent runtime test should isolate the producer of the invalid
target during detach with a bounded Wine-side caller log, keeping
the title, prefix and JIT configuration fixed. Compare against a
fresh reserved diagnostic directory and require the final termination
and Wine status to agree. Preserve the original DLL, client checks
and profile. Do not replay these fixed file names or request a new
Dock sign-in.

| Evidence | SHA-256 |
| --- | --- |
| Package pins | 5db19ec3561657ed936023e19145d9c48d7a1880304e499e0c20d496081b11db |
| Signed receipt | 28650a548088e9a9f14fa1e1c1efd4ec05dcedde42ee4e450bdef3e7f7e8b127 |
| Startup | c008275ac7b1e832fabe610f6dbf67025cb8cf458a193224d0afa0095dca647a |
| Waves | 19f383d07f061535fac1fa41b3426d1499fc5041e6bfba35a2f091e8ec778fac |
| Precheck | e42c5676c4def879eb46c298afba00624d438b465a753d43ab3c10709f333ed7 |
| Installed wrapper | f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf |
| Installed SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Arm check | e7941c782154eac058bd6c4558a0cc41b1cfdee7da99e3d9146c532146a1b770 |
| First observation | 271662eb4d5d926b34fefc07641a6d797d61fb3ab5f27014c1af95e4dd1b25a5 |
| Process tracking | 785f5c8b01b51e31941a43ec40ad002f525d9ab44329746fb75503da731976d8 |
| Final observation | 5cc2b872993dd5ca1709790acacbd9ed8cf3b9b3b875bad23ff454732fae979e |
| Final health | 7b98b10cd9e653ac782b5ab4162648e4df27cbf71cb166ca2151581e6bb0c767 |
| Final native log | a6da0fe7899a5f86cc223de59e760bc86fa46c9491e0f409bf6deb5c070ee2f5 |
| Verification | 55ed7c6032df7367e7d2676f24ec34d0b0ff169e201485671a86e62c4bc6fd0e |
| Prefix listing | 6cbe4d6ee56e9a3fff924c61dc525c51a3174f7c3cc8ef10de2c99b0b8dc5ebb |
| Final manifest | af2a757dc0d637efcb9d6adbebcb3c29308600fdcf4ed548c799c09f80784aa7 |
| Game | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Game SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Windows ntdll | 596ba0e4853e56ed61e006a20651edfb86cf49162bb0ac9bedc91d5873d43ada |
| Reader | 76f93a0c16b22990ebab144476afcf9c47d6d54c5aab5bf33373118b53843b35 |
| Checker | fd247ca1a77e6f6667ef991bb944bae142e29291f93581bb0c0731415dbe0399 |
| client177.exe | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| x64-query.bin | 01d017852a3bd553155896522b0a3ed8f0c9b87868dc56bce2cef61c0c8a5cff |
| linux-reply.bin | 129e82c79428ef593fabdcdb41a0a6bb89dc3be527f7c96d4388dbf47b7ddab8 |
| owned-terminal.json | c8189baae341ba38429caf54d133f4fdb7e2360bd0265c45b16ed9f3dffd58db |
| owned-health.json | a055bd477e419a2305c881bad565ec69947ea282a78e4d799571b7124fb68012 |
| readback.json | 5a181386b68ce6f841b8b5d5cd55548dff311b968e1ad5de78e0f07c58546f7c |
| jit.private.log | 9126ff4968d4744c7d3fd0c75efcc377334d5e85432c35f0efb9432d3a582f46 |
| Screen b177-after | bb8ae453d2f1699e8d119f6061c2582538313742d4d0f7de6e3b1a71badab75f |
| Screen b177-armed | 3e42a363b76ed8745a667f2cfeba7595a9d0581b427c399d6308bd7948a64a0c |
| Screen b177-back | e01d375719bf36e36324b4c67734c4fc11181bd855805ec640c6f2c889c85a4e |
| Screen b177-back2 | 6c066c29b89d4b8f9a38b2da6f9e2001b38859b85b8124095db7a1a8821150c1 |
| Screen b177-bpm | d8f78234c94a13691954ac1e92395e6fca47c543a630447265288880f9af45d6 |
| Screen b177-detail | 13faa12bb251cd045c696d51d0ff3877b0f932ddccd3b1c5bb9ba66ace6b66aa |
| Screen b177-front | 026e58a62639e5fba425e101b695e515bcf03bd387755982a724919f06d49bd8 |
| Screen b177-gameinfo | ab51dfaedfb0a3dbffe15a0e797d1eeb8a0141d7868e363d823263456b718675 |
| Screen b177-gameinfo2 | 23ebcb83800db47bcb2cd99fa240e3abb49e99088c249270654fad2d99897e61 |
| Screen b177-grid | 4f61a3452e4540567427ea3e936838d936f5db4326518d8d5ff88e417832704b |
| Screen b177-grid2 | e3a2a5e642b95b8b3c4c26ce37de3bd21bb6a32e9346bf87e1209658512f5dfd |
| Screen b177-home | bb0c639700b8ebf51238135d5361fcca9b0edb4cf139112d495208d2ebeb87c8 |
| Screen b177-home2 | d8f78234c94a13691954ac1e92395e6fca47c543a630447265288880f9af45d6 |
| Screen b177-installed | 7a729713121e0a90eb520d99fb0faf11c4becafef133836f9226d37f28e1ef53 |
| Screen b177-loaded | 6dc0828e2f378421d98582986ae4f1169575c1502dbb46413aa7827fb3d0326d |
| Screen b177-menu-final | 2a1452a4ef7413874fb8cb4f861300b518c51064aee8442b838fbdb637dc69f1 |
| Screen b177-menu-full | 14fcd8be516fcac7425337665d208ea5dac8fb16f8b97c853c49c188b597b908 |
| Screen b177-menu-ready | d418b8a8b50b786ef7b261e3c9f53eb272af8f1851ff99fdbdd6c91c6b41b381 |
| Screen b177-menu | 80cdd269ddd90ec23636c3e5cca18901d977069442ad01392e05d34515dcbcc1 |
| Screen b177-play | 21f5dbc45e805bc34382c7cbe59d05900a52767df79d1311c59a1e5973917a96 |
| Screen b177-prompt | 95b9caa7b6e00574f60193301b27aee52a93d675104993c0f9970f54610758d9 |
| Screen b177-ratatan | e7e47eef74d06214c850f4e42567831cff4e42e20ab3d31560b3323c46173c88 |
| Screen b177-ready | 92a525a4f76f1d6679f22dbaae6b0ac1390b3ea2779db7fc4a481f9447f39a4d |
| Screen b177-return | abe325d6b407d19ea7fe4620782a6fb9361dd3d271c1a894dff9149db94422ed |
| Screen b177-title | c4263cf9694dbe7d73cc170b9b1371d03051f22368ba7115f6c103a346b95687 |
| Later health | 2def19065adaecac2882d1fec32d87947f3ac9d4f8c3ae9d95e4cad04b88b9bd |
| Later observation | 10fb665f7048b593937048b362d7fed103daded78aa66b5a64d921662d93255c |
| Isolated symbol build | 1af9b214d5cc24bf06266fc86f3538e5cadf5e3e409db66ebdfa97e620d65357 |
| Wine configure | dde88d3d1f739b506a16d816c85085bcfddccb727e4e550faaab85ab43712c26 |
| Wine loader | 2c37e04bab1974bbd712158170ce0279e2cbe1d03b1e8387bc1d27b7cfc857ea |
| EC call dispatch | 7278b590b38a67b429cbbcfd4bef26df1de389ec2c3f9bb155575700ffb4e218 |
| Wine sync | 4f9d310a0a2beded4ddfa14d532b3d2131126ef0e012014af29b694ee5fe9abb |
| ARM64EC compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| Source map tool | 873db504a0ecdf83c4afa4602747ed4b635342f5a39d71ac9b8a01fd179fdec2 |
| Reference PE | 645cd1b76bde8367b40e79379c9eee56283dbbe18e137390b2101e78cfaaf401 |
| Comparison code | 3a575d86c153a6e8aa931c03472c8d76f1c0f7c150b6fd18054258fdbab7ef3b |
| Trace verifier | 13dd8cb074050b78b1a1eaa54b94ae5a2cc5f66139cc7a4fd071ab0d21ea95b5 |
| Comparison results | 315a7a39e4781d4c245e1232d4aa906987cc60b49180c20576fce7129e44dfa7 |
| FLS reference | fa5fdf72cdc15b1944bc9bb6a8ca9cbab901240f22d424765ed24d7f795a5c4b |

#### Build 178 staged Wine translation provider detach control

Baseline 7b4bf999eeae3ecc464d7e5b178f021b8ae8a2f7 with the working inputs
below. The selected Air had an idle 177 shell PID 60531 with zero
guest activity or Play. It no longer had yesterday's PID 59593.
The manifest matched the prior end sample. No active test was replaced.

The first detach fault in the 177 log has a return address in the
signed translator image at RVA 0x11dbe0. The function covering the
preceding instruction is InvalidationTracker::InvalidateAlignedInterval.
The subsequent repeated exceptions at RVA 0x1015d4 map to
ResetToConsistentStateImpl. These are results from the actual bundled
symbol table. They separate the first problem from the secondary
exception handling loop. They do not prove the source of the bad target.
The test hypothesis is reentry through a local VirtualFree notification
during destruction of the translation provider.

The Lab uses two staged Wine PE sources from revision
9129e9684daaeae70da9435e7c6060e59392634e. The stage tool checks both
input and output hashes and refuses existing destinations. Compile the
two replacement objects using the pinned ARM64EC configuration and
the original include paths, relink the private ntdll target, strip it and
pad to SizeOfImage plus 0x50000. The two objects were rebuilt against
the private symbol build, which differs from the original full PE.
The provider is identified by the actual module initialized by Wine.
Only on its final process detach and on the detaching thread, Wine
performs local frees without reentering that provider. Callback scope
ends when the module returns. A completion counter reports coverage.
FEX, the Unix Wine archive, Valve SDK, wrapper and caller are unchanged.

The original Play still selects a diagnostic. Its files now go into a
fresh canonical UUID directory beneath drive_c/iDeckLab using exclusive
creation and the existing prefix lease. Add a third const char pointer
argument for the attempt to ideck_title_client_reopen in the Lab header.
No old messages may be used. Host sanitizer tests exercised malformed
names, same-attempt collision, lock contention, normal unload, other
modules, other threads, remote frees and syscall failure propagation.
Neither a host control nor signing establishes a normal Wine exit.
Require a matching original Play, successful response, provider counter,
a second termination call, actual zero exit, joined server, physical
input and no translator exception. No Windows game factory is bundled.

| Evidence | SHA-256 |
| --- | --- |
| Baseline live receipt | 6cc0eac5739e6ac5bfbb2552a236d049758c9946b43f8e836526f91d258e32ca |
| Baseline Wine observation | 9126ff4968d4744c7d3fd0c75efcc377334d5e85432c35f0efb9432d3a582f46 |
| Earlier manifest | af2a757dc0d637efcb9d6adbebcb3c29308600fdcf4ed548c799c09f80784aa7 |
| Preparation | d0bdf12e56cbb674428030b4e2761040a328c3899a1919559d1f3625078fd9bc |
| Build inputs | 4d1a787a1f48c69af32937b4ae9d602066eaeef89c8d2688cd864ccf916e014c |
| Build | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package | d987e24d68863f526a48252bd0302f07c791b8d9a3c7b704ccd7493ac0504d9e |
| Signing | ab09d41c5470ae976a8ff278a610e9b840c588202d9030130fdf30d275c5afe5 |
| Linked code | 9b2dd1a18222b0ddf9d89465cb9f037fe99d66743f76c5f2d769d69ad58747df |
| Lab | 88ae8a6258f698678d7ef8e291062a8ce5eb0a82c2ad5f296577e449eade2a57 |
| Helper | ff1f0ce28a5bea80184ad5248aa557c8f5125144ff8cc91eceeb3eed085611ab |
| Wine host | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Wine PE previous | 596ba0e4853e56ed61e006a20651edfb86cf49162bb0ac9bedc91d5873d43ada |
| Wine PE candidate | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| FEX unchanged | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Template | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Guest caller | f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf |
| Linux SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| PE caller | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| Frontend | c79fd90a71da9147be172502643f09af1f4c7667b5c86f17935ab3eeaf20047d |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| SDK waiter | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Mount | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Prefix validation | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| Header | 5c5bcf8407939e6e48a0203f4dfe2aec8e7f2635e16ca28c56095e45e95e5791 |
| Host claim | 7e0a655f6811c7659146e0a7896f26d24ffb11314376763dd7b5ba6f147ed41d |
| Host claim tests | 139885351cfb83c2242fc14f3c71882cb40127bd477ffe5e6e03e90867570a98 |
| Lifetime test | 3fe62959acec6f67ae4a0bde38959086915566e32b4f50dd0d1c1e0fdb6a09b4 |
| Lifetime result | 5200221c14e347ed0c4f384868773871263362ca2688cbfada4abe18e3d8c1f7 |
| loader.c | 68c46a80f1afc672e904ed1d0c233ee3cc0f39381f69fcb8a8e415491b1e4279 |
| signal_arm64ec.c | a3d3ea1da958895dbf1180a12c87527440b8acecc37af380e9c94e642f6ba34a |
| loader.o | 7047c8e3e4f53ef410d5f979b6e2547a211529c6c5b37809f4cdb2e62476d7ff |
| signal_arm64ec.o | 9c9655d46fe0d084ec908116c39d86bb48cc215b0c2bc63177977c53d369597a |
| ntdll.dll | 2b86b327adfab066fb3e2c9c77845c28a1af0ea3ea279c98afde48f27a64b04d |
| TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| LabTitleClient.swift | 12846f509009a51759ca440c0565c0f94a060e2952674c0197bff20e27a3d0e6 |
| client-control.c | 38e620786c337cf8878c9d6a6d53772291029174001316512498b6690796a89a |
| stage-wine-provider-detach.py | da7932164f153b0dc3c1e4cfc8e9021fa108d16c7d23f581a855718ebdba9c80 |
| test-provider-detach.py | 6d334232bf4add8855810d8966a8274d36c4ed52baadca13482bd8b6e4226f82 |
| build.py | b2fce1a6ac1ab31bca88793be682e6a7ae9b00488c3e7e3037053abf6f9d8c6c |
| wine.py | ef73b3f9401a6aa4ff42a07f8309f43cf09171ecac741bffd6e33b5387585a4f |
| testclient.py | b242f81aa6aa29ed0bb39e94b5d1a9aeaeba765aa90d9f070f231dbd8b5cd8aa |
| LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| preflight.py | f9b926e1567e049619e5f3a3cc9809ec98d6e9659d55bf0dc21778387038d040 |
| fresh.py | a6cb7b99860d4f9df906c7035a8f2f2d496bb3cc543c7332d3b8d21313bbdfc0 |

#### Build 178 Air joined Wine cleanly and returned to Installed

On December 17 the selected wired iPad13,1 on 27.2 received the
package recorded above (db84a7fe5acf4e6fc03557223a8879ff5b9fbe25,
including the separately hashed working inputs). After rechecking
the signed Lab and helper, screen and idle receipts, retired only Lab
177 PID 60531. The in-place install preserved the manifest and eight
prior control files byte for byte. Startup, terminal and follow-up
matched Lab 178 PID 68920. The installed guest wrapper and SDK
matched the signed resources.

Wired iphone-control reached Big Picture, Library, Installed and Ratatan.
Armed the owned control, enabled JIT and tapped Play once (110,386).
No second login, manual Steam exit or save conflict choice occurred.
Steam showed Starting and returned to the title. The pre-existing
physical prefix bound exclusively with status 0 and no guest write
refusal. One new attempt directory had a complete request and reply.
The x64 control received the matching sequence 1, AppID 2949320
reply after Linux SDK stage 9 and the live Utils, Apps and User checks.

Wine used the 2 GiB fallback. The requested exit of 0 bracketed five
provider detach frees between the two process termination calls.
The Wine host joined with status 0. Neither 0xc0000005 nor 0xc00000fd
was seen. This supports the shutdown re-entry hypothesis on one sample.
The PE was rebuilt, so this is not an instruction-by-instruction isolation.

Steam recorded one waitforexitandrun at 05:44:03 UTC. At 05:44:08
it stopped tracking guest PIDs 402 (-1) and 399 (0), then removed
the AppID. Linux recorded PID 402 exiting with wait status 32000
(125 shifted by 8). That matches the explicit diagnostic response
in LabBridge.c. Steam's -1 does not identify the Wine exit status.
The reason for Steam's own -1 label is unresolved. No game ran.

Game Info and two Back touches returned to Installed. Pointer jobs
advanced 6 to 8 to 14 with no failures. Samples 72 and 88 retained
wave 2, the same startup and a single Play. The title executable
and original Windows SDK were unchanged. Only LastPlayed changed in
the manifest. No save choice was made.

The Windows caller was the owned diagnostic. Neither the game's
original Windows SDK nor game.exe executed in this attempt. Zero
qualifying game cycles. The next test must distinguish a supported
Windows client factory with live guest pipe, callbacks and release
from the narrow checked query. Preserve this Linux session. Do not
turn the diagnostic 125 into a game success.

| Evidence | SHA-256 |
| --- | --- |
| Package manifest | ab09d41c5470ae976a8ff278a610e9b840c588202d9030130fdf30d275c5afe5 |
| Inputs | 4d1a787a1f48c69af32937b4ae9d602066eaeef89c8d2688cd864ccf916e014c |
| Activated idle shell | 6cc0eac5739e6ac5bfbb2552a236d049758c9946b43f8e836526f91d258e32ca |
| Early wave | 165f5e727901331ef042ad3738a815ad07e7c99ff6833bafa94777c638766f7b |
| Armed | 9c085066c383fd8c151e4e450f856984748001e0a2e167a07af8f5370fc21e91 |
| Bridge | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Compatibility | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Views | 88bcdc0a1f758e0001eae1f18aaa49077855e2899c8f6fa1cb07ea3621f0fc28 |
| Wine host library | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Retained sdk175.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| Retained client175.exe | 8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd |
| Retained sdk176.bin | 9151e55c2475021025fb67a3b629fd2cd5414f42727d3e5a2bde46e0a720cf5b |
| Retained reason176.bin | e014b873eeeb48ae5bb5f624428dfcd5ab2db262c94bb9b9db1c82f5db7de54f |
| Retained client176.exe | 1d27d46d1000e5d4f30c1e15851caa269babb030b69ddc5dd628afa27613f8b8 |
| Retained client177.exe | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| Retained x64-query.bin | 01d017852a3bd553155896522b0a3ed8f0c9b87868dc56bce2cef61c0c8a5cff |
| Retained linux-reply.bin | 129e82c79428ef593fabdcdb41a0a6bb89dc3be527f7c96d4388dbf47b7ddab8 |
| Install ratatan-before.acf | af2a757dc0d637efcb9d6adbebcb3c29308600fdcf4ed548c799c09f80784aa7 |
| Install ratatan-after.acf | af2a757dc0d637efcb9d6adbebcb3c29308600fdcf4ed548c799c09f80784aa7 |
| Install install-178.json | 3464ed78e931701780c5824e0e191c7b3ccd8939350c1a58ab57c821349d3783 |
| Install launch-178.json | 27431dea23ba7a9f1497d3a414afb5551f91d4ce7a712210698bffc72b344bbe |
| Install start-0-health.json | 3f6c484b2e25a71e5629a156842ed7d236474bab29f693cc9012dd04aaaef54e |
| Install start-0-startup.json | 74340561dfc6e785c86aab329e120975b95453e469fc8daa7e02a1ee2a4b0658 |
| Live summary.json | 180ec3ec5c995cc0a3bb9125210e03a13443d1be4050e1b1759af0a5c6aaa3ec |
| Live wrapper.private | f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | 0ef7e5d7de3d431d0b1a467f63e442c384f3d30ddf971e7e965484671b31cf2f |
| Diagnostic owned-terminal.json | 5b16be638d9ac499e337f33702b972e0b4c3a18a4e69d755bbb6a3f10ab7854a |
| Diagnostic owned-health.json | 0c850c00a840014c69ac320b7f5bf9c8585b7eee520e5b5b9b4a1743e83dc347 |
| Diagnostic owned-startup.json | 74340561dfc6e785c86aab329e120975b95453e469fc8daa7e02a1ee2a4b0658 |
| Diagnostic owned-native.private.log | d8240d77206dec43e05c4f6084c510c65485e1b5057d278edfa77cc8099960c0 |
| Diagnostic jit.private.log | 3be874e996103f516edd4693369d9dfcc75993f56759250aab60177e5b66e3a8 |
| Diagnostic client.exe | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| Diagnostic x64-query.bin | 01d017852a3bd553155896522b0a3ed8f0c9b87868dc56bce2cef61c0c8a5cff |
| Diagnostic linux-reply.bin | 129e82c79428ef593fabdcdb41a0a6bb89dc3be527f7c96d4388dbf47b7ddab8 |
| Return summary.json | f6a898045866ac8c477f72d68beed862153a5e7ee1a15f5c035cce779969ee5e |
| Return now-health.json | 9b8520a401b5fe29d4fecacd2629086016c3a6bde1c997a31df63a682b534b02 |
| Return process.private | 75861c43618f2e9aa78e3656410e6d9ce429d61b33d22f9d7db7288e500f50a1 |
| Return kernel.private | 2d27f6029ec531f3f9cbfad9d2b14f2185e5e7bb4d2e597852f309dc2a7d0585 |
| Retained summary.json | 9e774cb200236e6f4e6a1e4f60121832abcb7fe6ab24f3dc3dd1e65c763e7d43 |
| Retained now-health.json | 1ab50bb5ba1f523cdf9d9b6a2578f43d002b91f3794282eabca9e061804ca228 |
| After verification.json | 8a3ea5a0e71c8350a3dff8084409c17e4fcf4611fa6a7b91ae7991cb8c197323 |
| After compat.json | b1d024373e919f0fec738c99e4b7dce1195180483f1144b1b00634eac4f9c180 |
| After manifest.private | fbfe1b87a8542d0f9cde4e62bc60011c7503956de2c3aa85fcfe1966b6f604f0 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Screen b178-armed | a6b004f791517796279c1dde7cd6341248ba7795b2207b23345fc8f498de5af2 |
| Screen b178-back | 0be736bb1f3a359179d979eee5b5dcf3d719ebfd517125b306eb51d207ce1421 |
| Screen b178-foreground | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Screen b178-info | 16d3db57f2685e3ffbe1565907089f5736b4fca0393710e6a617fa7763740b73 |
| Screen b178-initial | 844a75caf053c8594b0baf19cdddd468bebbd4429d053e135f430a8f62fddeb0 |
| Screen b178-installed | c00e5435c4070b010636271116f70fbc1a4904a1f5d0ce13c3d622ed41995e7b |
| Screen b178-library | a18d7d2546965234fd57848c97eb52f564cbc46e019cd7ef13a23927e0d2a2dc |
| Screen b178-menu | 7ee6981cafefc46b424f9018213a8b715fe45f5c69dd2fb6dc5a6422bf26633f |
| Screen b178-play | ca281ec7039a58463053847caa9d9688ea3bf1189a21c49dd07ad3d9c8d7bed2 |
| Screen b178-prompt | 605dd34e86c015e37bd4d9a11cd4242c8ece6ad23ad71b2f45faac4898ae04db |
| Screen b178-return | 0974b4b77cd365fa7101738b5a5da6476eceba9e05afb65dc52df9b6e6d045df |
| Screen b178-title | 5731128027d14f8bf51a730b19fd365e57cb106ef7b939b257d182a23e209c34 |

#### Build 179 resident Linux client factory check on Air

Built on 277dfb7f34749f31e18bbc64d57fc70522dd91db and the local inputs
below. With IDECK_LAB_CLIENT_VIEWS and IDECK_LAB_LOADED_FACTORY on the
bridge, and IDECK_LAB_LOADED_FACTORY on the owned x64 caller, the
0x34515149 request requires the same SDK subscription, pipe, user and
versioned views as 178. Only the Linux Play thread checks the resident
ARM64 module (RTLD_NOLOAD, no fallback), the factory and six other
entry points used by [Valve's native adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L716-L727).
It checks SteamClient023 identity against the borrowed SDK client and
requests SteamClient017. The additional loader reference must close.
The check does not consume callbacks or release the SDK's own pipe.
It never sends a client object, account or login material to Windows.
Pointer identity is a conservative diagnostic, not an SDK guarantee.
The [Windows factory](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L362-L369)
and callback translation are still required by the game.

Both host sanitizer builds passed, including nine baseline and sixteen
extended failure categories, stale and mismatched requests and replay.
An initial host harness limited every resource to 262144 bytes and
rejected the 390376-byte SDK. Only the private harness reader changed.
Using disposable LinuxRunner fakefs and both exact wrappers showed
178 to 179 upgrade, reuse, no-SDK refusal, wrong hash rejection and
downgrade refusal. A subsequent version lookup failed because the
7352-byte wrapper exceeds installed_tool's 7192-byte read buffer.
With 8192 bytes all seven checks passed. The committed source includes
this next-upgrade correction. The signed 179 retains the original
buffer and identifies the 6744-byte predecessor. No signed bytes changed.

The paired wired Air showed 178 in Steam Away after the prior terminal.
The first read used the request UUID as the directory name and failed.
Matched the distinct diagnostics folder through its preparation receipt.
A USB file read failed for the prior reply. CoreDevice verified all three
prior files. The initial termination signal left the idle owner running.
After a fresh screen, unchanged SDK, terminal, 14 pointer jobs and
unchanged process, content and cloud log metadata, retired only that
obsolete Lab PID. No game or active user test was running.
The strict signed app and helper used the same matching profiles.
The in-place update preserved the manifest and all three prior files.
The matched 179 startup PID was 69534. This is installation evidence
only. Verify the installed wrapper before one fresh Ratatan Play.

| Evidence | SHA-256 |
| --- | --- |
| Host arm64 library | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| App executable | 828ee07d34b3aa8e903ea5d65df896bc54d16089dcac370100328d823e4f71f0 |
| JIT Helper | 8e684188cbe50db234ce035af774bc76f290ccbbbf4dd8ad9bc665a97b9f5f91 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Previous wrapper | f0c350e420b021b08253dfd15959effec3a580997510062a15fa08e299438ddf |
| Signed receipt | 6c4c6f8260cda0b64ae3895ed01fbf7e6e795734ad0cd053fe59f34c55dffad9 |
| Pre-upgrade frame | bc3d68005e14b81a63ab2ad6b11e2b308f338f6cb97528dffad45a533507cc9a |
| Prior check | 31bfdb8d35f8729f444533ec42b3e5ef3d26c66ea06bc2571e8e33373268b9a1 |
| Failed attempt folder lookup | 857af3d9841c99a94c036b46fe27f28e1df8a6b9c023dcba598f5b160cc41afa |
| USB read failure | 5139b177d57c157a2fcc08148e1840999b064057230ae95c3364103e3aa6b7b4 |
| First retire request | 9fc3f90aa545e80aef9084d5e963ed8f270e83a16ba836d167ef6ed87300cad4 |
| Still present | 4b1392826182a37a725ffe57345f931f5a6372e376388823dfe88796638c5d9e |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Signed LabCompatibility/ideck-madeira | 242074e40e30528e42109dad1affb863ab9da99ad429de7159f440bb38f3bc0e |
| Signed owned-title-path.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Input LabTitleClient.swift | 5ea1d75488e749bba053644c5027e52136d2156e0074e3f824f704d624ae4dd1 |
| Input LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Input TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Input client-views-control.c | 1ffd5cb3e67298307c4c010dcd9e55a2e807ce24b72bb5b5ef9da75e764317ce |
| Input compile.py | e4f3534220d0d0aefb85fae43034e0668de380a267fb56ff5f008ecbe1e1ec11 |
| Input stage.py | fd6c4d34c8e83720896bae80175ad3381dfd5098d5ceb254dda0a0b32b3b1eb3 |
| Input build.py | 67c263bd33ddc52a788ed896a17659a1b072a27cb6f5298fb6bc35267fc92c65 |
| Input setup.py | adce29fd516e584e6add504422540b5cfa76ca9d0e62fae3266e2af5a2662467 |
| Input testpin.py | fe36ef4f2df57f2de931aca3df99de9825485a51f508d98453f48a8c27e70df5 |
| Input app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Input app/AirPlayQuery.inc | d73fdf1c0a8514874b67b45cc8a5703e79dbc7f63cb45065922231c7cd699004 |
| Input app/ToolInstall.c | c32fa1919b2df8e7f5759276ad94fd325cc4606c89a666e847d12a57675a0c0b |
| Input app/GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Input app/SharedSteamLibrary.c | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Input guest/compatibility.c | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Input guest/PlayClientViews.inc | 4045d866b3a16c6b83303186a4703707e34496ebb937d3c2b5eb3733ab0b23c7 |
| Input guest/PlayClientViews.h | 11976d7baf9f3cc72a9206683cec922b675268579ef752494dce5a8393f068f6 |
| Input guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Input guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Input guest/windows-client-views.c | 97560d1a14f9ce0bebf60d5f9721c728a9406567ecb3ee75a78cabca89841523 |
| Build preparation.json | f9f13a73b286a62be9dd0e96ffc48b0bf61321af2d6068efac57ce80d7449afa |
| Build prepare-evidence.json | 8ddad9c48eb1532b33f8e76d3fa0cbec45823520a4cb9ebff362b53e1127f0ce |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | 89d5d1baca513b160442fd73eeeae417f29b5429e188cdcee2db7162ef554b67 |
| Build linked-text.private.json | 0dde3469ddb5befe15dd233c728697aef2c88726fdac589f6656e5ddbd3dccaa |
| Build libideck_linux_frontend.a | e6441c3eafbba27e54b07be1eac241b1cc4de61f5fb9df1d57e01f572e710af6 |
| Host test0 | 68e58d6ebea17fbc0dd65a10751a68de576625a212190470a48959078e3990c2 |
| Host test0.log | 9517fc2dfc565e9d64a4fe58b1580a798c2cf591ca7d1f9b5efc6fdf01183fcb |
| Host test1 | 9adb7d354e8328ad74b82439fd4d85e989d25bd7cad5457b6eba01e77a180192 |
| Host test1.log | a998765196eff3976703d817b4b0fbab91020a74caf2a01fda2ceeecca72addc |
| VFS test.c | 904be39e36e6fdda600b29f8fcebfda4258eebe1176e37b64d9348f5706ddce5 |
| VFS 0/test | fda2ba6b3b1b42f35121bf32f65864472fdd2cf01ac2410ddc461019a785b6d4 |
| VFS 0/result | d344c6411d58d5b0dcbec60643de54aebf04ec7b94faf656fa41eb0f7c0b7491 |
| VFS 1/ToolInstall.c | 526dbf6d235b06328c941e0f8abdeb1900864b800d8e562dfeff1febb19ea54a |
| VFS 1/test | ffe11db88fb317beb2252b79436168ee8c91c53af83ee90fd9316794d04c81ed |
| VFS 1/result | 7ad6dec474150d01672bbca7b90ced95d4e3e4eec2c7d80afcd3910a937eebbb |
| Device check-health.json | 37c5bd893abee1089514b8a7b277d0f57694b9b3c2cba8c7bcad76cc80e51bec |
| Device last-health.json | 1d33b8f87af9284728e17699845a22ee767c02f37d3229ae085c5ad85e1668bc |
| Device last-terminal.json | 5b16be638d9ac499e337f33702b972e0b4c3a18a4e69d755bbb6a3f10ab7854a |
| Device ratatan-before.acf | fbfe1b87a8542d0f9cde4e62bc60011c7503956de2c3aa85fcfe1966b6f604f0 |
| Device ratatan-after.acf | fbfe1b87a8542d0f9cde4e62bc60011c7503956de2c3aa85fcfe1966b6f604f0 |
| Device afterclient.exe | 49b14bf84d1309369371155514152c7d90b94ed25660d532fc4fe6df028d0ad1 |
| Device afterx64-query.bin | 01d017852a3bd553155896522b0a3ed8f0c9b87868dc56bce2cef61c0c8a5cff |
| Device afterlinux-reply.bin | 129e82c79428ef593fabdcdb41a0a6bb89dc3be527f7c96d4388dbf47b7ddab8 |
| Device retire.json | ca74a45a64f4b8569735f66522a7b835b5f03bf2a2ac42dbb48bb1663c6460eb |
| Device install-179.json | 71cb604154edf232157da8209b8091b2cac64d1ea9f6e708bfb941ed21604f6c |
| Device launch-179.json | 6f5bcdb90225cb1ce65bf724ba5f32b3427ec1135f05c6a2bb239aefcd00d2f8 |
| Device start-0-startup.json | 9ff70e328cf410746e7445e1a94e0eef5e540059db401c41ab75cf880494bee5 |
| Device start-0-health.json | 8076b9427f9fae19719012354870022de4257d9550a3cf083cdee39ff15812e8 |

#### Build 179 Air observed different client objects in one Play

On the selected Air, Build 179 PID 69534 entered wave 2 at observer
second 198. Both installed wrapper and SDK hashes matched the signed
resources. The initial black frame progressed to the Steam logo and
then Big Picture. Wired iphone-control opened Library (40 games),
Installed (1) and Ratatan without any login prompt. Armed the resident
factory check and enabled JIT. At zero prior Play submissions the
matching receipt showed six pointer jobs. One tap at 110,386 produced
Starting launch. Cloud was out of sync with no save selection prompt.

The only waitforexitandrun at 06:12:23 UTC December 17 completed at
06:12:28. In that Play the SDK reached stage 9 and the existing prefix
bound with status 0 and no refused writes. The owned PE submitted
0x34515149 for 2949320 and received 0x34455149 category 14 with
matching generation and sequence 1. Therefore the prior live SDK checks,
resident-only loader lookup, six additional exports and non-null
SteamClient023 with factory code zero all passed. The direct factory
object differed from the object returned by the SDK's exported
SteamClient function. This branch never tried SteamClient017.
No evidence identifies a second account or failed license.

The caller intentionally exited 40 + 14. Wine joined at 54 with five
provider detach frees, no access violation and no stack overflow.
The wrapper still returned diagnostic 125 (guest PID 395 wait status
32000). The frontend resumed on wave 2, title page visible. One Back
input returned to Installed. Ten pointer jobs and no failures at
sequence 64. The 1736-entry prefix listing includes two complete
attempt directories including the prior run. The game and original
Windows SDK hashes are unchanged. Only LastPlayed changed in the
manifest. No game.exe ran and no game cycle qualifies.

The [SDK inline accessor](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/isteamclient.h#L134-L139)
uses SteamInternal_CreateInterface with the version string. Build 179
resolved the bare name with dlsym. These are different call sites.
Pointer equality across them is unproven. Compare the explicitly
versioned SDK path and the native factory on the same pipe and user,
with no game admission based on identity. Preserve the live frontend.

| Evidence | SHA-256 |
| --- | --- |
| Package manifest | 6c4c6f8260cda0b64ae3895ed01fbf7e6e795734ad0cd053fe59f34c55dffad9 |
| Inputs | 8ddad9c48eb1532b33f8e76d3fa0cbec45823520a4cb9ebff362b53e1127f0ce |
| Early wave | ac9a534bebd64f9cbf12513b2d9bda2126fd146057a01e6fb026d51df2245495 |
| Armed | 48cebe67bf4271507481a6c79c46f2d9cd50eb96da3343720cdfe858abf6ab96 |
| Bridge | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Compatibility | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Views | 4045d866b3a16c6b83303186a4703707e34496ebb937d3c2b5eb3733ab0b23c7 |
| Factory | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Live summary.json | 85e22b0bb8aa0458fe6ba326b8e04b03856c9e3f25063d5b548f0d308b539cfc |
| Live wrapper.private | 242074e40e30528e42109dad1affb863ab9da99ad429de7159f440bb38f3bc0e |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | df95a793bac2de5a32a5e68356e4f776df74682457af4fbb974e576e959613c0 |
| Diagnostic owned-terminal.json | a0b8eae81cf8091a2748b567199aa14223ced50ced3eaaf063266c449db903d0 |
| Diagnostic owned-health.json | c812ec0520ae8e99137d5b49476280016c3f746ab7b202a380dbf5a4a398a310 |
| Diagnostic owned-startup.json | 9ff70e328cf410746e7445e1a94e0eef5e540059db401c41ab75cf880494bee5 |
| Diagnostic owned-native.private.log | 4508b15c5483da9faa1993decb9f204b8882cec1fb46d4217e06b0d9acc94873 |
| Diagnostic jit.private.log | db95d71f6812b50e0614a7cc10a166ded99c25d88d30a5cd04ae8b5fea231f5c |
| Diagnostic client.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Diagnostic x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| Diagnostic linux-reply.bin | 805fe3d3775ce7df634300a76ea4f0d7af11e787b482cadefff0611b38f0299e |
| Return summary.json | f330c6a4ca186b68a5e554ecaae2a8fe4e7c3a3cd2dc5a1e4291713a20db6364 |
| Return now-health.json | 09ba22be06853304449f984cdc48878e83a09179cd4595c63df0b52bfcbc19f6 |
| Return process.private | bc6b3b305810b4d0ee55aa267aaa54a56218dd0410df76effeaa84f1b5560656 |
| Return kernel.private | a41705635ce263611c9940d9b3ee744238fce523a02530449ec122c6cce2c7d2 |
| After verification.json | d702bf9ab180868604c01482e277cf8f274f574843af6c2afaff0d5664d2b965 |
| After compat.json | 8ac3e14bddf465c3a4e70a0234ed6816dd7417f0b49bdd756a2a26f2091ad982 |
| After manifest.private | 57fe80b0255d068a504fca81c6546666e1f0f4405f054ac19519df05e0589b85 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Screen b179-after | f75f5d89c0593ecb13ff341731f52a1663e1dfa314bfa5505a29207def4ce512 |
| Screen b179-all | 36c4d615db2aec6c0f3477533a1d048d3f4d2d72f2bc29807dff612fe175a416 |
| Screen b179-armed | 0438ef76af30696868a16157bb0cb906ade13c795f4252f604906365bc937b70 |
| Screen b179-first | dd6628dc6e93aa1ee034bf587bd5cf64e41a3d4f56d375858ffdae8d299aeaa4 |
| Screen b179-home | a061130ad4febe9d19fd820bbfa93fe9f8743bc26df081290393101a95e05839 |
| Screen b179-idle | bc3d68005e14b81a63ab2ad6b11e2b308f338f6cb97528dffad45a533507cc9a |
| Screen b179-installed | 4d6a0319ffbb8439bf7baf4e465b1766daadb60bf12db4b5bc80514a8f0ce5e0 |
| Screen b179-library-home | 7f3f3643cfed4882395e1f2862ce6d3e1222650969fbb45c4c7416eb529f8b06 |
| Screen b179-library-return | 4c67561896e755f9f3dc3e0245510a0278a65695defa332b59decd8051e389a8 |
| Screen b179-main | 3e51f4a0f287471063a2be6c90cbff5f5895f54b0ebdb875b9910767b6272a76 |
| Screen b179-menu-ready | 044b6580c125bff52d74ed3f445261245e7e56aaca25ecef3f1224a86bec0b1a |
| Screen b179-menu | 0215e42d4d87a2cafce0a4fc6b701c0e9bf9c989d63d0597a179c0348a3ecd36 |
| Screen b179-next | b7e832f644f27adec1fa2569142cb895f841b2272d3716cfa86a65476860ea04 |
| Screen b179-play | df331e7245835ac8e682f04d5fa652a84316a4d1d35574d920cc17e6972317bf |
| Screen b179-prior | 83f95dda541cb12ce958e478657e38455992a158b00d9262eac938fd583eded5 |
| Screen b179-prompt | f55433374a1a9bbfbeb2697cfce8b533b9ed62e0316a2890d0c4475f4f421112 |
| Screen b179-return | 6cd0eed2aa13a2e0a59545f8cf379b19c779bab880b8fe0b0327c520789c9e3a |
| Screen b179-title | 84ac53e383e156a5349abc2613c73942f2c8d583c3c236c9dad69ba45cd68b0a |
| Screen b179-wait | 9d3c6aa5a968ba7f56f23e99399243ca97ca5807cb3cfaf78d1d52e061764c10 |

#### Build 180 explicitly requests the SDK client version

Baseline 244e58e73dd7b1fefcb5f3b386e31b319e13491e plus private
inputs below. The previous guest resolved the unversioned SteamClient
export. For the opt-in factory test only, use the explicit SDK version
request following [Valve's accessor](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/isteamclient.h#L134-L139)
and [its declaration](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamworks_sdk_163/steam_api_internal.h#L19).
The raw factory equality and client code checks remain unchanged.
Keep the same current SDK pipe and user, online, subscription and
AppID checks and all six export checks. Both factory versions must
resolve before a positive diagnostic. This does not implement a
game-facing Windows client.

Both host sanitizer builds passed for the legacy and versioned paths.
The versioned test rejects use of the unversioned export. The first
upgrade harness read the candidate from a not-yet-staged directory.
UBSan stopped at a null test buffer. Switched to the actual compiled
input and checked its size before the negative hash test. All seven
fresh fakefs checks passed, including 179 to 180 and recognizing
the new 7384-byte executable inside the 8192-byte limit. The Windows
diagnostic, SDK, ntdll, FEX and prefix template are byte-identical.

Checked the selected Air, signed app, helper and profiles. Matched
the prior terminal and checked idle foreground, input and log activity
before retiring the obsolete Lab. The in-place install preserved the
manifest and three prior attempt files. Require a matching startup
and live wrapper before a single Play. No game result is implied.

| Evidence | SHA-256 |
| --- | --- |
| Host arm64 library | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| App executable | 7aca747fe28f958c50651efa09580b6dc7ae748872ead9fbcf8128bbb803d646 |
| JIT Helper | 7982342e7e69445f608fe177e5a30fc11053637447beb100f86d2b3b86608459 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Previous wrapper | 242074e40e30528e42109dad1affb863ab9da99ad429de7159f440bb38f3bc0e |
| Signed receipt | 48762d4a27d12925f4a63e2b478c4d86963c748906ba69b2533d52701397ecc3 |
| Pre-upgrade frame | c04c54828c4395063eb46722e9ed1c0305eded354f4d146d837072a6bafe62dc |
| First harness error | 77bffb0829b65df033d17db053ac5627e37cdbcd1ca97aa86ac9927ab8ed4e2d |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Signed LabCompatibility/ideck-madeira | ab20d6f9978502b27f047434869ce56b43e65f0fb1bcbba769924b12540034d4 |
| Signed owned-title-path.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Input LabTitleClient.swift | 5ea1d75488e749bba053644c5027e52136d2156e0074e3f824f704d624ae4dd1 |
| Input LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Input TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Input client-views-control.c | 556c20510059d11d2894953c6115f90cd1b6e6c5aa758c78370e6feebfe3f5d8 |
| Input compile.py | 0686851d629be319768c1f86501c402d961df87342d25b2fe5c51ec98cc263aa |
| Input stage.py | 0fabe0eb6f2aca525a708d63af54861bf41fee8dcb9c21df468a5669768842c0 |
| Input build.py | 7276e2af7924b506299e3d688a936b6ed140124ca2d3e109cb4d69afc215b576 |
| Input setup.py | 8af70e634b879b9f720252223b5b53e6a135363077acb9f9f3f70ed327236aed |
| Input testpin.py | bdf505017aa92b0a2264d0a890b7503326b556a16d43fba770653ce822445ba8 |
| Input app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Input app/AirPlayQuery.inc | d73fdf1c0a8514874b67b45cc8a5703e79dbc7f63cb45065922231c7cd699004 |
| Input app/ToolInstall.c | db4d3a568da91086c2c961d5a1d9deb3cd140aeebba3da9b1de85068076e68d4 |
| Input app/GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Input app/SharedSteamLibrary.c | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Input guest/compatibility.c | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Input guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Input guest/PlayClientViews.h | 11976d7baf9f3cc72a9206683cec922b675268579ef752494dce5a8393f068f6 |
| Input guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Input guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Input guest/windows-client-views.c | 97560d1a14f9ce0bebf60d5f9721c728a9406567ecb3ee75a78cabca89841523 |
| Build preparation.json | 7ddd430ee6b39b7035079c6487e8cc71ed7c086b13f8eeb0f6bbd5c9a409ed7e |
| Build prepare-evidence.json | 596f1f72ff78dec5b5820bacc1e15b45e01012a6449b3db310c9376be73f4347 |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | 198f924df3087843e78632eb892c22ed6beeec9fd702086d43c8501a0aa65e53 |
| Build linked-text.private.json | f4ddcb8cdc5c42a6b5f4d72fcb8e00c4eaa12ff2c4733425a4c9a1d463d901cc |
| Build libideck_linux_frontend.a | a96079e8c16251ef1461005db573065107d06978ca17815533bf59fbd6fa36de |
| Host test0 | f5cc8a68d687699e89b70500c9df94654d79433c46bf219184b850faf9ae7775 |
| Host test0.log | 9517fc2dfc565e9d64a4fe58b1580a798c2cf591ca7d1f9b5efc6fdf01183fcb |
| Host test1 | ec80d668d58e8af9d273723acd3b6a91032b67b132d1ba7970e1829095b646a0 |
| Host test1.log | a998765196eff3976703d817b4b0fbab91020a74caf2a01fda2ceeecca72addc |
| VFS test.c | e263cb69c97c8c58d58e2b638aec9b79e4965f90d8b52d11fe8087be6ecb6ba0 |
| VFS 1/ToolInstall.c | db4d3a568da91086c2c961d5a1d9deb3cd140aeebba3da9b1de85068076e68d4 |
| VFS 1/test | 57864f7fa9268a7ad148f0d8f2f9bd0e9c566c88185ef35ceed7472a53a211f2 |
| VFS 1/result | 7ad6dec474150d01672bbca7b90ced95d4e3e4eec2c7d80afcd3910a937eebbb |
| Device check-health.json | a914575a49d5e19e99ebca48203e1c320ad965242df3bf66d4ae818fe36ded36 |
| Device last-health.json | dd9d7c6dfea343cfc0b591c4849cbcb669ec3cc0a016812e9e81c94886c6a7d4 |
| Device last-terminal.json | a0b8eae81cf8091a2748b567199aa14223ced50ced3eaaf063266c449db903d0 |
| Device ratatan-before.acf | 57fe80b0255d068a504fca81c6546666e1f0f4405f054ac19519df05e0589b85 |
| Device ratatan-after.acf | 57fe80b0255d068a504fca81c6546666e1f0f4405f054ac19519df05e0589b85 |
| Device afterclient.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Device afterx64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| Device afterlinux-reply.bin | 805fe3d3775ce7df634300a76ea4f0d7af11e787b482cadefff0611b38f0299e |
| Device retire.json | f960e59a2642625609d1cc780cc744b2f37941771a0b4637a55f3da61ce0c98e |
| Device install-180.json | 66a534ec158a148ac7c4a0cf188a8b4fd8ff374906ae63fc5dbef8ea8fd9ddc4 |
| Device launch-180.json | abb371ac9adb16c071fe34245fbbbcf4054a271f1b991f6c73f77de77099336a |
| Device start-0-startup.json | 5c6b4bc39d66d02b85dccf8b06d6fb88734e138f4d622a30671c232c61e183de |
| Device start-0-health.json | 1bf2d4c322f1bc200d54bf0ecc5525f057b728b58f8737736d719c03db7e2926 |

#### Build 180 Air exhausted Wine arena candidates before the query

On the exact wired Air, PID 69872 reached wave 2 at the 198 s
sample. The in-container SDK and wrapper matched the signed 180
resources. Big Picture, menu, Installed (1 of 40), Ratatan,
Enable JIT and the armed receipt matched. A single Play tap at
110,386 produced one waitforexitandrun from 06:29:13 to 06:29:20
UTC. Stage 9, AppID 2949320, prefix bind 0 and zero guest write
refusals matched the same attempt.

All nine on-demand Wine reservations failed with Mach status 3,
including the 2 GiB low fallback. The matched log explicitly recorded
NO ARENA RESERVED, then the native stack overflow and termination
0xc00000fd before any Windows query. The phase 3 terminal matched.
The two missing file pulls alone were inconclusive. The 1738-entry
listing showed only client.exe in this fresh directory, with the two
prior complete exchanges retained. Neither the versioned accessor
nor the factory identity test was reached. This is not a category 14
repeat or evidence against the versioned accessor. Build 170 had a
similar reservation failure after a much longer session. This early
failure rules out a long idle interval as a prerequisite.

Linux recorded wrapper PID 401 wait status 32000. Steam stopped
tracking PIDs 401 and 398. The title page remained visible and Back
returned to Installed with 10 pointer jobs and no failures. Wave 2
was still responsive at sequence 63. No second login, game, Steam
exit or save choice. Cloud showed out of sync. Game.exe and the
original SDK hashes were unchanged. Only LastPlayed changed in the
manifest. Zero qualifying cycles.

Next isolate reservation timing with the existing 2 GiB Wine hold,
retaining the later shared private file backing and original SDK
query. Require actual adoption by Wine, no guest backing failures,
real Steam interaction and a fresh request. A pre-Linux hold alone
did not sustain Steam on the older 159 build.

| Evidence | SHA-256 |
| --- | --- |
| Package manifest | 48762d4a27d12925f4a63e2b478c4d86963c748906ba69b2533d52701397ecc3 |
| Inputs | 596f1f72ff78dec5b5820bacc1e15b45e01012a6449b3db310c9376be73f4347 |
| Early wave | c6a71f2089c0625f4ab5a64bfd800b9c224eab6a69c659a46b7151f8b59977f5 |
| Armed | 75ff50d9657ab9eacd6cdefe72c3d4332f623491ea5323bbe3d5ea27d76a2fb2 |
| Bridge | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Compatibility | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Views | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Factory | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Live summary.json | d719a05a02f38e663283db162bdf4ae7d4f81378d5e0f70372446932bcb40cc9 |
| Live wrapper.private | ab20d6f9978502b27f047434869ce56b43e65f0fb1bcbba769924b12540034d4 |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | dd91581451b7f063de483e0f6911e93964d233c06a7cea86d239d54f3132db1d |
| Diagnostic owned-terminal.json | 30faa26f04e9113dd565c3363ca76de9da5264926ac129ed95180ec4fd472e3a |
| Diagnostic owned-health.json | c8db980492437fba2f9e3ac79452cb2c7a30ddeedca82302bb62659206a81b46 |
| Diagnostic owned-startup.json | 5c6b4bc39d66d02b85dccf8b06d6fb88734e138f4d622a30671c232c61e183de |
| Diagnostic owned-native.private.log | cdd605639ddeeb398076292cd78cd2574bedb992ec4502ecbf0733b7101bb70e |
| Diagnostic jit.private.log | b34a3106e96dd6791b15f8ee56fb88a786ff3d91a4e9616178298bd1243804c6 |
| Diagnostic client.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Diagnostic x64-query.bin-copy.json | 0a795f26af6b85560b3ab4ff08b8dd8e14b36537ca0bf2d847d7764fb95bdd47 |
| Diagnostic linux-reply.bin-copy.json | d9e2a204b93168901dccd7e33720c54efbeabc80b84ec3bcf22413f895562451 |
| Return summary.json | cebdd4486f6ffac1dd1f89da4d07a8288650703195ca4ffb4205957c19cc8146 |
| Return now-health.json | c7251f111365287c2cb6e1c364a064b65cd81f41b1e567a374d065cf2b15cdc2 |
| Return process.private | 8ecca0a84e6da513d942d30fc4f71e1fe73b1e85696bbc9e20c8c44733b81285 |
| Return kernel.private | d4cf442ca9cbe918954f8c53246ba2baa29cff8e10b2113b3a543c71063277f7 |
| After verification.json | 4a9f000c3de387ad225261709de0a6bd10f1c831907c95b7877e452e3a19e948 |
| After compat.json | ad5f1b65c2779881efe37122e013e0d50050a261639816bc78033836b2709bf7 |
| After manifest.private | 630d631782b776e36ecc0ad80860f64eedd691388b2e4934af4933ed268e9a79 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Screen b180-armed | 633c98edead44368b7e56e016d94004f392c4cc8d84c69b388d3809555effb64 |
| Screen b180-idle | c04c54828c4395063eb46722e9ed1c0305eded354f4d146d837072a6bafe62dc |
| Screen b180-library-return | 0a4dcf1ab899958c184d0038571adb2d5ff3202eca9fb98c7e5589727e10c7b2 |
| Screen b180-library | 4acf797e3cc91c66d3fea1339e0488d3b05753a5a3fd49795d3237c1b244134d |
| Screen b180-main | 1b0c66e5b38c74f5b7f76c3304b365ef2401b7390fc83e1eb427ebe0ffbf5717 |
| Screen b180-menu | 1b088c87397aff9430de4e7531c86b0aae33cb5e5e20e35beca573f9e351511b |
| Screen b180-play | 57837b7e1f0e584fdab95c4f340cf57ca8b467b9d4e266a2bb35ea9bad91a57d |
| Screen b180-prompt | ea8fc042f52c725bd3c9b53f248098c249e05b669224b4058ec8e02b46faad22 |
| Screen b180-return | 2f4a80f575c63ddac44a3e1974bfd4f152f3927fb8d38d85d7cc7bc8620584bf |
| Screen b180-title | 8f8192a95fbe94f68349a6c8213ca3725f2c36e98a6acca3f2a044a3b9f470a1 |

#### Build 181 combines the stock Wine hold and file sharing

Baseline e72334e9af5bc8f4cba541768b51f47df2d3c461 and the previous package's exact guest,
owned x64 caller, game prefix template, FEX, Wine and SDK.
The prior 180 had nine failed on-demand Wine reservations before
the caller sent any request. The older 159 early reservation option
excludes the subsequent private file backing optimization. Instead,
reuse the separately staged 171 shared hold entry point after
recordBeforeLinuxMappings. Its optional linux-steam-shared-hold-control
requires active file backing, the isolated Lab, retained frontend,
fakefs audit, owned title control and idle guest. It calls the same
2 GiB reservation function. A failed admission ends the experiment
before the guest starts. The original early flag is absent.

The staged entry point matched the prior tagged source exactly.
Its reproducibility check rejected overwriting and a different input.
The 26 frontend archive members all matched 180 individually. The
whole archive hashes differ. The stripped Linux wrapper and owned
Windows caller were byte-identical. Checked signed Lab, helper and
matching profiles on the selected wired Air. Verified prior terminal,
idle screen, input and activity before retiring the obsolete Lab.
The in-place upgrade preserved the manifest and prior caller bytes.
Matched 181 startup PID 70280. Require a hold receipt, retained Steam
with input, actual Wine adoption and separate proof of the request.
Installation alone demonstrates none of these.

| Evidence | SHA-256 |
| --- | --- |
| Previous terminal | 30faa26f04e9113dd565c3363ca76de9da5264926ac129ed95180ec4fd472e3a |
| Baseline log | b34a3106e96dd6791b15f8ee56fb88a786ff3d91a4e9616178298bd1243804c6 |
| Admission frame | 2100ad7f3f9e947a2eb88299dd480b6e50532be53fc29be81c4911eedb51bd58 |
| Staging control | 9023c7bdd9327cf3486251dc2dff4126d0f73c64f0214c165b37ab729e53c8e8 |
| Staging test | c353a193249ca8da08b8804d2807a9ebd75dcf50665fd970b7cfe99f4b325a19 |
| Archive parity | 74c0b9f37860c0e8372354ad558625323d3c7a5d947e916e15744ab179b42b3c |
| Lab | fe5d97fbe3e5c3e39c4cec530c922219eb08e93583326601a42728c617a61210 |
| Helper | 15f10853aee44f0b3374ab4e2729a57de959352a64d8dc6e96b67a045713aa51 |
| Signing | 37f0750c2dd07050216d50abd525775951884a369431acb760f3d5c461f7d5a4 |
| Build script | d56c8feed846c6fff5ca45ae1cc811199cfc6faef970018a958258b4465d4424 |
| Input script | d7930971699bbbd18d46b37ab2d563245c239fea39b862758309647558050f08 |
| Old frontend | a96079e8c16251ef1461005db573065107d06978ca17815533bf59fbd6fa36de |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| LabCompatibility/ideck-madeira | ab20d6f9978502b27f047434869ce56b43e65f0fb1bcbba769924b12540034d4 |
| owned-title-path.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| HybridLinuxMain.m | ed6e66d047e33a498c0717d5f9ba3a1bdcb76e8b741040c4ee740ec4338b53ff |
| LabMappingOwnership.inc | cd639088112b1d63f2048ac49e59f29a7124a4a5802c74f8942dc0d54c313c15 |
| LabOwnedTitlePath.swift | 5ea1d75488e749bba053644c5027e52136d2156e0074e3f824f704d624ae4dd1 |
| libntdll_unix.a | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| preparation.json | 8c3e411532ca7a51b4b20b16b41704040bf21634bc374a1cb7c35885f618cf16 |
| prepare-evidence.json | d3a440366db56cd483ffa655a5a4069c933b7da1e3afa67b0d5e2e33eb89f74a |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| package-validation.json | 3d404322be44a2af6d9b1f83ff8f4fa12a2843c9d86d97d2d1df8c0dedc0f15f |
| linked-text.private.json | fd5319bd228bcd3199573848bfc9be455f911ecdd43087688f889e654c679513 |
| libideck_linux_frontend.a | 331f537281db72753962fc365d83ef85518403d9ff62a7b6f60bacbf776069e1 |
| last-terminal.json | 30faa26f04e9113dd565c3363ca76de9da5264926ac129ed95180ec4fd472e3a |
| last-health.json | 76a6f1201e86228650219234c91114d11c2e5bed89f760b51d750fbed533cd7f |
| ratatan-before.acf | 630d631782b776e36ecc0ad80860f64eedd691388b2e4934af4933ed268e9a79 |
| ratatan-after.acf | 630d631782b776e36ecc0ad80860f64eedd691388b2e4934af4933ed268e9a79 |
| beforeclient.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| afterclient.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| install-181.json | 3945299a23ac16969271173aae2e6db603ce9439006bd938f170166e67e5f954 |
| start-0-startup.json | 2bbf42457ffa0a56cd6133d28b577df7ce96cc7b031eb133066bda93e1d8a08f |
| start-0-health.json | c63842f61c84fb04955365104a604345343ff54a36177c0106b5266052ba6b53 |
| launch-181.json | 24ef403c88c7e8ebcd9bff47899445f0b0f847fecc353d7d599b625761e180d3 |

#### Build 181 Air adopted the reservation and matched the versioned factory

Build 181 on the configured wired Air recorded backing enabled,
hold status 0 and 2147483648 bytes before Linux. Wave 2 at the 198 s
sample was followed by the real Steam home, menu, Library (40),
Installed (1) and Ratatan. Menu and title transitions took multiple
observations. The selected Lab remained in the foreground. The installed
ARM64 wrapper and Linux SDK matched the signed package. Enabled JIT
after the Lab control and checked the armed receipt at zero Play
submissions and six pointer jobs.

A single wired tap at 110,386 caused a spinner. PID 70280 recorded
one native capture, one SDK observation at stage 9, sequence 1 and
AppID 2949320. Reopened the existing prefix exclusively with status
zero and no guest write refusal. The matched Wine log explicitly
records adoption of the early 2048 MiB reservation. No fallback
failure or guest translation OOM in the captured logs. This distinguishes
180, which had the same caller and wrapper but failed before the query.
This sample cannot establish repeatability or sustained gameplay capacity.

The x64 request 0x34515149 received 0x34525149 for the same AppID,
generation and sequence 1. The explicit SDK SteamClient023 request and
resident factory agreed, SteamClient017 resolved and the extra reference
closed. The six auxiliary exports resolved. Only the live AppID,
subscription and online views were queried. No Windows Steamworks
client objects were returned. Compared with category 14 on 179, this
supports using the SDK's versioned accessor. The change in address
reservation timing prevents a strict single-variable comparison to 179.

Five provider frees, both termination calls and the Wine host agreed
on a clean exit. The Linux wrapper remained diagnostic 125 (guest 403
wait status 32000). The native terminal reported phase 7, status 0
and resumed input. The title page reappeared. Back returned to the
Installed list, with 10 pointer jobs, zero failed and wave 2 at
health sequence 77. A separate Steam process-log follow-up was
unavailable. Counts are from the original native log, SDK receipt,
paired files, before and after health and observed input.

The prefix listing had 1764 entries with three complete exchanges.
The game and Windows DLL hashes remained fixed. Only LastPlayed
changed in the manifest. Cloud showed out of sync without a chooser.
No additional login, Steam exit, or manual save choice. No game.exe.
Zero full game cycles.

Next verify an actual game-facing Windows interface and callback
lifetime. The owned x64 control has no CreateInterface export.
The [Valve PE adapter](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/steamclient_main.c#L362-L369)
requires translated Windows objects and a corresponding native side.
The [native loader](https://github.com/ValveSoftware/Proton/blob/proton_11.0/lsteamclient/unixlib.cpp#L681-L700)
cannot directly access the separate guest ELF from the Darwin host.
Preserve this live session and the Linux SDK owner's lifetime. Do
not substitute the one-shot diagnostic for game client admission.

| Evidence | SHA-256 |
| --- | --- |
| Package manifest | 37f0750c2dd07050216d50abd525775951884a369431acb760f3d5c461f7d5a4 |
| Inputs | d3a440366db56cd483ffa655a5a4069c933b7da1e3afa67b0d5e2e33eb89f74a |
| Early wave | ad92a1d804bcb8d75f358c50ebf2f76f39e07203db17a49a70c129b4ac668ee5 |
| Armed | ae0244ce61c1d21c814d8d4d9de6ba29bf73d22c283abbb5d5ab037794181378 |
| Bridge | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Compatibility | 0b21e10bc6bf506fe8bb18a689db383e379f7fad7e2294faf5e48dd459292a5a |
| Views | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Factory | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Live summary.json | 1208616c2046c737f84faf541dcafef80dbc6ba13948364852e828cf24e9c218 |
| Live wrapper.private | ab20d6f9978502b27f047434869ce56b43e65f0fb1bcbba769924b12540034d4 |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | 6c1f69aa58a323c1dac9639fbecb0e9a7143f67a259a4468c3c182aa51cbf6c8 |
| Diagnostic owned-terminal.json | 1565e99f962cd118771668fefc69801e032aad63d1fa92075fb69df3f5c10666 |
| Diagnostic owned-health.json | c0d1cca811f8029adfc09d3cc2cee7546cd2ac691a631bdd59d72cfe94a93fa1 |
| Diagnostic owned-startup.json | 2bbf42457ffa0a56cd6133d28b577df7ce96cc7b031eb133066bda93e1d8a08f |
| Diagnostic owned-native.private.log | 4174fbe64c9666f6b2a2e300129339005018bd96b43d13813cae1b176f8d31c4 |
| Diagnostic jit.private.log | b104f6fda15ae5c349264822cf460ec5c38b6018be0fb50475ca85ae47e8b5dc |
| Diagnostic client.exe | bbac359cd7fd8b57c346c18f4afb4c451a98557c856abc417896ad49d52b805f |
| Diagnostic x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| Diagnostic linux-reply.bin | 34a508eeeab1d40b6bc05e3178923df6bab2d3dc63ac136fe41efe7c249d3634 |
| Return current-startup.json | 2bbf42457ffa0a56cd6133d28b577df7ce96cc7b031eb133066bda93e1d8a08f |
| Return current-health.json | c1f0d6e84336c1414d10b936e8e5ce90ebb2ded193b1dc639366978bc32ddf1a |
| After verification.json | 3ad65e51ff873a9e9b2739665beb5e8ba242e2dae98361738b7705357928fd22 |
| After compat.json | edbd462c3176c1f5b750af6195ee27744743f7376630ba93823c9c98f23790f0 |
| After manifest.private | 9493fa304526f839c3c2b865dacba8195993a764fd1c2f92053d3eea4141a907 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Screen b181-armed | 4389280c2dfdc249038e8bc41e69e298b2f4fcc19b9784250d4bccbcc70ac729 |
| Screen b181-before | 532fb85bb996e34723d70f239fd9a2141dd1993d444688552fbaeb392fc6be09 |
| Screen b181-detail | 34618a1a99b66a6352089e7fc362d336918023865b7bf8018c343417100dc9a6 |
| Screen b181-home | 6e72e840b47bc5b13deec5c0e3772f2e44d3312542c162d1e54eb23cb9347c16 |
| Screen b181-idle | 2100ad7f3f9e947a2eb88299dd480b6e50532be53fc29be81c4911eedb51bd58 |
| Screen b181-library-return | dfa19c5f1e37d3455828ece880bb27e7f49b823c632abb614413ac4e96b00306 |
| Screen b181-library | 0a76cdc0ff0f772141143cb9e262ef39919e036730d374050beaea030880d61b |
| Screen b181-main | 368a4ba89e851b487e8e1009db4bf18728a730cc5ba98850f44ab77a436983d0 |
| Screen b181-menu-loaded | f52f238938532b06c74e5d312d3bb0a8cfc8b3b511713f1e245a72bc287e91fe |
| Screen b181-menu-open | 4c0eff9485f46915952efdb0afcbb15de969eedd7cedf4e7293979b26b5e9782 |
| Screen b181-menu-ready | 66c7397cc101ae82b2827f36cc054f9f73b6ac6c7962ec3646dce357069a38c5 |
| Screen b181-menu | 273bca811ef8437ae676f967845d20ba382a053d557448ba4231758b4d0325a4 |
| Screen b181-play | 88f70a60b504bea48f97ce00dc54d69c8feb06a76f1f4cfc68902999a1da6fa6 |
| Screen b181-prompt | 4425bc3623e332324f0acacef0f1b1ea44afb3e3f39815fe2f85555890ad8f17 |
| Screen b181-ratatan | 90d02ba1a20a73243b47cd3c281824f91e1c5bf960332d9f92a24421412f18a5 |
| Screen b181-return | bcbb41b51e7ba6394582fd2d503530faa4ed8821a6969bccc08a04e20c032b0a |
| Screen b181-title | 3274475f28e36abaa60104e706205b9ab4cadb14a5c55261bfb730674d0a5cc7 |

#### Build 182 keeps one Linux Play across three Windows requests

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

| Evidence | SHA-256 |
| --- | --- |
| Earlier health | 5fb7d8085a7707dae2ad43601c11f86abb45fcd6dab3369a3f8bda2a1607c34b |
| Idle shell startup | 407f946704d88c9081b9f5fd031e20148dea48552e0aea36a8b28bbb0e0baa62 |
| Idle shell health | 7d28e41960ead3835771960ca2693b4962134bc6380d2604b9d8c325e612451d |
| Idle shell screenshot | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| ARM libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Combined test | 0efcacf6294be30d2dc2d76fd70a5b9e1138d428dbad8a5793de72e34a34f621 |
| Combined results.json | a7d2ce47aa37db2eec0d839ed58cecea828315df0aa4cb95227e37c8d7e3924c |
| Combined harness.c | 51e431816966aa5ec48ca5065dd0c6f06262891fd9239c0f181f9007323b239a |
| Combined windows.h | 40a4ce6318d03af40eafdf5d316c160df880edf605f0a19c0fd56349c92354a3 |
| Combined check | 4ab1dd624c0a675510199add675a1cd6e1459cd3fe563f51cfd621e132a62f41 |
| experiments/linux-steam/app/ToolInstall.c | 0de93ad6b3ce10a5a6e23c2ac87f056107e5486cfe36b635b8fdf2b1e86fee79 |
| experiments/linux-steam/app/AirPlayQuery.inc | 0e542e3f86669fdaa0457cd61646423dace14fb81640b8f571cb1d710748d90e |
| experiments/linux-steam/guest/PlayRounds.h | a2b9b7186b67d9772c7d64772ecea097cc21e3081499cc25a7dc99649eaf1109 |
| experiments/linux-steam/guest/PlayRounds.inc | 3274975e1dcd6a2756a849414e3190827505e7a77644613eedd9af6d0e23b7e9 |
| experiments/linux-steam/guest/PlayDispatch.inc | 6858a4701f1c3957ab891487a25fb55fddcb3dae533381022dfe065952798caf |
| experiments/linux-steam/guest/compatibility.c | e14dea5e4f8b17e938e830673502aa4c345ef09b97a29b2ea0836714d9fcc894 |
| experiments/linux-steam/guest/windows-play-rounds.c | 060fb2f389aa60bc5d21a24a38dd0540c693508356941d54a8f724bcedd56844 |
| experiments/linux-steam/tests/LabTitleClient.swift | c1ce687c00888c9a734812885b4199ff338581a921b06e694213a39af6ec40e3 |
| experiments/linux-steam/tests/air-query-close.c | 2865caa3f64d88cd8171d2ccdb18e30dfd87c7f0e55b9cca3e7726a1604150e0 |
| experiments/linux-steam/tests/client-views-control.c | 15124422c418771fb4be6187b58cc11846ac1b0005e526dcf11a69ee716cb418 |
| experiments/linux-steam/tests/play-rounds-control.inc | 07d0cfbe67babcf01871374d64f58cc36975dc56d39b7ec5ef74adbd9df13b61 |
| experiments/linux-steam/tests/air-rounds-control.inc | 67b10879e40c81ef07780678391e12841742df33e0b299b7ab985f3d7355f440 |
| experiments/linux-steam/tools/verify-hybrid-package.py | e8159fe7fe63fae36c034487260df18179ac6647fcdf0895f7d9166dfa0e9b3a |
| Build build.py | 3f3556d1dc010ee61ca57d704a43c91ade08529fa89e462847df5189c862cfb1 |
| Build compile.py | 09854a62dff20263e5789c05d1ac0a825b7912a0340869b8f7c4936bc240772e |
| Build adapt.py | 02b5da168d8ad16ea7cc74bc25d0280a6baef606f1a47dafcb84be329140ea6e |
| Build controls.py | f31c10d58bb9a109da5d0fd92c4aab8651a28849eef5d13cde04d90c737e7f0f |
| Build testpin.py | 2cfd4ccf5ddc0d0f9582aa506946d7026693da54e7031b41f5b6aaf792195c63 |
| Build preflight.py | 1cf6f63274edb0f092953191b7eae68ec47b0470c9111f17f492bd48c0955a2e |
| Build verify-hybrid-package.py | 255c28a789f13ef89eb85f9ba4ca7eafade41f7acd4ad3dec8e991ecee89fc0c |
| Build stage.py | 55029064f245b39a0d4ddbd39cb92a704229f9f6ac6d074b102d138414c541cd |
| Build sync.json | 5d7b09508c2a290459702040c27f9565b88e870b94512e243c5b57a06361c2cb |
| Upgrade test.c | 80d2a57635a84089d9b78dcfdbf2abb8198455365967f94390b74dbc346e3f82 |
| Upgrade 1/test | f7f9edbb85bafa8bdace3e622432279092753e61bad93881bed1f36e30cefaa7 |
| Upgrade 1/result | 7ad6dec474150d01672bbca7b90ced95d4e3e4eec2c7d80afcd3910a937eebbb |
| Sanitizers air0 | 92a6b09aef4e73e254ca466d22a0d98077550cd5d615a87ae9dfdf58859f2d4d |
| Sanitizers air1 | 60f1586f2e708e9968d7e18f08288225ca287eaad1cd059ca340b4b7250fca14 |
| Sanitizers air2 | 8cb6b674a346fda311af8ef1956180af76189c3393c694d31c8e5a17a5bf8bd2 |
| Sanitizers views0 | 65ac61759c1b8650a43602cfc404d9550cf4603aa80634d0a4588c1951a08dd6 |
| Sanitizers views1 | cb8c69e2114e620babffced7ab79aa2929f3aee99a80e6e0005ac64425866589 |
| Sanitizers views2 | 68c4e4c3d79bbe10d847076e59cec7eee511a03cb0e979b01519910e1188f164 |
| Sanitizers air2.log | 69a4e8ec61e1844c3c0e3ab82d002dd83262cbc011c40dd1a9ef63aaaf8baf8a |
| Sanitizers views0.log | 9517fc2dfc565e9d64a4fe58b1580a798c2cf591ca7d1f9b5efc6fdf01183fcb |
| Sanitizers views1.log | a998765196eff3976703d817b4b0fbab91020a74caf2a01fda2ceeecca72addc |
| Sanitizers views2.log | 82ecbc52e02b87e14a54e0b473007b28a21436991ee0b9784e30312f350dfdef |
| Pack prepare-evidence.json | d1f220185bc5523022c67afcf38c913c5b1b4b66719249c9795accabfd42eeb4 |
| Pack preparation.json | 9ca93955c20aaf721497bebb40d2f698abebcf9b4d2d18426b32405c08e59551 |
| Pack libideck_linux_frontend.a | ceb18aa0e13039b002eb313d017680e97bb9bb3e484cb5b7a33a0d0afdb70cb8 |
| Source HybridLinuxMain.m | ed6e66d047e33a498c0717d5f9ba3a1bdcb76e8b741040c4ee740ec4338b53ff |
| Source LabMappingOwnership.inc | cd639088112b1d63f2048ac49e59f29a7124a4a5802c74f8942dc0d54c313c15 |
| Source libntdll_unix.a | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Source LabOwnedTitlePath.swift | c1ce687c00888c9a734812885b4199ff338581a921b06e694213a39af6ec40e3 |
| Source TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Source TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| Native ToolInstall.o | 7873cdb4604d78103703d55e0a9e33d8f4ce662e8e3c4349151380caed8968e1 |
| Native LabBridge.o | 0edaa4bd323aed2d491cdeba5e96d14e0010fcb64948cad3fd9af11a25b9b29e |
| Native app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native app/GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Native app/SharedSteamLibrary.c | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Native guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Native guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Native guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Native ideck-madeira | c0b1727896a5dd2335db52be7374cc9f2b9a9593e126a1b93cf6ce593b540008 |
| Native owned-title-path.exe | 6e53dbf53eaa796d0986925dd58450566ba0ede6bf643288420bf8d7c1a8913e |
| Read-only verification | 8b4e8d4813a98b8b581d4169dc68c60c16a303e6ce822e188ad50b0f0126e271 |
| arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Madeira | 59152239cf07b4cefe808b6eec4137c54889dedd4940c2cc2c99ff84ee5639b0 |
| PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | b505a0c4a31a2a8e2b24192a17fe37d379e3d2465c3fc7249809a713a72be2ad |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| package-validation.json | d947ecd7d6bb1c344813705eceae5a16ea92a382cb2bc0d5a6329019452d3654 |
| linked-text.private.json | 5b27733a3d162515d5a90ab05931ddff5fcbda8f075f9e2e89bec4995c2668bf |
| receipt.json | e28d932329501b343b86f172ae0dfe21a9610d651e90738c087a20198a2e6bb5 |

#### Build 182 Air one Play and three matched Windows exchanges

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

| Evidence | SHA-256 |
| --- | --- |
| Package manifest | e28d932329501b343b86f172ae0dfe21a9610d651e90738c087a20198a2e6bb5 |
| Inputs | d1f220185bc5523022c67afcf38c913c5b1b4b66719249c9795accabfd42eeb4 |
| Early wave | d4bfd3779049cd4fee2068907628eef2bb0deba5c0659a1e14fb2d3fc0fb9b0f |
| Armed | 81345e5ceb7df9426d2d11e381430a4dc5b4dd436bf6bdc93b6a2e99bc94ea03 |
| Early hold | b628215cb5b56838b64460bd3de771e4047d4203aa99074c111ff53bcf32d737 |
| Failed pull health | 9741f8ddc1eb233b0dd35f51e71c3b7c4cf944e64f7a7144fb2b3f02ab421390 |
| Core readback | ccda8c151aaca3f03e2f20f4150ef926dc6792f250278aa616ff63b993e89d68 |
| Verify | 3434da44e612e26c72cda384b7ab742f765698d8b60250dffa0d23aee1679af9 |
| Late health | 15afaefd150267a8211afe448a352fee03f2c7b8759d9c50982385be36f4486d |
| Wrapper | c0b1727896a5dd2335db52be7374cc9f2b9a9593e126a1b93cf6ce593b540008 |
| Diagnostic PE | 6e53dbf53eaa796d0986925dd58450566ba0ede6bf643288420bf8d7c1a8913e |
| Admission last-health.json | d8c06b03c8adf0748a2c542badf7b5570f79cc17c0dfd2ac085a399e4385466f |
| Admission last-terminal.json | 1565e99f962cd118771668fefc69801e032aad63d1fa92075fb69df3f5c10666 |
| Admission ratatan-before.acf | 9493fa304526f839c3c2b865dacba8195993a764fd1c2f92053d3eea4141a907 |
| Admission ratatan-after.acf | 9493fa304526f839c3c2b865dacba8195993a764fd1c2f92053d3eea4141a907 |
| Admission install-182.json | b858204aa5532e1e2ca994b8e40251258469e583a660b1ee40f25daa9f8ff7e2 |
| Admission launch-182.json | 98561e089542f862a271405c0a8111adb6b1e6a23686fdd026efe0ad69d46948 |
| Admission start-0-startup.json | 46314d6e1156c6f3d05f7ea2b1a0788ef85a5b839a562376c18a5782af3967a2 |
| Admission start-0-health.json | d4fe1c9efa132bcf889d2cf3b9b1274066e3042cbb326be6667e6b1f634cc90f |
| Live summary.json | 0e89d30a7c8f49be92c3bbc47ff9593b341eb1f62ec132d6589f18e4a6187de1 |
| Live wrapper.private | c0b1727896a5dd2335db52be7374cc9f2b9a9593e126a1b93cf6ce593b540008 |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | 85887986619ebf888a5df832c40265ab4be1766f8e1085a2d428b56eafd3c241 |
| Diagnostic owned-terminal.json | e21bd9d3dbed37846335c727d5566652167514c0000f3ded1fca56c4a88dc393 |
| Diagnostic owned-health.json | 3d481daa11b14528ca9d84b841562aa8a84eded85709ff99116b399ce39a0f1e |
| Diagnostic owned-startup.json | 46314d6e1156c6f3d05f7ea2b1a0788ef85a5b839a562376c18a5782af3967a2 |
| Diagnostic owned-native.private.log | 7ecff91f2c6ac2db7323ac1c75f22801768046a734de4bce818791a96dea2297 |
| Diagnostic jit.private.log | bb113e03aa1296b2fa599fd40bed89750a786f660180cd2e39efe1faef01c80a |
| Diagnostic client.exe | 6e53dbf53eaa796d0986925dd58450566ba0ede6bf643288420bf8d7c1a8913e |
| Return now-startup.json | 46314d6e1156c6f3d05f7ea2b1a0788ef85a5b839a562376c18a5782af3967a2 |
| Return now-health.json | 5f2325ca110963916f80605f08952d792189bf22943991436259656c1ad56278 |
| Return kernel.private | 024318ddefea4f509b4b50a80c27ff9ce51b582323c26e39a7e0c731fa3a9015 |
| Return summary.json | 88c7ab7afd3c49de7f5262b7e4aae31a5cb3a9b222ee786c1696aaa4bb3a92b0 |
| After current-startup.json | 46314d6e1156c6f3d05f7ea2b1a0788ef85a5b839a562376c18a5782af3967a2 |
| After current-health.json | 7cff05a0642b3378eea4898ce50a01e1563f8d0c02025d00a65083d7cbbe8c4e |
| After verification.json | 045105f8e81e45c51b445c47307965cf0d96636ab6bb60985ba541e6392c6955 |
| After compat.json | b465f1bff14b3537c2fa8dbaf943ef3fa0fe50530d61ee08b9decc4152349791 |
| After manifest.private | 714df2f3a625cada9c5aae829e3f1840f6b6478aa43ffa62881bad002b510306 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| linux-reply.bin | 34a508eeeab1d40b6bc05e3178923df6bab2d3dc63ac136fe41efe7c249d3634 |
| x64-stats.bin | 8abb949da3bfe65970c937150516b7cf04e76b82075f797e47b1d49ba3aaf1d0 |
| linux-stats.bin | b76bad541f6dde13e83ac469ae804ca135a014ad3c004b4f78a3beed986d30f5 |
| x64-close.bin | f8f5b5e17a0173b6951dc7943be914cfbe9ea71a2ea89473e17a574dda669198 |
| linux-close.bin | 97b7a53ff51cc517962c4e3d1cb027a547f6aa20bcea634ae8a63ad2f85ca8b0 |
| Screen b182-armed | 5d2e191f59a978b916d5de1baced0aa6f27d2246f91d22d081084764a44c9211 |
| Screen b182-bpm | b3bf843ed4f5fbb12829813a956e6682446fc6521a1f6aa350e3bfe46025b71d |
| Screen b182-current | 6ca1294a011dd217034e82d0141ab15bd79b6d8945bbda27d66bdcb08c9023e4 |
| Screen b182-home-ready | b7dde36b160191169dfdaf554e75d6fdc1c70cded517b393b1a8e9c253888517 |
| Screen b182-home | f534f669a0f879c2ff09cc866aaa7fe1a950f6492ddd1d759eaf1790a7fe5646 |
| Screen b182-idle | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Screen b182-installed-return | 1e8974918a6f110e05bed8a2f66ceb2f442f0be5e0a04ce4546c430d2fc9ea63 |
| Screen b182-installed | a67fe6204c963159f38d4aaa544f7a60bc992103ea302a846169fa54cad49c98 |
| Screen b182-library-return | 7a265b95b9d7aa3a7cdca08418d2527bf948b667328a18d48f9e8c234cb7a670 |
| Screen b182-library | c1661ac83957a6b9867a998014cd318df5798f96828cf79b745e3a2ab1ba72e7 |
| Screen b182-list | 022a5a1f4d72c66fdbaa8fd68204bbf98c8b3f8f1954588cc1101d4d9c4cce10 |
| Screen b182-main | 1db872868a592190cf39e8b495891bf9ac345b1a6eed6fa18ee9fbe23ea68c77 |
| Screen b182-menu-check | c7445f32cf5b9b491589dd770136c8adaee8f4e681e9207e6500a7f1fc45ac2e |
| Screen b182-menu-loaded | caaeedecf6334ab011965e559964a51c34ce8fc0127d0a9a7ec4e4e012665f2c |
| Screen b182-menu | 47f3b4550f0f11b3f044b2f5218011da82f4d1ff007279256ec62dd6d6464145 |
| Screen b182-play | b3a8a990e1459b0219caaa5a5759b585cdcbf5c65decf13e3810a9f855b5e589 |
| Screen b182-progress | e558930f2b5b882edcace16b5a8efbd20b024f0b7a28acf7ba93b85818a31228 |
| Screen b182-prompt | e639ae8d051df9c3d543fc9352296875e8207179c3f2d361df2a89d8fe7b979d |
| Screen b182-return | 20a7afdc580226f25a2bcf579ebb66d5c48cc0dba01ac2802461f52216a7c498 |
| Screen b182-shell | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Screen b182-stage | 61039499c71065c9d1755b68e553be6834430c4624ce343cc743b01ac76d3f99 |
| Screen b182-title | d417911b46caf75b284790a7d2e5a8173d20a9d4fac0d93fa1fcdb59e63d9e9a |

#### Build 182 host check of the Wine client adapter boundary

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

| Evidence | SHA-256 |
| --- | --- |
| Host test | 591148e7638c2ae7e43f01942a8ea807cb8778407fd13a62fe9f1a36b2cf70a3 |
| Source | 26330221b5fd2837440d95ba158b24de8399f2b8e7247d0a97372758b06c0320 |
| Selected branch harness | e3c005a6e7dc716a609bf78a389b7a1b73bdaab2492fff25d16ddca269beb173 |
| Sanitized test executable | 276f29b82414835f4672218a2b493c7b17b37943e4b86182023df702cf17cdb0 |
| Host result | c3906b8f6d3acc2ac1cc62f77c27409d4813f5d615fa997fdfd8f976f8a2dd5b |
| Named call tables | 5d09d219ecc9c4ce17a8ff0655b6c14a3cdf9d537348000cf5c8dc12c8685ae8 |
| Inventory check | e9d6492b65a16e98ddb80ad87b49246f0c19b93d760adc65624fce0967defe54 |
| Signed executable | 59152239cf07b4cefe808b6eec4137c54889dedd4940c2cc2c99ff84ee5639b0 |
| Unix archive | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Wine PE | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Metal PE | 20a9e486bd97bae599177890d280060e3e27478ca6d697fde68493233f2de8f0 |
| Prefix listing | b465f1bff14b3537c2fa8dbaf943ef3fa0fe50530d61ee08b9decc4152349791 |
| Windows SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Earlier SDK control | 852d1bf41564fd24df4f914caed99ef93a90609c1f8842d7c13b4bfdac417a0f |
| Earlier failure | 5610bb7c476e033437015ce4172ed56f24c1fa4ebb6571d5cb4d83a612990574 |
| Earlier category | e014b873eeeb48ae5bb5f624428dfcd5ab2db262c94bb9b9db1c82f5db7de54f |

#### Build 182 retained frontend after the callback check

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

| Evidence | SHA-256 |
| --- | --- |
| First | 88c7ab7afd3c49de7f5262b7e4aae31a5cb3a9b222ee786c1696aaa4bb3a92b0 |
| Late | 2606a7f1a1002f45a1cfee4c238608333d59a705146eb42d9a90ee4b3e082123 |
| Health | 4b8d35b9537e5de2b79080676fd51affc7d2692849ea3a55103ceeb0afd08b32 |
| Startup | 46314d6e1156c6f3d05f7ea2b1a0788ef85a5b839a562376c18a5782af3967a2 |
| Log | 86e6b52fea907b6009eac8b5486a03f8bc67bf11ff30a658c5ef78ce8b1f6175 |
| Linux factory | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Linux dispatch | 6858a4701f1c3957ab891487a25fb55fddcb3dae533381022dfe065952798caf |
| Windows control | 060fb2f389aa60bc5d21a24a38dd0540c693508356941d54a8f724bcedd56844 |

#### Build 183 Windows requests event consumption and release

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

| Evidence | SHA-256 |
| --- | --- |
| Lab before | b867b4c8fd0784f769db9a0a4d12bd3ea5c6a0e28da837868a650ed09cb8c672 |
| Earlier terminal | 85887986619ebf888a5df832c40265ab4be1766f8e1085a2d428b56eafd3c241 |
| First screen | 1dc3773e9464cfbe6a9c45a041337437ad693591168ee259213fc509e2004b6f |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| ARM libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Scene source | 6b59bd19a98290d9d62cea939ecfe67b14a83e3adc96f8dc0ddbbd1d8f3ddb70 |
| experiments/linux-steam/app/ToolInstall.c | f61d203586abfa74426f49a368e8ec020f195a7a8773323aa4ad439bedf4be9b |
| experiments/linux-steam/app/AirPlayQuery.inc | 11707c4117e98bb46e98491d59ed28a0915a38a792881bd6e02bbda50bd0e9a5 |
| experiments/linux-steam/guest/PlayRounds.h | ab6eef9919abbafce7420f2e234a29e40133cc38be052d901fd3167cc74ae52d |
| experiments/linux-steam/guest/PlayRounds.inc | 4a299037efff856a15f74962b6deebc451e6270502c2da3efae42a4496c1e5b5 |
| experiments/linux-steam/guest/PlayDispatch.inc | 074aa7064c13fe2d725c6af5442ffdfde17d7296891dc7294f5b5a35e2cf27ff |
| experiments/linux-steam/guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| experiments/linux-steam/guest/windows-play-rounds.c | 2773bb483b30110a2b5a201a389f43474f0d92f0ac766cb4a93fbf6ae45f1968 |
| experiments/linux-steam/tests/LabTitleClient.swift | a3e27b8121b7cb6ee241255e3b83dcdd302051ce4852f1e9621749d1104bb880 |
| experiments/linux-steam/tests/play-rounds-control.inc | 1a379d5b16d3941e3627621c6abf037e5a8fe4a8c7b586c039da22b2666caa97 |
| experiments/linux-steam/tests/air-rounds-control.inc | a08b4d9c30a34fadaa2b44f46315d76b4e8e0db558f4a519e2b53a4c05b72b78 |
| experiments/linux-steam/tools/verify-hybrid-package.py | 546d1478cab26fcffc7bff26d589cb6768222b17a6af34339d800fbf1b0623e8 |
| experiments/linux-steam/tools/test-play-rounds.py | f8bf2882718077b6cbf1d034146c5377642d621585ea97441775ed4d3e3b3792 |
| Private build.py | f51270691ed957753fd40cdd74e1e039f7959c0d18e2833691a3cad8f82a841f |
| Private compile.py | d040ec6f7eedd016e6d69a320293d4f3afe79b9ba56d6a92e0875ceafe147524 |
| Private adapt.py | 00f61489553e9ab98ec06dec454f6ce00950cc93c91ebb9717e4680e86a2bf9a |
| Private controls.py | 3b126f193999388792578fd271f5413f3984c8b6a20231c3a23d01da014ef042 |
| Private testpin.py | 7e8bd5df022df6875a674d349f879da73b1feda2ecc73ee6acb51680bbe0bfcd |
| Private preflight.py | 6106ca4bc2b956296f067d410b5dad3326f57068e268f3d69d351ee36bfa0439 |
| Private verify-hybrid-package.py | 546d1478cab26fcffc7bff26d589cb6768222b17a6af34339d800fbf1b0623e8 |
| Private stage.py | dfb3d478535efad65cb0dea9dc6170ddc892583480e97c3fbd0c10dbca8fdf3b |
| Private sync.json | fd577f0555ff2ce43a97691d28eca12005a09d749b99b119d54372ee9e7eef6a |
| Upgrade test.c | 1432d0c81d6067803b9f145d74ac0f7d1336ab5188647141fd51475d68c049d6 |
| Upgrade 1/test | 4dd3f1fc06532f08b29ebdfff3d21c9c9a9eeeff9ff12e17301d51d0d27ca01b |
| Upgrade 1/result | 7ad6dec474150d01672bbca7b90ced95d4e3e4eec2c7d80afcd3910a937eebbb |
| Harness harness.c | f8fbfae5ade72fcb8a41111d9acdb01b99ace846579ed2d75fc815485dc3625e |
| Harness windows.h | 40a4ce6318d03af40eafdf5d316c160df880edf605f0a19c0fd56349c92354a3 |
| Harness check | 08801658fb25ef210a3cad2f0613cc7fe2e4339bb6878422f1ce5e765f99c9b0 |
| Harness results.json | ed1dd7ce9dc11180e52d73d6021a9d8b02ddcd7b4940fa968b7cc99734c7303a |
| Harness waiter.c | 904c15f1820108bae80bce61f40aee95368c9768b4f10d7841e8af64bdfb7ee3 |
| Harness waiter | b98e8a11c2443dd840a6b06911f71aa9cb6261a832c5f9dfd329a7a65eb05bbe |
| Sanitizers air0 | e62c1a13d3764ea23cb6023226d8e47dcb4db53f03e9103d25a9c660ab64c6ae |
| Sanitizers air1 | 5b733c794d2d14d78a2e412c76e7a259fe3d3463b2912cbd1ef5b997f92f77a0 |
| Sanitizers air2 | 1ffada427e4301b22204c90cd48037ee8c074593e340ffa239e53115137afdc7 |
| Sanitizers views0 | f86db4c635fe649858ddaa1fc0ba2f7f99eb2c3c4c3334f7a85152784a8d0717 |
| Sanitizers views1 | ed7a126cc99a8bba4eaca1cc7529b14750cb4c47536fde9b075f44625e05b293 |
| Sanitizers views2 | dc284f87f1fa79a9a45cce7e179d18c81bcdc03f94a4a617299f5297319c6caf |
| Sanitizers air2.log | 1278df8bdf764246aaea844ffb31c67913f165ee33f25c420ba8c64c75aae9dd |
| Sanitizers views0.log | 9517fc2dfc565e9d64a4fe58b1580a798c2cf591ca7d1f9b5efc6fdf01183fcb |
| Sanitizers views1.log | a998765196eff3976703d817b4b0fbab91020a74caf2a01fda2ceeecca72addc |
| Sanitizers views2.log | 839dc235456aedda3018a067dec680085996f1659fc337dd7a415b51532286f6 |
| Pack prepare-evidence.json | d8ab8219fb3b636a54ad356b33bd93601175a97552c297020bc4e9e583716495 |
| Pack preparation.json | d9e288ac96ef155cf8bae90d5c98cf43962702b6512e1a11e318c6590961c295 |
| Pack libideck_linux_frontend.a | 1269286d4cc1f883a1cae38ac0180d8e7b35784b63b2e49c55902208977e57b2 |
| Source HybridLinuxMain.m | ed6e66d047e33a498c0717d5f9ba3a1bdcb76e8b741040c4ee740ec4338b53ff |
| Source LabMappingOwnership.inc | cd639088112b1d63f2048ac49e59f29a7124a4a5802c74f8942dc0d54c313c15 |
| Source libntdll_unix.a | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| Source LabOwnedTitlePath.swift | a3e27b8121b7cb6ee241255e3b83dcdd302051ce4852f1e9621749d1104bb880 |
| Source TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Source TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| Native ToolInstall.o | 3b284090bfec8ead554cb2b6dbaca87c1706a388c02846055f8bb26cf908c520 |
| Native LabBridge.o | ea418e1c447f6ec6d8126c2abe75302b9c7dc0d16714775610c524cb56df14dd |
| Native app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native app/GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Native app/SharedSteamLibrary.c | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Native guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Native guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Native guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Native ideck-madeira | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Native owned-title-path.exe | 88612a77bb6a6a576f433b07578000ddb59ace04859d7cc0bc0602d9e754c270 |
| Verification sign-183.py | 618012a14d2c0c0863061fb1171b0bd110d9ebcfdf8bb60825a79b52a204d7cf |
| Verification verify-signed-183.py | bf648bbc22b88bf8f94bf67cbb4567d289010b4161ce97d4fcea221d3b387ba5 |
| Verification admit-183.py | 2abb6a654c2759b46385db8f8708fc5191fc44fc0637207f562816f50f2c06db |
| arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Madeira | f3b64f2d0d022c2e0979d05172df482becc571b989e889703ea9a4b8a1976a68 |
| PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 1283be056244aef0b766047e016da62d4a3114dc029b1265205f88949100560b |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| package-validation.json | 5eeff7255711e8706247182d88b20b80d4b6bc9b6eaa3ae620abff9befb0844b |
| linked-text.private.json | 3863db2b55512d3191cd3232273aa1fa114c215a46558dc161929aa317210b25 |
| receipt.json | cd98de9a78075c8b6b642799013311fb594c4d7251b73a9455e5ae72f8bd7fb9 |

#### Build 183 Air Windows directed callback lifetime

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

| Evidence | SHA-256 |
| --- | --- |
| Signed package | cd98de9a78075c8b6b642799013311fb594c4d7251b73a9455e5ae72f8bd7fb9 |
| Inputs | d8ab8219fb3b636a54ad356b33bd93601175a97552c297020bc4e9e583716495 |
| Startup wave | 65ea76b03930506fc20c1263df5a28517c8efe457fd800d01b264fda67af1118 |
| Armed | 4e1b16acc65103b2cb8d52dbb7a9a2b716bd8ce96b3150ca2f1888bd00290235 |
| Earlier stop | 376902defcc1fc1d54d0257850fb52fc98cedd3ed400b84799c4feec5bcf88f7 |
| Old owner after stop | c52df7405dd4e8ff491f2cf1cdd34df8f16b912e05794d180823994039779b95 |
| First health | 60a864312ad58e348498e0466f981966cbb72299db113e86a90f9327d05c254b |
| First terminal | 8be7fe7f010d00d4f1fdb8b78eced50364c32a08af5dd7f68e39f99b26b717df |
| Core readback | 1a41eb8bc4c9fb87da67a40f731999e945f132ecb996dab597a201ea25f0f59e |
| Verify | e425d5bd72980b3573c57a2fcd60942a7956ac22cdd6341d636734017156a110 |
| Validator | 6f85391a9d50926697c4b59757923b1b460128f613dac7f91e23cfaf6a140eb8 |
| Wrapper | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Diagnostic PE | 88612a77bb6a6a576f433b07578000ddb59ace04859d7cc0bc0602d9e754c270 |
| x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| linux-reply.bin | 34a508eeeab1d40b6bc05e3178923df6bab2d3dc63ac136fe41efe7c249d3634 |
| x64-stats.bin | fce4aaecc2bab88e2f2a04566962ae288b1caad413b01723db1c5ab4443042a7 |
| linux-stats.bin | f74d1a1356c11c21a2a304f924a1b62434964cd6718ad67266da808bcc6b997c |
| x64-result.bin | 9dfb3fc5825e20c4cdc2c3fa7cc8bc36166784941c775c7a6cc8fac7bf263031 |
| linux-result.bin | c05bffc741322e6782efafc35c86fa3983b07fc76e40640fbb26029974c05941 |
| x64-close.bin | 4ee9adc01251de807f4053830d122e4c822a8f7936de35aeb36cf415d1eed5ad |
| linux-close.bin | fe005862f6b786d57271b824423421a239d25f81766035b4b4c213d95613807c |
| Admission last-health.json | 176c56f4762e1e56bea1b1d0b5aff4566093b3caa05ec26606b0e32ed7d92e17 |
| Admission last-terminal.json | e21bd9d3dbed37846335c727d5566652167514c0000f3ded1fca56c4a88dc393 |
| Admission ratatan-before.acf | 714df2f3a625cada9c5aae829e3f1840f6b6478aa43ffa62881bad002b510306 |
| Admission ratatan-after.acf | 714df2f3a625cada9c5aae829e3f1840f6b6478aa43ffa62881bad002b510306 |
| Admission retire.json | f5848e605997766e5c73e7a7af41d2d9ea8452b3348b0559d2b399b335d5dbb9 |
| Admission install-183.json | 109d079ab3c6d1eb894ea373179ad5fde89f118a2d0040de1088ec8edf62192a |
| Admission launch-183.json | 3a5e60283d69c413f13ad120a1a1080b296b0258e7cf71cf424d6741c26cb573 |
| Admission start-0-startup.json | aa0040271d53cc3b01c4c3c67864414877425c48fdf9dfb8e129a6920aded4d0 |
| Admission start-1-startup.json | 8c9b233bb1a4b944bffc686dd7f27fdff6a3fe584ab6df6af11a366751ce4824 |
| Admission start-1-health.json | 6dcc4101ecd3ae61742725ab8ededb856173c2f457832bc8619bb039e0e36c11 |
| Live summary.json | 0f9184c80387cabf120987dd8e72a272e6e46fd2c2b9b78a7bba89fd027eb705 |
| Live wrapper.private | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Diagnostic readback.json | d119e2a7cdce574131416e5eadf472faf3b9b7dbf2753402eac0764055c8061c |
| Diagnostic owned-terminal.json | 8be7fe7f010d00d4f1fdb8b78eced50364c32a08af5dd7f68e39f99b26b717df |
| Diagnostic owned-health.json | 651ef01a8f72717967e61d6bb0068406bfebf8bb9b090bdfc2c626bef9153c98 |
| Diagnostic owned-startup.json | 8c9b233bb1a4b944bffc686dd7f27fdff6a3fe584ab6df6af11a366751ce4824 |
| Diagnostic owned-native.private.log | ebab5d9e3b3cdd8e2d8191580e43b28743992a21553817fdd33ef952d50fcd7e |
| Diagnostic jit.private.log | 51c40e7dc78c10effbda0a18eee245e8e3c8621a607f3257beaa172b32ce1432 |
| Diagnostic client.exe | 88612a77bb6a6a576f433b07578000ddb59ace04859d7cc0bc0602d9e754c270 |
| Return now-startup.json | 8c9b233bb1a4b944bffc686dd7f27fdff6a3fe584ab6df6af11a366751ce4824 |
| Return now-health.json | 3931c53e814737ebde044d0e2dbb403a3d0bd0d06d08051949d229f72b607af4 |
| Return kernel.private | f4069a3d31988524d0d046436d147a16965b6a4aba93153afbb315cab9f2485b |
| Return summary.json | cb13b0440183a60a97e9642e5cf4796128b3a7f7d43b4db1720af80a37bdfb61 |
| After current-startup.json | 8c9b233bb1a4b944bffc686dd7f27fdff6a3fe584ab6df6af11a366751ce4824 |
| After current-health.json | 7dda726821e90a874bcf3be9f29f9b861767edb21cbb35a2ce259e6d2ee457cc |
| After verification.json | 5e25812835f817af3dacace3937a31df60c26da76bcb476c3cd69d9061a89839 |
| After compat.json | ac7b8bec9b1916f0fd5303de92c7ab2a210135f274be5873216b0cd516a9c063 |
| After manifest.private | 6b7fd955b94f242c8ad640766fb61fa0bdce21312a60e982976c4c381b7e34c4 |
| After exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| After sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Screen b183-armed | 208c568ab97ccfdaae9f0d2e011d62de9b4287a508d125f5af09e05ebd294ef0 |
| Screen b183-bpm | 467507a6499d371b67d1d3fa8f42d1ba1e9e62ecac2b27818d09589483cf1baa |
| Screen b183-details | 163515dd1a763a6beefe28dbbe291c8033ead239f26b6bd53ad889c9cfbc3563 |
| Screen b183-front | 6f7aa1ffca4ea78b9b19a14bc9fcb6382f9ecf8dcfe96bf8751b528d15a402e8 |
| Screen b183-home | fe314ee8a33632a2bdf97c92b5ea7881887489c800d693a19eb4b91204831c33 |
| Screen b183-home2 | edd7cf68fa52d2938a044c82a44d6fe8c98e9886754e712f66481c49a2d829c1 |
| Screen b183-idle-recheck | fd37df8600228c6c91e0e2bb5d574b4f5d92f33f330707fb07b74a41a776c309 |
| Screen b183-idle | 51ac7921ce004a93dee5d0a849933c7093c6e755cdb6a18f6fd92f0b0907ad58 |
| Screen b183-installed-return | 347ee02e584b30bdc34310badcaa1f69d4fee6b6ecf1a064730d2aba3c1d65bc |
| Screen b183-installed | 765d7a3d2f53d2bc8505fae7f35062f23c9c9c27910f5fdb6b0a78aad04d7353 |
| Screen b183-installed2 | d644f5823ad36735ebcd052c4b83545f77b3cc78aa53bf37c4c30ee1e8dfd423 |
| Screen b183-library | 8ae92e4f0581a16eff27c0f438e91f47d2723b77f6506158d5cd03de97f85e5c |
| Screen b183-menu | d49b1e158a683200e5cf37d2e58d37da74b82b9dab960f6027fad7184979b059 |
| Screen b183-menu2 | abd987b038b52fa4106ce9021563647160a9dda38d35ca056f8cb61a6cd20e40 |
| Screen b183-menu3 | cadb86dda3f59defdfe1254c6be029f4e7ecb8bda669b97e66f8d1ffe7148ee4 |
| Screen b183-play | c30dc283080fa536a4d89252388c265e49d07b885d997c6f08ee4b952e687995 |
| Screen b183-pre | 1dc3773e9464cfbe6a9c45a041337437ad693591168ee259213fc509e2004b6f |
| Screen b183-prompt | 57bbf03d588beeb935682756412582ffad4ab09dc3bad11dc59fa54873f16bfc |
| Screen b183-return | e3d808ec3239207fc138e1148a92f9d0c9ed43d8ebf70b1ae81f987094056113 |
| Screen b183-starting | c30dc283080fa536a4d89252388c265e49d07b885d997c6f08ee4b952e687995 |
| Screen b183-title | db906943c251ade446c825e7f48f9344849d23308d7ebeaf828016596f0ea4d9 |

#### Build 183 host comparison of an owned Wine module table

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

| Evidence | SHA-256 |
| --- | --- |
| Selector test | e8e20d809decd803b63db746c8733eadfc8665e79fb09f89595a86c7a2a94dc8 |
| Base | 591148e7638c2ae7e43f01942a8ea807cb8778407fd13a62fe9f1a36b2cf70a3 |
| Binder | 26330221b5fd2837440d95ba158b24de8399f2b8e7247d0a97372758b06c0320 |
| Dispatch bound | eda949b14df7a297c8ecc1bbd5b09edbed8e0c20af5cb9cce97693e8187f5929 |
| selection.c | 9bf9c63a3132485400d9a797ebc941f31a54c4239f9e8e20518710f6627ae9d9 |
| control0 | e47b03acee7c00c3b250e197b3c627b2a09d5142f987f0141748d9edd29ab647 |
| control1 | e18cd6dcbdb1f6afe3d5310d39dda5784fd6a24b01d5bd90b4d52cec6fdd715b |
| result0 | 45bc30a91587163ecb4f04080e450c8d14becf95ac6fe349972c96072c212254 |
| result1 | 6e696f55bd23375bbd6d577bc490b6f7c1947d4465862095a62bbb0094ada565 |
| app/AirPlayQuery.inc | 11707c4117e98bb46e98491d59ed28a0915a38a792881bd6e02bbda50bd0e9a5 |
| tests/air-query-close.c | 2865caa3f64d88cd8171d2ccdb18e30dfd87c7f0e55b9cca3e7726a1604150e0 |
| tests/client-views-control.c | 15124422c418771fb4be6187b58cc11846ac1b0005e526dcf11a69ee716cb418 |
| tests/play-rounds-control.inc | 1a379d5b16d3941e3627621c6abf037e5a8fe4a8c7b586c039da22b2666caa97 |
| guest/PlayRounds.h | ab6eef9919abbafce7420f2e234a29e40133cc38be052d901fd3167cc74ae52d |
| guest/PlayRounds.inc | 4a299037efff856a15f74962b6deebc451e6270502c2da3efae42a4496c1e5b5 |
| guest/PlayDispatch.inc | 074aa7064c13fe2d725c6af5442ffdfde17d7296891dc7294f5b5a35e2cf27ff |
| guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |

#### Air inventory of Linux Steam compatibility modules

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

| Evidence | SHA-256 |
| --- | --- |
| Scanner | 46668aee900faf99340b6566e8100a691c364688ee67257099365d5d3e7f6de1 |
| Reader | 9885b96cb87fe691b0123f038fa7100d88de738e2f139fa0ee9295004a53761d |
| PE inspector | e7991d37d5188a4952ceb7947b81c32acc598a50512ddc72c5369720edbaba2d |
| Links | 7835eff9a5d60dad400c0ddf23a5fc41bf055ac477a14d02092b12f78741de53 |
| Targets | 1de57adcd641e827097b04a0442beecdb380c6a4f35f827f8c3b7b3c723a5451 |
| Root steamclient64.dll | 253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc |
| Link steamclient64.dll | 0501d19acd4d3c17f8d8d801a7d625f8672bc3232fd6fdc542baee76b9a594ed |
| Root steamclient.dll | a9b8b9905889888787f9da18aa91550814cc36708129b3956af66e5dc037dc3f |
| Link steamclient.dll | d83bea0696e03461d5faa412562d15b8141ba3ab6d020240442ca18001f82a1f |

#### Build 184 dedicated Wine dispatcher and original SDK check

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

| Evidence | SHA-256 |
| --- | --- |
| Prior terminal | d119e2a7cdce574131416e5eadf472faf3b9b7dbf2753402eac0764055c8061c |
| Last old health | a0f0aa7b3593d8e79e636256d0e8efdf1163d8c61a01d62cf58de39a88679360 |
| Activated shell | 90d82521509d342bec0d800507fb81b3c447d862b3b1818a18db202223f1c101 |
| Startup after activation | 4c858d6bf502c6f8a2b21ad4627a0bd5e92cc6f69b0f498956fd8eaf4b639ba7 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| ARM libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Wine recipe | 44db5895722d3be44c59966e9cfbf4972a0aafed62a05a29f4a394af3ba1611f |
| Wine config | c76bdf0604151fa157155ced412e70b1aa3e561bd3f74ea378e618f4347d2cc8 |
| Wine PE reference | 1626e51eaaa8841cc6a034afd868581efe2ee2f8357ecc96128d0120a2e02f81 |
| Base virtual | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Base archive | 4fa06fef8e6fed45926d39b8cf2f237164f615dd25ec06503f3dc641be083894 |
| experiments/linux-steam/app/AirPlayQuery.h | 853cc496d6bdae048df3fd5ac1e3e950b4b364e0475a5756faa1d37504195e94 |
| experiments/linux-steam/app/AirPlayQuery.inc | 2909aae6b3c5103c724e575b696ea1470b894c0b7f2291d12656a7475332c45d |
| experiments/linux-steam/guest/windows-play-rounds.c | 0448c23bf6bcfeb2c5209167030435ae70cdb9d55657d93f5ff37a56b737f110 |
| experiments/linux-steam/app/WineRoundSelector.inc | 191eb0e5bd36a4b4daab11f956e9f9776b23ecfffda14e79d2ff142af6f23661 |
| experiments/linux-steam/app/WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| experiments/linux-steam/app/WineRoundService.inc | 78d4dd3e393279b3195378d6b738990c22ca01e574327b861f89028e0b5e412e |
| experiments/linux-steam/guest/WindowsWineDispatch.inc | 9ffedc2987e91e2b5bf7a8b50d4c5f503125d98dad702ea53203cd54e3cabcb5 |
| experiments/linux-steam/tools/stage-play-unixlib.py | 856f3797251063c13b330e7657a91787ba4e068ebbbecbd22a5eb046edd8eafb |
| experiments/linux-steam/tests/test-round-table.c | 9acab5bbfbf6d68b045d705e0b49daed1fe2173c79284cf887a2c07026c50545 |
| experiments/linux-steam/tests/LabWineTableClient.swift | f9ffd195801d525e0e185b4c905bdf1e510178ca12ebc34fbe4f9597ae6d52bd |
| Private build.py | 894b8465c5736074a3d2ae7bc334824da1cb077decfaa858214826639813fe0b |
| Private compile.py | fb2cb76353e1c9119b94ac402d1b8edd7ba86576063b1b3e40566e8dbf142e72 |
| Private prepare.py | 24d2a8d7bba39ff3c6eaf4d7c587c0267eb48912e7d9466fb612385206dcb468 |
| Private rebuild.py | 6ecaa2afd8a4dfd917dcb29afb4b1c664f841c460c802b05173a9b2bc6c1a1fc |
| Private preflight.py | 3dc3842470469eb938515867937a4799ee355340e627b08c005ffa3dfe990f9c |
| Private verify-hybrid-package.py | 546d1478cab26fcffc7bff26d589cb6768222b17a6af34339d800fbf1b0623e8 |
| Private stage.py | 129859db090b40135b528413f92512d795b42d89d8d4a3861da3791357b3bef4 |
| Private sync.json | 06cf4e582740f698608bf72257a714723b31aba0594f653c04346a3009c4d117 |
| Regression harness.c | f8fbfae5ade72fcb8a41111d9acdb01b99ace846579ed2d75fc815485dc3625e |
| Regression windows.h | 40a4ce6318d03af40eafdf5d316c160df880edf605f0a19c0fd56349c92354a3 |
| Regression check | 59e6d4d4e486a4743d8941a969fa07f45a25b7c2e539fd7aed205dad67ecf0fe |
| Regression results.json | ed1dd7ce9dc11180e52d73d6021a9d8b02ddcd7b4940fa968b7cc99734c7303a |
| Regression waiter.c | 904c15f1820108bae80bce61f40aee95368c9768b4f10d7841e8af64bdfb7ee3 |
| Regression waiter | 38bdcc060efadbebf49f3b4d0e5e6155fe53784fdfb5a5cd1cfe3a68b03e2a54 |
| Sanitizer check-owner | 7705b5d51acd1cac5400c592f590c15d1e53f5cc98342380d8a74d80399976de |
| Sanitizer WineInitialJoin.c | a18ca065a235293d37af4650d8c46d48dde3a6a2be33290c21e31a5dcae884a9 |
| Sanitizer virtual_ios.c | de8661a3784502caed8627c08a563b6d71b6394ab8d75a2649c8dc2d9dbeec97 |
| Wine stock.o | 84a81e9323c3cb66db65873d5ea5797855399c6b50621eb81ac6b3edacc4389e |
| Wine rebuilt.o | 84a81e9323c3cb66db65873d5ea5797855399c6b50621eb81ac6b3edacc4389e |
| Wine virtual.o | 382979943f16675d7b472ca0b35321e52b297545f75faa9add64a18b042ee6f8 |
| Wine libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Pack prepare-evidence.json | 8e891a45e351b2ba7fa6479d30a4fdf3fc2b6b9d5e7ece19d2a2f716d97ebae5 |
| Pack preparation.json | 469d934f8e2e5abf46aff313bfff165e5074ba14ccee28085ecbc75be223e5da |
| Pack libideck_linux_frontend.a | beff44ba04735dff45b77b30ec887bdbb59187ffa328a58acb62d25414e58af8 |
| Source WineInitialJoin.c | a18ca065a235293d37af4650d8c46d48dde3a6a2be33290c21e31a5dcae884a9 |
| Source WineInitialJoin.h | 088e3de860226d66c125a19e08e3d5cdf8260e661fd5e2be991cb469b7894108 |
| Source WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Source HybridLinuxMain.m | ed6e66d047e33a498c0717d5f9ba3a1bdcb76e8b741040c4ee740ec4338b53ff |
| Source LabMappingOwnership.inc | cd639088112b1d63f2048ac49e59f29a7124a4a5802c74f8942dc0d54c313c15 |
| Source libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Source LabOwnedTitlePath.swift | f9ffd195801d525e0e185b4c905bdf1e510178ca12ebc34fbe4f9597ae6d52bd |
| Source TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Source TitlePrefixBinding.c | cf182e0e1a452c1bcdeea115aedd0791302bffad333e934830790b885eb7d7f9 |
| Native ToolInstall.o | 3b284090bfec8ead554cb2b6dbaca87c1706a388c02846055f8bb26cf908c520 |
| Native LabBridge.o | 4e1c289a3175b2f6d02ccb5b0ad067c397e8d97c9efd6e3cf5ab49d092f4a513 |
| Native app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native app/GameFilePolicy.c | 91a84073c326c86407ce2653eff540d7eee56141ac57d2734f571ce0a4daa081 |
| Native app/SharedSteamLibrary.c | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Native guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Native guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Native guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Native guest/PlayDispatch.inc | 074aa7064c13fe2d725c6af5442ffdfde17d7296891dc7294f5b5a35e2cf27ff |
| Native guest/PlayRounds.inc | 4a299037efff856a15f74962b6deebc451e6270502c2da3efae42a4496c1e5b5 |
| Native ideck-madeira | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Native owned-title-path.exe | be98edbb35de3532ef89ebf7e4518582c5dabac48fb128d842553636e1283383 |
| Verification sign-184.py | 3db8637bd4e89e11402faa8a7d660c8e53073e7d3b527d0e788a0fee40663a7b |
| Verification verify-signed-184.py | 24ce239b23ee4a7be461650d799b67f068c24423af89b65a0d4afed7af37af78 |
| Verification admit-184.py | d494b085e98b3d4d02138dd1805255f1b7a329f1e61ee33588e3d95781f69ebe |
| arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| LabCompatibility/ideck-madeira | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Madeira | 330a5ddea866b559beda11c07784bc05708a87600f49db0b41507356dc54ff73 |
| PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | a4ee0b25a8bf7b08373e39c958880a04b9c46e386ea21ced189bc5c4c96ea53f |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| package-validation.json | 51372418ec3b2dc5bd957fc4fb83cecb8dc1e226fd5f591a026e14f9a4dc4115 |
| linked-text.private.json | 9c0098c3d48dab1cfebace846d3cbff341bcfd7efa11b8b35af000d02004a7fb |
| receipt.json | 96ce25b66e629faf10882d202be031dcf2aeb358d09a10b5502bd84c8f32d75d |

#### Build 184 Air stopped before Play at a Steam update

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

| Evidence | SHA-256 |
| --- | --- |
| Package | 96ce25b66e629faf10882d202be031dcf2aeb358d09a10b5502bd84c8f32d75d |
| Initial admission | 53b9e5c98359718a4e963ca88840382573f3a500308c0c4c859c5efb09adadc0 |
| Retired | 2831575d2da03209c826896410e9a129d0809251561b36193a0ac0b4dd0097f1 |
| New owner | 6ab2781cc7dec10cc1b07918f68476f9c92f6ae4b553cd0842483b0e2cbf06a0 |
| Reactivated | 5132443610cb43fc13fe45fa7b79496381c1c8e9cb899b2f3d8b7faa8b689dc1 |
| Wave | 52b8be95bb56dbe1d50be870852787686ce88045e67e2b8c89cfcfc1c4b0ff7c |
| Storage policy | 6e72e66c87a9c0d6fd4526fecb44e250593a6133817008bfbcea5d0eac42ba1e |
| Exact mount | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Updater observer | 84f4c2db743cd3fdb6af81d44e340c58e0051af150e6c2f2511947c3781d41cd |
| Installer | 04a0c8669314ebbdee0ffdc0810544b4ef26fc29bb56dfcbc914be3bbbccb1c1 |
| Install last-health.json | c9ba814806630338ec9ca426f79409841174c16689c46dcad1b6b297de1e6f55 |
| Install last-terminal.json | 8be7fe7f010d00d4f1fdb8b78eced50364c32a08af5dd7f68e39f99b26b717df |
| Install ratatan-before.acf | 6b7fd955b94f242c8ad640766fb61fa0bdce21312a60e982976c4c381b7e34c4 |
| Install ratatan-after.acf | 6b7fd955b94f242c8ad640766fb61fa0bdce21312a60e982976c4c381b7e34c4 |
| Install install-184.json | 59f3d2850d21ea525d84ed8ac5bccbf4ec87c487cb3817a0561df30e3a8ade00 |
| Install launch-184.json | b76bea12941df3efec2ef38b9cfc2cf515dbd9260c2e7a566a4144ce3069d927 |
| Install start-1-startup.json | 265c9a34ad7e176e7e0f007424cfb4769a713cde9bb4eb624bec1db95875a393 |
| Install start-1-health.json | 94928fc27bf63048db46afdac4bfab6627d458d48df2922e21ca7ac12f85f481 |
| Boot summary.json | e889e16e6ece7a74ca6ebfedc14c307bfbb56b6a0a8862c29db3898536edefcb |
| Boot kernel.private | 0cbb522bf8f7059050105d68f55efceab3f069dbc24302d1810f28249cff6a44 |
| Boot wrapper.private | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Boot sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Update manifest.private | 8dca79c30e1c3a95c87633a9d617ee03479acbd820f31e4df9814dbbbffe8ca0 |
| Update content.private | ef5144f50415bb592c2eeb23a8616f501b8cbe609d58a79aeb1a0af96ca83a7b |
| Update now-health.json | f33242393e472cd4e02fdd22a40baa899fd544933dbfa6e7ebe9bbaf94b4e0f2 |
| Update now-startup.json | 265c9a34ad7e176e7e0f007424cfb4769a713cde9bb4eb624bec1db95875a393 |
| Screen b184-bpm | 326e2ebe65882dc9960784e7fae96742fea99b9fb48fe6ed4a6ab809368b31a8 |
| Screen b184-details | cbe2d284102087dca6b40afdfed81fddea64bbd5c1ef6b415c942f3eb5a1824e |
| Screen b184-front | 6a7cda4a8fa51870d9d22475928345e88b6aa78d2f125e28a5252fd295d905a7 |
| Screen b184-home | 95827c9e77fe75f9e9756a7a932b31e2d20c455ad863d0c7fbd607dee87b5e20 |
| Screen b184-idle | 50cec4b5a6c8757ee4093d369211215ee4cd8bade1f51b334c31b0c9ad00fca4 |
| Screen b184-library | 5b14018c51b26bf72cdf3d85a53ea3323894312b2249ffb2d101c6739aabba12 |
| Screen b184-matched | e1253d907b6f84a7142b0f28e8e84c621dee49300b0de82f23a67ec4e4dd2d2f |
| Screen b184-menu | 3311d5ddc2e54eb73875fd106de58c1c3b7c774e3a830788d2aa93fcbfe06ddd |
| Screen b184-title | 200c1b66edafb17b4767c1620ed1f90ae4b78345a4c30213d89d543582b2467f |

#### Build 185 cold update admission on Air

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

| Evidence | SHA-256 |
| --- | --- |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| ARM libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Mount | fb2c74fc59876ab160fc71cbff301408acb2919824bde106cd6e3916bf661d18 |
| Installation script | 20d6ff7ee97aadc613b258fe4bc1b3612f5426d662a2685c3f3d9f077ed3dce4 |
| experiments/linux-steam/app/TitleStorage.inc | c3f01a04f092f9a0d32d4bb67b0ccbb89c00949276c031456e8b0e38856801a5 |
| experiments/linux-steam/app/TitleUpdateMode.inc | 5130aa867d809ef076d725346b9eb75c40fd3ac305650633d64a50320b6efa2a |
| experiments/linux-steam/tests/title-update-guest.c | 67ed2d5dc746cbeea2be2826c16ce128d9c77e470565740facad81d1caa4d7f0 |
| experiments/linux-steam/tests/title-update-host.c | 30e36644f211506f77cdcd6150e29d354710d21840abfc5fc251bc69b19300b4 |
| Source build.py | b2eba52e22d7a153c598f188c2742ddc3d00eb4042d9b9b101e17fb7728472e7 |
| Source compile-storage.py | cbae6d0917fd8189d8576bbd8fcb0ed4a88c270fac2eea465f7aded5ec15b5ce |
| Source guard.py | 4311b3cc6be48a8a9019b47a3f7e6c7898084f65babeded93a508db3e1c6ce96 |
| Source preflight.py | 9fd7d85cd12dc574edbf978d8a4678ad7ae637984dcc8f7a4abd1caf3be3ad19 |
| Source retry.py | 59970c7685235bffa31e78e870610bd3c0dd4853a7d3213801e6f351ebcc850d |
| Source WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Source LabTitleClient.swift | f9ffd195801d525e0e185b4c905bdf1e510178ca12ebc34fbe4f9597ae6d52bd |
| Source guest/WindowsWineDispatch.inc | 9ffedc2987e91e2b5bf7a8b50d4c5f503125d98dad702ea53203cd54e3cabcb5 |
| Staged HybridLinuxMain.m | 63eda4586eb36e44bd804eb75759f9a7c882d874fdb63d2809db4348afa0a465 |
| Staged LabFakeFSExitAudit.inc | 1373532f23a2e9c6993801316edd9861fd66f71d012e67621d2f15a1e7b68383 |
| Staged libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Build preparation.json | be44eb333768220f958360621e4a02c48e774ed644de9a4fbce615de7f460ac2 |
| Build prepare-evidence.json | d24e5a1ebf17e2f84fcd46c6ab1af164fff81a7351003277502e1deb25e4b514 |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | 0c38e3432f103d845a34c1b94d33f6ba9142574958d8aeedbc5c17e59484843e |
| Build linked-text.private.json | 1edeb3ac98b741a6768fff268fa57b171a3d8af17a3b759fd0ee239216ffeaf2 |
| Build signed-owned-control/receipt.json | 13cf4da68e560fcd6b75e52277d99f948ddfb80fbc5a95209c36d26276c961e4 |
| Build libideck_linux_frontend.a | 85b6077bed92b5b49eb2a21af0b80ca5bf655a9bdb28c822ffad98649352fdd3 |
| Signed Madeira | 285c6f929218c3cd066ded384f7a1519f484edd4f302fc3c0b7fa96bd1c02573 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | eaecc6765722b04b594148ffeee344486503c369379659a59f6246c7d050131a |
| Install last-health.json | 1fabef2508ce2490b0f797764dd5ecb6f2816d8292761c8a420307866de1c447 |
| Install last-terminal.json | 8be7fe7f010d00d4f1fdb8b78eced50364c32a08af5dd7f68e39f99b26b717df |
| Install ratatan-before.acf | 8dca79c30e1c3a95c87633a9d617ee03479acbd820f31e4df9814dbbbffe8ca0 |
| Install ratatan-after.acf | 8dca79c30e1c3a95c87633a9d617ee03479acbd820f31e4df9814dbbbffe8ca0 |
| Install install-185.json | 4c67227524b642dcd937b484842600ade9afdaf818fb43e2d9f0c7c50eb3927c |
| Install launch-185.json | 6626226694b9d12a0f98c9e55a2d9751266bab6f3b20a6d8138914b23f7e713d |
| Install start-1-startup.json | ca3b040c42aa2b7ad86ba9ff4622e038000857a4a145a28fb8bf4d1e85e56561 |
| Maintenance b-kernel.private | e788c4e373470cd9564a039a98fa3b4001beee4d725db02a244d117477bf3ce7 |
| Maintenance maintenance.json | 682de2a50aea39c48bd71f347f817989f4588281b3c4d8daa1c0fbccf2fec153 |
| Maintenance start-0-startup.json | ef36446c034dd50990776a73e09635d8600bfb28a037d99c502783cf98584e49 |
| Maintenance start-0-health.json | 2a62ae70a17cac375aa47af5f69e8f27eb87f54b676231a858eed5344d0f7bcc |
| Maintenance kernel.private | e1e17d3974905b7f786e1a1c707bc1d8c02806c6f95646130da14ea8d9b89bc6 |
| Boot summary.json | c3b9739c3b00f26ddeb7e01059c0c5caffcce1c6f91388aaf100cffe17207eca |
| Boot kernel.private | 5f6b3a4c5928d2a65b22d6fd3c101d64224b5d845bc12f0a46f2493479a870ac |
| Boot wrapper.private | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Boot sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| UI b185-idle.jpg | 5e049e8320804f810722a6a5187f1b421296e62197fd3187520cbe2804f75530 |
| UI b185-refused.jpg | 6515badf1b8c00888bcda73c03120d23ee8eeae00dcfe101ef922892ab823d69 |
| Play host | 71cbdae5d15cae5e4236ac0ef56e626f9fc13d8465db630f1867b8e76ba40422 |
| Play probe | 61b704bbe2c3fd3f79f8f615fc218c572f4547e19d38290e47cc76f66fb3c61d |
| Play result | d8e3e9bfe545f46e8f066f3e9866881b16e7b70a3fa16a1a8b65e877f9e3a0e0 |
| Update host | ae678c37cec1ef34c390a92ded4580693333cc7c31a7d76ec5bf950cc6ee5aa2 |
| Update probe | 8818d872b359d3ca07fff62d4d8f9fcb1f01354e4f7bf6eb8d5ab615083b5fe3 |
| Update result | d8e3e9bfe545f46e8f066f3e9866881b16e7b70a3fa16a1a8b65e877f9e3a0e0 |
| arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| LabCompatibility/ideck-madeira | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| owned-title-path.exe | be98edbb35de3532ef89ebf7e4518582c5dabac48fb128d842553636e1283383 |

#### Build 185 Steam completed the Ratatan update on Air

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

| Evidence | SHA-256 |
| --- | --- |
| Signed package | 13cf4da68e560fcd6b75e52277d99f948ddfb80fbc5a95209c36d26276c961e4 |
| Startup | ef36446c034dd50990776a73e09635d8600bfb28a037d99c502783cf98584e49 |
| Cold maintenance inputs | 25dc33dc9c4dc4a951e5cff660e1b3174705cf1e34a9e640edd8d4f6592b90b8 |
| Previous controller | 5e72045aa9d9275c480f274d30ef66cab8448d1be472c3ff5c4283a72ed9e834 |
| Empty shell controller | 674c5036e83c6f3cc621f71bf51e3d0cab66c19e796c0d4b4496d296842ca483 |
| Content observer | 1cbd21c90fa61f47f5335295b4f95ede90d87af7be3036078a1f1759a3ae57d9 |
| Cold wave | e857d053b13e7b80fbe04ca8a703553b94a4f9dc236b0913062dec6887a647b2 |
| Before manifest.private | 8dca79c30e1c3a95c87633a9d617ee03479acbd820f31e4df9814dbbbffe8ca0 |
| Before content.private | ef5144f50415bb592c2eeb23a8616f501b8cbe609d58a79aeb1a0af96ca83a7b |
| Before now-health.json | a1a57823492d68b3184e0ee0938c06d7746df93c909e334218c10890ef69d242 |
| Resume manifest.private | 6e6e7750d728f9fbbc15f5415b69c2ffc9733020acf36aef27963778a2f19f0d |
| Resume content.private | a44da10b01515820d02ebd3e2b6da06b4ec48e4d072911a0017f9b34cdccbfd5 |
| Resume now-health.json | 853dcba7fc48f8711ef159c09c8338a01ac8093f158ec565b9ead92515fb2812 |
| Commit manifest.private | b19434f5d9b07389d4345374242e31081134ad4cd2991e39a36f39fb1140df9e |
| Commit content.private | 1dd5dc988606f66337efcb0c24521645325ba02e0bde6dd74bcdce5e07766a21 |
| Commit now-health.json | 7f51fdfd980e2f941969bb73b996fce6fc3c15420974d6d7760e0858a1a3cd68 |
| Installed manifest.private | ce6b30d971b590f92138af10ce0400f46abaccd2eca3bc956684b2996cafcaed |
| Installed content.private | a91c0b802592ada4a863707fc75d4e928a3e447a6eb0f0ab572f1c57919ad1ac |
| Installed now-health.json | 7f51fdfd980e2f941969bb73b996fce6fc3c15420974d6d7760e0858a1a3cd68 |
| Title verification.json | a48da7b6cda3fbf246945b13b23e39e26855f3686c54ecde8fadb8ae5ad6432d |
| Title exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Title sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| CoreDevice protected.json | a8904faaff6d0234899f3d06ede0d22cba36ac8e9c4892daed026d89937a4fde |
| CoreDevice last-health.json | 276fb43780e0d4a181f04ea27ae3ae99073d9b636e5695689793543873b116e9 |
| Empty shell now-startup.json | 7c699ed5e3d671f3eb34d7719da799c48bea2d9ee7454cb47f832700cecee50e |
| Empty shell try-health.json | 5d5dfb43e6f2a30ac31547413713d24983ef078b74891ea1c026bd73910d5ab0 |
| Empty shell kernel.private | d9509e0207aa847510be2a7af493d18ff407b4e6d2b052b899d5940f25bef2f8 |
| Protected last-health.json | 4a4f80740ad6df03a2d9e4d937d76053339d063724b1f46346ca1aa8366f7bec |
| Protected protected.json | a157ddf46641b86e1bb5491e69ecfb3015ac720f4ef541a448baa98825760746 |
| Protected start-0-startup.json | 7dec814d1e5d3856e5bdb02559ab2b3f9680bbaa8d0a25785b68ad5cfaa11b4f |
| Protected start-0-health.json | 6e8f0b10cd49508341f26824605e90363cfd40a9b896fb5b4da21713c5148443 |
| Protected kernel.private | 468ff9dfa0721e47f3c0699fc0ce7973848beb2ac3ec540db9932e24115aa5c9 |
| Installed wrapper.private | f7450950070a27131c47f6961471cf1ffc9eba394db384b124d1da64718ee503 |
| Installed sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Installed summary.json | d491f5c01a37099b5d462d5a7c135fa8c282ddcab7ca602c15e3f1b03708e8f4 |
| Installed kernel.private | 556efb6b80d6cb1a51a883584015370a6a0a95e1de5b6511f8b63edc8fbc36a4 |
| Screen home | 4e63c6b3f1cf9a23ec723e6e09ae06079df31c6af0a9e55145a6c9f373614b57 |
| Screen loading | c045b2048011e05c3ba3c912d64b060dfc1922cad7c74500796cb9a877375e33 |
| Screen main | 9c2e832299fe609a3369d39d2cc7568c0196a8d7dcc0fbd9de8edc0abe1c5de1 |
| Screen main2 | 4b74168f5df7c1b564d5dba6ef8ba4c7e403c0f9c48b3fc94a7ef8e57fd29739 |
| Screen title | 48e18b6ea8a21cb2f03fd1247a94d675e038ded9e9a916211916704955bdc43a |
| Screen resume | 2d94fba38e519f6fe97055c2d2bbb8cd08ed7bf8d56ea6d860ade96c13aa6196 |
| Screen updated | e61602ba32a56744f6389945e088597ac94bcf86897bf4742d1d5275f960b198 |
| Screen empty | 650b265467c0456856b42adc6c4c8698003c324cff10948be78e5da9cb9a6104 |

#### Build 185 Air Wine dispatch passed and Windows discovery failed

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

| Evidence | SHA-256 |
| --- | --- |
| Build 185 | 13cf4da68e560fcd6b75e52277d99f948ddfb80fbc5a95209c36d26276c961e4 |
| Build dependencies | be44eb333768220f958360621e4a02c48e774ed644de9a4fbce615de7f460ac2 |
| Wine table | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Wine x64 caller | 0448c23bf6bcfeb2c5209167030435ae70cdb9d55657d93f5ff37a56b737f110 |
| Windows discovery | 9ffedc2987e91e2b5bf7a8b50d4c5f503125d98dad702ea53203cd54e3cabcb5 |
| Linux lifetime | 4a299037efff856a15f74962b6deebc451e6270502c2da3efae42a4496c1e5b5 |
| Observer | e41beae1ae6611b48c465cf1ce6f0c8a42553acd839934650b90d57a0e5df0d0 |
| Offline checker | b2cd6b14974c0dc32ae30c1d27087439d4ea366a9f615a6a88664b10556687c0 |
| Wave | e1068de7f74f31496303d3bd7057cbc9e5ff23337ec09f94fb83dea480eac0f8 |
| Lab startup | 7dec814d1e5d3856e5bdb02559ab2b3f9680bbaa8d0a25785b68ad5cfaa11b4f |
| Armed | 2276c47e47b556587f04b8a251f865a9e17465323cd55afa98ebb00221ebd4e9 |
| Prefix preparation | 406bb35679e19201c166269031d4ad617c31471caf1ebb4fe7603ba9c75a711e |
| Play client.exe | be98edbb35de3532ef89ebf7e4518582c5dabac48fb128d842553636e1283383 |
| Play readback.json | 62f629e46626531311b5bc7c8aca64bb9994dae08b030ae8de0038d59fe1b6ef |
| Play owned-health.json | f6b83cf854ac4a6d552d474e9e9ea36c2bf0a0021b3851152e3437c64f87f618 |
| Play owned-native.private.log | ba73cebf729acaf71e173205416c88235e473058b718e68aca4cc413527d14b2 |
| Play owned-startup.json | 7dec814d1e5d3856e5bdb02559ab2b3f9680bbaa8d0a25785b68ad5cfaa11b4f |
| Play owned-terminal.json | b926875d99bd8e018de2d11b0d7d65a0b14a333b895c2a159acf9dc501cb39de |
| Play sdk-check.bin | 9874eb311bc84323a6c8fcb88fb149f14b8bf49e492ba0a56cb0e4f856f0c155 |
| Play jit.private.log | 5b6b7b234104f1ab2e42135655bcdcaccd29f9c03f4b327c4fd95bb1e95b3f76 |
| Play fakefs-exits.private.txt | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| Play x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| Play linux-reply.bin | 34a508eeeab1d40b6bc05e3178923df6bab2d3dc63ac136fe41efe7c249d3634 |
| Play x64-stats.bin | fce4aaecc2bab88e2f2a04566962ae288b1caad413b01723db1c5ab4443042a7 |
| Play linux-stats.bin | f74d1a1356c11c21a2a304f924a1b62434964cd6718ad67266da808bcc6b997c |
| Play x64-result.bin | 9dfb3fc5825e20c4cdc2c3fa7cc8bc36166784941c775c7a6cc8fac7bf263031 |
| Play linux-result.bin | 4b197f47db0914d9c56e0fd4599a6baf41ec11a6413c1360618be3a0752a5210 |
| Play x64-close.bin | 4ee9adc01251de807f4053830d122e4c822a8f7936de35aeb36cf415d1eed5ad |
| Play linux-close.bin | fe005862f6b786d57271b824423421a239d25f81766035b4b4c213d95613807c |
| Back current-health.json | b33ed9cd54576a73ed9d9124947789fc78f476ad8653dcbaa416c150cb7f20c4 |
| Back verification.json | 6ce8542b1844debc3668943df0ea9bb6c84f288cf2fd971cb439e24d25cdf435 |
| Back manifest.private | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Back exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Back sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Back compat.json | ac72a6e2091b0b1efd1fe9a1fa10ff3acd2eb6f465832eac3346ace77ecf5c3d |
| Screen protected | ba6b7d1b960dfa31ec679d32a44e2fc12d0b8507d97098e5f465422e46de2268 |
| Screen home-protected | 57e0a9ea9521c4f0aaf6473ab163a16bb2b08a11cb2479b034f4ffec53facea6 |
| Screen bpm | ffd1cec62c811ec79cf2d48e2c535c7e7f325fad2d51c022a4e68db9ec5800e0 |
| Screen menu | a33df6e572d9a4f7c34c3521687bea64927300da97425eff976b2c647f03e826 |
| Screen library | c6ab10cc96470843da2db1a15f72eeec2019acf32c8bda132f470a94afd85c78 |
| Screen gamepage | 183a0fdd720318618da590b7c3938bd7a4f170b7577a374efbfd36b636f03df6 |
| Screen arm | 72bbe5fa93ba0b7f405965f2f7ff4e5a5a4d5b017812475d6b32e125d129e65e |
| Screen beforeplay | f486da3a1ae1e48229ba7f407c02d51513b3e1dea7ab9a3448f96c701d7c6873 |
| Screen play | 8f856fa5d209caf4beae7f4caf6f6efe4c0a50d0a44eae89204e6c4d1236a36a |
| Screen diagnostic | 7d6764782666c3f2ea5d32ba59c25879d94cd1cd100cbbd8ef0808ad15c2de71 |
| Screen back | 3e2ab134d6addfb509b4cd662e50bc61c7f44579ad87b23db34bb9360656827a |

#### Build 185 client discovery boundaries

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

| Evidence | SHA-256 |
| --- | --- |
| Module | 253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc |
| Reader | e7991d37d5188a4952ceb7947b81c32acc598a50512ddc72c5369720edbaba2d |
| Import inventory | 5481920d168c3b1e79343b3017bd607b326cc01151c39537823b975b73df938d |
| Imports script | d70a1d2983e160bd0f815b60cba11e83f263d3cefe0db0bee9a822a759872c8e |
| Directory script | c5202cbd47b0ddcb3ec762b00d9a0165b36a81cafa82343384b9cbae16b7e1f3 |
| Directory matches | 3c0e1467972eb4c5756228262ae9f0c11888138e170e54d35191abe3d27091e8 |
| Prefix inventory | ac72a6e2091b0b1efd1fe9a1fa10ff3acd2eb6f465832eac3346ace77ecf5c3d |
| Loader source | 2c37e04bab1974bbd712158170ce0279e2cbe1d03b1e8387bc1d27b7cfc857ea |
| Wine template source | 18348b4c54d4bcdfa498b607bc20ecd53a6db2b0b9825b2fc9ae8730810200a1 |
| Packaged ntdll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Title SDK | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Package | 13cf4da68e560fcd6b75e52277d99f948ddfb80fbc5a95209c36d26276c961e4 |
| Scope checker | ba804da53d130000a6fedefa036894c79a0b6102bbf12fdf77a5196aac2f00f9 |
| Lookup tier0_s64.dll | ea82bd90afa61b296eac6a33904e1d45aa214b6bd18e04a481917d37995ad589 |
| Lookup vstdlib_s64.dll | bccb2a8706e7f93e8d018ae57c5de0c908dc9119acab3fcff8a23b09bc256269 |

#### Build 186 dedicated Linux pipe control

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

| Evidence | SHA-256 |
| --- | --- |
| Current HEAD input manifest | fa5bb25815b5e79efa7b4363eab7f93599d820d7ca2f43af0afcbb23efc45905 |
| Host probe | 6849f9a11601c38b1d36c05bed1cea50321a32a909521ef34d366f25d9847380 |
| Host result | 498bc783c58a07ea523cbbc422818ff253aee1480998f69757fa5d197e08c270 |
| LinuxRunner | 69a620b9cbae7ecc167f560fa73684ee2caf632826d8c50f69791098e933fd14 |
| Fakefs | f77a1f1869340622de096c9d126b365d8b489d1a2bf962ff37f262a07ae195a1 |
| Libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Wine selector archive | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Host harness | 278e34c303e2d31ad9ed090dc8b88f33234ffad982978e9c5b4ff925508a2f17 |
| Windows compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| ELF linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| experiments/linux-steam/app/ToolInstall.c | 41a7912fc8679e908e5fc0c6405b33d937690bfcb86eff87f7ea313b1564c22d |
| experiments/linux-steam/guest/PlayRounds.h | ea9d376ced665e08b01458a4fa96142d9f7e1a1638f97b9397c5d62d1115853f |
| experiments/linux-steam/guest/PlayRounds.inc | ca2eb2b2f24a9192553f3c2a2e445ca4fa514a98b7a37fe5a1decf49960e0c89 |
| experiments/linux-steam/guest/windows-play-rounds.c | a32717b4daf0ec17cc94c796b948cd9423ada6aefd698d89a0de7db7905c7d75 |
| experiments/linux-steam/guest/PlayPipe.h | d1104ae73be0ce5272c6017c7ff7e82a6d9629aee7f0872a5bed636c730de3ac |
| experiments/linux-steam/guest/PlayPipe.inc | 80abba590950b55453df34cc405f293ad6728eb0a2fa4902c9e440bc1224bbe4 |
| experiments/linux-steam/tools/verify-hybrid-package.py | ac1dab754eae951f35e19a06804f79638291b45cd9340d801e11ac4649998edd |
| experiments/linux-steam/tests/LabWineTableClient.swift | 884ab05ba05fb47380f08fa01c7cbef08f4057d4e15082cfc9538827c3ab4d20 |
| experiments/linux-steam/tests/pipe-control.c | 6cf96adda6d856831a92481ad47e3c82a688fdfe8d1c780865f9c8135ec776b1 |
| Source build.py | c925f1b0e006eb0075ab3243035109f31dd5552d18d23494277e7e059669054b |
| Source preflight.py | dbdd35dcca79954f1b943ee5bef4cfad7d52e7d7ecf0e780e051b281865aed2b |
| Source integrate.py | 118f51b1360e0ba6085d852ff43f4ca0bd674d1d018c38f392063882ebc9d7c4 |
| Source stage.py | 995d194b659d5b6608495c478b04927d18d24a27d58860a8b8b8f90924fe7fdb |
| Source compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Source WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Source guest/WindowsWineDispatch.inc | 9ffedc2987e91e2b5bf7a8b50d4c5f503125d98dad702ea53203cd54e3cabcb5 |
| Source app/AirPlayQuery.inc | 2909aae6b3c5103c724e575b696ea1470b894c0b7f2291d12656a7475332c45d |
| Source guest/steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| Build prepare-evidence.json | c5844e25b457eff3d17800c8242f78b9c9da5353352b4b4cebd237374491741f |
| Build preparation.json | 1f08aee0761732e82faf0e981eb263af7e896bd787a8f07ec2e6e9840b423e47 |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | 20a51f931efc39683ba4f19f785db67144cee564dc5de5e5d53ac664f07c893b |
| Build libideck_linux_frontend.a | 426e252e9e086ca590d1d0a019b1f920481987ad99eb1a562e823ecb48473207 |
| Build linked-text.private.json | fb6109b0ce0e8536f4e535bd87ea840a207a34bc229066ebdefa925cdb179b03 |
| Build signed-owned-control/receipt.json | c91f4c309d33f5907ad9e52a6625ba9a21752a656cb85768f32a1726a988a290 |
| Signed Madeira | 19bc035802f51dfead4880681da119e752d7f8df6a82174e1d5ec399e8101e18 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | de0a2d25398a97efe9f305dd9f621e055b7daf5c389215b8cb48cc077cd52e7a |
| Signed owned-title-path.exe | 65343f2d3496207691d25a1c0f91aec25e9550bd24affda6661d5eff063373e6 |
| Signed LabCompatibility/ideck-madeira | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |

#### Build 186 Air first launch closed before Play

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

| Evidence | SHA-256 |
| --- | --- |
| Package | c91f4c309d33f5907ad9e52a6625ba9a21752a656cb85768f32a1726a988a290 |
| Preparation | 1f08aee0761732e82faf0e981eb263af7e896bd787a8f07ec2e6e9840b423e47 |
| Upgrade | 04242ec9c160b67c67eb6b3702c9434d181b561a90f9d8442c97e4e83e4eeff7 |
| Observer | 2ed3477f460c71e97d308f3f319b5cb59d1c3180b91f84a177700c522a5d6cdf |
| Retry checks | 779692aeca2a64677298ce2b0a4b11b8711d7b95b5f9dc09b78f4df67b6603e2 |
| Wave | 111580607681f48c07805850111f4cec21587f85ed75200fe96a017068d11d66 |
| Transport test | dcf023ccc879fc70359f0941173310f3b1d9de2101bb8da04f2c9dc404657846 |
| Admission last-health.json | f38d5f4ed32dc7c1d086fdd67888e8af74a86e24989f0e97d82191c32bc6d021 |
| Admission last-terminal.json | b926875d99bd8e018de2d11b0d7d65a0b14a333b895c2a159acf9dc501cb39de |
| Admission ratatan-before.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Admission ratatan-after.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Admission install-186.json | dde047dab6442650e5e9f95e2e9f7c7dc5f2d3d1160839a87d0e9d8c37536d3f |
| Admission launch-186.json | f5a547d1940a6f969cf7829a352791172e310f6f651855f050b44cf2c8c69fac |
| Admission start-1-startup.json | 4de64b30056b70e80b06890e02eba82f210bcab2d8c41ad22b140f4d7e9162aa |
| Admission start-1-health.json | cb8dce7219f85dda9d3bccdea5d0eaac38546fc396d4e761ca5e4f2278f140f0 |
| Boot summary.json | 677c4fdb3b99891f479b098ce332c5becbc0b154a061ed09dabb848a7496ab91 |
| Boot wrapper.private | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Boot sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Boot kernel.private | be87e39a54ffe0660563ff433dfa1fceafb8d4793c6a7c2fc74b95c3c10358a6 |
| Closed summary.json | d90b97abf4139d3aec309aee6cd2f24a5c02944582f3b237e3b019751313eba5 |
| Closed kernel.private | 516f7a754df3b577e1c4413671e8902d57b615c7bdae515c1aec67d402188901 |
| Closed now-health.json | e309e2b8e69cd41d931b58f70bb81488542b433a1e888e546d7e1f47cc7dc35c |
| Identity steamwebhelper.private | 8e94ce7a6f6504e9f157da75d1c073b1affffe13b242209b1b2f46e0adcadb55 |
| Identity steamclient.so.private | 33ae8d62d122d1fb6a653598259beed34117d09ca4ce87a1d6e31a9af3eb170e |
| Guest bootstrap_log.private | 6ba1c9e862e7475a31637d540e7646f3f7abc7392722fbbac530efb26994756f |
| Guest webhelper.private | 0ad6a2706e82042ec9e7603fdd3817f9f84d9616c0f466ba3f3bbdbd5e78397b |
| Guest cef_log.private | ddf989d707cdbd198ac013aed31ae51d5495ee4c5e056af0f41a4818a367b506 |
| Guest connection_log.private | 77fb57a774174416281e33c77560d3b8083ba1e846126465ef6659b40733d41b |
| Guest console_log.private | 1d2efda25f8d4f948c4418cbb8e7d1b87fe98c83135a8652da5b5dd56b254192 |
| Cold first-health.json | cc6c7b32de0517ce152c49c0de7287bf98b95e330884bf725b4d31849b46073b |
| Cold last-health.json | 72974b8a5f73d84789c8d341d61097cef4e28f2dc46ad909cd5b5d6ede4c6c82 |
| Cold protected.json | 5561f0079e03e19ca630a4e1d087161a5fdd33fe35b1ff71639e2e24980bf2ed |
| Cold start-0-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Cold start-0-health.json | d5777bcf9a35b57bcc36945587a821071a4a79850435689f4848623696ff4bf4 |
| Cold kernel.private | efb44c07dfb50cbb602a3795eee1d2a04933def177d7f150457fcf459a0ee2c9 |
| Host pipe.txt | ee49e8555862db5c2db041068e17ae4a3af60236e3d0d9eab72d4d1c7451b024 |
| Host rounds.txt | b37b07f76103398d5577e3f6698295907f673e85691291a6058274b9d7bf14f2 |
| Host pipe/waiter.c | ea1e914f8537a4a07e0fb01243984f77653b41214b83210ad4242a7dc7c40eee |
| Host pipe/waiter | 2929eaea89c3e5cdc0e011b0595f7cfaccbd5b5dfb1bf90b36d807e2c687171b |
| Host pipe/lifecycle | 7d50493f582478f06d8a89c85ebec9c8ed801e5cbf9b37b127977b597e5aad0e |
| Host rounds/results.json | ed1dd7ce9dc11180e52d73d6021a9d8b02ddcd7b4940fa968b7cc99734c7303a |
| Screen idle | f2694713cb85a6e7a26efda238b73677a70404262f04da37de43ed40f18b2139 |
| Screen start | 617328699cd1a5c38ac05ccbcea2ba897ac6341eebdaf12f99064d83d2cf5313 |
| Screen bpm | 7392e740e7e69975b8ab216638ee2ffba7902335b9e81b70bc216c45a3fc63d6 |
| Screen terminal | 01be7377d2beeb788e8a1a5961b3f22c5cd8b3e852ab5acbc9f7cec301ca55b9 |

#### Build 186 direct startup and December 20 Air recheck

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

| Evidence | SHA-256 |
| --- | --- |
| build source and dependencies | 1f08aee0761732e82faf0e981eb263af7e896bd787a8f07ec2e6e9840b423e47 |
| paired signature receipt | c91f4c309d33f5907ad9e52a6625ba9a21752a656cb85768f32a1726a988a290 |
| steam comparison | 13abab19dac7ad0c48e7e4f1c6261c0131b5f05c228f020ff8b5f98778ba12e7 |
| health observer | 492399c0bed96a256b303dfc96afd4442593c12286955462a5989c9a0c9cf06c |
| client update observer | f4e8926397477b094b292dc3547a3a9f11777a1bfc0a053380ba16999a500f28 |
| launch gate | 884ab05ba05fb47380f08fa01c7cbef08f4057d4e15082cfc9538827c3ab4d20 |
| verification tool | e8547578834f6c8fcfdaf4f2c65e6872876c005a6ce8f310c032bef4fc79ca8c |
| previous launch | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| second observation | d19d5fa88c88178b6ce366cfb697076002d15e9c4c65247b1e49058c93e73bcb |
| second steamwebhelper.private | 8e94ce7a6f6504e9f157da75d1c073b1affffe13b242209b1b2f46e0adcadb55 |
| second steamclient.so.private | 33ae8d62d122d1fb6a653598259beed34117d09ca4ce87a1d6e31a9af3eb170e |
| Dec 18 now-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Dec 18 now-health.json | 4fffc0e244c25936924e097e8f332a3bc55034fb6d91c8050a352b6c4a326971 |
| Dec 18 summary.json | 94f07b4d4502fd43ff0eaf8eeb80f979789a32890f81387335fe07f414d330e3 |
| Dec 18 kernel.private | 7da8bf67e84ecdc5c8f5f26596e1f122ea2bb1003191f7ece05be4652cd153c8 |
| Dec 18 sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Dec 18 wrapper.private | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Dec 20 now-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Dec 20 now-health.json | 846a0b73e4b3c9faef8f4ed92e9901b902f29df787e594350b30c5b9db9af98b |
| Dec 20 summary.json | b746fc8bd7192078976a3f1cf468215996a4b3f0ed5a725041e68a546c4f7cf3 |
| Dec 20 kernel.private | 7da8bf67e84ecdc5c8f5f26596e1f122ea2bb1003191f7ece05be4652cd153c8 |
| Dec 20 sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Dec 20 wrapper.private | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| webhelper | c6e65fad9bd8291056ab1446af7fee01aa59977580301da34132372d79e8d922 |
| bootstrap_log | 0141241fe06bfcd709ed79a9019cca1b73a31becb24fbd097dc57f9b29cd92dc |
| connection_log | d67ef2cd650dc887debe9598b11356c05d07d810993750837cc5264140bf697b |
| title verification.json | 2a7ce4f6cb2b6150e4a1239cfc029518e5b4f4d60e6589b168da316bbba03ce6 |
| title manifest.private | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| title exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| title sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| title compat.json | 6d01cb73add91e2082b56209e6e65df53713cbaed9b4b4f9d14209d667f2e57c |
| frame direct | 870e842d05345066b78a8391edf76f601e062f6bb8d81728458f010a1decfa61 |
| frame wake | dee1fd435222a03cfcfdf826cc246094451ab08cb202933733b4b16644f1b613 |
| frame direct-title | d1831d00a2e8b9a3d4761268f52d5e0763d104d905a01203989cc65a8bacc8c8 |
| frame direct-arm | c1032e604ddf2ee0c4c40decd397f2bcc9bdd35a8224a242271653f5772593ea |
| frame dec20 | fa637e6139a5b484b60ce26f3684dd47844cfdd1a991c7391a4339da19ec2900 |

#### Build 187 Windows installation metadata control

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

| Evidence | SHA-256 |
| --- | --- |
| Preparation build.py | 82325ba62ae4fb5fed31940eda4f77840ada49ceb9b3203d165be15d57649d02 |
| Preparation compile.py | 2cb43421a532974e250aedc952ee41198c0c3cec7cc63547d73b87ccefc69712 |
| Preparation preflight.py | 366fe3cba1c1864847badcfb95cbf457fcd36018481e1d558f311c2b6cc001eb |
| Preparation LabTitleClient.swift | 1af092d4112ea00178f207c75bef322963f0b17dd366651b8e683ded3377e479 |
| Preparation guest/WindowsWineDispatch.inc | 5cfadca87edcc424ac0b772c378f781aaaba0cf86900bd8b3d0d8e670e77b808 |
| Preparation guest/windows-play-rounds.c | a32717b4daf0ec17cc94c796b948cd9423ada6aefd698d89a0de7db7905c7d75 |
| Preparation guest/PlayPipe.inc | 80abba590950b55453df34cc405f293ad6728eb0a2fa4902c9e440bc1224bbe4 |
| Preparation ideck-madeira | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Preparation owned-title-path.exe | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Preparation WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Preparation WineInitialJoin.c | a18ca065a235293d37af4650d8c46d48dde3a6a2be33290c21e31a5dcae884a9 |
| Preparation native/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Preparation reproduce.py | 9bfa1da95dc27bf07b9b1dbff7f14ad3ff14240b97e7bab695b7b12aa986c7fe |
| Preparation discovery-test.py | c6650749a7ea2b46bb3b7561d42cae13cccbc0ff71fdcd362889def593873bb8 |
| Build preparation.json | 717015287f6141c87d034487cd68bdc0907478883bec204fce81278a4eb23fcc |
| Build prepare-evidence.json | 32dc9e881c4028134b6a44f3f743760700ecd94056f41faa58024a006cc343c8 |
| Build package-validation.json | fe2d690c2fbf7cc72f792e99fcb689bf11fe1b341ebb556cd91d3ccfc01a2c0c |
| Build libideck_linux_frontend.a | 2aa573a58cf458b7d371f2559fccb340a53fc166f6fae634f8b32d467df04255 |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build linked-text.private.json | fb6109b0ce0e8536f4e535bd87ea840a207a34bc229066ebdefa925cdb179b03 |
| Signed Madeira | 70f02237040c1be959d48a9b04032d17f1f60527b7d5a344fd2b9130a0684841 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 0adcbaf2f7fafe8bb0b660a1bb9ca536d0c32ba52c48f71f5dab1052cc35498c |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Control sign-187.py | 9838148c97cf34897071b1a13c3d14dd1e30279620ea4baeb6ceb351626b587a |
| Control verify-signed-187.py | 3f38801e2834b88047803b59f50352c4b4deafce5223a7c156415b8cc27c8afc |
| Control admit-187.py | 66c6623d549d6ba751832ad296cdc7da892a8664c57a2dca08ba77b7de3ede19 |
| Control upgrade-187.py | 52a74f48faaccdc03a7b9ec105b9942485a14ba67df272fcb5a1005b89764228 |
| Repeat 185/ideck-lab-rounds.exe | be98edbb35de3532ef89ebf7e4518582c5dabac48fb128d842553636e1283383 |
| Repeat 185/imports.txt | 918b755f2add0f5a1f240036361e4fa8ef78ecae57a14905b9235895dde45cd4 |
| Repeat 187/ideck-lab-rounds.exe | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Repeat 187/imports.txt | 66d2dbf6e5121346e5cc7d39abb4f8739488732e464fec5646f52f1e8a62694c |
| Sanitizers check | 2a9a54137222c0546594947afb078746f260f86d073110a51827a98e7841817e |
| Sanitizers control.c | f74a7edd649bf79cbf762300510bc006bc28e506b033968437db61d329d92441 |
| Sanitizers check.txt | aaf4f064c8f60a83b68f1ee18da26ec7e7099962b32b0ac9586a1c3cebc12d64 |

#### Build 187 Air installation stopped by storage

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

| Evidence | SHA-256 |
| --- | --- |
| installer | 52a74f48faaccdc03a7b9ec105b9942485a14ba67df272fcb5a1005b89764228 |
| inactive installer | b143d3a076c16d0b22d6b03c6ffa23b2953ec4e7f139672c3149c9285e1e4bab |
| disk observer | 251f7174e47d9d6a0bbabe72ecd1b5cc6c3c8aad9614c9db303b71bcf43619b6 |
| screen | 709e17932b9993e98e29b584ab0e278b343e021626f53c00661f704a6d94ff3c |
| startup after refusal | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| last health | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| Air installed | 7f65590f77912b9175c653b8fcb763301b88ab8e9c26152db41ed163149e66aa |
| Air ownership | 44dc8cdc093fa1134413ea60a1f2bd7aba7b9c8075ac2005405817c744b97285 |
| unused alternative resource reference | b0cab62ecf51076da696c7f680008cf2a178e79b921a54a8bd8cc5429fdb6d54 |
| first last-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| first last-health.json | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| first last-terminal.json | b926875d99bd8e018de2d11b0d7d65a0b14a333b895c2a159acf9dc501cb39de |
| first install-187.json | 0f90c0a54278c12813021304218dd8a97ef15ef470437532133450dfc7d28a29 |
| first install.private.log | 8e56cb7cd49d6505d080a564628a6efdafe25d3fd817ae0507796ce82b389250 |
| first ratatan-before.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| first preinstall-processes.json | debad3ba5978f0643b52b64415c671c93f910330e2e2062427f77194c2476f38 |
| second last-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| second last-health.json | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| second last-terminal.json | b926875d99bd8e018de2d11b0d7d65a0b14a333b895c2a159acf9dc501cb39de |
| second install-187.json | 773e4076756e21c195d3456e780ff9185d18c850e2836580c55e9dea45263a05 |
| second install.private.log | 6644f56e5c65229a18a8cee7afa185107e56c6c6eeb7ecf2e59bb9d46f8aa321 |
| second ratatan-before.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| second preinstall-processes.json | 69d62712b52606fada3732300a7af4ffab9f3041bbe19719bae75df33e85c592 |
| initial-space | 43a70e6e8a3d1519e296872a254dbfc8aaf5cc8763597c6656be349678168f89 |
| preinstall-space | 184cce5f1be12b35567306e2efacc133079752f7e0069c298476e636c6e70bb6 |
| space-m6zet1g4 sample-apps | 3ace0bb40e4c634f15dc723c309f35ef59a209558c784d7e9a43391322344e11 |
| space-m6zet1g4 sample-processes | ef4eaad97b8cf8092915f8c280a5a7aac072f5dbb0a82f7524215773a5d14b5b |
| space-m6zet1g4 space | b61483705cbdd49f4d3de456d2865080a08ede116f197a306dfbc4fe16ae069d |
| space-6jj7dlh6 sample-apps | ec480c2ee625e5622fb7bc69a5e45607cc4a6a281143f721a99e9940108b1424 |
| space-6jj7dlh6 sample-processes | 1bd79211ba5ddcec8406a57ae97c244315db5192e20cdde46d62b9027e1a7e2a |
| space-6jj7dlh6 space | 4726216c15b0aac452e751073791cae076dbf8c73a0c4407078f0fe1fddb0774 |

#### Build 188 Air installation and developer trust gate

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

| Evidence | SHA-256 |
| --- | --- |
| Build method | fd16a39a8db0bcc2e0c53010c9312f77af58ef2e48de19437acf9c691f0d6909 |
| System alert observer | fb8190789778e8f1378ded2b8fa56d358a9e8de79f1870ed115013db0d6ff502 |
| Untrusted Developer | ba8d6f9c8ffd73280bfccbc0b3b78867549e88252b669723589aa17cad941126 |
| Source build.py | a1128fb4857a384eca71b6673c97dcbd6d673d0d8817200670195e58e4bc6478 |
| Source preflight.py | 476e46ee4596ec393e66e99ae1e512ca1715365ef4ad84661a4e36a05db9f626 |
| Source size.py | 13fae687a7e26ed1b18a3dd8690454aed07572b63580e2491d0fe779ab687fb0 |
| Source state.py | cf807ba5184592ec704343c22257ea683cdd224b12361b0f1a0217d92d156c2d |
| Source alert.swift | 02b4857cff6d1e3e12819e6012aa124b5eae4d17c80a1e3519e2b3c3ca396f5b |
| Source monitor.py | 422471c8befbf57a0aea156530c9986a0b601be6af4c6aa74faf6b47c4a765aa |
| Source trusted.py | b4c53e58b1bac357e82b5f81058682cf3a5d94922c138136766185d6e1061fbe |
| Source LabTitleClient.swift | 1af092d4112ea00178f207c75bef322963f0b17dd366651b8e683ded3377e479 |
| Source guest/WindowsWineDispatch.inc | 5cfadca87edcc424ac0b772c378f781aaaba0cf86900bd8b3d0d8e670e77b808 |
| Source WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Source guest/PlayPipe.inc | 80abba590950b55453df34cc405f293ad6728eb0a2fa4902c9e440bc1224bbe4 |
| Source WineInitialJoin.c | a18ca065a235293d37af4650d8c46d48dde3a6a2be33290c21e31a5dcae884a9 |
| Build preparation.json | f013adc9f7006e10defc51312d213d43500f05d6304810dffc5cd04c2e0884f4 |
| Build prepare-evidence.json | eb8ac630ee441fb1b975c1a6f3815158add20c67786bfa4d4b00682619407ca1 |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | aab818a2f912eeefee700322b87bbdf6e919cbddc5a904a917b6424fead5f5a5 |
| Build linked-text.private.json | fb6109b0ce0e8536f4e535bd87ea840a207a34bc229066ebdefa925cdb179b03 |
| Build size.json | aa327dc66ffed15d32b0ab9fedbe92688875c95b4160322b7ec03e7ec17af6c2 |
| Build source/app/Madeira.xcodeproj/project.pbxproj | e44ee8eeb5d3df0e61de5f9ba2a71ccd8d65d8271f1d487c7c600d39bd60a48c |
| Build source/app/Madeira/WineProcessBridge.m | b0cab62ecf51076da696c7f680008cf2a178e79b921a54a8bd8cc5429fdb6d54 |
| Build libideck_linux_frontend.a | 8442c4ab67ba0c74e0bf66857262d2c582e37f159f91cbbaf5a481585b9b249f |
| Host admit-188.py | 83d2cbdb28e43b16be065929b42c3bc3f27a8224c2efb2f28bea1bd667bc67e4 |
| Host sign-188.py | 72254b6c5c294f468cc4369792d01e073631a23b56cda0b7b6d99abd95758981 |
| Host verify-signed-188.py | 05cbf8a48fdf737f1d941c923e135aa59fc5cc29a76d3aa3e8bf1d520e92ea7f |
| Host inactive-188.py | 4acefb7123ecd31c52f6c1cf547110353d1154baae12fe1a173a9f008d562262 |
| Signed Madeira | 3d423136948ce1e4aabf3ae96529cff1baf0ddd1e8a97aefb37134658c1619bc |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 2354ce254d819c052d86de731a67c8011819d8f52105b22030f3c090b93f8faa |
| Signed LabCompatibility/ideck-madeira | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed aarch64-windows/ntdll.dll | e97f6511d260ad50c8307ab00ea26e2e7b223786ef5c7220b5c564cbd74a1961 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Air initial-space.json | fc089acbd396f542c1da23be5f238f6b2ae7fc5ed41ccd673bbab2d8a2de4877 |
| Air preinstall-space.json | 746507e9b3b7eb3a3ceb59dfb1df70aa1fe34d740586c3bb848dcd9bedab74c4 |
| Air last-startup.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Air last-health.json | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| Air last-terminal.json | b926875d99bd8e018de2d11b0d7d65a0b14a333b895c2a159acf9dc501cb39de |
| Air install-188.json | 07770265b27d6e7f6050bc1f19cd15ac7d238cc2f076d315caf054868c2d99ab |
| Air after-install-apps.json | 420d55229ea41c79b8b808af966eabbd42e03b8a38008334c712da0f1f43343c |
| Air launch-188.json | 93fb6d03538263c9a7ec81a3982cc18c2cfe9b67d0ed0c99011f7f543cda9824 |
| Air ratatan-before.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Air ratatan-after.acf | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Readback last.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Readback health.json | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| Readback post-apps.json | 1afd11b875b5b5c81a4ac114b2c2d419de702347a9edb95715bdc2091111210a |
| Readback final-processes.json | 21d7d248ea63d4738489226876e7251974b977556accdbc315e6f21fd7ce2624 |
| Readback manifest.private | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Readback exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |
| Readback sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Retained client.exe | be98edbb35de3532ef89ebf7e4518582c5dabac48fb128d842553636e1283383 |
| Retained x64-query.bin | 397fca39f6496e9732bcdf32ea4a0ed9a92f3210b17e6ba78d882684102a81af |
| Retained linux-reply.bin | 34a508eeeab1d40b6bc05e3178923df6bab2d3dc63ac136fe41efe7c249d3634 |
| Retained x64-stats.bin | fce4aaecc2bab88e2f2a04566962ae288b1caad413b01723db1c5ab4443042a7 |
| Retained linux-stats.bin | f74d1a1356c11c21a2a304f924a1b62434964cd6718ad67266da808bcc6b997c |
| Retained x64-result.bin | 9dfb3fc5825e20c4cdc2c3fa7cc8bc36166784941c775c7a6cc8fac7bf263031 |
| Retained linux-result.bin | 4b197f47db0914d9c56e0fd4599a6baf41ec11a6413c1360618be3a0752a5210 |
| Retained x64-close.bin | 4ee9adc01251de807f4053830d122e4c822a8f7936de35aeb36cf415d1eed5ad |
| Retained linux-close.bin | fe005862f6b786d57271b824423421a239d25f81766035b4b4c213d95613807c |
| Retained sdk-check.bin | 9874eb311bc84323a6c8fcb88fb149f14b8bf49e492ba0a56cb0e4f856f0c155 |

#### Host comparison of both Linux Play users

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

| Evidence | SHA-256 |
| --- | --- |
| Linux assembly | 3328a5b911130784205bc4eee30bd151206c06f80b6c635185b68ecde9b4d630 |
| Independent assembly | 3328a5b911130784205bc4eee30bd151206c06f80b6c635185b68ecde9b4d630 |
| Prior reproduction | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| SDK exports | 338ad4c622f3f0814e83471f687fd2356c20e9f6106b2ba8fb05ba4c1846dbb6 |
| SDK | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Compiler | 8fd78e964c370e3e2129825a3a0bec7921c55f70ffb4ae00b2b550c05860d639 |
| Installer preparation | 89ded174a392dca00d9efa217f618c027e58fd1109e58025418770c9a86bda75 |
| Linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| ARM64 C library | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Prior attempt code | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Host driver | dcf023ccc879fc70359f0941173310f3b1d9de2101bb8da04f2c9dc404657846 |
| Lifecycle | ccb61f433a368e48af7df4716757b67a6d53b742de841254827a28757cf7f625 |
| Waiter source | c1ba6d40cac7e399350654a1a7ffd02de3f31f22a7b387525d723e917099a002 |
| Waiter | 3068d0658c99fabf7badab6e9fe6f99f42bedcd8f208e99cf6853414fbccc7e7 |
| Host cases | 47f99daa5a67ec20b8f5738240e6a6e9f0857ed61d23a939fbbe87d69c694826 |
| iOS installer | d93f80b707542fbbd3156087976f938f11451a2d0609668e8539921e5f138bd7 |
| iOS bridge | 16f9ffa4e30f28b97770ec56a4f9b7e34e98f0d8f1bdbc7c0c9d398bf18bf5d9 |
| Bridge source | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Scoped ToolInstall.c | 5110a33c3f957bd0becf7cf99cc4cc52046c4215bd9c1b201d3d586c774cedb3 |
| Tested ToolInstall.c | ca130c689cc1a464f7d2b36b038005aac1a95fc0d599e832f018597f26674a4c |
| Scoped verify-hybrid-package.py | e3e4a7993052df66f186c4d8e95bc002232382d8008e0404b499745b174e8df9 |
| Tested verify-hybrid-package.py | a5667e2d957fbe2fca971a8a4534cea6a46653a9e25c7e9a114225068f1cc190 |
| Scoped pipe-control.c | f68c640e0fa939223b0121fd892b5a1b02de50bf7cb6af451f99cb5218addec0 |
| Tested pipe-control.c | f68c640e0fa939223b0121fd892b5a1b02de50bf7cb6af451f99cb5218addec0 |
| Scoped PlayPipe.inc | 89695b43ec075d8e09251c6571e15d5b115fee2eb1a074263a475ee32c38df6c |
| Tested PlayPipe.inc | 89695b43ec075d8e09251c6571e15d5b115fee2eb1a074263a475ee32c38df6c |
| compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| PlayPipe.h | d1104ae73be0ce5272c6017c7ff7e82a6d9629aee7f0872a5bed636c730de3ac |
| PlayRounds.inc | ca2eb2b2f24a9192553f3c2a2e445ca4fa514a98b7a37fe5a1decf49960e0c89 |
| PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| steam-launch-sdk-observer.c | c2471776c0975305537231ec823d5244227dfa579b849729ee5c90516f91ee20 |
| glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Air post-apps.json | 36faa00473473d9274cd6798ac0ce223388a74f02db7e59936298b8a56d2cce5 |
| Air post-processes.json | 95e71030e9311f94a2b7e1c4f2ab7e7b482695cb98ec73c28d8f0adac6febd63 |
| Air last.json | 9319e882fe3be6d9bb18a002b96189e9ec6e2ccc1fa83d6d99dfe91238955162 |
| Air health.json | 79c951e08041a4fcc81e9fee8b8e79e3911299bb219e91bb986dc4bd53c210fa |
| Air manifest.private | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Air sdk.private | e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d |
| Air exe.private | 2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4 |

#### Build 188 developer trust and first Air launch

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

| Evidence | SHA-256 |
| --- | --- |
| Signed Madeira | 3d423136948ce1e4aabf3ae96529cff1baf0ddd1e8a97aefb37134658c1619bc |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 2354ce254d819c052d86de731a67c8011819d8f52105b22030f3c090b93f8faa |
| Signed LabCompatibility/ideck-madeira | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build package-validation.json | aab818a2f912eeefee700322b87bbdf6e919cbddc5a904a917b6424fead5f5a5 |
| Build libideck_linux_frontend.a | 8442c4ab67ba0c74e0bf66857262d2c582e37f159f91cbbaf5a481585b9b249f |
| Source trusted.py | b4c53e58b1bac357e82b5f81058682cf3a5d94922c138136766185d6e1061fbe |
| Source monitor.py | 422471c8befbf57a0aea156530c9986a0b601be6af4c6aa74faf6b47c4a765aa |
| Source live-core.py | a53fb84755a977165851d5973e5e79df480764e9ba18c9a60fe8e2a2235fe4ea |
| Launch manifest.private | 12f4fe9ceae2030f84f43b3a0fc225d3a7c06c1a87572d525f241c5772c9de5d |
| Launch launch-188.json | a39cc5748a333592d7cc5b2b5aac944b915066150bf1ea212ab585d7cdcd4271 |
| Launch start-0-startup.json | 1310f0feb1a1b3ce6c6b19185297ff76a2b5d765761ac4aad9e0ed6088af76c2 |
| Launch start-0-health.json | 1f7ada46d0f95a1a1772dec3323e46af8d93a05d63da1652ad54cb6e99f14a2e |
| Launch kernel.private | 403592033855113a32f6ffeebab6da5b8263e288518df4a486db22f444afa47a |
| Live summary.json | f3418a4c0ee6a8589443dd8e6d48b9c472cea5da9ab80cfcb1237fbae3c3b1b3 |
| Live wrapper.private | 246083d196ab6eae941d50ddf8fcdbc69f5b885482fc5ca1938eea1e40e619f3 |
| Live sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Live now-health.json | 44b3c8bb053153c10acd45ad5525d0347c8c6883055f2ca339dc0dcdbd6b4f35 |
| Frontend samples | f0202899e2712b75ebc79084d6f47bc180a387fd5b2cb3fe6b3b7998b2be251e |
| Last screenshot error | 960595ac0c61cef79e4bc729a985188f9a637bfdcace3a8669d04107066ef010 |
| Capture fallback error | d29f41c297e9897e6d40999b741d9e2b0780f287592dfa7690917c5a1e1e808b |
| Final inventory check | 42679f16f6ab9ade05b6b476c5f6eb76d4fd7974104f0b187ec8f9c6de725802 |
| Stage two health | 5090b079f5f5d28cdb559feb061e51db2c0c7bbd179cb620b6958cdd1132e5f4 |
| Startup animation | 68d7255c6a713dc97fe05268b8b692831a3e7b1a5ccdd208a5e8acb6f380ac4f |
| Subsequent screen | 12e98a001811e75441683f2a28f75305dbec7392b24eb334ba9471b996230f36 |
| Observer | bad8a5cf4702550f452a828196046bb370e23b236fedc460d42f86b4973b0b15 |
| Matched settings control | d009b8ffabc1aeb1dd301b81586e24afe672b251660caa7e2d159c9948ef592a |
| First refusal | f1a32602745fd805f3c780aa37b86892cb619aab9d6707ef56d53ffb7e57486c |
| Developer list | a747daaf3cdebefcf109329d2d6a9c0095dbdc64354d623c3365efa5b59fc55d |
| Trusted detail | fc4420e646c9d12b2c1469445a6e1e73ca65ee3ce78b892fdbce2c7b0320607d |

#### Air 4 returns the installed Ratatan build through the Wine caller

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

| Evidence | SHA-256 |
| --- | --- |
| Source guest/PlayPipe.h | fef38f5b12244789fbc4d88aeb23ef937b21171bcd2ea6572f1230e3ec654be3 |
| Source guest/PlayPipe.inc | 77c99d6f04ae7c43d7cb768155e1f08b88e756ada117d3b9ed6f99ad6202f947 |
| Source guest/PlayClientViews.inc | ec666e071a06b455e64c0cb4d47dd20e918f2937c6b71060fb5ba65ca5399604 |
| Source guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Source guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| Source guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Source guest/windows-play-rounds.c | 28cfaec474155c55a0238948ef486a377d8aa26036fb614e6501776ba881f9c3 |
| Source guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Source guest/SteamPlaySDK.h | 27936272a36c1a59e0a0522440737075c07c5f61169940a710e45ec5489b229b |
| Source app/ToolInstall.c | feac048d7560643a530c5f9b51561687aff53521886836e3d5ac3554b5c23b26 |
| Source app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Source app/AirPlayQuery.inc | 2909aae6b3c5103c724e575b696ea1470b894c0b7f2291d12656a7475332c45d |
| Source tests/pipe-control.c | b5eb129d0bfb0fb3ebd40b2e53e300861ab961a81bfd3d5d784d0753378f3860 |
| Source tools/test-play-pipe.py | c72b9ba744eb961d9873d65da13ad0b376f5f3a3e0daeb593f1e8382c2021b40 |
| Source tools/test-play-sdk-lifetime.py | a61d6f1f243e4b136196954e546c5b8eb40b786817887fe6818d8a6935d36261 |
| Source verify-hybrid-package.py | b5f8c5d3ed95cedf3498da076a9df438324a1304780eefa2210b3b9bbdf4c8b9 |
| Source LabTitleClient.swift | 024ceeb1779d3db41def8d07d53e988a0871634ae78366de0d01c2ff9e66ba25 |
| Source LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Source WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Source source-checkpoint.patch | 3ddb3fc938cfc9d0d532b288727bffb18b034cb827897d307913f9b1932b6911 |
| Private cross191.py | c70e859f0bf94074ed20483d0e870ff2822dda4b36c6ce0e4d3e151cb68a3658 |
| Private stage191.py | 426073b234368db87b3b7467427a867cbde7ee1dc884ef686378fdd4d060efec |
| Private stagefix.py | a140aae384b451595169d764b78573c1c3fbf6b7977cb60f803a68f0cf4ef124 |
| Private build.py | c60a59eda676e9d9c774ee4092b32f62e41984ca298adf91b4a6bdf26923580e |
| Private objects.py | 870491a690fc008b91cc678d77d0f4b5164039d7bc7e141461bed669dfb491e6 |
| Private predicate.py | 59d2ac5fb539e448217086e3ff745c006a53cad4a9dadc456212fa6eee4a5f1c |
| Private preflight.py | 9d8e599878ad0cdccd02b5e68612976bd5f514dc8b0577f463c8d2ef4fabe36b |
| Private sign.py | 463a6fca738686cfa9372d6e2b062779d75bb4b5d30fb5e629fa4a5ea4b75263 |
| Private rollout.py | 8ef6a9f24036f5f1fc88f8c19b775cf4d60ed37487ce7d4f4ad301bbad826bb0 |
| Private fresh.py | 65742120c5d7289a0ffc7b7d7c2e4c8c9824ff75ebb5a9fc7fe0ea1cf07bc89f |
| Private observers.py | c1ae624d2428231d1ccce79ad61ed42de925ae864aacc8c3e5a360fc78d09e65 |
| Private sdk_report.py | bf45f6028485d8ac2ee5766680b9da67501d890ed0f090f90f41b70f5fe89b33 |
| Dependencies revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Dependencies revision188/account/pin.py | 89ded174a392dca00d9efa217f618c027e58fd1109e58025418770c9a86bda75 |
| Dependencies revision189/continuity/admission.py | bc5c221bb1d1df5751be8694bf0218d4667732f38ef168c7bacd0a3042832db1 |
| Dependencies sign-191.py | ee9e645f34a407dd1015886d16effb277832dc53b4b981b862593b537bdd912d |
| Dependencies verify-signed-191.py | cd9e53af9b9bff01c9f0b334eb6b24705192f43dac1b5157d28af7a0ec2cdb05 |
| Dependencies admit-191.py | df543315981172fb17833437e51199f5a940fac01ef710dc1acd9f7fa2742160 |
| Host abi.json | c2411a7c70f903401d5277a7901a522366855b1f495ebced7f86a3b7239f20ae |
| Host control/ideck-madeira | da23c90313c29916a7e6978ad0763a59d93d178d2a495284df761d04818c5824 |
| Host control/ideck-lab-rounds.exe | 8c18141f5e94df1bbd910c78ae186defa4ef08be1776c18c4e620896ac66049d |
| Host first/ideck-madeira | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Host first/ideck-lab-rounds.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| Host repeat/ideck-madeira | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Host repeat/ideck-lab-rounds.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| Host admission-result.txt | 92acba85021dca864ff9f953b2879ea912aabe7a78e52c883d67351a653ef59a |
| Earlier Air 190 idle-startup.json | ba009fa0e31f89e82bd7b719f224302e12ada63b68bb6b4e1e56af3df49eb5ca |
| Earlier Air 190 idle-health.json | 14917c5f5f504fd9db0bc802e8528128ad8ed79b58a60b88f7cd71d358447ac5 |
| Earlier Air 190 game.acf | 53379a48f6eb7f2dce4f8ed0ea0327ca7fe9a73b770b9f1d960c9c85dfc7afdd |
| Earlier Air 190 wrapper | da23c90313c29916a7e6978ad0763a59d93d178d2a495284df761d04818c5824 |
| Earlier Air 190 kernel.private | 2d4642475a22b647470d65b522cdf4fbbd4f29a0a9fcf9f476402940efd48bf7 |
| Air screen axe-air4-session.loa1lhrl/axe.png | 04ce0174a96668ea4624357143405c2200a5319b32b07eafe5d197ade7abcf64 |
| Package preparation.json | 471d1449ec9356c30f4a4342ab055037249afa18e6e6ca8aea40256fe23968f7 |
| Package prepare-evidence.json | 84cd9eb0f728be65c3a453c805b72d481b7d1b80cf8791a698448577f835c761 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package package-validation.json | 318b4052524cdf66c813a5dbe06c1124f5aab17267ac2c31ab3e7516c87dd0f2 |
| Package linked-text.private.json | aaa5fb2e955eee8809faaa516d4090b54db66685e8369150e5742fae115cf645 |
| Package signed-owned-control/receipt.json | bc4d2949909d268512d5cdac854129ed132e98217cec9357db064935989e3eb9 |
| Package libideck_linux_frontend.a | cf9bae318a6fe462ac0d21249dea0dfa31dea1ecb86a93a81ef58146372de2ac |
| Signed Madeira | d8d4f63f4f88abd30819495caa55e9cfe3c4f960e730f27addf94c75364d57c9 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 70d0e9784a8735388fa43312b5c6605b963d57959e28e7e5a53a043e9c817dfe |
| Signed LabCompatibility/ideck-madeira | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| ARM64 glibc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| AXe preflight axe-air4-session.95j16ysp/axe.png | ac6464ddcecda6ad1a52f5bb66d0ec9c1edbde0ed14c69999a43218d3ffb3c05 |
| AXe preflight axe-air4-session.q0qllo3u/axe.png | 3a76ee2accfc77543939b38268ca48398f76c4d9c2f9198175fefa517590296b |
| Install before-health.json | 14917c5f5f504fd9db0bc802e8528128ad8ed79b58a60b88f7cd71d358447ac5 |
| Install last-health.json | 14917c5f5f504fd9db0bc802e8528128ad8ed79b58a60b88f7cd71d358447ac5 |
| Install last-wrapper | da23c90313c29916a7e6978ad0763a59d93d178d2a495284df761d04818c5824 |
| Install preinstall-space.json | 2901d37bc4dbe3fdef327a322c19ddc84ba78b9a14cdf0f86d4114dfb263163a |
| Install preinstall-processes.json | 07e0ff9f572939acb63542ffb869a6ce8a7321c665dad8d8388c00a4232bf160 |
| Install install-191.json | a364e781e5c02ff9c7a8ef94fcf42055a3a7790c37c45358db433ebd8309b1b3 |
| Install after-install-apps.json | cc3257695be617ebd849b04fea229736efb28bb210a8352455dbf9ac08d5d8ee |
| Install before.acf | 53379a48f6eb7f2dce4f8ed0ea0327ca7fe9a73b770b9f1d960c9c85dfc7afdd |
| Install last.acf | 53379a48f6eb7f2dce4f8ed0ea0327ca7fe9a73b770b9f1d960c9c85dfc7afdd |
| Install after.acf | 53379a48f6eb7f2dce4f8ed0ea0327ca7fe9a73b770b9f1d960c9c85dfc7afdd |
| Install after-terminal.json | 67a2ed13c148c232faebc9beb08034a4287d839aebc0515231dd1be0c6f9ad0b |
| Launch launch-191.json | de5a6e964f36841736492319ec25a7ab2c463110ce0adcc405f0f3d77039a9e0 |
| Launch start-0-startup.json | 5c8764f977eecfc080e7da218fb1fcef3ab811f7a18614f6163787d3ebf3055b |
| Launch start-0-health.json | 8b6368f587ceb0848d95ac213597df92a35d43224124056383c2e3ce5bf598db |
| Launch manifest.private | 53379a48f6eb7f2dce4f8ed0ea0327ca7fe9a73b770b9f1d960c9c85dfc7afdd |
| Launch kernel.private | af752a8a59dddd465164d05ad02b80d8cf8ca1eb62c8f56c4245e77668b9117b |
| Runtime summary.json | c7b95f0284f09130f063802e4cdb9c6a23c6f7977c48253bb3a77097d551bffa |
| Runtime now-health.json | 77750212746fc80164b9c152fb115917d144ae7f7214400fc77cde4b3dae9518 |
| Runtime wrapper.private | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Runtime sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Runtime kernel.private | f92560224dfe802f5a6bd1ee47fc92bcd937f43f053e8a910f2ffe1f09f8bce6 |
| Reader verify_attempt.py | 4eef7513a7629034bdc6974355b4c48502d17162ceb03fcae7e76d5cd04a2ffe |
| Reader bind_receipts.py | 2e3c654b6fbcf220419c9f9c28ee3a1828893d8dcdd4e499c91da009f7b18779 |
| Reader touch.py | 0eb8be7a7cc6def9b958a64f9497b6f0d8f0fab390842615e7eae0cbbd46b91e |
| Reader match.swift | 8a7b676743395455a0340a7fa9313086a82b0d4ac62d8d07112c89a02cf49049 |
| Reader trusted.py | 300032524539b23efc4ce77cb6ba1d3560b071120362823fc5c07c793189f337 |
| Tools observe-191-core.py | 8ce853f23a14ab79c98960de0f407a18886107ad0c7f8e80f3a964afe8028695 |
| Tools wait-191-frontend.py | f07b6246c0d532dae1c1056cf62237ef5cb0163dc68d9e410a8acecf110e0a11 |
| Steam bootstrap_log.private | c2a3561f9d80f7fae5fb2b2866b3c4e89deced7b7f8dde439806d8b354f0e021 |
| Steam connection_log.private | eb98e1134adb5da91658c1dea021e31ae07efe99034b05bcdce9e8dc031e9c1f |
| Steam webhelper.private | 0ee183ecc1f22b8c38dbc0f13e68283329407ee57ea26890aeb1fc3958b6f5a4 |
| Steam now-health.json | b2b927df8b69911f77a683f6e875682884272997c5839bfbb06cca82d5a36b95 |
| Guest waves wave.json | 9cbf6ac5383c173d7172120747d138c29db8c0c7984287abee0b72eeef89fdd9 |
| Private observer verify_fallback.py | c839d6cd171c16e85abc5621afaaad27ffc8e44113737d834289a0e5b158c5a3 |
| AXe axe-air4-session.torwwkwg/axe.png | 5425ebd208cb5e89635e1a8e05461b94c3bd578a1661b224570e0ad00e34f797 |
| AXe axe-air4-session.yglf273x/axe.png | 7fa046e698ccd974190d997fda5bc0c167d5faaa1211e59723b6c8c1eca4e5b9 |
| AXe axe-air4-session.3226elva/axe.png | b1f87fe019a202985e0681013a4f476800828426a968ff5fe7e8274de184a75e |
| AXe axe-air4-session.4k7hyt27/axe.png | 304659f3761e12f08abfa94e09e5c7167f113da337bef1fa0ec3dc946cc3aacf |
| AXe axe-air4-session.1d8ro3bw/axe.png | e23d3b5ddb4239d83c04b43712396272c6c9663ea50ece70814429c2dd868bc0 |
| AXe axe-air4-session.2invnpdc/axe.png | 99b2369e841783fb4e35589ae96d5a2611f2272bc123505b0f5a84d784f2c898 |
| Title now-health.json | ae78967772eb2c763cbe0d62eefd21f46b2235b8d265ddaef83b0739679cd4ea |
| Title pre/axe.png | 0d3447e458ea3ddeec9372745ac60b69d63c92891a5c6a18336976c8ce45c4d2 |
| Title tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Title post/axe.png | 9c6cc9616e9b29065d26b51aa2d5a368ae18c981c6e863c124ae37d965485136 |
| Arm now-health.json | 35f12292533baa58f1079466679a98db96f89d17f4290bc292a093c790d0adc5 |
| Arm pre/axe.png | 105e9f9686c8dcce960c4f1be3e926465c9a2a4a0d526564d645201107f2b7af |
| Arm tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Arm post/axe.png | 943b90624b050d7a738373313eee98ca183f195fd70544a15110bc58ff9e394c |
| JIT now-health.json | 9c622c5f1fb5bf8076a27f3639defe9b7f4947ec1ffa823b27b55b1df5aad211 |
| JIT pre/axe.png | f81048bb2f5fb88901f175141686492f7cf392655b78237ba2d025c97219b4dd |
| JIT tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| JIT post/axe.png | e555818536d105a5bbdde91818d63cdf645570a09055ac72c3462ea097abad81 |
| Play now-health.json | a88c282935d7522e1d74d3e9f60de75ad8658eb044c2e056d5f4bd43ae38b3bf |
| Play pre/axe.png | 91974d448ffd27e1ca08a9d77897ea9f9223c537b26c1ae9d440caf23b207374 |
| Play tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Play post/axe.png | da77dabc752b751a7ae881523786ffac4f246226848e5fee53d3d797747afa11 |
| Navigation 1 now-health.json | b3794418eeded861eb4897089e45d0cd4c4338c45724c8b429a456aa7f04dfba |
| Navigation 1 pre/axe.png | 4c36ddf55a8ca0c5c6965cd03a2d255960c87eb8bb8baf61ef1da3d1a1e35b6b |
| Navigation 1 tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Navigation 1 post/axe.png | e46832a305b196ab5095dd3b4a093844c66e36dc8e5d0f7cdda1bd4ca7c60179 |
| Navigation 2 now-health.json | 0a1a55992a8aa83f3d6bb3545ca3ff565aad3cf12025a0294fde9b9257829f0e |
| Navigation 2 pre/axe.png | 6bd65a61167a19f7058a70c9f39ed3d305ffc0ae36db2cc9301774aba779dbd6 |
| Navigation 2 tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Navigation 2 post/axe.png | b3bd655679066734583d2897f8960702181044bffea19d04d2e47cf2d3d6b165 |
| Prepared arm-check.json | 3245790bff548d47b0e4bcb478724d0d783e21117c79428d8bee447c0f5f1efc |
| Terminal owned-startup.json | 5c8764f977eecfc080e7da218fb1fcef3ab811f7a18614f6163787d3ebf3055b |
| Terminal owned-health.json | bc03bd9a82a8a51f8a29736112e783c2af72962e04d5f7eff5d42c623e449d65 |
| Terminal owned-terminal.json | 598b9ab96c267e9cf97429f09ac44d8871cc0e753fc0c81462a6b1f8c3c79b66 |
| Terminal armed.json | 8b12569ca17dc4ed6ec01bffe32d7ca36a20a1c4af7e324829a5232676d1b1d4 |
| Terminal readback.json | 69e62bcab98f201c1e1dc10bcdd31948d7662dc576c9da0736eff25da34a6a82 |
| Terminal owned-native.private.log | 5830dd71e8cc6db27d5693e2db25931c77863e38b7d3e86a7c7ab3b3f6ff3ea2 |
| Terminal jit.private.log | 85860f3464cf48ca4c3513a725b2ca2f33edaff7db1c10939b53ca2087e5d4d9 |
| Terminal fakefs-exits.private.txt | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| Terminal client.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| Terminal x64-query.bin | 8470a73b9ce27a8a17fca23fece5cd722bd52b7dec25f2382dbee091d3634785 |
| Terminal linux-reply.bin | 0103e168c2880d17df67fcd9f07f513c8ee45b9a9b98edd4b620c262f71425b6 |
| Terminal x64-stats.bin | a994b18de88264d053c3720495373f56c3a48c03e9ca364f14c68f91bb6dece5 |
| Terminal linux-stats.bin | e7f9ffc8030a67dfbc5193517c4b0fb4e4303f0c97e49fd437acea7c3f0fe20f |
| Terminal x64-result.bin | 70e2910f3583c3c6e55b4f1bf736fee9d722de31d1d3016f0d33a8f411129666 |
| Terminal linux-result.bin | b328e17a4d8712c14f0a20b8fcef651479949c52ac3231835b96c683caf3d891 |
| Terminal x64-close.bin | 030a959bbb70b18bf2e6a984fb5bdf3ff239895b3662c7c237b0de1181aa95fd |
| Terminal linux-close.bin | 6c0f9662910d032b68e83e21d77f54be67a3b8aa82748f37033c3abefe8a9344 |
| Terminal sdk-check.bin | 56f3053e228e5a090639bd636df840cd2359227e1d51c778551d3ef853fd543f |
| Bound preparation | 1246b7492512517ceb271492893417372b200af6ef703e9185c75afc5188a609 |
| Copy receipt 1 | 289981c0fab683855b78c6cd3e605ed5ba417d69701c85a3ae9c31242d40dede |
| Copy receipt 2 | 1246b7492512517ceb271492893417372b200af6ef703e9185c75afc5188a609 |
| Copy receipt 3 | a1daddb6680a1b11c672b6e7f5393ab5c88fa517ae7ba1e849f6610d7a51b327 |
| Copy receipt 4 | 92a2683abb5ab2df937b40de20ebac8ff340e5b411384bc21e389561d9e11de4 |
| Copy receipt 5 | cd89b847e464a61eacadf3eedeb60b9b1fa6b8740c090ed16d5c1a6a0f6f4d07 |
| Copy receipt 6 | 452eaa3c6b96d0125f5a144d758b364a2f589d5e21291b216de6f276ac111d07 |
| Copy receipt 7 | 1a88b98726fdc75f22aceb35b5f39dc37bd953cea885053aa2dae518064c3a93 |
| Copy receipt 8 | b842b305af69a66b9e936921558b91692e69e783ef29a948e6f07abd52ab77ff |
| Copy receipt 9 | 293452b381b2bf3baa2329ae09466313401d97734b736a720c4bb7273ba706ea |
| Copy receipt 10 | 630cac38e68ee0f43e0ab113e75d8555a2df82e214aedc7619bf3e984eb7fa61 |
| Copy receipt 11 | ac8e09a5168231fc38d5fced8cfad6a689ad6405b9a3d06180b4fb54e6c55351 |
| Copy receipt 12 | 483323450df08a496f958f1e75ef4a271a429f28e006d2a2086ffecae388953a |
| Copy receipt 13 | ced7afb56b900fb3b938fc7dbfa89b6800deb386c91c3531a86b0f1fa7a02dee |
| Copy receipt 14 | 0e9783c81db3d9e0999e23609543486a25a30eb94f0d4706a174f00c2a96457e |
| Copy receipt 15 | 9c7c091472591cd7d66d0dba31a8b00e32cd84c36cfea3024e8a87f1f507d51a |
| Copy receipt 16 | c6857b0b57ca91ceb2ca8f7822cc5fa091895a71bb597a5f63113afbe4829f7d |
| Copy receipt 17 | aa0febb34658c7aca1048207290280415e5bc6e4916ad71229b6617e40281ca1 |
| Copy receipt 18 | 9e507472a595be9c7540ff85ee6c951ab51d9bc27dce8883e591ff9e3d123077 |
| After navigation now-health.json | 59dd422e1d7fe7485946cc2a626319fad7ecd2f02dc98df4672d41b9d315ec02 |
| After navigation summary.json | e37b19927ec27bbfa5ad3987daca1d6a31cefa8b6ef131a0de80e7fca084223c |
| After navigation kernel.private | e4af50f15a0e71b0428d946da654ac46500b841429a166a393840c6f28d4a70e |

#### Wine x64 Apps009 method boundary and the Build 191 diagnostic exit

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayAppsMethod.h | fc4ad9eb9b3b8a2c400cc0c67c7e10570e46cac8bf8666ed72dba8d81e80e23d |
| guest/windows-play-rounds.c | 00d5edf9f93e12859e52ec162cf080875f78dfa8fdeb09970d0d11e217070d21 |
| tests/apps-method-abi.c | b742f7f8aa499ce14a6d5a956dc64f74ffd146ce1ab0f45e412ee11b62bb5630 |
| tests/apps-method-control.c | bcfec0d44f2742671d4f8ba939311c399ec028bb36def52f2a06b84e2636a15f |
| tools/test-apps-method.py | f6c78d6c844d2655ecec59bc7215435f3679f1c6251bba9d4b3ca81cd81fda00 |
| app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| app/WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| guest/PlayPipe.h | fef38f5b12244789fbc4d88aeb23ef937b21171bcd2ea6572f1230e3ec654be3 |
| guest/PlayPipe.inc | 77c99d6f04ae7c43d7cb768155e1f08b88e756ada117d3b9ed6f99ad6202f947 |
| guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| tools/test-play-pipe.py | c72b9ba744eb961d9873d65da13ad0b376f5f3a3e0daeb593f1e8382c2021b40 |
| tools/test-play-rounds.py | f8bf2882718077b6cbf1d034146c5377642d621585ea97441775ed4d3e3b3792 |
| dispatcher source | eda949b14df7a297c8ecc1bbd5b09edbed8e0c20af5cb9cce97693e8187f5929 |
| reference cxx.h | 48ce885f88448e8a8e6c58a595de9035a5e7249880ca0ac4ac124feee175fe45 |
| reference steamclient_generated.c | 3b06a32fb66e8dcc10c4e02135fe3775a59b39951d3c8ccd5f97b9f50a69adfa |
| reference steamclient_generated.h | 10d38ce432beb9207bf931402a875623ae4706a5a921dc696780ee217a27b4d0 |
| reference steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| reference steamclient_private.h | fe753c4ca0d929ed6c17fdac12c194ec5e2357bc70587587d3add1eb171130dd |
| reference steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| reference steamclient_structs_generated.h | b193d004f55886175079931683c072e676245e98353ad524a3078ffb97185633 |
| reference unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| reference unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| reference winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| reference winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| reference winISteamUser.c | 726b16c9d8427dfc33b076c379ecad2862897fcb64b151760221d14ad8b630fc |
| reference winISteamUtils.c | 3d780dc345a9bad9ed35c535b1877a0b78d917168c745efe8f69d71c7689db87 |
| reference steamclient_generated.o | 8ad6b419aa1c3ae960799b3f84c62befd092bc8c1b0e090978e165280e5bad4a |
| reference steamclient_main.o | 0305d004e65ad7e47b48e6115eb8ab24118606c43a0e829a3f143db03b58ccca |
| reference winISteamApps.o | d96b8a7a75da546c485f339f24efc019dc033d3bf421d8c65423448747fff337 |
| reference winISteamClient.o | 6ee434cef4d1c0501c77b3f12035ee51e2cfd423c9d1fef3fc9efb648c049747 |
| reference winISteamUser.o | 12db01b60d8775d37b9557a69d36ea00b81f74a9bc6232da29e24930273eb8d0 |
| reference winISteamUtils.o | 61eedebe2dcc70b337dbd94ccd046e8e1831838977ea89f6e01079f241348647 |
| offline abi.o | 0df6b444f9cd794ab577c8da46d2d95af56fc77ad6cea1d396a675ca58d37791 |
| offline control | 1e4cd3c7f2af143cc44ab5cf24f4d9efb92670d4bcd47d76b519b453a68b31a9 |
| offline method.exe | e885f497ff20e035ff1ecdc3d3d6c248dc6f812d862fb1c1789ae4027f8bf67e |
| test summary.txt | fff7236ff2eae7672f6d686fa1f56bc16e910afda16d78d3faa9e9d773a1a749 |
| test lifecycle | 0f7912f71b079995fa8460488f129d5df4cc3dbcf59eadfb2634e8f789dac7c5 |
| test waiter | 4f1e2c981b8b04a46b35188cbd7a6910d74514793c34eaf9ad5fa0969f8fba8a |
| test results.json | ed1dd7ce9dc11180e52d73d6021a9d8b02ddcd7b4940fa968b7cc99734c7303a |
| 191 x64-result.bin | 70e2910f3583c3c6e55b4f1bf736fee9d722de31d1d3016f0d33a8f411129666 |
| 191 linux-result.bin | b328e17a4d8712c14f0a20b8fcef651479949c52ac3231835b96c683caf3d891 |
| 191 sdk-check.bin | 56f3053e228e5a090639bd636df840cd2359227e1d51c778551d3ef853fd543f |
| 191 owned-terminal.json | 598b9ab96c267e9cf97429f09ac44d8871cc0e753fc0c81462a6b1f8c3c79b66 |
| 191 owned-native.private.log | 5830dd71e8cc6db27d5693e2db25931c77863e38b7d3e86a7c7ab3b3f6ff3ea2 |
| 191 readback.json | 69e62bcab98f201c1e1dc10bcdd31948d7662dc576c9da0736eff25da34a6a82 |
| 191 client.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| retained now-startup.json | 5c8764f977eecfc080e7da218fb1fcef3ab811f7a18614f6163787d3ebf3055b |
| retained summary.json | 564ff17eaa5ceb048130b709972275fbe3c5ef5be23612eb44d6d52f45b9b693 |
| retained sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| retained wrapper.private | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Air screen | 7439d9754df304458c2318f17c41b6c0a490d380aa7b6e5662c8a92791a6fa69 |
| compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| 191 unchanged PE | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |

#### Air 4 Build 192 reaches the Steam concurrent play prompt before Wine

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayAppsMethod.h | 290ff56a5e2d55f94f60b5e6ba818275c218b23450a965c3b01bd7b5057786f3 |
| guest/PlayPipe.h | cf9a4905c72020226213a0215139e1857fdca1b5065b52e2c442ea19b92c97f3 |
| guest/PlayPipe.inc | 3cf40707f646217bccc775567b7db24c6aa773887c3ad9720f650ef6bc6e5f64 |
| guest/windows-play-rounds.c | 81594d3f99ac3dbf68135109116308794d35f11ed3322879dcb4a8104a6747ef |
| tests/pipe-control.c | c50857fd94bbe1ee171f1c1d1338f9be6ca925344fbec6455fb02bf00a8c608a |
| tests/apps-method-control.c | c3c9dde1ccd4c26a73be99ff3d3b20d1189ad86b74635543f4ec2fb6b68b8617 |
| tools/test-apps-method.py | 70ab26288d9f320107d86f0ccd6c27e10e4123ce92faa3853c2299db8ba241cb |
| app/ToolInstall.c | cf9251f1cafed3b3f418481d7e039cf2708bed643c34264f33e9a178b54735b5 |
| tools/verify-hybrid-package.py | b3251e0f85fc4bce805419aeb2e35c0ee1e9a56fb5727c572c46de82da1d952e |
| Input guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Input guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Input guest/SteamPlaySDK.h | 27936272a36c1a59e0a0522440737075c07c5f61169940a710e45ec5489b229b |
| Input guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| Input app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Input app/AirPlayQuery.inc | 2909aae6b3c5103c724e575b696ea1470b894c0b7f2291d12656a7475332c45d |
| Input tools/test-play-pipe.py | c72b9ba744eb961d9873d65da13ad0b376f5f3a3e0daeb593f1e8382c2021b40 |
| Input tools/test-play-sdk-lifetime.py | a61d6f1f243e4b136196954e546c5b8eb40b786817887fe6818d8a6935d36261 |
| Input LabTitleClient.swift | 0516900f2d2719c602466862551396e5c8b92016a3f51fb08ff2e25bca4b664b |
| Input LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Input WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Input source-checkpoint.patch | b2bc6bf0b1c4ded93f42b6239945ba31a13ee0f446b759b680d91abddcc84314 |
| Input tests/apps-method-abi.c | b742f7f8aa499ce14a6d5a956dc64f74ffd146ce1ab0f45e412ee11b62bb5630 |
| Private stage.py | 608afba770557cb04b91ec8761df025dc8e367d7de49fb252f39bfce821b37f4 |
| Private compile.py | 15100e5bb0a0aad7a0ae7c8891aa704f240810404fad1f8447cbd382dd229b28 |
| Private integrate.py | b90a50db12b4572b743a8e265743b96891819b6753d37b3e9def93efbc6248a5 |
| Private revise.py | 7860f9e1d87c738373330c63015d256bbfb54504ff271431da3d8fa6b82a2287 |
| Private prep.py | c26721213c771c43b34e1bfa5c9e81f86d7db798fd02c1c9807dfdb84060ebaf |
| Private build.py | 47d0e197ed6457b327a0973c1c793f02cc8e430723952e4e145a3dd4fff5e3c1 |
| Private objects.py | 870491a690fc008b91cc678d77d0f4b5164039d7bc7e141461bed669dfb491e6 |
| Private admission.py | c38e2230ecfa4c006ac0a1af1494b4f1772e2f588e23bb651dec5c6110d124ae |
| Private preflight.py | 765f1a5fe487c5cddda92a0e10857d79e1b89f2f16ba89c4452d8eca1b13fc04 |
| Private sign.py | 01e83b019fde213f6bb9152f3070048d5a5302de2a6fe7a8be1150e0f657c013 |
| Private rollout.py | dfd14771b1457da14583297f84f8d08f45ef37c96cfa43e018dafbb2fe87f791 |
| Private trusted.py | 90a9ce1afddee71db03f1fd284d7e9618bab95af13d89b811ad8c0f9c2269bb8 |
| Private observers.py | d674b5f3b9f129da0f8c712a47320435d9a8f844ecd256a8efce5c03f4bfd0ef |
| Private sdk_report.py | bf45f6028485d8ac2ee5766680b9da67501d890ed0f090f90f41b70f5fe89b33 |
| Private touch.py | 187933373ba5253bd316b547261ea70db9f2706bb6ac3bc849a0b11b227df194 |
| Private match.swift | 8a7b676743395455a0340a7fa9313086a82b0d4ac62d8d07112c89a02cf49049 |
| Private bind_receipts.py | 2e3c654b6fbcf220419c9f9c28ee3a1828893d8dcdd4e499c91da009f7b18779 |
| Dependencies revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Dependencies revision188/account/pin.py | 89ded174a392dca00d9efa217f618c027e58fd1109e58025418770c9a86bda75 |
| Dependencies revision189/continuity/admission.py | bc5c221bb1d1df5751be8694bf0218d4667732f38ef168c7bacd0a3042832db1 |
| Dependencies sign-192.py | bc64195372a787dd482fc8c4ac1f1f094decceae920c66e6f2d97d4bd03b0a7a |
| Dependencies verify-signed-192.py | a9c719df023766610544a1b88f2862a704f753c318cb9e929f65e778822c3a74 |
| Dependencies admit-192.py | ebdf6db262142cd4312193cda15d425c29182ce61e924595525d339dfc4688e9 |
| Dependencies revision192/upstream/unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Host control/ideck-madeira | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Host control/ideck-lab-rounds.exe | 4bc6835c0513036694237a0e11adbc1312b20c7283441111e26be62f7fa2714a |
| Host first/ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Host first/ideck-lab-rounds.exe | 681320cd5a1a59ba6d2abce8f47d07c1b4e5cd9669571001c807d9a7a21bf182 |
| Host repeat/ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Host repeat/ideck-lab-rounds.exe | 681320cd5a1a59ba6d2abce8f47d07c1b4e5cd9669571001c807d9a7a21bf182 |
| Tests admission/admission-result.txt | 92acba85021dca864ff9f953b2879ea912aabe7a78e52c883d67351a653ef59a |
| Tests admission/predicate.c | 9f17281b9a26e43ce2cfda33ba63b00a40712aaaf226c47000bd14dcbbe1c2ec |
| Tests host-x6atohn3/apps-method.txt | 3bbf3c674b79c336e611b01192033a7cf99fac7098f9cbbf838f7411f6efa5f8 |
| Tests host-x6atohn3/apps-method/abi.o | a088384085436bc0ce6b769b270736ff9cd28a8066497365ba798261a99c6a93 |
| Tests host-x6atohn3/apps-method/method.exe | 1728d83bcf28fc968d5b497e7d36b035226fa9daf83d2da156e1fbb182d0d5fa |
| Tests host-x6atohn3/play-pipe.txt | b849654a1501f60436c6f999fe3edfdf1d5e8da320dfe95e7480f358f10892e7 |
| Tests host-x6atohn3/play-sdk-lifetime.txt | 8cb0920d0b73c967d656da59bdd12ddd70b7e00bf4dbd45d7b998f4e38385b48 |
| Package preparation.json | 7778a6428ead2a499db1a16dbb7f824daa315d2c17abc924af21fb6d1c5b30c3 |
| Package prepare-evidence.json | d5415258b77efd34ec429d40519dabb5c64afc7ff14ca6ddc4427047dcf8dc58 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package package-validation.json | fa77085c66279a636a673f09456e294aeb3857bd4820d0377615b639bf7b8888 |
| Package linked-text.private.json | cfb2936084e22e9924db7251f33f148ce0d78a575e385b83ad38a9dea9ca0c08 |
| Package signed-owned-control/receipt.json | d790823f5641a4155269e4a352032bdcd657fe1fa3b65a6dd10ee7744c4e177e |
| Package libideck_linux_frontend.a | 55ab9eb9273129847ff79e4ca6d2b37e7c49f2d0161470a8c9e632950fbdadb9 |
| Signed Madeira | e8b72cc91795e6c68f708724f1762954214e41c77536d0aef7e3693b8ba62dd1 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | c440ce0c416ffe4155d3ca9bd73d98506b9769e47790768f30af4a85045863c6 |
| Signed LabCompatibility/ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 681320cd5a1a59ba6d2abce8f47d07c1b4e5cd9669571001c807d9a7a21bf182 |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| ARM64 glibc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| x64 compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| 191 summary.json | 54d787e6d44676367812ace8e5f9338dc22774432ed73bf949772914ed03ca35 |
| 191 now-startup.json | 5c8764f977eecfc080e7da218fb1fcef3ab811f7a18614f6163787d3ebf3055b |
| 191 now-health.json | 9fed51ff5f332806512d6c28df3dd6a732da409a9572b4c1be728e464e9c6d97 |
| Preflight axe-air4-session.djg56pua/axe.png | cb7a13d71621d2b8af098ac6196559ed122fe095ad78f8b26d92416be7815765 |
| Preflight axe-air4-session.03cixmj8/axe.png | c25994673eed8fb96d8f5212201edb8638b134c09c2d43f7678100d45fd1af0e |
| Preflight axe-air4-session.qgx8ier3/axe.png | a4a428e378392bceaf9a038087c7fdf5cd7799288c70e1c882ef9fda9e1974dc |
| Install before-health.json | a5eff7edb38918c9efc87f0a7072d4ceb46682b08c0b8ed8a24a53d47a4a2bcb |
| Install last-health.json | 8aeffe822b3b7d96440cb03cda1303f174fdc2d71207fb96f7b32bf932848bcd |
| Install last-wrapper | b432f5d67b01e2b4b2109ad3b0396f79ea774b39fb6fe618b0f50ef248b50c9d |
| Install preinstall-space.json | 9ba27f64e6dc2d109faf54fabec2efb8d10cb570b7ad9698a6238f795b2ba407 |
| Install preinstall-processes.json | 3022ec40fd8fa0c1df31c3eb82ab5955c4b2791072df2861dd55ae97136a174f |
| Install install-192.json | ea6b7d09def91431a16dabceb701ed3811e2a3c6539ac3b88ad96c214f64e639 |
| Install after-install-apps.json | 99978a744d8d9173148b5558e038843fed02cc44a5325c1c7324407d2dc883f7 |
| Install before.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Install last.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Install after.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Install after-terminal.json | 598b9ab96c267e9cf97429f09ac44d8871cc0e753fc0c81462a6b1f8c3c79b66 |
| Launch launch-192.json | 706a7c799f486b1487c5cf639272805aded01ce3ac450570aa5ed7c48cf6932f |
| Launch start-0-startup.json | fbee85319e51a8d670c21493600dc41bb6fe4a30cc636cedf04f15029063dd6a |
| Launch start-0-health.json | d5276676a0c5541e8ef07f3f2d3146b6cc997994577b1ab88f4e99587e4c51bd |
| Launch manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Launch kernel.private | d785e39d5a326ea4008ea9665fb4e46de2796a81697050ec9833642cbc527080 |
| Observers observe-192-core.py | 96129f03424a7e6cc49249d573c557d1ab82d95313f0bbf70556e5a57509c467 |
| Observers wait-192-frontend.py | f6c8dc3d59b6aba17accd3e072382abd295e0b8d65a4759ff01eae5ba842ca3a |
| Steam bootstrap_log.private | a0f2b0f2611164710630238eb4f12b461a3e3ab6c042d7c9120cff022bd3bb6a |
| Steam connection_log.private | b7d106108c348678ac0075a2f13342a4fd927566c490fbfd6a98f5ea49cb58fa |
| Steam webhelper.private | 9b41396992c7455615ba8a53ce866cbad124bd3379b790f1cc09caefc4552ee0 |
| Steam now-health.json | 4719be343eafeef850628263e2608529f449c2b0545d7cb35eaa8cde6cef8212 |
| Guest wave.json | 8ad3ba15d48d0a4c8f4e9843d0bd81bc7556fb07b92ed66d62f989a6e7549d47 |
| Installed runtime summary.json | d5ef1b84fd122febffb979fd439971e03e48195c7c2fecc98caf177c908f94fd |
| Installed runtime now-startup.json | fbee85319e51a8d670c21493600dc41bb6fe4a30cc636cedf04f15029063dd6a |
| Installed runtime now-health.json | 16d6b7ae0ac639c3bb9955ec8c3cb1678f0326ebf324ca6ef2cfa63ab128ecef |
| Installed runtime wrapper.private | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Installed runtime sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Installed runtime kernel.private | 60873fe395056807911ae140cfb1241e3ebc5224c92d8ab8669f61d1b337729b |
| Arm arm-check.json | f903e8e943dbdf0ffdc1c9086ccc1885954c51307bb9a66ed1e516ebb580ea16 |
| Arm armed.json | f404619c8053f2ebf0d53e7d396595a92ef37808fb0e425f8bd570e6e45fded5 |
| Arm owned-health.json | 2fcb1bee0ef0b669ff92ebb339a51a111dae3ae03cdba172b209946fbf208f55 |
| Prefix receipt | 41d09d61c4265d37316303b5586c9eb8be809a912b6d5b4febc29eb532575a1c |
| Select now-health.json | 2ac8a6bed41021c9d068c17ef0c6c6cfd026e6e1532f9a347edd40b504d18522 |
| Select pre/axe.png | 328b1a3f515720511191e2c107c9fb3417fc483b7e3b4c80ad9cfcb78f279615 |
| Select tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Select post/axe.png | 68e66eeb0f5db15704554b133af5fe49d31cf20391a5c1c4984c89aaf5ac2516 |
| Arm Wine now-health.json | 386833679b9d7571e4498dab44ab766d1bff020645f81393bd44818410ba94c9 |
| Arm Wine pre/axe.png | 9070df1d0676a3f4a7a8ec35b8d82b22e12068b587b7ba799b6252145904d3ad |
| Arm Wine tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Arm Wine post/axe.png | 5cdae04157398252ae2c0e0c18d131c5fb71e70de96c54b688373601b21e7e6b |
| JIT now-health.json | 3dd4d10dea35af2fc3e61296173f72e3d5aba02ab0e2486337c691a7be591edf |
| JIT pre/axe.png | 5cdae04157398252ae2c0e0c18d131c5fb71e70de96c54b688373601b21e7e6b |
| JIT tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| JIT post/axe.png | adba17719d7338b44b0d50e38026c41372f0017cfaa6ef6ede6560ae33267981 |
| Play now-health.json | ce12d1cefe624c0e85744081173cb1992f73d6a03353e811f211e12cffc0767e |
| Play pre/axe.png | 425f50236412e22ac9d22fd8d092d8e49730b71c52340083b242f0681bf6ecf3 |
| Play tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Play post/axe.png | d412e2c690cd1b0fbaf0b218014be2e48fcbba2c914ff22786fbd49c735e27c9 |
| AXe axe-air4-session.eky8dcpe/axe.png | 068e407577a6d4847ebadcf662951d3abe6e6d09bacdad82e50d3987d5d5bb2c |
| AXe axe-air4-session.64vgqt96/axe.png | f93269f4ed30699b32c8d2c53f7b37a6d328c9671f00eff9750ff76b12737867 |
| AXe axe-air4-session.p4gr6q5c/axe.png | 301fe0d0d6b9c1ae4583cc3b1d6188a3003885ed98c9570646660f5b80d1fc91 |
| AXe axe-air4-session.zv5c0ltz/axe.png | de37cb1d1c067b55f9311826faab925a79079a5375a1949c6745a70df37ad4fe |
| AXe axe-air4-session.ohh8labi/axe.png | 188f51c1399e1ce1978e3896194fc819ec84a10e2023140b8df5bb348d9a5c70 |
| Pending 57 summary.json | 519054b763ebf31641fd3e20edcdb62d5841d78d8ae9a5e1878030073d31856f |
| Pending 57 now-health.json | 702c7359897dbdd96390d1a9255316d5c05cacc5359ae1d53ef5b35e50ba362a |
| Pending 57 kernel.private | 8d660ae089f0a6afd53de8de83c5b2ff1e466c1aaa320996d909148585a7360e |
| Pending 66 summary.json | c26ef6895ae6c515b59b3a7606242f729107319422ec5536141af2ef99a4197a |
| Pending 66 now-health.json | d9f7ae2c5d41937dbec393b838a721fa9d45af4d5672241b32b8098764807657 |
| Pending 66 kernel.private | 61f1190e0cf17b7f68ef80a3ae0f0f63d9bbbf0a1d4f80d74948901345d83c3f |
| Host joined tools/test-play-pipe.py | 814a51159a146e007df206ad7ce99ea3708f9c5bf68208e7b05b8270cbb2415e |
| Host joined tests/apps-pipe-control.c | 831f24a1aa490644faabe10a6053091bb3f2556fc9b152d9c5df5a7f6573d0b5 |
| Host joined control joined/regression/joined | 007d7bc922f1518c19c973d9299355c096ec9473b4f7e014fd59d1ff2e30d139 |

#### Air 4 Build 192 wait expired before submission and PE close regression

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayAppsMethod.h | 00d86f4caf18f2af8f15725d87c0d28819940b759aef578cb90d6f4581aee3a1 |
| guest/windows-play-rounds.c | 9315f1e62d03b94205cdc8e395d93c97ced2fb187c7c10e3a8cc0b6121b945ff |
| tests/apps-method-control.c | 7fccc17701bc5c785aead2e0b426bf777ec56d7b85867aa717f53cfd26708427 |
| tests/apps-pipe-control.c | 39aa646acc777ecd72fcbe4498f770ed55aa776490617ea329d035382ac13d4e |
| tools/test-play-pipe.py | e5eabae87a930708f4ea41b4f8d00e179a1e00392ea7ae2214c0fecfef0b6f45 |
| Air 192 attempt-dir.json | 702ec899dd35ecb54e58c197939cac971df65fa076ee518dc7665c46ab5d5b28 |
| Air 192 usb-health.json | 799c8cc35ddc74e1a2865f0ba55e8ad22b5b8c844251714052e447410f20ec42 |
| Air 192 usb-startup.json | fbee85319e51a8d670c21493600dc41bb6fe4a30cc636cedf04f15029063dd6a |
| Air 192 terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| Air 192 before-processes.json | a73e5cd93220dc04591c2aeb1519ec3667a1d422d1dc1194e379fad0d5c7d01c |
| Air 192 last-processes.json | d389f055513694dfce4a597dabbbcaca9107204c60982f14c02b89133cf269ac |
| Armed armed.json | f404619c8053f2ebf0d53e7d396595a92ef37808fb0e425f8bd570e6e45fded5 |
| Armed arm-check.json | f903e8e943dbdf0ffdc1c9086ccc1885954c51307bb9a66ed1e516ebb580ea16 |
| Air 191 sdk-check.bin | 56f3053e228e5a090639bd636df840cd2359227e1d51c778551d3ef853fd543f |
| Air 191 readback.json | 69e62bcab98f201c1e1dc10bcdd31948d7662dc576c9da0736eff25da34a6a82 |
| Air 191 x64-result.bin | 70e2910f3583c3c6e55b4f1bf736fee9d722de31d1d3016f0d33a8f411129666 |
| Air 191 linux-result.bin | b328e17a4d8712c14f0a20b8fcef651479949c52ac3231835b96c683caf3d891 |
| Source guest/PlayPipe.inc | 3cf40707f646217bccc775567b7db24c6aa773887c3ad9720f650ef6bc6e5f64 |
| Source guest/PlayPipe.h | cf9a4905c72020226213a0215139e1857fdca1b5065b52e2c442ea19b92c97f3 |
| Source guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Source guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| Source tests/apps-method-abi.c | b742f7f8aa499ce14a6d5a956dc64f74ffd146ce1ab0f45e412ee11b62bb5630 |
| Source tests/pipe-control.c | c50857fd94bbe1ee171f1c1d1338f9be6ca925344fbec6455fb02bf00a8c608a |
| Source tools/test-apps-method.py | 70ab26288d9f320107d86f0ccd6c27e10e4123ce92faa3853c2299db8ba241cb |
| Source tools/test-play-sdk-lifetime.py | a61d6f1f243e4b136196954e546c5b8eb40b786817887fe6818d8a6935d36261 |
| Source source-checkpoint.patch | ea632e52683c87429be7a5e65dbda9b7d3007f2c3a0a831576675cea96c0e9ba |
| Source compile.py | 7ebeda75a66dd0f2cb092cab71b296d56de2d31a88de93266411954c5adf06c5 |
| Source verify.py | 80e95b1212155da68f7029fe3ebba10f849e1439a735e20fd9c30e008d6790fa |
| Controls apps-method.txt | 9be5c70ae2b9323e3158c68426c3754d150ad998e24b92900bc51f64deddb9d2 |
| Controls apps-method/abi.o | 25f7c4ad36454de853522c300966e735e2a80d6c82c51d77b0f1cd8310dd687f |
| Controls apps-method/method.exe | 1610b143e1988b1187d1d00a4bc86507f45dd67fa56d35bae43ee294f062e20f |
| Controls previous.c | a2316e5c05b57663db271564fed2c1b16ee56b2e3f3fc76e34e0f3640e5f9c57 |
| Controls previous | a661ee494a6d1153a39fba45c710ec032c7b0e123b10acc7fe6beb7b0c5bd6d8 |
| Controls previous.txt | 264ba2179a9bce2c93024a1efbfa169079b0073ab208217b9418db16c67a961c |
| Controls play-pipe.txt | 7b70ea100cc309e0e16fe3776728c30e86cdbd0620bf552cafd9a9697c5fd512 |
| Controls play-pipe/entry | 85dd8fa30f5d1325ebc8981a2c0b932838693bd9454f3d0fcd3c9212238c9b55 |
| Controls play-pipe/joined | 27ec1ce72d6359a4e6c10f916971da9c69f9c203cf2d012998b86eea93dc330c |
| Controls play-sdk-lifetime.txt | 8cb0920d0b73c967d656da59bdd12ddd70b7e00bf4dbd45d7b998f4e38385b48 |
| Original LabTitleClient.swift | 0516900f2d2719c602466862551396e5c8b92016a3f51fb08ff2e25bca4b664b |
| Original guest/PlayAppsMethod.h | 290ff56a5e2d55f94f60b5e6ba818275c218b23450a965c3b01bd7b5057786f3 |
| Original guest/windows-play-rounds.c | 81594d3f99ac3dbf68135109116308794d35f11ed3322879dcb4a8104a6747ef |
| Original sdk_report.py | bf45f6028485d8ac2ee5766680b9da67501d890ed0f090f90f41b70f5fe89b33 |
| Dependencies revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Dependencies revision192/upstream/unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Installed package Madeira | e8b72cc91795e6c68f708724f1762954214e41c77536d0aef7e3693b8ba62dd1 |
| Installed package PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | c440ce0c416ffe4155d3ca9bd73d98506b9769e47790768f30af4a85045863c6 |
| Installed package LabCompatibility/ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Installed package LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Installed package owned-title-path.exe | 681320cd5a1a59ba6d2abce8f47d07c1b4e5cd9669571001c807d9a7a21bf182 |
| Compiler x64 | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| ARM64 glibc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Linux linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| control ideck-lab-rounds.exe | 681320cd5a1a59ba6d2abce8f47d07c1b4e5cd9669571001c807d9a7a21bf182 |
| control ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| first ideck-lab-rounds.exe | 238bb0f9d502dfe2822a518785c54f21db4b2c797802124a51daea6152903648 |
| first ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| repeat ideck-lab-rounds.exe | 238bb0f9d502dfe2822a518785c54f21db4b2c797802124a51daea6152903648 |
| repeat ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Concurrent prompt | de37cb1d1c067b55f9311826faab925a79079a5375a1949c6745a70df37ad4fe |
| During wait | 63f8b2d3f1dc6f8c1b28ea5816765d76a36167ad9bfb45d263874fdaf524d6a9 |
| After expiration | c6966476820125cca97a0c7d525652709964e4e34a639e0b7c1f1af15be5a0da |

#### Build 192 Wine selection and upstream Windows client interface link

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

| Evidence | SHA-256 |
| --- | --- |
| Control build-client-pe-control.py | ad92eb367dcd884d2dabb614be3c6471be0f544a38a8a695cd4dc264ea31a8c9 |
| Control test-steam-unixlib.py | d4ba31615a7f8e67f52b9b9d3482b6d2cbf5ea78e1ca9ffe27091b5ad90e46d6 |
| Control validate.py | 098f3f7c1ec3c8e3fce684d41c86b57404b0376ad35d790434f25bb1f02b8562 |
| Control paired.py | 9dca00770a220b391162d07e528e4dd8c3a6d4b2d0b01fdcae1c52368a8ebdd5 |
| Control audit.py | 408f06050d1a074ce98a5cf5ddd5672e0bce7137c4dc6ae86609e9232befb406 |
| Control importcheck.py | 9553d354e559ca499bc06d6776448bbe2e1bfedcad8a6aecf573f57b4d69c269 |
| Control sources.json | fe82684099252151bd1be9caa92c60691ef30a8fcf741662432f7427817387c2 |
| Control resolved.json | 62459ed32e0da561990efc06343b99732d84bf48df17272cb15d8869a14b1df1 |
| Inputs Makefile.in | 94035e57becedf8d982dd5b39c8e77647230e63e25284d94681740bee2abd757 |
| Inputs LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Inputs lsteamclient.spec | b50dfa66485c9aa99018915e16401c350da68a315580adcd226efe9146ca6cc3 |
| Inputs steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Inputs unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Inputs unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Inputs unixlib.cpp | f911d83bf6b161cb77154a90fb97c1e6863fc2c5f2467bf4c9cb98ce26f5ce8b |
| Wine CRT unix_lib.c | 1626e51eaaa8841cc6a034afd868581efe2ee2f8357ecc96128d0120a2e02f81 |
| Wine CRT debug.c | 0066aa351d4f60875a712a0ef82ec9b9ad0c8b3c6bfa07b2510f68d6f2fc675e |
| Wine CRT stub.c | 76db5b78e8a6fc3eb2c1ad27d5f31154cc842cc4bb0a4f1955acc2f1e0a33a3f |
| Wine tool winebuild | 5d23840947cbb10e987e14a36f5429524c3604eb647e574301c0ec67a2b49f83 |
| Tools x86_64-w64-mingw32-clang | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| Tools llvm-readobj | e7991d37d5188a4952ceb7947b81c32acc598a50512ddc72c5369720edbaba2d |
| First errors link-qx5x0f4c/first/link.txt | de5f9eb76ee03899e09b921fbb7947e425bfdafa10c39409c77b2c575801cc6e |
| First errors native-ejr_tahk/link.txt | b8035928b0109a134dd180ba30216697b7639a460afe749b34bcdb02c7b9467e |
| First lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Repeat lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Script lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Wine apisetschema.dll | 515f37514dd996b39deb86393ea5fd0c93bcf411e7d591351cc448d6221334b4 |
| Wine kernel32.dll | 91ff5ec8cf5b72ef081f93ee7f16069be15101c9f39b6c3d65b5445e10f5c69b |
| Wine ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Wine ws2_32.dll | 0d92b310a2c9726fc56aedc506c049ab43280bd7ec3e2a44dc8b023707858590 |
| Wine user32.dll | a5d21cb52c40c093d35f096573dde0f46672613e4c922874ce8b826ad485a367 |
| Wine ucrtbase.dll | f43f7110434978853c83ba4d66a6d8d718b8ecd544eae2b4063767675eb83e59 |
| Package source/app/Madeira/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Package source/build/ntdll-unix/virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Package source/build/ntdll-unix/signal_arm64_ios.c | eda949b14df7a297c8ecc1bbd5b09edbed8e0c20af5cb9cce97693e8187f5929 |
| Package signed-owned-control/Madeira.app/Madeira | e8b72cc91795e6c68f708724f1762954214e41c77536d0aef7e3693b8ba62dd1 |
| Staged virtual.o | 382979943f16675d7b472ca0b35321e52b297545f75faa9add64a18b042ee6f8 |
| Staged virtual_ios.c | de8661a3784502caed8627c08a563b6d71b6394ab8d75a2649c8dc2d9dbeec97 |
| Guest guest/LoadedClientFactory.inc | 195738206a513c665143b360bf25743b3002c2bba46e345a37594b1cbe427127 |
| Guest app/WineRoundSelector.inc | 191eb0e5bd36a4b4daab11f956e9f9776b23ecfffda14e79d2ff142af6f23661 |
| Host verify-fa358eci/stock.txt | c3906b8f6d3acc2ac1cc62f77c27409d4813f5d615fa997fdfd8f976f8a2dd5b |
| Host verify-fa358eci/staged.txt | 2ba0e46910d7604e10e4e2087e8cfd303a4f671e86852556aea95f02cd3683b6 |
| Host control-nxb03vei/summary.txt | e8006decf42f63a3ada80c880d22b116e8205cdd6cd53fd5059edfd5ac76726b |
| Air now-startup.json | fbee85319e51a8d670c21493600dc41bb6fe4a30cc636cedf04f15029063dd6a |
| Air now-health.json | 884918ae8e37c0042e1f5d75f61d1f13c1ddd292186fc964607aa30c7a51f03f |
| Air terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| Air pre/axe.png | d3fab8513d89fd689b38655ff867dd58bc67de33edcaecfd932e86e73ba558d5 |
| Air verify/axe.png | 2a91d308df0ab707e44b485aa7029bec7b9fc5759e6e6804f55543a35d03dd8b |
| USB usb-health.json | 1e84af9dacdc912e652c0fd5dc390119fb4f8021c1be29f72d63dae7e307d114 |
| USB terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| AXe idle-c6r02mj2/check7/axe.png | 985cee306180f0e661ce3963e3e905024ddd360ec012a3ea829543da80561377 |
| AXe idle-q6isyv6a/pre/axe.png | e68b902d6f1b9fd78b7eae9fa0b19645ec0acb5016b6828be9e3ce2218ece0cf |
| AXe idle-q6isyv6a/verify/axe.png | e7f51e294e857b833d6923b712a88279b9d862ca0be6c3676a30bc04e7409b76 |

#### Build 193 retains the Linux factory and reaches the concurrent play warning on Air 4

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

| Evidence | SHA-256 |
| --- | --- |
| guest/LoadedClientFactory.inc | d99d9481676c6b15209d54dfc209a0df89d6c1f09f96982ef95c72f15289170c |
| guest/PlayClientViews.inc | 7eb5edc030470d9c6c839c6da24b513d3d43bff7f03186574d50b82aa9b3a7ba |
| guest/PlayPipe.h | cfeebed85985db37e45c93b0507943734125f0be44ec0188d9bee443689d4116 |
| guest/PlayPipe.inc | 34392d0ae3d870f8b9c7f940c446d5792943f234abacc5c63a173119d604b8c0 |
| tests/pipe-control.c | c51b92acd2b5fafe4880601251da9abc37fbeaaba3a6d888fbc6d37c1835ac87 |
| app/ToolInstall.c | 8392f7d48e2ceccff3bf6461f281e53442db60b8e3511f143a73a9db66ebc427 |
| tools/verify-hybrid-package.py | b4eb21f1339a6ccf816c3c081cb59191616392c59898da9263ee79726b9d089e |
| Input guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Input guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Input guest/SteamPlaySDK.h | 27936272a36c1a59e0a0522440737075c07c5f61169940a710e45ec5489b229b |
| Input guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| Input guest/windows-play-rounds.c | 9315f1e62d03b94205cdc8e395d93c97ced2fb187c7c10e3a8cc0b6121b945ff |
| Input guest/PlayAppsMethod.h | 00d86f4caf18f2af8f15725d87c0d28819940b759aef578cb90d6f4581aee3a1 |
| Input app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Input app/AirPlayQuery.inc | 2909aae6b3c5103c724e575b696ea1470b894c0b7f2291d12656a7475332c45d |
| Input tools/test-play-pipe.py | e5eabae87a930708f4ea41b4f8d00e179a1e00392ea7ae2214c0fecfef0b6f45 |
| Input tools/test-play-sdk-lifetime.py | a61d6f1f243e4b136196954e546c5b8eb40b786817887fe6818d8a6935d36261 |
| Input LabTitleClient.swift | 2b7cf152b5315cd7ec56deee0e323e11b809265cbf6633dfc41a9b54b4e6d3d4 |
| Input LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Input WineInitialJoin.c | a18ca065a235293d37af4650d8c46d48dde3a6a2be33290c21e31a5dcae884a9 |
| Input WinePlayTable.inc | ef90d3f690f77593ddf0c328e7793b0c44f77a881f024c1594d48e18373f820c |
| Input source-checkpoint.patch | 949937f59d91dfd1a73ef75f9c5475f3970e54f1720f7ab6da30a06cf55c331e |
| Input tests/apps-method-abi.c | b742f7f8aa499ce14a6d5a956dc64f74ffd146ce1ab0f45e412ee11b62bb5630 |
| Private stage.py | ba09df39cd18d7fc050ee89ddb73b64682d1d5a9f8290fd3a5325859b3a3d7d5 |
| Private compile.py | 5cb3ae3abf06bca224413d7a078d674a8f3484da41392ec1aef91ca996b8a1d4 |
| Private run.py | 8d4abe46519a6900d25cba11abf5220cdbc65c467e690c40992d6282083d5e61 |
| Private objects.py | 870491a690fc008b91cc678d77d0f4b5164039d7bc7e141461bed669dfb491e6 |
| Private develop.py | 5e9e2f4b368fb957adf79f836748a0ad86dc6da745d3e136b7f92ae2a0b6622d |
| Private fixture.py | 991c6a7f8569abbed06e5bbca0355701d548b0d1241f87b24496fb900dabaea6 |
| Private build.py | 6a7bde6deaa7f05113c4748ebd5a214ed8ee050e675ea6435330d8eb797ee295 |
| Private admission.py | 110841594e26386e637b0121c35beaf4ae7bdcb62d0057fbe9982e32baab2ba8 |
| Private preflight.py | accbe9a7b943c7ee581ccaab654635237428698aa0428b3724af4dd87b179a1a |
| Private rollout.py | a3262c0505535f3aa8c845abbb91a524ffe263d2587fffdd2bc9fcfc4e1ffbc0 |
| Private cold.py | ca9af1c318b19f8e31b6af8012cf15da1e143628128b2e89ad73e3f2bcbeb6b7 |
| Private observers.py | b34f0371dc66518410fdb83e48ac783324015749edd07c7555f0238d6e306d77 |
| Private live-core.py | c03f4aeb0f49b8d414cf3e6331f172fb6a975eed66349795dd2a775da5e85274 |
| Private bootcheck.py | f1a1da1e178364f9155d256ffad6db62e3aadabe354b47b809478d27997672ed |
| Private touch.py | b5a2a5d252ae39f24d09c804a997b4abab77d801e2112378aeafffae5f9c2d81 |
| Private match | 0b232b4521922a8d33b393e1ed59248f365a1d17cea8852e9b09236a738e0158 |
| Private sdk_report.py | bf45f6028485d8ac2ee5766680b9da67501d890ed0f090f90f41b70f5fe89b33 |
| Dependencies revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Dependencies revision188/account/pin.py | 89ded174a392dca00d9efa217f618c027e58fd1109e58025418770c9a86bda75 |
| Dependencies revision189/continuity/admission.py | bc5c221bb1d1df5751be8694bf0218d4667732f38ef168c7bacd0a3042832db1 |
| Dependencies sign-193.py | a4641093a281014c71b694edb38f4cb904ade98e197654f9ab81ac63b01d8123 |
| Dependencies verify-signed-193.py | 4b75f3c8f4be74b6972d2d0fec90915d4ca4793d2efb5759a4bff09c586015be |
| Dependencies admit-193.py | 9b53704641df769c8d061fdc171a5fe7b6f26ba28c68c61470cea56fba7fdac9 |
| Dependencies revision192/upstream/unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Dependencies observe-193-usb.py | d2ca3d89d4a991ebb1bb0f8cd65c60c7372f60833cc08472f83bb984b86f425a |
| Host control/ideck-madeira | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Host control/ideck-lab-rounds.exe | 238bb0f9d502dfe2822a518785c54f21db4b2c797802124a51daea6152903648 |
| Host first/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Host first/ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Host repeat/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Host repeat/ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Tests admission/admission-result.txt | 92acba85021dca864ff9f953b2879ea912aabe7a78e52c883d67351a653ef59a |
| Tests admission/predicate.c | aa1508d95b6a5e1629ec41f65416e9dea6201bac141f6137f6292eda85c15c38 |
| Tests host-1ij5wuja/apps-method.txt | 38c1a9632eeea15d74a95635b4cd5072e257c8ba24b105c096696cca85c0b933 |
| Tests host-1ij5wuja/apps-method/abi.o | 25f7c4ad36454de853522c300966e735e2a80d6c82c51d77b0f1cd8310dd687f |
| Tests host-1ij5wuja/apps-method/method.exe | 6c0134ecfcbbd49b602e380ee5a18282e7a760258247143f0d082c93b5bbc2bc |
| Tests host-1ij5wuja/play-pipe.txt | 856f216818ad28f5ceb47dd3af546761ac611f805075b4149ee707c9f4ad082c |
| Tests host-1ij5wuja/play-rounds.txt | 64f4786d5957c0ba6f518f7ef876428e56c7fb442878c27feee86526b42ab14e |
| Tests host-1ij5wuja/play-sdk-lifetime.txt | 8cb0920d0b73c967d656da59bdd12ddd70b7e00bf4dbd45d7b998f4e38385b48 |
| Tests joined-zvbc3_5e/file.c | fd93d6cc9098c67df4bd3a0abfa3c617723c0307f4f07df40019e99cc4b72f52 |
| Tests joined-zvbc3_5e/results.json | 0eb381c1c3093bb1b77d8efe53303ec04ddf6f36a6d0b72c426ecacd38433012 |
| Tests join.py | 14409925ec0d7f67c660772055501328d27b0e12a882fb69c6429f524d91dd19 |
| Package preparation.json | 902e68d15500236cf5110f3d08653787b9fd609685e203cdc6d85187bae45b02 |
| Package prepare-evidence.json | c3b1089b66ebb687abaedd648d82e201cb8ae5b154d5e5c5a3b61be6ad5b571a |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package package-validation.json | 7c891c63e3e0cfaff4ace59f2ec1199d3c939527186a05e003cad07d7f0b62de |
| Package linked-text.private.json | b7aaf03e97c71759211e1d548f6f28d02396035c0b37d52e3c43700582865a76 |
| Package signed-owned-control/receipt.json | 1e8d482bce5cc5ba650a82a5b91e50bfff45940573be5e5d951dd5fb9b0572af |
| Package libideck_linux_frontend.a | f5615febf876243e36c8a036fe2e42f19abf0998e0a48370f5cccb0de873a557 |
| Signed Madeira | aa70224e16a0ff3112b57a63fd4e95876d138d5a61053c3ae911861128fddb25 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 64cad3e217a0a89db04be0a41c2bfb35124b905a1a65a9a22c471ffc9d40ab92 |
| Signed LabCompatibility/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| ARM64 glibc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| x64 compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| lld | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| 192 air192-usb-aqumduts/terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| Previous idle-t4mok8ce/check0/axe.png | b89d84c4b6c795b20fd86309d7bc0914b644388931ae66519aefe32a97a1e174 |
| Previous idle-t4mok8ce/verify/axe.png | b89d84c4b6c795b20fd86309d7bc0914b644388931ae66519aefe32a97a1e174 |
| Previous idle-t4mok8ce/tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Previous idle-t4mok8ce/after/axe.png | 821103e020c7e3ab20d02a9c5f3f91d49064007a085d90e19742f70719de1521 |
| Previous cancel-j9kusglo/verify/axe.png | eb24e1feaa84104ae8b6787f41e84f75039aeebe5c08a189a7d73f1b77a61afe |
| Previous cancel-j9kusglo/tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Previous cancel-j9kusglo/after/axe.png | c9b29acb57647feb0e50e5720cf37386c8557fd28d341d50e77927ac9948baff |
| Concurrent | b10b9bf23e27e790e91744b1a50277cf0b6a3003421608eb6d4b3dcbd850c800 |
| Canceled | 4052b7d92294b38635f52ed47156861c1581b8e126c306217a7549f269a69615 |
| Idle | deabe2bebc0feaf2321ae5fb2673e05f6c147c13eb4ab5d8b12c7f95ca75a023 |
| No Linux | b5e8468b9ac13c5bfc28d2e157ec454ea4d20b22b9a96496cb5c6630722f0229 |
| Extract | 71c2de1b3b115e2762827f4396bb575fd42328b81da74d36b0815de7fe222e75 |
| Upgrade before-health.json | 6bd0460f79251ddde67656aafd5ed5815c3444622472108b5794401274a951f1 |
| Upgrade last-health.json | 60b1923a4d82d719f07e69fb97099b791acf52e055003087de327527b053c0b7 |
| Upgrade before.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade last.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade after.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade before-terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| Upgrade after-terminal.json | 6a5a1be568224067c0959f308534f8869df1f5df34a6ff5308441fdf76c69ef7 |
| Upgrade before-arm.json | f404619c8053f2ebf0d53e7d396595a92ef37808fb0e425f8bd570e6e45fded5 |
| Upgrade after-arm.json | f404619c8053f2ebf0d53e7d396595a92ef37808fb0e425f8bd570e6e45fded5 |
| Upgrade last-wrapper | 0362ddd6157a0af1cf667e78df464ff9a13c251ccedf70144982d32582e09da0 |
| Upgrade preinstall-space.json | d693495f65ddca4e38672b1696bd5450fc4835bf92aef8e7e733129cf5728a42 |
| Upgrade review/axe.png | 983077f914697db2dd3a15854561473a23a5182ded4f0aaf3027cf2a1758c6c3 |
| Upgrade install-193.json | 44c4575bf60e47563825006e2ebc4abff90da57891fc9db5d02940231dbeea62 |
| Upgrade after-install-apps.json | 3f0d1f8ab57043f1c0ed4adab25d21a6a35a5dc202d53cb693a18468ec7e36c8 |
| Guard protected-gm8layh5/before-processes.json | c0e7dee7ad89fea0037d5f781e82b60b6521958092e8e2527f3f83e63faa9b61 |
| Guard existing-d9vynufr/receipt.json | fbee85319e51a8d670c21493600dc41bb6fe4a30cc636cedf04f15029063dd6a |
| Activation launch-193.json | c4a382463c98c688916af4d9de35db9fef9df2bfbeaf23c955fd629253584662 |
| Activation start-0-startup.json | e5d68305b4605e2a7454f19fb213d89d15483dc0c08404b4bd26d4283b7f3dea |
| Activation start-0-health.json | f31d9638dd5f6dc9e0d9af69636b7dd874e70ec32e720c420bc5f543884e856f |
| Cold review/axe.png | b5e8468b9ac13c5bfc28d2e157ec454ea4d20b22b9a96496cb5c6630722f0229 |
| Cold old-health.json | ccff3f84787033d94ce7f475a3818cd0483fa2edf79f66c4cae024ac06c2bc17 |
| Cold prelaunch-health.json | 582d5328ebb51793c6920b71f5aeca24bf0af4f44eecabc2c60f21130ddbcaba |
| Cold manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Cold launch-193.json | fc0f62da3b0cabe95750e390b081a9e75edc6e739d408419b78cbd270b785200 |
| Cold start-0-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Cold start-0-health.json | 94b3d560eea4209e9f2985d439b358a352c2dfbecc82761388536559e951d52e |
| Cold kernel.private | 22eb732d6cc61f48fd827de90df3730bfb89d1c2eb3100f31b970b80d59d64eb |
| Readback-mb6gg_hr now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Readback-mb6gg_hr now-health.json | 1e59a5e26e62cefb8a5b0356897e3fa8f9d734483e72ac95685f1587934389c5 |
| Readback-mb6gg_hr wrapper.private | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Readback-mb6gg_hr sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Readback-mb6gg_hr summary.json | fac8107fea988356d611f55e666c0df86a84394306a2fef3cdc1a74f3bf685cf |
| Readback-mb6gg_hr kernel.private | 032504594931bdfc8e4ad1f845b148e89e9fe46d2f5d4d9065f349892272ad0f |
| Readback-vsv8024q now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Readback-vsv8024q now-health.json | 38460ac308f8c09e90eab472fc0377b5bd8a534c9d0eb940c3580b19798549c4 |
| Readback-vsv8024q wrapper.private | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Readback-vsv8024q sdk.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Readback-vsv8024q summary.json | cee4feff0509f6a624d9cdb8b0597ddf35b41691180dae8d00f52d172f353b12 |
| Readback-vsv8024q kernel.private | b5334f70168357a0475747d8d438ccf3abad2829513c615a330694282c614a87 |
| Sign-in now-health.json | 8f3642fc1e4074787e898b4f6bc0d3f3e712447e022be232940ce1a4320f10e4 |
| Sign-in bootstrap_log.private | 96cdb83ed2ca1a7a081490b29a262491beb3e0fd75ae1eae91d57414db946afb |
| Sign-in webhelper.private | 87657d345a7ee5b4aa712f96fea60057988a70ebbf57925502e7a7bbd89abb68 |
| Sign-in connection_log.private | 707bb904cda05b73234d5d3df94c9ccbc48c56b1ab336c188696e2168a5f70c3 |
| Steam logo | 697b76a6efdf398c58538592a585df99e8dfc16f6d17e7d0ddd75a6b3e50b054 |
| Recent games | 93bba396d35d2af43da8e29160f19a3b8f3ffbee5444ff8c7675ce6c6856fc6b |
| Ratatan | abea24966d124d648a436a802dfe5cc4809f7eccb775aa3cf41cd2355ef2615b |
| Starting | 00e9db7ecb849fa6adad6c1422201e5a243b1f276caed9418e17f45bd1e6135a |
| Warning | d0e5a836db5afaec754ddc416da648636c062438217c1a2dc3967bac28fe2162 |
| Title now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Title now-health.json | df95cfc0d2139f86496a04cef3dc4d7f179cbf0a6e520b623b074e652f888d66 |
| Title pre/axe.png | 42c7735877e58cfbdae1bb264769b5f20d3deb1d4ac7566a79ce68fc6cb87ce9 |
| Title tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Title post/axe.png | 74b65786f9300f5ab101b7db612b1816eaf29908d9bd79cce69974b6d931e9cf |
| Prepare now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Prepare now-health.json | 76c516077d5f0ebb82c813c7fb5fe25eefc465e7cc3a228b18a7852fa360293d |
| Prepare pre/axe.png | 534d7b4c69c1962dab92045b52dad888c1ba9000defe3165f39ef9f62da5238a |
| Prepare tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Prepare post/axe.png | fc0a81ae01101d228d4e3cbbeb41344bf12cd59a993aea5300b8ba826c69643c |
| JIT request now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| JIT request now-health.json | d68c6166ad57289f44c87b58918f830aa2ffc1a8ab4ac546aff45b340b4d2a0d |
| JIT request pre/axe.png | fc0a81ae01101d228d4e3cbbeb41344bf12cd59a993aea5300b8ba826c69643c |
| JIT request tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| JIT request post/axe.png | c26e8417ef349b94afd005b8febdee3802d764dd29fb30c2bd7642a46443b9cf |
| Play now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Play now-health.json | b204bc532096f6ce2db32fcefd18a733da535a3c21a504e492fefa669d5bcf64 |
| Play pre/axe.png | 0711be9bee3f699435217be0c68296866f42c3166819f70d7a2d1599de3b37ff |
| Play tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Play post/axe.png | a1c23d2774b461e36d6245c71e0588a3c72c95415c9ddc75c1029a414beff4d8 |
| Arm owned-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Arm owned-health.json | eced9773262eb48ce125b8caa02cf34f0b48a7354d2f95968bda1e7f48f3db10 |
| Arm armed.json | 0f182e367552449e6f8cc1f6f2b3c1adcf862760865a315cba753c890812a75c |
| Arm arm-check.json | 5db57188641b5febc3989d2ed10735346829b46cf06451c01394ce699b29c080 |
| Prefix preparation | 56616694a102dfb3a6436616f1f55ab035ddbe2c0a33d542a90980bdc977bf0d |
| Prompt now-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Prompt now-health.json | 0b2f36bbed8688c3b02b739c6a4704a5bdc33ef74320fb943ece289c147a9a86 |
| Prompt summary.json | f34ee3dcb7e43fdbfd859d8ed3fc483171df1bbc565a48a04c05591c50a8dd7d |
| Prompt kernel.private | a340440b21b011d70da16869c3991b5adb02a1aba3e20db023d1323bc665ef32 |

#### Air 193 wait expires before submission and separate Linux client calls pass offline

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayClientViews.inc | 64a092e41f9af94a3d2c3d3cc5c81a3498c66d1535d474077af77fbd4f4718ab |
| guest/PlayPipe.inc | 5deec530da5e2c20b9375061516055a1641053d05e8faf557ebd26fc076e3d58 |
| tests/apps-method-abi.c | 7e8c45de11637e38466be64566d0672bb0a5010fe8d9dc3b766431a047860f4b |
| tests/pipe-control.c | 0d237bff76e63086e814a6d866e2e33cd03ee2febcc4057120980260513a1052 |
| tools/test-play-pipe.py | 16f724a33ed66d33a806bac40f14a1d364e974b18e7c872d58b57c699026f0a0 |
| guest/PlayFactoryCalls.inc | a8afaf0bcd9a26f6fbe37bfb664fabc794680a350d95294b944928d4130619ea |
| guest/PlayCallbackScope.inc | e8c74e5cc3dbe74df0be697582bc3c56c5cf9d96b628004c51037b637e5d1c46 |
| tests/factory-calls-control.c | 8252e8f4aef05a71d1432c17a780b63b83e656e130d84383e4ca87cb4a315d91 |
| tests/callback-scope-control.c | a9cbb2df555d22217ed4a350eeb5cfddb493089b60bfbe5a66bdb46cb6d8b50d |
| Inputs guest/PlayPipe.h | cfeebed85985db37e45c93b0507943734125f0be44ec0188d9bee443689d4116 |
| Inputs guest/SteamPlaySDK.h | 27936272a36c1a59e0a0522440737075c07c5f61169940a710e45ec5489b229b |
| Inputs guest/LoadedClientFactory.inc | d99d9481676c6b15209d54dfc209a0df89d6c1f09f96982ef95c72f15289170c |
| Inputs guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Inputs guest/compatibility.c | 69defebccfdc6d7356b1db884b4552d442da3e05eb3cb564f5e1548f54b703b9 |
| Inputs guest/PlayAppsMethod.h | 00d86f4caf18f2af8f15725d87c0d28819940b759aef578cb90d6f4581aee3a1 |
| Inputs tests/apps-pipe-control.c | 39aa646acc777ecd72fcbe4498f770ed55aa776490617ea329d035382ac13d4e |
| Inputs tools/test-apps-method.py | 70ab26288d9f320107d86f0ccd6c27e10e4123ce92faa3853c2299db8ba241cb |
| Inputs tools/test-play-rounds.py | f8bf2882718077b6cbf1d034146c5377642d621585ea97441775ed4d3e3b3792 |
| Inputs tools/test-play-sdk-lifetime.py | a61d6f1f243e4b136196954e546c5b8eb40b786817887fe6818d8a6935d36261 |
| Source audit tree.json | 84c1efd29636f5c513cce1056ae1bd02a0afa3c7cb9a5dd8bb86d33d63d47dd4 |
| Source audit sources.json | fe82684099252151bd1be9caa92c60691ef30a8fcf741662432f7427817387c2 |
| Source audit upstream/steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Source audit upstream/unixlib.cpp | f911d83bf6b161cb77154a90fb97c1e6863fc2c5f2467bf4c9cb98ce26f5ce8b |
| Source audit upstream/unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Source audit upstream/unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Source audit upstream/steamclient_structs_generated.h | b193d004f55886175079931683c072e676245e98353ad524a3078ffb97185633 |
| Control boundary/split.patch | 8ca6020c1d50a6dca933695cd71ea731b2c201145d88b6f406cace8c970ea5ab |
| Control split-cross.py | f64b13dfb45fe762ac54ad2bc45c185c3b7d1863ed42bd26506a50b9954f70f1 |
| Control callback-arm.c | 48a3ad38ad1a9605765cc02a7f7e963b35fdb3a16a5c2453dca8eeabbe5be23d |
| Control callback-arm.o | 2fe6e3f5214d43c843bd73a4971f20ad9e29481e9be10cbf2cb0da594f49b28a |
| Control repo-run.py | 73744f76479ca6e8beca10482ac1aa753aa9f35f337dfcdfeb217e79e7d0440e |
| Control verify-wait.py | 39496c17545c925562b73e51f7b3b97d1aa88f27c21d9377df8130e91c68fd02 |
| Control LabTitleClient.swift | 2b7cf152b5315cd7ec56deee0e323e11b809265cbf6633dfc41a9b54b4e6d3d4 |
| Test apps-method.txt | 38c1a9632eeea15d74a95635b4cd5072e257c8ba24b105c096696cca85c0b933 |
| Test apps-method/abi.o | 25f7c4ad36454de853522c300966e735e2a80d6c82c51d77b0f1cd8310dd687f |
| Test apps-method/method.exe | 6c0134ecfcbbd49b602e380ee5a18282e7a760258247143f0d082c93b5bbc2bc |
| Test play-pipe.txt | 0601afffc38290be490b820cba4d63cb399f8d224d548376a4ef265c3d626042 |
| Test play-pipe/factory-calls | b7efb0e957c798f27a79b55e1ab7720c4d4c392da0f6a1aff4b8aecbb9b2d68f |
| Test play-pipe/callback-scope | 10e64024f44e50fef4b98856da2f7855631a3b338d2a7023817ea8c436664080 |
| Test play-sdk-lifetime.txt | 8cb0920d0b73c967d656da59bdd12ddd70b7e00bf4dbd45d7b998f4e38385b48 |
| Test play-rounds.txt | 64f4786d5957c0ba6f518f7ef876428e56c7fb442878c27feee86526b42ab14e |
| Cross baseline/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Cross candidate/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Cross repeat/ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| Cross baseline/ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Cross candidate/ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Cross repeat/ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| Early host-kelpm2pc/play-pipe.txt | 0ffef34be776a7758ad0d112b1a1300fd46b4a7c0bacbea0b1e3b2ecf892c1cc |
| Early split-cross-lhuxjpd2/candidate/ideck-madeira | 2ac5eb31dffdf02ad399c5f4d6a62c549b31ef68d557eb4da4f955554ebf7650 |
| Regression extra.py | 4b801d5815f3874d61c87708bad63a3f7af4d7f17cbd99d1268e87691494875d |
| Regression regress-rf85ohrx/sdk.txt | 9517fc2dfc565e9d64a4fe58b1580a798c2cf591ca7d1f9b5efc6fdf01183fcb |
| Regression regress-rf85ohrx/factory.txt | a998765196eff3976703d817b4b0fbab91020a74caf2a01fda2ceeecca72addc |
| Older views tests/client-views-control.c | 15124422c418771fb4be6187b58cc11846ac1b0005e526dcf11a69ee716cb418 |
| Binder selector.py | 6770f598a62ac036f69ec71cceb322c6fa5f1e29566e3dbb87c8dd70f771c66c |
| Binder selection-qa2g4oxb/0.txt | 2ba0e46910d7604e10e4e2087e8cfd303a4f671e86852556aea95f02cd3683b6 |
| Binder selection-qa2g4oxb/1.txt | 2ba0e46910d7604e10e4e2087e8cfd303a4f671e86852556aea95f02cd3683b6 |
| Staged virtual.o | 382979943f16675d7b472ca0b35321e52b297545f75faa9add64a18b042ee6f8 |
| Staged virtual_ios.c | de8661a3784502caed8627c08a563b6d71b6394ab8d75a2649c8dc2d9dbeec97 |
| Selector tools/test-steam-unixlib.py | d4ba31615a7f8e67f52b9b9d3482b6d2cbf5ea78e1ca9ffe27091b5ad90e46d6 |
| Selector app/WineRoundSelector.inc | 191eb0e5bd36a4b4daab11f956e9f9776b23ecfffda14e79d2ff142af6f23661 |
| Archive source/app/Madeira/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Archive signed-owned-control/Madeira.app/Madeira | aa70224e16a0ff3112b57a63fd4e95876d138d5a61053c3ae911861128fddb25 |
| Compiler recipe revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| ARM64 glibc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| x64 compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| lld | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| Installed signed-owned-control/receipt.json | 1e8d482bce5cc5ba650a82a5b91e50bfff45940573be5e5d951dd5fb9b0572af |
| Installed preparation.json | 902e68d15500236cf5110f3d08653787b9fd609685e203cdc6d85187bae45b02 |
| Installed protected-_d2hyy4o/start-0-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Installed protected-_d2hyy4o/manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Play tap-wclju3vx/pre/axe.png | 0711be9bee3f699435217be0c68296866f42c3166819f70d7a2d1599de3b37ff |
| Play tap-wclju3vx/tap.stdout | 881676bc7d04e3ea96a8bf86416c7658f509a9d0abb25a68379a4be2d3a64bb9 |
| Play tap-wclju3vx/post/axe.png | a1c23d2774b461e36d6245c71e0588a3c72c95415c9ddc75c1029a414beff4d8 |
| Screen axe-air4-session.oxq0mlv7/axe.png | d0e5a836db5afaec754ddc416da648636c062438217c1a2dc3967bac28fe2162 |
| Screen axe-air4-session.xkyv4fm6/axe.png | 3ba1509796ffb08e70874e64d473c24e9112ad0c96e7bc47440823cb0491b11a |
| Before deadline before-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Before deadline last-health.json | 0c7dde2c8659e56b1ffcde8db38d191379c88c120e4a32f4aded409e2c17c20c |
| Before deadline armed.json | 0f182e367552449e6f8cc1f6f2b3c1adcf862760865a315cba753c890812a75c |
| Before deadline prefix-preparation.json | 56616694a102dfb3a6436616f1f55ab035ddbe2c0a33d542a90980bdc977bf0d |
| Before deadline data.json | 4f0f42b010925fbc0a1c1ea7d964e2bf429d6cd6423ab54f508287352e491499 |
| Deadline before-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Deadline last-startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Deadline last-health.json | ca6911f41d4e6715cbbae8d80c8f9532c4f2442022f013aee94a2b39de960826 |
| Deadline prefix-preparation.json | 56616694a102dfb3a6436616f1f55ab035ddbe2c0a33d542a90980bdc977bf0d |
| Deadline armed.json | 0f182e367552449e6f8cc1f6f2b3c1adcf862760865a315cba753c890812a75c |
| Deadline entries.json | 491c6d6e068fd44c4a383dc4bb54c1db2d85074396199348f5e3bc83e75fc062 |
| Deadline terminal.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| Deadline data.json | d897ee53adf7cb33f033c83fe70837522e0898254d630d71f761040b0fe62d0b |

#### Build 194 signed with six bounded Wine calls, Air 193 owner mismatch and RSD failure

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayPipe.h | d1f0d200f7c6936585717bca47656cd2650f0e97f27bafa10423245acf8d1283 |
| guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| guest/windows-play-rounds.c | a774d27238cc6103f217f1c3dff5971ae7666a27ce2b59fe94ff9aae305d9bd1 |
| guest/PlayFactoryWire.inc | 8e57884cfc9387fc59a0d408693c43edf2c4ed5314e3be80064e5642edb83a81 |
| guest/PlayFactoryMethod.h | ed0916ec12c14b079cc1fae32b43bfe346a18ad67a5abafa1410ee366f83968f |
| guest/WindowsFactoryInput.inc | 44480bf95d1895fe9536f23efd9017d4b55db8722c57690b09ccf476882ec882 |
| app/WinePlayTable.inc | 7bf102f9f63e926c2e8e5137753bdf60cf45061a5207a2e581f3bfcda70e370f |
| app/AirPlayQuery.inc | 6b9ddf7dbbbb535cf5414ef20a3dcc10fa4573709db92b31ea9f710311f0a21c |
| app/ToolInstall.c | 39f15fe8ac09b85684aca55a797ce4088e372ba37c51b7d1c7cd989dd682f922 |
| tools/verify-hybrid-package.py | 3fdeb073df39fe9ac81a5163ecbeedad0414ab9673cae2246a3b9623f2328538 |
| tests/factory-inputs-control.c | 783347a7c9718c645eafc8749cdcf7c0e88336841e8ff11a9a58f1641b72eb4a |
| tests/factory-wire-control.c | 9c254c9842e5ef1cc1b2aa65d960541d057ba0c931c14bc287ea0c5cc578eb7b |
| tools/test-factory-wire.py | 0117ca81a00eb4c6d17412b778c033ff4d41b5959ecdb6bd976b782eb3950698 |
| Private source.patch | 536d8d9cc9fa76593eea78445dae741f755078b2e6a06fca4ac3e39ecf496239 |
| Private LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Private LabTitleClient.swift | 247471fa6d2b33816599eb2e2907b11f5c8968d88189b88f451c44ecaacf681d |
| Private TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Private mode.inc | 5130aa867d809ef076d725346b9eb75c40fd3ac305650633d64a50320b6efa2a |
| Private WineInitialJoin.c | d08202f1fef793502d47064d1197ebe5abd4141e830be20f17e203d1c95c33db |
| Private LabBridge.o | bba5d35d2fe3fcc08061a5681a64fd1f28b20e5f99d6276fc5ef10880a596c82 |
| Private ToolInstall.o | d32aab26c647fedaf1b8296952df944ef3deeb0fc1b3304abc0661ee60bfc513 |
| Private build.py | a9457f0b60f8ca85651ac2fbd3fa3788bab69f58af18707b95fa2a88d299dd74 |
| Private cross.py | 1e38c646691805008b97a0d25dece7fe1d744b901855dab45fb87a71e96d60e3 |
| Private objects.py | e46956b2c8f65286c6d00a57b4c55f81946d99618a6148b3e41d7ccc0923de58 |
| Private stage.py | 54a3ca82877291b6885b0e76a3cea30a76f40ddd044eb0afb1018cf50469285f |
| Private sign.py | ba1451e2653f3415916d83e6d4bf3665cce499b8a80697125b9f5e64aff93e15 |
| Private admission/admission-result.txt | 92acba85021dca864ff9f953b2879ea912aabe7a78e52c883d67351a653ef59a |
| Private admission/predicate.c | 977577957d077f13c098b7eee9c4d6c80610c46ce045352127322e23c1d67947 |
| Private repo-wire/results.json | 392692d75bd7e57371332b9712135e150e9824f9de6d0bbd8f667850051d2ccf |
| Private wire4/results.json | 392692d75bd7e57371332b9712135e150e9824f9de6d0bbd8f667850051d2ccf |
| Private linked.py | e60380428af928aba6481982125a6b66f6da5fe7ddf1091379c11120ae2142b8 |
| Private tables.json | 72ee607367fd33c20ea7ad8531fc26c9549fb706be11398e6e7a90354c938c1c |
| Private via.py | c30f733839a81f962251ab616dc6ef2091f0691c2e631464ebe5c2799472fa54 |
| Private exact.py | f777ed59ddfb91b03cbbd61b17fa4a5cf3f2a897aa99576c436a7bbcdb75fc08 |
| Private direct.py | 137f2cf7d90b21e02e160d949b915c7d03d294ca69046aacf5bffcb8cd9754c4 |
| Guest glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Guest LoadedClientFactory.inc | d99d9481676c6b15209d54dfc209a0df89d6c1f09f96982ef95c72f15289170c |
| Guest PlayClientViews.h | 11976d7baf9f3cc72a9206683cec922b675268579ef752494dce5a8393f068f6 |
| Guest PlayClientViews.inc | 64a092e41f9af94a3d2c3d3cc5c81a3498c66d1535d474077af77fbd4f4718ab |
| Guest PlayCallbackScope.inc | e8c74e5cc3dbe74df0be697582bc3c56c5cf9d96b628004c51037b637e5d1c46 |
| Guest windows-client-views.c | 97560d1a14f9ce0bebf60d5f9721c728a9406567ecb3ee75a78cabca89841523 |
| Guest PlayDispatch.h | 51e7c5b7c7feae0e04bf75649b8e35bbd77f90b7c68507ed83d328c4ab9eb906 |
| Guest PlayRounds.inc | ca2eb2b2f24a9192553f3c2a2e445ca4fa514a98b7a37fe5a1decf49960e0c89 |
| Guest PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| Guest PlayRounds.h | ea9d376ced665e08b01458a4fa96142d9f7e1a1638f97b9397c5d62d1115853f |
| Guest WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Guest PlayPipe.inc | 5deec530da5e2c20b9375061516055a1641053d05e8faf557ebd26fc076e3d58 |
| Guest SteamPlaySDK.h | 27936272a36c1a59e0a0522440737075c07c5f61169940a710e45ec5489b229b |
| Guest steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Guest PlayAppsMethod.h | 00d86f4caf18f2af8f15725d87c0d28819940b759aef578cb90d6f4581aee3a1 |
| Guest PlayFactoryCalls.inc | a8afaf0bcd9a26f6fbe37bfb664fabc794680a350d95294b944928d4130619ea |
| Guest PlayDispatch.inc | 074aa7064c13fe2d725c6af5442ffdfde17d7296891dc7294f5b5a35e2cf27ff |
| Reference tree.json | 84c1efd29636f5c513cce1056ae1bd02a0afa3c7cb9a5dd8bb86d33d63d47dd4 |
| Reference upstream/steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Reference upstream/steamclient_generated.h | 10d38ce432beb9207bf931402a875623ae4706a5a921dc696780ee217a27b4d0 |
| Dependencies revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Dependencies build172-host-name/preparation.json | 14c7576b0959b3cb78270d4d9bacdac383a1d94e43eddbcda6a5eafaf2b23000 |
| Cross libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Cross linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| Cross PE compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| Tests apps-method.txt | 38c1a9632eeea15d74a95635b4cd5072e257c8ba24b105c096696cca85c0b933 |
| Tests play-pipe.txt | 0601afffc38290be490b820cba4d63cb399f8d224d548376a4ef265c3d626042 |
| Tests play-sdk-lifetime.txt | 8cb0920d0b73c967d656da59bdd12ddd70b7e00bf4dbd45d7b998f4e38385b48 |
| Tests play-rounds.txt | 64f4786d5957c0ba6f518f7ef876428e56c7fb442878c27feee86526b42ab14e |
| legacy ideck-lab-rounds.exe | 348bd3560f2f10ab80dc3d47f0976aed461d49acabc312d8c664c0aeb0a30d43 |
| legacy ideck-madeira | 9efd3a75e4b043eb68ba1fb9f0b147fa6f1a7ee589a557f6febee1d8f5ead826 |
| first ideck-lab-rounds.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| first ideck-madeira | ed2d9cdbc70726c5961de466982b9973765019797ea3f71801d8324edc096578 |
| repeat ideck-lab-rounds.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| repeat ideck-madeira | ed2d9cdbc70726c5961de466982b9973765019797ea3f71801d8324edc096578 |
| cross-4g6ib0bc ideck-lab-rounds.exe | 894aa505c2e23c30e97df8b3565710fcb3c7bafb714a79f4500509a2152eb3fe |
| cross-0u90583j ideck-lab-rounds.exe | 60ec13188705a739231a739ca4701727e8d62dae4f355437ac5ba128d049db2e |
| Build 194 preparation.json | e974b59505e8c9771fbf883b73a86c6a66f167509c3d1f62632af525e93c21b0 |
| Build 194 prepare-evidence.json | 51fec8d725d69ba2411f98b3e29bfd18e8b7b223e8260b42e226d818a116c0f7 |
| Build 194 build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Build 194 package-validation.json | 6c84dba133b5171e38fd2eb1f7d3f6f9b3e73a0ea6125486c1297e52a426743f |
| Build 194 linked-text.private.json | 61b58bc7b2671e62c5b2de95b6b7c33b3e62cb4d516808f4a466904a46a99c2c |
| Build 194 libideck_linux_frontend.a | f5d521b12b722efe6f892d1822913ac8e817aa2aa880fdf25a1ebdc887a5bfef |
| Build 194 signed-owned-control/receipt.json | 40ebd7a188275656d3d997cffc094c09a769e16d83e8544cc050d446a2546bb6 |
| Build 194 source/app/Madeira/HybridLinuxMain.m | 63eda4586eb36e44bd804eb75759f9a7c882d874fdb63d2809db4348afa0a465 |
| Package Madeira | 96f119529d3a53172769c50e78d6a89dd467d643c36db5fbeb2e170d851843e4 |
| Package PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 2f11e151a983ad098aa70c69ac67c5821e277d17777ee5642090b91dbc1a8a79 |
| Package LabCompatibility/ideck-madeira | ed2d9cdbc70726c5961de466982b9973765019797ea3f71801d8324edc096578 |
| Package LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Package owned-title-path.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| Package arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Package arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Package prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Prior Air same-apps.json | b8254377514ba86d87108bed21ad7b36f248a47d3169b62620378c61889032aa |
| Prior Air same-details.json | 51da18ffc5da91b696f1fec0c2bd00a14ec92867370dae70491abb63fb4ebe67 |
| Prior Air same-processes.json | c5bf39254c2ca46af62c8d522ee10128c002a882f048bd24fa484dd11c7ec165 |
| Prior Air after-processes.json | a56a1adc4ff5459d7eacbbac658ea35565e715a5723f209eb7126cd32a74c1b7 |
| Prior Air latest.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| Prior Air health.json | 6f0f9e0dbb577aaf9d9a554327e774501744528fe1c55f53df53dfcd87af9a3f |
| Terminal terminal.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| Terminal armed.json | 0f182e367552449e6f8cc1f6f2b3c1adcf862760865a315cba753c890812a75c |
| USB Air startup.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| USB Air health.json | 6f0f9e0dbb577aaf9d9a554327e774501744528fe1c55f53df53dfcd87af9a3f |
| USB Air kernel.private | 145f2f9008db3177d0f01bab7d63f9909fe34185c4ad6454999df55ff0ea9dc8 |
| Air air-info-bcd_wagl/paired.json | 3b431a5786fc29f910eec9988a31ccc11683214bb59cf4e0eafd3a138ffca0e2 |
| Air air-info-bcd_wagl/lab.json | 298ad60e9af10c6e978c0e1bb8b8d9632d9f377332494374eef3efca2a352f75 |
| Air air-info-bcd_wagl/current-processes.json | 7696fa2ebb3452d791dfccb202601c5700a65dc6831c12f3e49bb1a6b5a8affd |
| Air air-info-bcd_wagl/current-processes.private.txt | 308e886b1198920bee8df896c17f4ceea374275cfa2a084521dc0e48e7f2c983 |
| Air via-rbkvomga/details.private.txt | b87fc50c5dbe3d39708f8df7fa58ecf5b85826f11e4d055c03e00477dbc724f7 |
| Air air-nshj8qfd/visible.json | 21163cd94faa5617cbbd26d6488fed8fff176a37a579e68d5b23d674bd97240a |
| Screen axe-air4-session.uayhs1yy/axe.png | 5243e0a3bb8dabcf112730f43ea9e827d430368dbbb7535691bb51b728e8aeba |
| Screen axe-air4-session.7wk8z5jz/axe-screenshot.stdout | 960595ac0c61cef79e4bc729a985188f9a637bfdcace3a8669d04107066ef010 |

#### Air 193 USB manifest matches while CoreDevice returns partial details as success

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

| Evidence | SHA-256 |
| --- | --- |
| Transport before.json | 22cbbd2167d8aaedca3efc2255372b29d40127d6949d3005b2efec9d16f023dc |
| Transport after.json | abf46526e29a5731d7d6786de28da813331c6d0f424ae09818b596bac0e1db3b |
| Transport details.json | dd90575bb2baa6b95b602134d0a5e4212482f8c578081115f5158a770c4b0567 |
| Transport details.private.txt | 765980a71c83f7b2449866c5292d3028b696bc3a566dcfcd15d3390594648c5f |
| Transport summary.json | 8190413bf6082947a3e7113709096288ded43c99a406cd6046e7f9838b95b6f7 |
| Transport peer-types.json | 0d5d8612ed9f83de88dd9d2b3b307088974aa726efbfc3e1dabd18ae1fe36919 |
| USB boot.json | 1c0066e4aadb6791910fb08e29085f91cf23c22d509b67ee7c98d9015dc43098 |
| USB terminal.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| USB manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| USB summary.json | 81e6bcced2bf88352fc2948b591a3eb368e069311ebeb69140cce0d84b0c6228 |
| Reference after.acf | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Tool routecheck.py | 2c8272f79c6686e2a1a3148c3e5d0b8f6aba35784fac999657751d5c8b28e92f |
| Tool preserve.py | db4d68a3775e9242eddacacab2f3af5508611011a15eb6298f00736456488ec4 |
| Tool defend.py | beaecb74cf496a9e8e5fba7a96447b62311c5766d92e9b440b439c5207d7f323 |
| Tool guards-i62qky10/air4-axe-session.py.previous | f1e22752ed4aa5898eb11dc5e4028f18dd63e4c3523751c481777035b497e655 |
| Tool guards-i62qky10/air-lab.py.previous | f13220d512f80de050389c6ffb5cff47b2c29a858b93d41da31d8686fd635dea |
| Helper air4-axe-session.py | d43df2cfbd9e70d7946521086878ecfcf9d2546b01a80901a9ebf0f9b9d3ae95 |
| Helper air141-iphone-control.GUyW6fKk/air-lab.py | b58d9775a763c26643dca94323e49c928ced6bb68533f6db35d1dd061d0124cb |
| Guarded read device-details.json | 3e977c61f474dafef80eb6afe475daed4bf54d0a8ee4d89e3a999715b3fc13cb |
| Guarded read details.stderr | 23a0dd621d54ca7fae66e210387c0b964e5bd358bead1f4d2b8ad84fc6130145 |
| Guarded read hold.log | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| Control device-details.json | 35c4275757fdb0ea6c6971fe7f9c7c88234d8cf7651c72c5128105061744b5c9 |
| Control details.stderr | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| Control details.stdout | f5105e5fa45faebddc5bef1202c199ee37f491fa98c039e6d0946e533a7dcfe4 |

#### Air 4 Build 195 in place and a retained SteamClient017 interface check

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

| Evidence | SHA-256 |
| --- | --- |
| guest/LoadedClientFactory.inc | 623db383320fc9c2b3583231ab65991970092adbbe974df4e1893754ec7a90a1 |
| guest/PlayPipe.inc | 4b66e540baedac628628d1307729f50353be171edd338ff240c1ba8570491097 |
| guest/PlayClient017.cpp | cd42b4bdcf077c5c4e76df547040ee16493c594a262e85063f31962acac80b47 |
| tools/client017_abi.py | dea694e48c8e5bcc46217c76f2a1a501873445353c980828f87679992ace2cec |
| tools/test-client017.py | 18631b375285e88f1439a060834c91ac0219de801beceb7be4b611a7a0f407a8 |
| tests/client017-control.c | 0a62cd12d57b6685fabf060a6d15123ae6acb6185db9dbd051810e1ebb22a7ac |
| tests/client017-control.cpp | 00ce3d577e8fe7922fe5b980a57fd4712527d6b4151aa726213373633c766816 |
| tests/pipe-control.c | f114a4a1f53b290c5f6492eb1fe118e0591c23a3df81a730277d3ea193b2179f |
| app/ToolInstall.c | 62188d6ce489e02b0114168f9db14bce1ae8dc4d801b4bb2b69c904a12b276dc |
| tools/verify-hybrid-package.py | 965a5f080aa2179e6459a1d791e9d2b69038de8ec7c2dfea34bd100bff561bf1 |
| Control source.patch | ae2b8b5f5bbda13e789bfe8f5ceeb49a135918155fca20295d92508386f540c7 |
| Control stage.py | 3035d23866bbdb40ffc26297f877b46fa80f9afa8aac2f6104899a67da4c667d |
| Control build.py | fe0eb169fb01520c996c7a60c322e15d1da17960746c9bf3815668c05a7ce1f2 |
| Control Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Control objects.py | e46956b2c8f65286c6d00a57b4c55f81946d99618a6148b3e41d7ccc0923de58 |
| Control ToolInstall.o | e5fbe0691e70064bf4243b18607a431bde6bebe701763efec0fe07857d5c3789 |
| Control LabBridge.o | 0000e45be6794b620829183fdd2fe69f32de59f507adcab73210aa91686077b2 |
| Control sign.py | ce551131acba53b675b3b0aaee6e60b0dc38097c8f0cfda5f9d1c7e36c5e5a8e |
| Control admission/predicate.c | 2530515be7735373313d6139304c0a10fa686aaed9f48f07ff5560141a308640 |
| Control admission/admission-result.txt | 3f027fed76b1bf32ba3b96dcc4d573692de862f185fbc585a62ced5cc4ff1adf |
| Control trial2.log | 368efb458ed26879d0d3c8062b308933320fde1a9c8336e42980410a7320d832 |
| Control repo-control/check | 0e902298f78a4be6d63b13e7101ae779bd78ea34d4364a5b04f834659ff7ed35 |
| Control wire.py | 3afb174fa678cf38c827b61200b661d0f43354c3a7f5da550999730a84043c3f |
| Control wire-check2.txt | 0768519621bb6ddca04ad43611403972ef4e90ab9d37b1f9f85aceccf0d938bf |
| Control joined-0insbtqi/results.json | 1754cafa4727e3a37e587795e6ca62090b927a6f1d3d9ae3403f1172ef210de3 |
| Control cross-l43oti0w/baseline | ed2d9cdbc70726c5961de466982b9973765019797ea3f71801d8324edc096578 |
| Control cross-l43oti0w/default | 2b9216f9595b25ae56e0967070dd377f6ef6fc7a432514e8d01ce12393585656 |
| Control cross-l43oti0w/size | 79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117 |
| Control cross-l43oti0w/again | 79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117 |
| Control reference.txt | b09f8f4e85ea4fc74f67997f6733aac4da081a2b91a618c65e941d71933b480d |
| Control tables.json | 73779b4a3570a4d04972c54899ac8486d619f8ad098074b1e7e86a775702352f |
| Control linked.py | e60380428af928aba6481982125a6b66f6da5fe7ddf1091379c11120ae2142b8 |
| Control preflight.py | cdb44891ceae3cc3f3e0ffd3278492b9384f1871095aefd3abab201135905302 |
| Upstream unix_private_generated.h | 7e5e6798fe54f649d35b000903436b77e8ff5ad2deae214a66ca0bf64a2c1cd0 |
| Upstream steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Upstream unixlib.cpp | f911d83bf6b161cb77154a90fb97c1e6863fc2c5f2467bf4c9cb98ce26f5ce8b |
| Upstream steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Package preparation.json | 28b27e8a6ca06b8472043ee49558b3cdb3db6f39c77e4df86248978109cef49a |
| Package prepare-evidence.json | 45862b60467fd62d5bceea37973bc5da4885added22a2e92eda69751ab21eef5 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package package-validation.json | 6199ffd43c3ded0465dd5ab35b1a812017ada0d160fa199a6b5c44bfea75b9fc |
| Package linked-text.private.json | 6c9ec3ed23fd6c23182b8138038ad57c99ce1e85248a06b8350c2b81fa09bb1e |
| Package libideck_linux_frontend.a | a89bf502a1e21d3bc076042df403972a63c57e9ed185e16786db6171135a760a |
| Package signed-owned-control/receipt.json | edf52b6bb1eccea64e38f9ce9216b39deb3011134f63bdee0b6c40f1e0817362 |
| Package source/app/Madeira/HybridLinuxMain.m | 63eda4586eb36e44bd804eb75759f9a7c882d874fdb63d2809db4348afa0a465 |
| Signed Madeira | 6293a6cc6ae5b2e666fa996629e2cdf2f24c22d9e8dafe24b75a6e78954c0044 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 7a918ebf3fa78731d86ba83d284789b6258da6c1adfcfb57f5038c4b784954ea |
| Signed LabCompatibility/ideck-madeira | 79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| USB CLI | 0b841d42da8d98141efcb0a63f0abab90c86b36e7b90011b1b68eee2c2d1c234 |
| iPhone Control | 614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196 |
| Air front-ukj66yf5/after.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Air front-ukj66yf5/after-startup.json | db14dbf9a487f019c198742dacf4889c512806326721d08d99c65bee2b67bebd |
| Air upgrade-_kdx9uzy/install.txt | 08dd13e37f9a93d8a548bf1698d68b7d9686058ef92bc6732a45addf5b130ecc |
| Air usb-guard.py | 7504a8ddb1cfabb87738e4a755ee35ff91a8fb52705c81ced306a7592d6b44b0 |
| Air channel.py.first | 5d6b8040750673c2cd0f9df8412a50d1907fc4d430f99601da0e1c446275084e |
| Air boot.py.first | 0b7ad42483a19f00d40451fb0b179694a013f7a1be438fd780066a5f10011ddd |
| Air channel.py | 5b3c576343f2611037e7e5236c7035e45b1e376546755b96e277108292cb9cbf |
| Air boot.py | 1b20e5713836f5b3056b6b44c7360a151cee3528e4fc2c596b01b23efc0c2151 |
| Air observe.py | 2bebb130eabc51201d091575ae4e1822197625aebf286eab9e8520864c1494c1 |
| Air progress.py | af728897796fa002489d233bdda35dea1e577283df48595a775a1556b2539bdd |
| Air boot-wggz83dg/launch.private | 37a839112e85e906813d5eac35392eccebff4d32f3e4dffbe2c5339109ebf9fa |
| Air boot-wggz83dg/first-startup.json | fd1f4837716748cf89475ddd62bc575d4722c55ad5badb55e08b2ab4f1c1e142 |
| Air verify-3ex2l5ie/pid.private | 1cb3c9e74ffda6cee2d224004a36c7081f93ef50fe368edf36e11795c059261a |
| Air verify-3ex2l5ie/now-health.json | a9c711298f80bde0192ab5958df1afc875ee10176a81e59a0a8be18a473b3899 |
| Air verify-3ex2l5ie/kernel.private | afb455593851e7188befa9644ee037600ea5a246df0e9c6dee5c554251435459 |
| Air capture-r2o3rwii/before.jpg | 8a5ea70dd8c1cafbedcc3e8ade7581f70264822d414189889ce80e6934516f30 |
| Air live-jm_sf1rv/before.jpg | 877a60154991c817d1d1f8fc014330c83103aa137e4f2a426b0624491ccb9f70 |
| Air live-jm_sf1rv/owner.private | 1cb3c9e74ffda6cee2d224004a36c7081f93ef50fe368edf36e11795c059261a |
| Air live-xq72b5xd/current-health.json | 04025450db63bfd9f59640ce773e3b0bd87405f5f299225e1289c712213f5bc1 |
| Air live-xq72b5xd/before.txt | 4b5543a9250c354c4bb6fc333d254af77edf17caf80e3a1c3b75ae5c88c7f20e |
| Air update-2ivcaj3i/kernel.private | 614df74ab6d8ac43985e1ff5761091d8858e5e50f30e502e0250e590791df67f |
| Air update-2ivcaj3i/current-health.json | 0a4251fcccbc40c1ad5bd3fa10545581d97f2aba758230daa3db60a91c6abf65 |
| Air update-2ivcaj3i/before.jpg | d689689e992aedb672f2082b9383207d1ab9f5dd65c484a0b8aa7fc849602f58 |
| Air update-vue62amt/current-health.json | d2c13a8cb08d92d087bea934914424c9eaf3ca151b299021737a89c2bad2389b |
| Air update-vue62amt/before.jpg | c43017bf1d7060c966d305552f16ad1134e00cc466d23de17d9054c4ff3af814 |
| Upgrade last-health.json | 6ca93abc00e9248f645c5967918cc65c01eaa4b77b9929ee7df7248f0df3144b |
| Upgrade last-startup.json | db14dbf9a487f019c198742dacf4889c512806326721d08d99c65bee2b67bebd |
| Upgrade one.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Upgrade two.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| Upgrade before.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade after.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade terminal.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| Upgrade terminal-after.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| Upgrade usb-install.private | a124a7638cc3a1706e7ab4c54390d425169e1626eaa5669f4591c39576824096 |
| Upgrade version.json | 25e74eb7627645de4e262b1f480236e56ba848cb0f3ba3e15f84094ca79aa4f8 |
| Running update-8_vyp3zf/current-health.json | 5f0cd55cc90e6b82fd9e05d860500a79cc66cac7f673aaf392eee72615abc7d5 |
| Running update-8_vyp3zf/before.txt | 4b5543a9250c354c4bb6fc333d254af77edf17caf80e3a1c3b75ae5c88c7f20e |
| Running match.swift | 3d63f89bed5f2bd59328541e11481c08e72ede3d01db2ffb4d4c09d96796b28f |
| Running control.py | d530ff3a484c78c5b6a272796d0dcb51d50a37debdadbb724790c8af8bcfece6 |
| Running installed.py | 5068e7f4bc636815e28bec677c0ea4123fdaede31fcfd91493e9e984dbfdb4cd |
| Running view-o6xdjfqo/before.jpg | 9a5f350e4cda959f5d786d7f6c880637009d5c8c1262304df51e2f4742f603f1 |
| Running view-lrllwb3l/current-health.json | 2840721c2c22b2eeb1dadb8555b58df91594d3312c8935c42ec400841666b2b5 |
| Running view-lrllwb3l/before.jpg | a3e8b8f3fa06fc1156f5ea0d2610fb0ba91b268600a76669be901c76adb655a4 |
| Running view-lrllwb3l/digests.json | 09790577e36e54b2dafe7da3c0eaec135eb0a2ef9b96e7840aee3991f12c6ead |

#### Air 4 Build 195 reaches Ratatan details and the earlier SDK result is distinct from a Play timeout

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

| Evidence | SHA-256 |
| --- | --- |
| 191 readback.json | 69e62bcab98f201c1e1dc10bcdd31948d7662dc576c9da0736eff25da34a6a82 |
| 191 owned-startup.json | 5c8764f977eecfc080e7da218fb1fcef3ab811f7a18614f6163787d3ebf3055b |
| 191 owned-terminal.json | 598b9ab96c267e9cf97429f09ac44d8871cc0e753fc0c81462a6b1f8c3c79b66 |
| 191 sdk-check.bin | 56f3053e228e5a090639bd636df840cd2359227e1d51c778551d3ef853fd543f |
| 191 linux-result.bin | b328e17a4d8712c14f0a20b8fcef651479949c52ac3231835b96c683caf3d891 |
| 191 x64-result.bin | 70e2910f3583c3c6e55b4f1bf736fee9d722de31d1d3016f0d33a8f411129666 |
| 193 terminal.json | 07af0c1bbeca648cfdb7179fa5444dc619a05aa6ec17104232575b3fad931067 |
| 195 control.py | d530ff3a484c78c5b6a272796d0dcb51d50a37debdadbb724790c8af8bcfece6 |
| 195 live.py | 079a8db2984966936b7234642dd5ed9e3457b7c6fdfad1a6311aa90dd3c7590b |
| 195 match.swift | 3d63f89bed5f2bd59328541e11481c08e72ede3d01db2ffb4d4c09d96796b28f |
| 195 guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| 195 app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| 195 guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| bnudx4e2 before.jpg | 16517a600c0e4fd94e0528e8540cdf6d390e72199a4f591442a18544d11a81df |
| bnudx4e2 current-health.json | 3dd368f67cec9dc41bb30d201591709aed418c9c7832d1dfa81b5846ae3c2f36 |
| see0ar_t before.jpg | 19508fd9de6ade382d7d9b37c1bbb5b6588ca359c2810e61618b325166288046 |
| see0ar_t current-health.json | 61d884651262b8a53cc4270cfec3b488ceac35a9f12a2189113b5d950b243762 |
| ev5g3291 before.jpg | 0c0f220b4bbc8672148c425980af12d696b34bcf60d3225ee4960e1616fa946c |
| ev5g3291 current-health.json | ac1d207724e63a37907eaf24a0339b13805a34e7166d5cf8bdf8672cee232dee |
| ev5g3291 second.jpg | 0c0f220b4bbc8672148c425980af12d696b34bcf60d3225ee4960e1616fa946c |
| ev5g3291 tap.txt | 724438015803e923f792baa69090e47794ff8344fbd2fd147ab9ebd5bd19e3de |
| ev5g3291 after.jpg | 269b120163ffaebe65eafcf079703bfe4984767cd1bddef3b4d13159b3dee906 |
| 5enexheg before.jpg | 423603386df8ac4ff35ced772b8a4c8a7c8351905d59d2f316a1051bdd8d8976 |
| 5enexheg current-health.json | 0475e3ddb20a34a447e45643ccbc505732484b004c9707bf5a40b801cc4c63e4 |
| 3etp3q98 before.jpg | a600e419521d032f5a1cd573c38f2eb2d054f83e9eefb8a11e3758a3add243e4 |
| 3etp3q98 current-health.json | 6cbe5c1de44226a8afda7333c1d83230697450d16657b6ae565dbb4889fd7000 |
| 3etp3q98 second.jpg | a600e419521d032f5a1cd573c38f2eb2d054f83e9eefb8a11e3758a3add243e4 |
| 3etp3q98 tap.txt | 8c7bc0dda95097e0b10b583fe7e1a75431d53f26777e518f4c5f21c7bbfb1a62 |
| 3etp3q98 after.jpg | 7a0af7b6c7ab0d1df01002ec16b33b232d8a38d65f301d09d55ee1e4116adc2f |
| nw8ye99o before.jpg | 909b7957711b41580e04920613b8248a2a098e0cc5c5007b3370d380806eff54 |
| nw8ye99o current-health.json | 45138b1d911e833a4de4b83d17a5e02172d5378dd6779a1a108fbdea61d8b89b |
| gma50flo before.jpg | 5fbabb8f5e296cf572711fccb98e98912453cc426a5de3a7f90d693d90f5769c |
| gma50flo current-health.json | 6ddb81c9b6c63815646237264a01e5611329d6d5161f1adfb2baf52a7f570820 |
| yeg2lmdo before.jpg | f293892ce26bf6a8f2179939ab14bdd7386180da989767dad250e50f8db66cb0 |
| yeg2lmdo current-health.json | 7889f1dde5dbc6d942f6f8f25714e6067ec7cacbe885f54794ed34a437783b85 |
| glr55hn5 before.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| glr55hn5 current-health.json | 1f6297467a449fc4306b2431a0d3ee2220389aaebf1310ed4c30f31b9254109a |
| glr55hn5 second.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| glr55hn5 tap.txt | 4c5a54fc54f901fe7d10235b86baa74042f69c95a8edbab2692f11104c4fa9d3 |
| glr55hn5 after.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| tt6s91f9 before.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| tt6s91f9 current-health.json | 0d375b5a726031b024708543879bcdcff26dc4fcf525a5f5515b7b94e9f014f7 |
| 9ooire0q before.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| 9ooire0q current-health.json | 78624bf2b69335f86240cf84b0f4ba1f962b7332c3a4f69c132a99a4a7e6bb3a |
| 9ooire0q second.jpg | 94c2a3d6548174d2526c58c343f2d633d06ef7c64d9158ab028e767acaa1de56 |
| 9ooire0q tap.txt | 16f575b1504d22d296db17c7b6e6a6d62e80f5f409aa9a2796b1fb597d189b40 |
| 9ooire0q after.jpg | 19d3122d45d3aa24bebc004817595fe4584d699be425312436382ee5eb574c5a |
| egbohuiu before.jpg | 19d3122d45d3aa24bebc004817595fe4584d699be425312436382ee5eb574c5a |
| egbohuiu current-health.json | ff9d7ad58a105250c04e5deea8fa925ad93c625130dd27da0c25ac6829193202 |
| ka081di7 before.jpg | ab31c718d8b7bf24588ab39861b2fe5912228c2cd454d580fbab0568fdcc76df |
| ka081di7 current-health.json | 8ded8129638c03c070e2fc3feb1a37e221cf4086adba913b43e1829ba098b6b4 |
| mditdq3j before.jpg | ab31c718d8b7bf24588ab39861b2fe5912228c2cd454d580fbab0568fdcc76df |
| mditdq3j current-health.json | ca8857548adb9c85cb97572840c086e606dedd74ab311a468f954b409e1d8b90 |
| lc57ppcj before.jpg | 3a6a367269ec32cf59b1697061533cbce43823c48b4cf0e8c349312f22467b79 |
| lc57ppcj current-health.json | 7694a8bbdcd747a179f241af89ae1dfe2894263879179977683f2d1791fa7079 |
| 8t_2mn1j before.jpg | 6a72a0792ac4efed558852e119a13b3b9d2519778a35a8981b5eba9dc0d29d42 |
| 8t_2mn1j current-health.json | 97b73ed79535bc7eba3543aca9033f814d6610c2b9f6545dc980cc3f24339548 |

#### Air 4 Build 196 and six generated Linux Steam methods under the Play owner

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayPaired.cpp | c78d8eb473f44490ee7bb28dd8f3216f7bbde9ff520a1ff712ab13ebbf2be256 |
| guest/PlayPipe.inc | 297cb5435a0b0f8c905f3b63549ba502c9d0bd23951d6f95f69c015703f0934c |
| tools/paired_methods.py | 507c9e16bd5fee4a5e70f0f40a5679d15a8df2dd96c1dbe7b2d92a0507b81d33 |
| tools/test-client017.py | 4079871ba7942bf1c37e758ccc34edf1498dc5186460d392e9789b98fcb8d44e |
| tools/test-factory-wire.py | 5d871c5a0d76b7cad8c46fc2025831e4b9d25e8d80c2cc264448b31c39e0f63f |
| tests/paired-control.cpp | 224b9fd62b83157aef890887382374d5ca3cccff085773ca401e5973342e3c44 |
| tests/paired-control.c | 058248a7f59eef65b42c9732fc6ef83f6b1f9c2bb17ecd20239cc6d4f7eff893 |
| tests/pipe-control.c | 7ac8e5866617972fa5917e2f0f0778fd3840b76ddbfe9b1d99d82c3f1bb54f6e |
| tests/apps-method-abi.c | f7770556a40a5a193194e6f4ec3a097475ad4c1482ee1730a8664288e243ea67 |
| app/ToolInstall.c | f6b5a49f7cf737b7528ab86dedfc63d7fb1e1bf76599d8d4f46465e886ca4d4d |
| tools/verify-hybrid-package.py | 9a0b3eee97b1d2c4758dc9027668c349d6b5b2816865d8cc814199326b0aab4f |
| Private input LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Private input unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Private input unix_private_generated.h | 7e5e6798fe54f649d35b000903436b77e8ff5ad2deae214a66ca0bf64a2c1cd0 |
| Private input steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Private input cppISteamApps_STEAMAPPS_INTERFACE_VERSION008.cpp | 664efdf186d559e87c9791446f60406dd52aaeb3b18841eec887729d3fa1c860 |
| Private input cppISteamApps_STEAMAPPS_INTERFACE_VERSION009.cpp | 20e64818d61320bd98e52256725b920c7ee036d91939ad1d4b7268a40d6bdb1e |
| Private input cppISteamClient_SteamClient017.cpp | c9cf661549901991baa68bd4fd46c4067cfabc4935b3872602fda850ef9be795 |
| Private input cppISteamUtils_SteamUtils009.cpp | b7dd814619d0df187faa5ed0979834f3b4d550bf4109e7de578a380bb5f641c1 |
| Selection collect.py | ad7f425d8cae2cf70ad7f5633db765ba18c23a184571f761399dd2284dacc03f |
| Selection finaltest.py | 6a8179b82598040c55b4ae718dbce565b8d6c73290c6751120a0b097a8d59c4f |
| Selection crosslayout.py | 111b57f85adb2d134c0c721f740c5f5a4b5fde4e7dfedbdb9433da6e3ca900d2 |
| Selection cross.py | 29555894af4cc2590f00db207477a16f5e86cabb328f2e84af82bfe34028f59b |
| Selection abi-lso2xqk2/args.bin | 2a764338fb630e0b9a06bb400127a3b4bdd572853cf20ce3860dd098fdf1a532 |
| Selection layout2.log | 6356fad9674cf97ae6c94168090f465ad0e0a3ae84f93e8944a5130a1b190b89 |
| Selection cross-jfpn976e/baseline | 79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117 |
| Selection cross-jfpn976e/pair | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Selection cross-jfpn976e/repeat | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Test old.private | 368efb458ed26879d0d3c8062b308933320fde1a9c8336e42980410a7320d832 |
| Test new.private | 701d832c8c89b0964052d3aa493ccf241efe47257d05d21dd51c3d2b629c5292 |
| Test default.private | a2718451eedae6aabb5324d3513300c65dec69e090915df1bd14b8add0d99fe1 |
| Test wire.private | ff855e7458cb0387f0388841af8b45802ed031acd2209700b48f1e2197dc781d |
| Test abi.private | a5018fa52561908f8a4b5619cd874709faae7917ee01e4d10494762fe6efa4a3 |
| Test abi.obj | bf610abe52a5d0c689436954b073de0a8700085279f727467a276384ac9afa5d |
| Test generated/check | 3cd6c4e853471ec36d54944bc13c9b8c1bd9fcee6d6933e6f58ecb54bcd0c306 |
| Test original/check | 2bb75a156635c59bd65758cd4c274981bfb673a53fac86f210b20b3fe307b1ae |
| Test joined/results.json | e9be643a5f6ad0b6d920624713ad3646571e16b403cfc3c523866ce1c660cfe1 |
| Test standard/results.json | 392692d75bd7e57371332b9712135e150e9824f9de6d0bbd8f667850051d2ccf |
| Pinned libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| lsteamclient tree | 84c1efd29636f5c513cce1056ae1bd02a0afa3c7cb9a5dd8bb86d33d63d47dd4 |
| Lab ideck-madeira | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Lab source.patch | f33428aec7cda5d13eee07dde36db2bc3ff4fd0754456f1aa598fa6bf957ee31 |
| Lab stage.py | 88450d04a3d95710cbc09c58906283449b145f6409c86cd59653907da70a590b |
| Lab build.py | 152137c9fb02a4b6dae74c206ce058c7b3345f9dd9db208446eb9c37f72fb8c0 |
| Lab objects.py | e46956b2c8f65286c6d00a57b4c55f81946d99618a6148b3e41d7ccc0923de58 |
| Lab Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Lab PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| Lab ToolInstall.o | 7c303e2a3f4bd657eaca9d7f47f68a463b0a6c43b0a29eefa6a46a350075fe70 |
| Lab LabBridge.o | 273ed3ba14c558a7a0ac1f0d52abbbcf279c628682d36794ae93a70267cac099 |
| Lab linked.py | e60380428af928aba6481982125a6b66f6da5fe7ddf1091379c11120ae2142b8 |
| Lab linked.log | 56588610a6c487a3dea646ca01552e26655d3db9366f6de0f01d3bfdc87a99c9 |
| Lab tables.json | feb71f8e49d121fac64fad17c66cc69c3363ec2d42fd65f0fbfc84378e8de57f |
| Lab reference.py | 3454a60c7afd11c97b54d0fe012ecf370163dade92a0ca4c490fe121e5c79939 |
| Lab reference.txt | b09f8f4e85ea4fc74f67997f6733aac4da081a2b91a618c65e941d71933b480d |
| Lab admission/predicate.c | 6480cfe624693b71f3b7b9077c875d5e67aaf9f19b780812f2f062da4a7f71d3 |
| Lab admission/admission-result.txt | eca26f76450ebb0f07e6a9e61adbd171b73a434bd8ddd65119790e4b4639b635 |
| Lab preflight.py | 1d91dc3374cbcf2453cb6892ce10854ad7176f9f3e5a550914dd6d97202ed74a |
| Lab sign.py | 806299c293ee61612d01e3b4303cf8602eeec0ab62618c052ca82b7d298a7cdb |
| Lab source-zyiwqll9/methods.log | 701d832c8c89b0964052d3aa493ccf241efe47257d05d21dd51c3d2b629c5292 |
| Lab source-zyiwqll9/wire.log | ff855e7458cb0387f0388841af8b45802ed031acd2209700b48f1e2197dc781d |
| Lab source-zyiwqll9/wire/results.json | e9be643a5f6ad0b6d920624713ad3646571e16b403cfc3c523866ce1c660cfe1 |
| Package preparation.json | fe0beefb9d17ad5bbbc814aa9eea1beb37c20c07b6fa18bd2a7f4605d748b6de |
| Package prepare-evidence.json | 0595a46719e3998546aac3a2eee4ed4df8018757b51615a9571cdd73646f8cf0 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package package-validation.json | c0ba25133e9c1dbbf4b246702641b6b29cc1da58b377042a8f9b78d90238e1af |
| Package linked-text.private.json | acc6bbf9843ca4eedb398c08e8979245b84afb71825a4a6cb18fab3a6916419b |
| Package libideck_linux_frontend.a | fc081005bed34cbfe1ef7295d359fa16cdbf9943ca52a4280b5fc49491b098da |
| Package signed-owned-control/receipt.json | d78e2ba9d2cc0c27c17f7cce678603856771af0148893ba2930a04df81672e08 |
| Package source/app/Madeira/HybridLinuxMain.m | 63eda4586eb36e44bd804eb75759f9a7c882d874fdb63d2809db4348afa0a465 |
| Signed Madeira | a9c68a655b4affc02055eed2e8a00bf9bf7874f90cfdb937e948bcbf57c967f8 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | f50b181c632dde2dded95f70769428e9c97debc54a5523f833169dcc76d77c5f |
| Signed LabCompatibility/ideck-madeira | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Previous Air live-l1zrdhse/current-health.json | 5930a0b772688fef408ecfd4dafae614411fbdbcff2514a9bb05f2cc3191722c |
| Previous Air live-l1zrdhse/owner.private | 1cb3c9e74ffda6cee2d224004a36c7081f93ef50fe368edf36e11795c059261a |
| Previous Air live-l1zrdhse/before.txt | 4b5543a9250c354c4bb6fc333d254af77edf17caf80e3a1c3b75ae5c88c7f20e |
| Previous Air view-5n3cyw9h/before.jpg | 9aaa710eb8e884a58e024c4bd9bcc1acc31b8a17ab470ef58176cbec0a56e08e |
| Previous Air view-5n3cyw9h/current-health.json | c343fecfaa5f065507b614869ffb3ba26c81183adc65ce7d8c42274f99fb1583 |
| Previous Air view-hrxk8eky/before.jpg | cc8f416b91b4c8b8d16261f173c3639793d88074d3b8e66278fe5d9741587823 |
| Previous Air view-56abv231/before.jpg | 78a42960b0f0b3c3765767ba1a7ec277a986fe89ad54407b9bada1c6a9991899 |
| Air channel.py | bff0449f19ea5c77451bebbf2473941783563c983d57c7aef6ff6155ceffe458 |
| Air boot.py | 97a7932c686a0e37c4873c1b0161dce278c70a2e2c3fe156267ea592c6866972 |
| Air protected.py | bedfc05e2803c1054e32be99b2cbbb8cfded4f1bf35681b0b28f6c741e26df6d |
| Air idle-diyajrid/current-health.json | 2fb91767cfc11ee281dddf4cd7cb87665400391ce5afd0af6fde16b27b564d35 |
| Air idle-diyajrid/before.jpg | 4c77a6a008f19890beb1eb33f83d7f098a9a2eb8687aff184c8616ab86320c75 |
| Air upgrade.py | 09e483b11087cff31b4f547d97781a8f81e1137081dd9d9d8773d588aa845d78 |
| Air upgrade-q43bq0g_/before.jpg | f730b5026937282f14d531b8aebac96d365634a6f1dca767a6a8a85ac7c2276e |
| Air recheck.py | c976cfe18b02de136a3d9d9f9cf52ed61be8609e87ee7d8d15afcda664cf5900 |
| Upgrade owner.private | 1cb3c9e74ffda6cee2d224004a36c7081f93ef50fe368edf36e11795c059261a |
| Upgrade now-health.json | d8d186c7cabec978dab1f5df5ed95b42c8f579931298c614b543d58d59a55006 |
| Upgrade last-health.json | 0529dd98e850c367bdf8b4a916ecad4f1d019cbfc1ab49db056f7bd95538ed35 |
| Upgrade last-startup.json | fd1f4837716748cf89475ddd62bc575d4722c55ad5badb55e08b2ab4f1c1e142 |
| Upgrade before.jpg | 2e4fc57d76f3fb26dc24ec2ecc299776c5b631b72526a21d1476524b1f0c8fa7 |
| Upgrade second.jpg | 2e4fc57d76f3fb26dc24ec2ecc299776c5b631b72526a21d1476524b1f0c8fa7 |
| Upgrade confirmed-19i825vq/before.jpg | 2e4fc57d76f3fb26dc24ec2ecc299776c5b631b72526a21d1476524b1f0c8fa7 |
| Upgrade confirmed-19i825vq/second.jpg | 2e4fc57d76f3fb26dc24ec2ecc299776c5b631b72526a21d1476524b1f0c8fa7 |
| Upgrade ideck-madeira.old | 79e78cd383bce5cc8002e98613c7dec03e7f7a1ecc0c08861b8c6ca3871ac117 |
| Upgrade libsteam_api.so.old | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Upgrade before.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade after.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Upgrade usb-install.private | ad112442d221eec1642e2b797a20376bc761423fe08451528284e8ef33c80d1a |
| Upgrade version.json | f3e3558177244620bfcaa3ea329cb74730e3b3cd11270a25c25c82ed2f8b8de4 |
| Upgrade after-startup.json | fd1f4837716748cf89475ddd62bc575d4722c55ad5badb55e08b2ab4f1c1e142 |
| USB CLI | 0b841d42da8d98141efcb0a63f0abab90c86b36e7b90011b1b68eee2c2d1c234 |
| iPhone Control | 614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196 |
| Prewarm snapshot.py | 8333ad13c1826ea3aebbb226d5a56b38d26317f9be2c48c77d748235dc9423f1 |
| Prewarm capture-we1m_xpx/owner.private | 8737809ccf835f497885512a58be5d422fd97abc6124c3cc70d1b60309673259 |
| Prewarm inspect.py | 3fac954f2119c9c047181304f5ac830615f15807e61632abb9522ec36a78a03b |
| Prewarm receipt-nv234dsa/now-startup.json | fd1f4837716748cf89475ddd62bc575d4722c55ad5badb55e08b2ab4f1c1e142 |
| Prewarm activate.py | 8d6ca9030e65474ea751fb461e2af5e23b49395aeb315eb44173ab225306c537 |
| Prewarm activation-dzmrl6vh/launch.private | c9c6deb3322cd6a9797cf1b4ad318e878b0c5127fce5049c06852c8b5bbf036b |
| Prewarm activation-dzmrl6vh/owners.private | 8737809ccf835f497885512a58be5d422fd97abc6124c3cc70d1b60309673259 |
| Prewarm activation-dzmrl6vh/first-startup.json | ea9589bdc7e25a77dfe551094158c0118df886f8d601b4cc3901bb403c146723 |
| Prewarm activation-dzmrl6vh/first-health.json | aa620774d23ebf1d54723eb8509bf70e0915dccd8d03bf841d8ff30146c58fb0 |
| Prewarm receipt-g62viooo/kernel.private | 534a574aaf4f78550659f5f608d714231f39239b8c5b4e887131884b48a6853f |
| Prewarm receipt-g62viooo/now-health.json | 2e7f3ea50e1ae2112c824fa6dc0ddf8b3df408ca81d3760021b50a30f246d949 |
| Prewarm receipt-g62viooo/before.jpg | eddb6bfa67c7f2bcda4b60887001cf2c26bf15bbd0df5e675e123a877ac4fc8d |
| Prewarm boot196.py | ffccb76fa8bdad7ad8d8e5f3674a4314695ce0d0fe747c88246adf1a924a37ed |
| Prewarm cold.py | 66f36f00b63144c43709d833dff251bfccdddfb03e96cbc9aaba075c6a859002 |
| Cold before.jpg | deb17d9d2eccc6722685fe97d15262789f91ee88d3953dafb828fd6164b03fb6 |
| Cold second.jpg | deb17d9d2eccc6722685fe97d15262789f91ee88d3953dafb828fd6164b03fb6 |
| Cold latest-health.json | 50e4933f716fa2a4fbb079815a4b9463fd3b226e14c6357e3d0b9387748ab575 |
| Cold latest-startup.json | ea9589bdc7e25a77dfe551094158c0118df886f8d601b4cc3901bb403c146723 |
| Cold shell.private | 600b90c36ea95507abd5f85da0691a625ddb27ba7f8728ca45636e22110a4a18 |
| Cold launch.private | a251ff10df9d59216a7e55f7d3861e4b3436f212fd88605f6cf5b1f5ec8d7654 |
| Cold owners.private | f58888820c3373eb2b9851fb2ca964b4a4d6e3416435f93be0ccec96172cc0d3 |
| Cold first-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Cold first-health.json | 20707cf7791a157e68f4590be408a619189e92b370afee70069e3402852e1394 |
| Cold kernel.private | 93bb99aa16c62b9bc2ec832521bea71863199dcc8cad70f011ce455a4769bb1e |
| Readback verifylive.py | 30a4e5351424066a9d0cd9afcc1fbec7e939aad62e298d842c71c8c7536bc3b4 |
| Readback live-ki6rjz9t/manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Readback live-ki6rjz9t/current-health.json | 9ced5ed1cce93831cfde47c69685dbf5e70166ef61b5c1d67cb14522b7d0176c |
| Readback live-ki6rjz9t/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Readback live-ki6rjz9t/before.jpg | 7fc2f47390346edc49ac36a82f001eedbf095bafc16e5155604fd58e24fbee0e |
| Readback live-ki6rjz9t/ideck-madeira.current | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Readback live-ki6rjz9t/libsteam_api.so.current | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Readback live-ki6rjz9t/kernel.private | 4598d09b0d6824a6d56a94938448cc60214c51b25b4158704c07d5c25819802f |
| Selector discovery.py | d3173f1d33588ee831e84b1d3bb46c2375267688b11d62af58d31dabf237abdc |
| Selector discovery.private | 2ba0e46910d7604e10e4e2087e8cfd303a4f671e86852556aea95f02cd3683b6 |
| Selector dispatchcheck.py | 50d3a55136cbe9d820425d915528c890a99d334b9089d786bef15cb266ba000c |
| Selector dispatch-7vrf6g6k/discovery.c | d12fac2624a1e6cef388a199f1a433506520f494966f5328ec3411f838c04825 |
| Selector dispatch-itsu50qe/discovery.c | e779aa7cfeada83ba3b6cfa31c1dc887a9592c2e1fc5aeb3428e18322b20a95a |
| Selector dispatch-itsu50qe/check | 715114dcdd398c8f2f8879088a3ac64507a9357d44f1df7a9337b557ae6cb88a |
| Selector dispatch-itsu50qe/check.log | 4196e23aca42dcefb4f5fee32ad23ebc402a178d6b9a7b8bc5e69b02eade64c9 |
| Wine inputs build/ntdll-unix/virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Wine inputs app/Madeira/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Staged virtual_ios.c | de8661a3784502caed8627c08a563b6d71b6394ab8d75a2649c8dc2d9dbeec97 |
| Staged virtual.o | 382979943f16675d7b472ca0b35321e52b297545f75faa9add64a18b042ee6f8 |
| Selector sources tools/test-steam-unixlib.py | d4ba31615a7f8e67f52b9b9d3482b6d2cbf5ea78e1ca9ffe27091b5ad90e46d6 |
| Selector sources app/WineRoundSelector.inc | 191eb0e5bd36a4b4daab11f956e9f9776b23ecfffda14e79d2ff142af6f23661 |
| Selector sources app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Selector sources guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Selector sources guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| Upstream sources.json | fe82684099252151bd1be9caa92c60691ef30a8fcf741662432f7427817387c2 |
| Upstream upstream/steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Upstream upstream/unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Upstream upstream/steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Upstream upstream/unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Upstream link-t1c0a05p/first/lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Observed live-jkf45imh/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-jkf45imh/current-health.json | cf6b140e6ff23f4fd99966855d589a868ea52c8a69efab1d6ab1e17f054cc1c1 |
| Observed live-jkf45imh/before.jpg | 5715139d7c51d6c29054cb40067cd81ef985704bc87fd0117a4088c58b089a76 |
| Observed live-v8lnorfg/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-v8lnorfg/current-health.json | 1614a210a308d5c653a57b6d77d552de3f0c67d03975cc84da3106a8721e6adc |
| Observed live-v8lnorfg/before.jpg | 5715139d7c51d6c29054cb40067cd81ef985704bc87fd0117a4088c58b089a76 |
| Observed live-bipojwh_/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-bipojwh_/current-health.json | db0d7dea2534f167c306eceb07bd57808cc0eed0fc20bc937824c6fc6c5a4bed |
| Observed live-bipojwh_/before.jpg | 583b3855f808e4465ccd720c51020e168e3129949b6ed2238d94a40dd7f17a09 |
| Observed live-x46qacou/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-x46qacou/current-health.json | 3b554544b7c31062425dd72a85f9906ebf35db9d6a5406438f5b6475fb804a98 |
| Observed live-x46qacou/before.jpg | d741d7760d70a37eeafb4239e0242f76f20353a573cd42bfd2ab89595e86f273 |
| Observed live-fz_hddqz/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-fz_hddqz/current-health.json | f162809bda526580f260a3ee59a7feeb6a7306e5a9890b0c508b42b8c118ab93 |
| Observed live-fz_hddqz/before.jpg | 9d68db08944e1d81433d34ca90a93a7a427e840e86287cc2d8a796684f4244a5 |
| Navigation control.py | e2a33352fd8dc31eb499ccd70d2de6a910b9fe5d887879db3f3e628d848f3aa0 |
| Input sources match | 2d01473acbc414439c6f3a213324752e5dbf33dcdb3eacc39142222579415329 |
| Input sources ictl.py | 7ca32cdd9a7958b036710b6996cab63399e075b649bbc63f1f2401396c84d4ac |
| Input sources capture-qwi7q970/capture.py | b962935cf281f4d9337d3c8b774987f560b1f74d27386897e2030780e81caafb |
| Observed live-jq_x2th6/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-jq_x2th6/current-health.json | fd63aa985f216c844bf6e5d225faaf953146884b1295c94757c1e07cb8b4c782 |
| Observed live-jq_x2th6/before.jpg | 3c94c91ab3caf17dc5df44c15142093c3e2003a848e4bfd729670757e18ecd8d |
| Observed view-0i4wpz_j/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed view-0i4wpz_j/current-health.json | 17f73727323bcf9fdb45a3d0578771d96a6c4d742c2880dd8e6a8a88ed93a9ac |
| Observed view-0i4wpz_j/before.jpg | 8f5029b233f26b81653da017229689892a24db6d4508284bd88c21a7605c5a0c |
| Navigation view-0i4wpz_j/second.jpg | 8f5029b233f26b81653da017229689892a24db6d4508284bd88c21a7605c5a0c |
| Navigation view-0i4wpz_j/after.jpg | bab4b3aff71d312d76c44ac28eb3da16db248e8cd7d9ca2345df77b56980366c |
| Navigation view-0i4wpz_j/tap.txt | 5cb2d9b606d41e101f03368ad7fb071957f35aee564510e84f421a585aeabeb4 |
| Navigation view-0i4wpz_j/one.py | cd226e22b756eb87ce04dfe45d8a1aa74c6334649320b57e1f83799ba47bdfb3 |
| Navigation view-0i4wpz_j/result.private | b3777ad08a8258061af615e1abc0a3dd0373e7c059b17c3387e0a66eacb5c852 |
| Observed live-nys_iniy/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-nys_iniy/current-health.json | dcec9a40d7e559c85e4c2d0462be642be15b812f3a3549dc65d0ff70e8b4d6bd |
| Observed live-nys_iniy/before.jpg | f22f45d6bbcc5c5ef8815e622640963e06c35886aa6df30b3c3f4c461e43fbf4 |
| Observed live-mf0wrohe/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-mf0wrohe/current-health.json | 5f115671806877bd192867c2aa271afe90f10649b25b6edd6117ecdf08328aa2 |
| Observed live-mf0wrohe/before.jpg | 2ea03ada7c478ef19cc1d79aaee89ba1f501f4ea75f0e58071dd960859637261 |
| Observed view-yzw64ckc/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed view-yzw64ckc/current-health.json | 3185066cac91bb60341c16b0679a4e0363d255d1d9c5c0689065ea8e9d0c1443 |
| Observed view-yzw64ckc/before.jpg | b1d15b2579d51797e8dd05cd8958da5bb39073d87927f5f9aa08d352478c7c00 |
| Navigation view-yzw64ckc/second.jpg | b1d15b2579d51797e8dd05cd8958da5bb39073d87927f5f9aa08d352478c7c00 |
| Navigation view-yzw64ckc/after.jpg | ea82fef002f200233a4aa1e342801a1689b9e629c8c040d486ed4df6594f0633 |
| Navigation view-yzw64ckc/tap.txt | 53a22512b14f4afe499f525a2832c6232c6554837033dc1fc4fc3de5c3735fab |
| Navigation view-yzw64ckc/one.py | 5be35bc92102a2a3cf03b034863eafee75afc4dc92d3c98c4d561aec6e5a7cf7 |
| Navigation view-yzw64ckc/result.private | c0613fd6b15a6d680cd058532838b4b00d258543647c29834772e528ae9d5d95 |
| Observed live-2vnlwp8v/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-2vnlwp8v/current-health.json | 83186cadcad5652f3e39abd9d6baa63e3e66477317458cc36801d832e98e3281 |
| Observed live-2vnlwp8v/before.jpg | ee47ff23b64a28a594dd9dd7aaf644be9d89a35f6686b6de919da252a7354428 |
| Observed view-t579d175/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed view-t579d175/current-health.json | 51ea75c9d43b0571338369a02eb8482ee4274c8c5881fec1757658cad1f4436c |
| Observed view-t579d175/before.jpg | ee47ff23b64a28a594dd9dd7aaf644be9d89a35f6686b6de919da252a7354428 |
| Navigation view-t579d175/second.jpg | ee47ff23b64a28a594dd9dd7aaf644be9d89a35f6686b6de919da252a7354428 |
| Navigation view-t579d175/after.jpg | 30044c41fe33ea9d8eb17d38f4aebc6589e456563f3ccf6ebbb6858235fefcdc |
| Navigation view-t579d175/tap.txt | 4c5a54fc54f901fe7d10235b86baa74042f69c95a8edbab2692f11104c4fa9d3 |
| Navigation view-t579d175/one.py | 19e9556f0b06bb2ca58a1d304ed94b769e815e20880c824206620d25f6d36bed |
| Navigation view-t579d175/result.private | 732e4ded3b3751b58be99b711691964aaa2fa62ab43d25541db374404bd4029a |
| Observed live-7ja_q93k/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-7ja_q93k/current-health.json | eed14979f162395862fb512d7ec391d31c53c2ee6903f22c3f6d407a19790c6b |
| Observed live-7ja_q93k/before.jpg | 30044c41fe33ea9d8eb17d38f4aebc6589e456563f3ccf6ebbb6858235fefcdc |
| Observed view-91c553yy/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed view-91c553yy/current-health.json | 818a31c58fccf1c75a8ad82188468bc6edf0df5b42e3dd95dd88a498ae24c5df |
| Observed view-91c553yy/before.jpg | 30044c41fe33ea9d8eb17d38f4aebc6589e456563f3ccf6ebbb6858235fefcdc |
| Navigation view-91c553yy/second.jpg | 30044c41fe33ea9d8eb17d38f4aebc6589e456563f3ccf6ebbb6858235fefcdc |
| Navigation view-91c553yy/after.jpg | b64eeb542c63f75d869e9879a7db866e9e55c1bf04acf13887167d7df62b6133 |
| Navigation view-91c553yy/tap.txt | 74205634f5787407b8c12570d56f31b6cab0d143d2c8fdbeed7f7a0f485e3276 |
| Navigation view-91c553yy/one.py | 51f31c9ea8cc8a0562cc3d9cf7a099e4e34f6737c161c845f56d1065bbd4aec2 |
| Navigation view-91c553yy/result.private | cd0e5dd356caa73b8b763540e243e8dc31a753b70d638a0cb5aec9cf08c72568 |
| Observed live-srkul_e_/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Observed live-srkul_e_/current-health.json | 00e6e8bb4f88694c3bc222856413a2f9f586f5822ff28e508901cc015700e3b6 |
| Observed live-srkul_e_/before.jpg | b6a4a0a7e10ee9eb4cc62fe7b8936be54180298ca9f9dc23263021c8c412573b |

#### Build 197 private Windows entry sites and the retained Linux owner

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

| Evidence | SHA-256 |
| --- | --- |
| guest/WindowsPlayEntry.inc | 095cd939bcc8958c07ad34f831589145e1dc6d84bc9dea87489fecd253ba8217 |
| guest/windows-play-rounds.c | a0b01e26973ee3ae52d84b445cf2b1a81fb2f6b78fe15b5497bacf1702d4ae3b |
| tests/entry-host.h | bb51fb5f84d3112db3561dd0b57b2b2d027044083f4bab250e551ddc933629b6 |
| tests/entry-file.h | eed207bab6791c373e6745b5f2476ca7db3f1fbf1ea2472c6fe91908c0b59293 |
| tests/factory-wire-control.c | 9b97596d18115c9291b3fc4892fdf39d33531e46bca056e1997b810853a5c355 |
| tools/pe_entry.py | d3944ded690562c3b57ea447095ed3db71cacf3f734cd158581f7ebf46068911 |
| tools/test-factory-wire.py | 09248bc15f72aeba2b726e14d46aa4412667022b0696997b784a202a9c49c0e0 |
| Private PE stage.py | 81fae2a9c4fd13322cd2226ea10cb63dd7eab2f98167a3c35c7d4a3a14ceb875 |
| Private PE cross.py | 22f3e80c3909499b616c50a015a0a6af29b58eac4829b782f4225f0377dff5f4 |
| Private PE joined.py | ca0e251d4fe8391165ce06bfc8bee4271b886a71f346b3cc67c289f581ae6884 |
| Private PE entry.patch | cb358c4071aa5281a4f4291418f02b13d1e5cd6340f254c9b977ba5e2b9809f8 |
| Private PE selected/PrivateEntry.inc | 92f389219b272e4ce1c9c7cc1d51e98a3370353551731f9d81699de273bc56bf |
| Private PE selected/lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Private PE joined-xgi5iau4/entry/results.json | 11134e74d7add45bf38920972d3dcbaf437072de8960a7de6c0b1c3fca905c4d |
| Private PE joined-xgi5iau4/baseline/results.json | e9be643a5f6ad0b6d920624713ad3646571e16b403cfc3c523866ce1c660cfe1 |
| Private PE joined-xgi5iau4/entry.log | 4a6ac79a3d067da80ea027370cc5e71bd7b272643be083808463bf9dd0fe9fdb |
| Private PE joined-xgi5iau4/baseline.log | ff855e7458cb0387f0388841af8b45802ed031acd2209700b48f1e2197dc781d |
| Private PE joined-xgi5iau4/entry/probe | 6cc7e37202c74179c6f10047c4a820380e064bda79225fadd4bf2665e009268a |
| Private PE imports.py | e86110fd51abf8756746b44df33e63aa7706d80c833825da30ebad6d12904f11 |
| Private PE pe-refs.json | a81245c345e89ac8daa17eab2a5f10bb84b61ed507a9ced512122b82d6329f44 |
| Pinned steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Pinned unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Pinned winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| Pinned steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Pinned unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Pinned LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Guest baseline source-zyiwqll9/methods/Client017Fixtures.h | 2f820f16408486aeda37163f93f0fc2640620dd3fd07f7dc8770a780710d1c1f |
| Guest baseline PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| Guest baseline Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Guest baseline source-zyiwqll9/wire/results.json | e9be643a5f6ad0b6d920624713ad3646571e16b403cfc3c523866ce1c660cfe1 |
| Baseline readback live-djkuhoxx/current-health.json | 43e7d68400699dec223a74b0b3ecc87653425850238a937d13dcb074d2cf7d29 |
| Baseline readback live-djkuhoxx/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Baseline readback live-djkuhoxx/before.jpg | 07c83d93f9b16ad386a89e6ce686a85446bc536aaf1a08d904d6ef6407746d08 |
| Cross cross-2u365dlr/candidate/ideck-lab-rounds.exe | 05323f10297196eadde4c08c3e5d8bf66b21d2ce65b20a6682820e9a3515c4fe |
| Cross cross-lfknvsnv/candidate/ideck-lab-rounds.exe | 2caa35d3076c4f98ddb6f17bcdc2dbb6140232bfbdb99207fc1abaad1d27cfc3 |
| Cross cross-hfvezcat/candidate/ideck-lab-rounds.exe | f8964adf4a5c1f44e347c49d5265f388bd2cec9e95dde0239f22d18361c91ecc |
| Final PE control/ideck-lab-rounds.exe | 321a58c094419ff150bc8c9061b05dd58180ee808e43f650cc3a840b03256ad6 |
| Final PE candidate/ideck-lab-rounds.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| Final PE repeat/ideck-lab-rounds.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| Lab inputs build.py | 3cd41e2c5f876b7c77bc1167c374afdc875190cd9fb843ec0009acf8fa2397f3 |
| Lab inputs sign.py | 3d87539358ce56fd45deb7c4ec3cdf976262e2c24f8ced8fac5c1e926f048ff8 |
| Lab inputs preflight.py | 181a03ae2b54f3eed8594679f932ffa58f8f66adf10d583f62d958b71a7e0231 |
| Lab inputs WineInitialJoin.c | d08202f1fef793502d47064d1197ebe5abd4141e830be20f17e203d1c95c33db |
| Lab inputs WinePlayTable.inc | 7bf102f9f63e926c2e8e5137753bdf60cf45061a5207a2e581f3bfcda70e370f |
| Lab inputs ToolInstall.o | 7c303e2a3f4bd657eaca9d7f47f68a463b0a6c43b0a29eefa6a46a350075fe70 |
| Lab inputs LabBridge.o | 273ed3ba14c558a7a0ac1f0d52abbbcf279c628682d36794ae93a70267cac099 |
| Lab inputs GameFilePolicy.o | a6b90f39b826d1b38a07bd630dd36074007b5b00d6c944d692461e45af8ef8ca |
| Lab inputs GameFiles.o | 39ed5825c8472dc181d89cdc60dcc441214ce8b3d78f65677b26466eaa44c661 |
| Lab inputs SharedSteamLibrary.o | c8ea02413a8c0faaebada210ef0fb1eb10eb831056d2327eb137a858ae9d0564 |
| Lab inputs linked.py | e60380428af928aba6481982125a6b66f6da5fe7ddf1091379c11120ae2142b8 |
| Lab inputs tables.json | 4a4d3f7237a6292e0872516fabe9bd809e95313881e9d8712a0549bb001295e1 |
| Lab inputs guest/PlayPipe.inc | 297cb5435a0b0f8c905f3b63549ba502c9d0bd23951d6f95f69c015703f0934c |
| Lab inputs guest/PlayFactoryWire.inc | 8e57884cfc9387fc59a0d408693c43edf2c4ed5314e3be80064e5642edb83a81 |
| Lab inputs guest/PlayPaired.cpp | c78d8eb473f44490ee7bb28dd8f3216f7bbde9ff520a1ff712ab13ebbf2be256 |
| Lab inputs guest/WindowsWineDispatch.inc | 90847f10426b3eddb8175a05471c610bbe85af13d356480c052e61f19b7e3828 |
| Package source/app/Madeira/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Package preparation.json | 25a04ed620de627ee3842b1a1e503060f8fca44183d65e2da9b5a6de570790d5 |
| Package prepare-evidence.json | c0f7b1ddd4a52f465af137f2602758e72d52b939ff87c153627783d121e14231 |
| Package libideck_linux_frontend.a | c678ed5f235dc9109efdeb12e2d5e72ebd9673dc9a3b6ab352ee563bad0715a0 |
| Package package-validation.json | 3e6dcbb5a842e87d32b1066d052ec8fc02a7dd040b4c01b16d9d62ae79f615b0 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package signed-owned-control/receipt.json | 1d91aa4b623a52f51b1e0a59d0077046e466311964a86a326c1f4cd276158390 |
| Signed Madeira | a343877232c4e53b4cf881e50ccd1df0fb50417774dc4c46cbc7ed27e6f79174 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 85364a992104b36be30539ad3b0b33ab6c3c3f3dcb02d958d7d43b8ff5d51acd |
| Signed LabCompatibility/ideck-madeira | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed arm64ec-windows/kernel32.dll | 91ff5ec8cf5b72ef081f93ee7f16069be15101c9f39b6c3d65b5445e10f5c69b |
| Signed arm64ec-windows/ws2_32.dll | 0d92b310a2c9726fc56aedc506c049ab43280bd7ec3e2a44dc8b023707858590 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Compiler | c9b86311ade81d53235c93fafabdf98328d094de344ea9a9038e0dab6695ee9f |
| Reader | e7991d37d5188a4952ceb7947b81c32acc598a50512ddc72c5369720edbaba2d |
| Air live-85iigu0w/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Air live-85iigu0w/current-health.json | ce9cadce2c641680a623aa55f33da44786dfda81957ed4a9ba55355415ea9a44 |
| Air live-85iigu0w/before.jpg | 9cc4495dbbe24089e398c5bfdcd3803098f386c7c8a7377410482d1553b275a7 |
| Air review-bajwnqtk/current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Air review-bajwnqtk/current-health.json | d4b2b454857b61530b1945f3321c96055760794c78b8435dcac86fc08f709ae8 |
| Air review-bajwnqtk/before.jpg | 23166158d534f49e68a77fb7b397d6c49fed6777df0e6319d02f94c99048b30d |
| Air review-bajwnqtk/manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Air review-bajwnqtk/owner.private | f58888820c3373eb2b9851fb2ca964b4a4d6e3416435f93be0ccec96172cc0d3 |

#### Retained Air USB listener and the private Wine client table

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

| Evidence | SHA-256 |
| --- | --- |
| app/AirPlayQuery.h | 410bec66facc33b8709b95c398005b28328d7cd6be7b629c3f1ac464804e1817 |
| app/AirPlayQuery.inc | 45c2740af62613c3d54e82135a0b569fed4d411817a2564002a28f71acbb08f0 |
| app/WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| app/AirClientService.inc | ece9a5c04bfa0dd7daa872685cbf24557d3d71caa08d9fec72d89249d0b2b8cc |
| app/WineClientUnix.inc | 32b7d34326949da89fc2a79c724e09461fec71fc4cadf8d9b551a1b17d36342f |
| app/WineClientSelector.inc | 51b68e9b1b61578ea24d8d638cd562b57146635bccea6010c4d6c9fa4e527e77 |
| app/WineClientRegion.inc | 28c06fccc6f917bca762ed297b2e881b1da973fcfda4ddfa08472069aaefb055 |
| tools/client_unix.py | 6ca0435841873fa13f66613dd0bffae94227ae12b149259a35b542730563c5b5 |
| tools/test-client-unix.py | 2018c326725956d5aef93a52be0db6fd4660cd98f6e8605a56788216052b3272 |
| tests/client-unix-control.inc | 6325dff9919385e9e26024e764257390caec72027fd0b65880875980086ffab6 |
| tools/relay_tasks.py | af2089b3a824a9852a6a147030973daaf069a7065419c98ff328b515d5964cf4 |
| tools/test-relay-tasks.py | d7579b7f6b1ca9068be917402d72b4af1e5dfd8ff43c6f9bade2c58b93111039 |
| USB iphone-control | 614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196 |
| USB crates_ictl-daemon_src_supervise.rs | 5ec0fed178054fc445ea04741ac9e47034f690e8f85297b8bedc70c30fe1f54a |
| USB scoped-trial.py | 33d07a42ec25114343db28d2e74f3dc5102d62546ef53b31b3a45e2b8de88d15 |
| Control control.py | e2a33352fd8dc31eb499ccd70d2de6a910b9fe5d887879db3f3e628d848f3aa0 |
| Control wake196.py | 2e065dfee9a9b4bcc4e60a3a4834955dae51eb483f039b24014b952315e13482 |
| Control listen196.py | 201c9ca0296d5620935ca89da593f568ad6f564e9d50c4349d08547ba6f27487 |
| Control retain.py | c829959f5f34728ad9a3bc4ac9ad295bc499dd079ef67282c4e07843c3fc46f1 |
| Control listenretained.py | af0cda1a9a5045404d02e61ff312cd5313b31918e62babd6228b0b84d2643205 |
| Control wakeretained.py | 36bca8647081424fd5beb8755288fdc2120be309315d0cbf0732b2ddc3115965 |
| Control readretained.py | 21870bb0ef3b184ea67904071bc5318520ffb6284423131b78731349441d98dd |
| Control wakefar.py | 79521d6194eb895911ce56eaa887cf723e9579f01e73a6a7a86eb6631bbcd0c9 |
| Control display196.py | b06da0b00195ca33bd89f3b2ed5cbdd64d8ee85bbdeac769152363bba3f3cf07 |
| Control back196.py | d4c7059ee0c244a19f4500099756e0a9e472db808b964cb0782c3479818d3d0b |
| Baseline current-health.json | f2f3d5fb34dea572b2cf76a4fb502277fb798347d8c406e8b89bdeaa6c31dede |
| Baseline current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Baseline before.jpg | f210902a46deb2e407854fb6097f2cb57f4686063baef4e7b786b14b0c00492b |
| Baseline owner.private | f58888820c3373eb2b9851fb2ca964b4a4d6e3416435f93be0ccec96172cc0d3 |
| Baseline manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Readback current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Readback current-health.json | 7e8b7c0b6e8301f05a2be8e54b78161611e12d5e36762d5733966e002ff7df98 |
| Readback manifest.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Readback ideck-madeira.current | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Readback libsteam_api.so.current | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Readback kernel.private | 74c2ecb63f23a0ad2c1f06b53cd5e53bba3a72f2e3a7a6b056be6f72e4e5b87a |
| Readback before.jpg | c0e2659d78dff46fe36a007a439446096689eb007b0f3bb6d8110fa5fd160be9 |
| q5zbry28 current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| q5zbry28 current-health.json | df813f5905d3957b710c269c69462c581f8f031da4245d59d5eb531f5e5f5ad0 |
| q5zbry28 one.py | ff79fa8b39127c2577d3c38c522f4e25fbb38deec40d4fb498ac5bc27f0b8367 |
| q5zbry28 before.jpg | 31abdefe05b28b9a5c35906a92c9bca899fad618497a824f277a76d063f5ebc2 |
| q5zbry28 after.jpg | 31abdefe05b28b9a5c35906a92c9bca899fad618497a824f277a76d063f5ebc2 |
| q5zbry28 daemon.private.log | 06aefa4d92a6ac9029a61ff564734724917d8e78d34aedf00cdee333793e9a91 |
| q5zbry28 result.private | 4a45beb53d855dcee5efd6545c72a32931ae140e2e69cfdd941f1b4017ea4aab |
| q5zbry28 tap.txt | cdbe54a263b2aaea2148ae3a50cf6b6143c56f08bea77f5ece26c90fc5759905 |
| q5zbry28 second.jpg | 31abdefe05b28b9a5c35906a92c9bca899fad618497a824f277a76d063f5ebc2 |
| 8mhutje7 current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| 8mhutje7 current-health.json | 3abd3f3ddff149a6a946484521c8b344a3ee6c445329c04e8a460472d5267710 |
| 8mhutje7 one.py | 437b23c8a72cb59c3d37485907f6e0661bcabb780b8a1118004c45703811c774 |
| 8mhutje7 before.jpg | dc2f27f2275e014017c6b0b89e2438c66bfbdf9eb207060a8e770619a7b2583b |
| 8mhutje7 after.jpg | dc2f27f2275e014017c6b0b89e2438c66bfbdf9eb207060a8e770619a7b2583b |
| 8mhutje7 daemon.private.log | 1157b305e71425116df0c55f1fa53986d33142219ccb3289b346bb05ae514b41 |
| 8mhutje7 result.private | d27d208e950a56dde8428602d90c6c39314faf742912a3a8fab65780d8d44a67 |
| 8mhutje7 tap.txt | 4c5a54fc54f901fe7d10235b86baa74042f69c95a8edbab2692f11104c4fa9d3 |
| 8mhutje7 second.jpg | dc2f27f2275e014017c6b0b89e2438c66bfbdf9eb207060a8e770619a7b2583b |
| 32uiprsm current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| 32uiprsm current-health.json | 638daa015079a92aac38bcc124a748ed42a0e31726779f29ae170837bf993be7 |
| 32uiprsm one.py | 931b697012892795c59bad58b67353ffc2b000462dacfc19b2e6af25018bafb3 |
| 32uiprsm before.jpg | fc4ef3f70a3e12fb74e9a2d4fcecab04b294779e281644e6e817cf3814218b82 |
| 32uiprsm after.jpg | fc4ef3f70a3e12fb74e9a2d4fcecab04b294779e281644e6e817cf3814218b82 |
| 32uiprsm daemon.private.log | a471b9546c2f9caa696a5a7d3f7dff0aa4ee96152db1507826778402563ad389 |
| 32uiprsm result.private | 2d67435e0920d825f780a96e0d48f5fa585e20d2a44602bce6aeb017cba49098 |
| 4jnz5ya8 current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| 4jnz5ya8 current-health.json | 610e081a71fdb2189dbca31790363eea221d409eff0d20cd32b77d011de79803 |
| 4jnz5ya8 one.py | 8b5e47645e87c5060e461a2a7e8ae3a9a813380e6f5df63e3c32b70f75530bdf |
| 4jnz5ya8 before.jpg | fc4ef3f70a3e12fb74e9a2d4fcecab04b294779e281644e6e817cf3814218b82 |
| 4jnz5ya8 after.jpg | fc4ef3f70a3e12fb74e9a2d4fcecab04b294779e281644e6e817cf3814218b82 |
| 4jnz5ya8 daemon.private.log | 6a9222e42563d0d38f3ca2268d4a247b40f08ff2c468913c00c77ac67a279115 |
| 4jnz5ya8 result.private | baff892f668594ccbc6d713c8be9596457f187e33eb87b63b51b781d0b87326f |
| ar_hwr4o current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| ar_hwr4o current-health.json | fdded3659c6157ec121e882b41833196cce4f7646c76494dc9abc252202e12d9 |
| ar_hwr4o one.py | 48ccbf1d509560e86eb604377d64044be9ff62c42d976beeda9a9115f0665eaa |
| ar_hwr4o before.jpg | 9d449ebb95cd8c1eb3d521ded03781ec326be9e20b4ac48850f5016322d7c1d7 |
| ar_hwr4o after.jpg | 26b8dd87b8f8a2365b3f658ee7edca45bff4b96e8f7d1300ba7a439898c7e7c1 |
| ar_hwr4o daemon.private.log | 37c9fb3c198e9a17b404270bf96f44b737a20162a11c529b3fdebc0681d2c97a |
| ar_hwr4o result.private | 3061e3c2a272c0297e0f29993a7c7d185f0d7d939b55ef712c9e6aa9df6cc489 |
| ar_hwr4o tap.txt | a4bddcfe2a09edc5eca856d6d61dc48bfaa42fb14bf937f574bd3a89fe124a93 |
| ar_hwr4o second.jpg | 9d449ebb95cd8c1eb3d521ded03781ec326be9e20b4ac48850f5016322d7c1d7 |
| aqv_3cze current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| aqv_3cze current-health.json | 774df4ef7d7a5e91b8e6c82d88ffe3f67ecdcb2d3fe4afd6be6b7c6455506e87 |
| aqv_3cze one.py | b5f2935703c43a83dee0e9860d806e3cc135476875295667f18f6607078bda9d |
| aqv_3cze before.jpg | 26b8dd87b8f8a2365b3f658ee7edca45bff4b96e8f7d1300ba7a439898c7e7c1 |
| aqv_3cze after.jpg | 26b8dd87b8f8a2365b3f658ee7edca45bff4b96e8f7d1300ba7a439898c7e7c1 |
| aqv_3cze daemon.private.log | ad10cd672a5927e7dcda6eda2a00072c510fbb188eba64ec3c739067e18c0ab7 |
| aqv_3cze result.private | 3d9cd3ecd7a9ee498a3e84235e6a667013cce7b0c7ba8da7acbd32fee30cb8e7 |
| gc23o60h current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| gc23o60h current-health.json | deb5d6802112db3cde2d172746942c8c46cdf3cedb82567fc8b77599b4b895d5 |
| gc23o60h one.py | 2cb960256d578ee7450e4e7f6f79763204dfc067a9022404cd60834b2af2cad9 |
| gc23o60h before.jpg | 03a455ca9f8c3b73e05f9db14d42b03b10845d77e60aa1d5b02c539e0e7b2020 |
| gc23o60h after.jpg | 0cb0231e759b69dba9dd9e922a7a1ff77823f1b7cab957750623a08e4eae9abd |
| gc23o60h daemon.private.log | 6a9c9e575fdff91480c8ce22935b392612848d738bfd5b69459870d822487dd8 |
| gc23o60h result.private | 0a9e7b082768e01286d9e95a8305d4106fd2c78c0a519c104267a2b7c7604872 |
| gc23o60h tap.txt | 0953ba5a0b0538075d60846dbdb2e4ed0ebf26e965b0c9d8cb894d47f21ebd7a |
| gc23o60h second.jpg | 03a455ca9f8c3b73e05f9db14d42b03b10845d77e60aa1d5b02c539e0e7b2020 |
| 8zfdh1_t current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| 8zfdh1_t current-health.json | 77f34b7ec947689947332786ab7121bdb36dd653b0bdc054e0d5706e187db93d |
| 8zfdh1_t one.py | b5f2935703c43a83dee0e9860d806e3cc135476875295667f18f6607078bda9d |
| 8zfdh1_t before.jpg | 0cb0231e759b69dba9dd9e922a7a1ff77823f1b7cab957750623a08e4eae9abd |
| 8zfdh1_t after.jpg | 0cb0231e759b69dba9dd9e922a7a1ff77823f1b7cab957750623a08e4eae9abd |
| 8zfdh1_t daemon.private.log | bad65d5496383725c57ead1847052c876a46d5d40471c37ace89d927a00dc19b |
| 8zfdh1_t result.private | 0d3ed2d2457a95a8b741f1d926581e0f578d34f25849f6c9768cabd536d95bf1 |
| 8zfdh1_t webhelper.private | e41fc0c51b4aefc31b7a4cbfb9ad21982e5c49206d29f26f30ad22655d965164 |
| 8zfdh1_t steamui_system.private | f9f5e6011dc6b92855996e425bc5699f9fd5164487ece5f387d71206aa9aa7b3 |
| 8zfdh1_t cef_log.private | c19ceefb48b275e87cc16aef31432fa28f23d7cb97fcb7a35e35705d59bb0303 |
| lrh4dwet current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| lrh4dwet current-health.json | af8f45166fb9e9d5c27ab6cd2b9ff53cd6e302625e428ff81f02473f069efab5 |
| lrh4dwet one.py | b5f2935703c43a83dee0e9860d806e3cc135476875295667f18f6607078bda9d |
| lrh4dwet before.jpg | bac93eada094e3600b647493b3bc6c31571173e81291f2c106851cba6190bb6b |
| lrh4dwet after.jpg | bac93eada094e3600b647493b3bc6c31571173e81291f2c106851cba6190bb6b |
| lrh4dwet daemon.private.log | d4302df215a5e7ffcbccab408a40b66f7bb95b64ec6f33ceb6b08adc6b8a703f |
| lrh4dwet result.private | dca90b834ff52579434e7a3f720bb70dd712d21694203b13b095739cfb2f0800 |
| lrh4dwet back.private | 06d5932a913181831d0f59e3026b7fc405dac013611f137779449e48e0fba998 |
| lrh4dwet end-health.json | 409e4ab752ed1770edbbcedbb95281ced0e6f38de6a73c5be925b2ce09ca0d34 |
| Private input entry.patch | dedf469a0f817a2c2e7bbfa7e081ced3109fc9a1cbe634a04ed3dde401fece9d |
| Private input native.py | a32f24198904aa6a66c61da120566a445f5b467770de1fca07da8fbb02f9121c |
| Private input run.py | e56f32b976a8dc20f23af4203f67693a845afe3c43af2d9e47aa78f02ada39b3 |
| Private input check-yik9iyym/log | a3ea2147b4a337708d62cac25c5fcf44dc0b85dcf515a5f401338dae8226e76d |
| Private input check-i_dtjfae/log | 09ad0b73405c2778493bfca58181fce3c7579c6024695555b45995876ea76e0c |
| Private input check-8cp4e1uf/log | 4fc7516b5db4a34efe37a1a821dde26138603e6231c97e796de5b01248e08d1b |
| Private input check-m0u3q5pc/result/results.json | 6febc5f870144b129d380fa9bda9b9ac9a516c8b21f6e07eac4a166b08126ad6 |
| Control result control | 47abbdfa8bd685832798e8ce85846055a53ec6be91ba1e4a5f6d67e24e17d514 |
| Control result host.c | 9ceac4d0993582337053223410ed5625ab05811e7c69080e01dc805912fb5355 |
| Control result host.o | 4f1f1b75b1f3f6fd3d5a285041ed083a1dc16a679953d1ff8d40bf119d174e23 |
| Control result selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| Control result PrivateEntry.inc | 92f389219b272e4ce1c9c7cc1d51e98a3370353551731f9d81699de273bc56bf |
| Control result ClientEntryCalls.inc | 8a15d28d2391dd89be05f382e78aff6f3115153dd20358a4fe88f105a0921ae0 |
| Control result ClientUnixTypes.h | 087f19a088fc8846083811e05e74f3803e549be18eac3dd9c9033ebf355e164b |
| Control result lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Control result results.json | 6febc5f870144b129d380fa9bda9b9ac9a516c8b21f6e07eac4a166b08126ad6 |
| Producer tools/pe_entry.py | d3944ded690562c3b57ea447095ed3db71cacf3f734cd158581f7ebf46068911 |
| Producer tools/test-steam-unixlib.py | d4ba31615a7f8e67f52b9b9d3482b6d2cbf5ea78e1ca9ffe27091b5ad90e46d6 |
| Producer tools/paired_methods.py | 507c9e16bd5fee4a5e70f0f40a5679d15a8df2dd96c1dbe7b2d92a0507b81d33 |
| Producer tools/client017_abi.py | dea694e48c8e5bcc46217c76f2a1a501873445353c980828f87679992ace2cec |
| Producer tests/entry-host.h | bb51fb5f84d3112db3561dd0b57b2b2d027044083f4bab250e551ddc933629b6 |
| Producer tests/air-query-close.c | 2865caa3f64d88cd8171d2ccdb18e30dfd87c7f0e55b9cca3e7726a1604150e0 |
| Producer tests/factory-wire-control.c | 9b97596d18115c9291b3fc4892fdf39d33531e46bca056e1997b810853a5c355 |
| Producer tests/pipe-control.c | 7ac8e5866617972fa5917e2f0f0778fd3840b76ddbfe9b1d99d82c3f1bb54f6e |
| Producer tests/paired-control.cpp | 224b9fd62b83157aef890887382374d5ca3cccff085773ca401e5973342e3c44 |
| Producer guest/PlayPipe.inc | 297cb5435a0b0f8c905f3b63549ba502c9d0bd23951d6f95f69c015703f0934c |
| Producer guest/PlayFactoryWire.inc | 8e57884cfc9387fc59a0d408693c43edf2c4ed5314e3be80064e5642edb83a81 |
| Producer guest/PlayPaired.cpp | c78d8eb473f44490ee7bb28dd8f3216f7bbde9ff520a1ff712ab13ebbf2be256 |
| Upstream steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Upstream unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Upstream winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| Upstream winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| Upstream steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Upstream unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Upstream LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| PE first/lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| PE second/lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Methods Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Methods Client017Fixtures.h | 2f820f16408486aeda37163f93f0fc2640620dd3fd07f7dc8770a780710d1c1f |
| Methods PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| Air objects virtual_ios.c | 022f1b5026d080a308f4dd1d4a83840b546f4d3f34d5854ed9818a2b28518c0a |
| Air objects virtual.o | 4bc976da76c28e4764ea38cad01ae05df504e43aa3d28e1d4fb79ec021785c47 |
| Air objects LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Air objects LabBridge.o | 9f9e2c8faa59c6e0fc60e054352e577a9d3296ae88009bf7924c2aa31d361f26 |
| Air objects WineInitialJoin.c | d08202f1fef793502d47064d1197ebe5abd4141e830be20f17e203d1c95c33db |
| Air objects join.o | c83608bb2533cac34d817078f1cf45d87ef186f140b1cca967a931508d8f9d0e |
| Wine virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Reference preparation.json | 25a04ed620de627ee3842b1a1e503060f8fca44183d65e2da9b5a6de570790d5 |
| Reference signed-owned-control/receipt.json | 1d91aa4b623a52f51b1e0a59d0077046e466311964a86a326c1f4cd276158390 |
| Reference signed-owned-control/Madeira.app/owned-title-path.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |

#### Build 198 pinned Wine mapping and Windows factory caller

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

| Evidence | SHA-256 |
| --- | --- |
| app/WineClientMap.inc | e37b613461a0a911c8491847196fdd112cabe8cb7dfb0ca2f7f5acafdd7a82dd |
| app/WineClientUnix.inc | 6c1acd670bfbb540a97f49926911a9806d7fc9b0d9d04908a352569754aebf43 |
| tools/client_loader.py | 336eeb7789ad4f887fa5030fc57df5f9961d2d22af55d61bef856ae8676f2eb0 |
| tools/client_unix.py | 18f7e68bce881fb19e77068eb5241dc378e2bc46ce5e932e010529c25bd6be6c |
| tools/test-client-unix.py | 0aac72e1091aa4301ba71c82a8ba223095ac41375fcec45643cce14e1437451d |
| tools/check-client-package.py | 6e4e86651fa6269e587929700c320bc2954500eeffe0631be347d8dcd6a84e8d |
| tests/client-unix-control.inc | 994a1d1170b155fc2027eb87f819669ed85796751e0a71b0a56e2bb73ef3ae13 |
| tests/LabWineClient.swift | 9149343ff83f10cfb7d48b5f77cdbb10a820c68b5fab23049daab5d9611d0b10 |
| guest/WindowsWineDispatch.inc | 94c261c930cc046960dc65d969007d88f82d4f2c017dab820d6edb8c745d1061 |
| guest/windows-client-probe.c | e37535ec54b1beacd08da1f5b2a1f566b4ee5c611e867ce3b42891f97aed0bd2 |
| guest/WindowsClientView.inc | e653058ca4b66b00981e1f40cfdf74c714fd82f674f352091446400d7356b5b8 |
| Input entry.patch | 2c19b2a2c4d8af0067c3cfbcf2dc58e658be0bd85610bb48027862e646329c71 |
| Input native.py | 2c63f446c747471beb9bee1d34eb54c8d0ba8a908f73be24314204b9209bb922 |
| Input run.py | e56f32b976a8dc20f23af4203f67693a845afe3c43af2d9e47aa78f02ada39b3 |
| Input history.json | 4b09ad3051110083f30d210d9f5111ea496b3784691381e36035eba6c056c661 |
| Input linkage.py | e171092751fddd4aca2d470918fd85811bf4d6afce7fe1eb680a1d438d7e5d5c |
| Input stage.py | 81fae2a9c4fd13322cd2226ea10cb63dd7eab2f98167a3c35c7d4a3a14ceb875 |
| Input owner.py | 94bbb23a46caa884e536aceb0d371804643bfacd966dd2b06a0cf9b0401414bd |
| Input cross.py | 17a9b6763c990dd0017d91b72616186aa3f8e57bf957fda4eeaab4099a4e51ac |
| Input unsigned-map.json | 413ecffaf5a178d7860b06b7ef13ce63b7ce66d55802d30399bfe1cc728e4697 |
| Input signed-map.json | f666e4c408e6fc7b452ab2c1b02824f8e37846a3ae0d758252c652c38760dfbe |
| Host ClientUnixTypes.h | 087f19a088fc8846083811e05e74f3803e549be18eac3dd9c9033ebf355e164b |
| Host ClientEntryCalls.inc | 8a15d28d2391dd89be05f382e78aff6f3115153dd20358a4fe88f105a0921ae0 |
| Host lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Host selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| Host host.c | 9ceac4d0993582337053223410ed5625ab05811e7c69080e01dc805912fb5355 |
| Host host.o | f6bb9b0161cf3b8c5fd79313856b2687f1b2bd74ccf62ceb843585016145906d |
| Host control | 210ce0e08caa41c00a751c86d50ff6ac1812f047d78c2db0526f852acf7756b7 |
| Host results.json | f9126120818c7aaa778497f4ea1e5c9b6e6de13bec24958ab89352cde1b6b396 |
| First control results.json | 4a254da27d07d9b6c93d2f4489e194e999311dc2adb27b67efb818b1685e23e5 |
| Native virtual_ios.c | c7fa34e5b676bcf3bf44a01e6b1b3476858c5ef94d79be0c27169e5207024284 |
| Native virtual.o | 0a5898ed313c9c685fe9c83a2a1ec6a32c91fa573b5c5abed46ed69d583daa02 |
| Native LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native LabBridge.o | a3b03c6cb1573fcb91239064899fd0e48428903e068ac68b18963c38d36cbf3f |
| Native WineInitialJoin.c | d08202f1fef793502d47064d1197ebe5abd4141e830be20f17e203d1c95c33db |
| Native join.o | 48ad4d282e882786980d66b8a1d3a9972b100bcccb37d0c84949d0de9d93449f |
| Wine loader virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Reference server/mapping.c | 230190f38359af4fbca7c5ca5b75c85716c8737b88ffe13e0b48271d8bfc7f93 |
| Reference include/ntstatus.h | 0d121ee627e62ce0ea7cad7ef63264c406340b5f7a8e6cf2788143f069d68541 |
| PE steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| PE winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| PE winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| PE unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| PE unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| PE LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| PE input sources.json | fe82684099252151bd1be9caa92c60691ef30a8fcf741662432f7427817387c2 |
| PE input link-t1c0a05p/first/lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| PE input link-t1c0a05p/second/lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| x64 control/ideck-lab-rounds.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| x64 candidate/ideck-lab-rounds.exe | ffebd7df322bc7ed13e024815f3160876cc5e13d41d63c2dd0d37a8a42ef618e |
| x64 repeat/ideck-lab-rounds.exe | ffebd7df322bc7ed13e024815f3160876cc5e13d41d63c2dd0d37a8a42ef618e |
| Input LabTitleClient.swift | 247471fa6d2b33816599eb2e2907b11f5c8968d88189b88f451c44ecaacf681d |
| Input owned-title-path.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| Input native/libntdll_unix.a | a7e1261c75f01b0602b171ebe1e14c59ad428868b5ceb915a727d00db33f29b9 |
| Stage build.py | eb179cf17879a594699d5e4e9dedbd8eedbac33e36b6e5dee0c0ce790a832e64 |
| Stage sign.py | 81b724bb42a78bfe9dc658b2e8ab463b5c503dadd3a1e9e56db644b8158c0376 |
| Stage preflight.py | 578ba5d80f6382eaa2d2ba84d3e4cf1f12606507a73a94305ce7ceb048451e60 |
| Stage WineInitialJoin.c | 141df59dba149200ce346f4b8e0840ab38ba3245dee33e3074dd12c32157f3ab |
| Stage WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| Stage native/libntdll_unix.a | 9ecf146bbbbfb323521a019ea02c52dbf471811c03998ff0e5c1578970926db6 |
| Stage LabBridge.o | a3b03c6cb1573fcb91239064899fd0e48428903e068ac68b18963c38d36cbf3f |
| Stage ToolInstall.o | 7c303e2a3f4bd657eaca9d7f47f68a463b0a6c43b0a29eefa6a46a350075fe70 |
| Stage GameFilePolicy.o | a6b90f39b826d1b38a07bd630dd36074007b5b00d6c944d692461e45af8ef8ca |
| Stage GameFiles.o | 39ed5825c8472dc181d89cdc60dcc441214ce8b3d78f65677b26466eaa44c661 |
| Stage ideck-madeira | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Stage LabTitleClient.swift | 9149343ff83f10cfb7d48b5f77cdbb10a820c68b5fab23049daab5d9611d0b10 |
| Stage LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Stage TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Checks admit-198.py | 97e26509c55d043a634ecc2d8b1d9c5ffab6db95286645c7905992c2d0d4220f |
| Checks verify-signed-198.py | 3615f5045f0ce157af6bd5e3d78a3f476266bdb89775fd4404fb106ec6b1fc97 |
| Checks sign-198.py | ea8884642a24b33e54cc1487bded6f91b40e528b7ffecbae5cf87533bcdec5b5 |
| Checks revision154/check-ntdll-rebuild.py | 44db5895722d3be44c59966e9cfbf4972a0aafed62a05a29f4a394af3ba1611f |
| Baseline tools/test-steam-unixlib.py | d4ba31615a7f8e67f52b9b9d3482b6d2cbf5ea78e1ca9ffe27091b5ad90e46d6 |
| Baseline tools/pe_entry.py | d3944ded690562c3b57ea447095ed3db71cacf3f734cd158581f7ebf46068911 |
| Baseline tools/paired_methods.py | 507c9e16bd5fee4a5e70f0f40a5679d15a8df2dd96c1dbe7b2d92a0507b81d33 |
| Baseline app/WineClientRegion.inc | 28c06fccc6f917bca762ed297b2e881b1da973fcfda4ddfa08472069aaefb055 |
| Baseline app/WineClientSelector.inc | 51b68e9b1b61578ea24d8d638cd562b57146635bccea6010c4d6c9fa4e527e77 |
| Baseline app/AirClientService.inc | ece9a5c04bfa0dd7daa872685cbf24557d3d71caa08d9fec72d89249d0b2b8cc |
| Baseline guest/PlayPipe.h | d1f0d200f7c6936585717bca47656cd2650f0e97f27bafa10423245acf8d1283 |
| Baseline guest/PlayFactoryWire.inc | 8e57884cfc9387fc59a0d408693c43edf2c4ed5314e3be80064e5642edb83a81 |
| Baseline guest/PlayPaired.cpp | c78d8eb473f44490ee7bb28dd8f3216f7bbde9ff520a1ff712ab13ebbf2be256 |
| Package preparation.json | b518717a36499663219bd3bd3f94a7a6893e03142b1640680d9976d763aa1024 |
| Package prepare-evidence.json | a9a38035ede7118991f9995995e890bdb721a2e777ad513d0dae3694b2696381 |
| Package libideck_linux_frontend.a | 99f7ace5b6e065b977b0e17ee3676f4233cd8d2c0d245a461a7705a976d5a267 |
| Package package-validation.json | 2e02a3aff665ef5bd42cd6d4afda180fd3f42fa9f0d012ff3d45f62f991480e5 |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package signed-owned-control/receipt.json | 179095d5d833b601a77f7004ccc642e27c3ba9b1a5d68f21dfc086b5408881aa |
| Signed Madeira | e15b046588dd065a4fd6810eab7d27afe09d64110e830cc9de142d520a406ed7 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 41d9b3f2671a0c2d1a3590a23f378b1ec912b378ae8401670b39e656230d97d1 |
| Signed LabCompatibility/ideck-madeira | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | ffebd7df322bc7ed13e024815f3160876cc5e13d41d63c2dd0d37a8a42ef618e |
| Signed lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Signed lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Control refresh196.py | c64dd1fe02ddddcc910c98ae4f8d16587b3e283ee6ccedb16426533ef51375b1 |
| Control readretained.py | 21870bb0ef3b184ea67904071bc5318520ffb6284423131b78731349441d98dd |
| Control idle198.py | 99d5ea3f8e970fd80f43ae2459e53ea5f5048df1b88cfde20043947ad688da04 |
| Control upgrade198.py | 8d63c9a785cef91f67cb812734433acbb124768a8443f8d6682f52ab62b48716 |
| Control boot198.py | 5eb19c18b0b5fb75cb324482b671559d9b4d8b8aa13c506aad3c1d4eb796b74c |
| Control inspect198.py | 60cf672a3e3aab7c33c63fa99b0825d708306b7b41e6155736465232454279f0 |
| Control activate198.py | 4bba86c3963f2a14f1e5b2f74355c1125c48f8eb506bb7a997e28dad81d696c4 |
| Control readempty198.py | e2352bcb9ce60bf0dda87cb5b48960da0533b23b1d9cdd86ce815ef4ca792f9a |
| Control cold198.py | e90120dbc95bcac5fd9073766bda47905c8a1b8af6fe276c4639ed9527943170 |
| Control screen198.py | 00a1dae03d019b787c05a7c7077b8361835aa5c5bd54781905819666a95d03fd |
| Control retain.py | c829959f5f34728ad9a3bc4ac9ad295bc499dd079ef67282c4e07843c3fc46f1 |
| Controller iphone-control | 614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196 |
| Recheck current-health.json | b74ec87517491aa19f8da97591492380b41e18e2d4c123f80d41d865e8c7a1e2 |
| Recheck owner.private | f58888820c3373eb2b9851fb2ca964b4a4d6e3416435f93be0ccec96172cc0d3 |
| Recheck before.jpg | 5b26d40b7761ca25235743d408483199d4dbb95a0430ae812767c3342f1a4b2a |
| Display current-health.json | e257a66b769ed8bd758bc766b7f8d4e60c790dd8c65534187f3c484d058851ec |
| Display end-health.json | 12813f01d2cc51e826891decae516987528c814d9640ec7dd0193babe562e26a |
| Display before.jpg | f2ee298bc24953b98d7e69e88fbc78ee8af5c2b756563f4f454e87f82d2c2337 |
| Display refresh.private | 308e886b1198920bee8df896c17f4ceea374275cfa2a084521dc0e48e7f2c983 |
| Display display.private | d933f7665cafc33920d4afe49d29fdebb6c7408a76089ba5c6b9187326d693cf |
| Display web.private | 72f9f86292d98721e44c3c02d07580d1d7a62f184ec0d7a1b9aeb77d63977b69 |
| Air upgrade initial-health.json | 8f090d5cbd9dd0306951ac693e4ee4f6da0169054793aca7173505ae07fe59cb |
| Air upgrade last-health.json | 6b03385328c9dc298bdfb6b992a1cc25ce6ec20f711191d39965e63246cef4eb |
| Air upgrade last-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Air upgrade after-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Air upgrade owner.private | f58888820c3373eb2b9851fb2ca964b4a4d6e3416435f93be0ccec96172cc0d3 |
| Air upgrade usb-install.private | 51339353e20678e5c6bf229e11c015caaa5ad2ce2123e288f88b00aa04891a8c |
| Air upgrade version.json | 81e6b9f7fec15a2265246ba4a1ee1daf9045165caba47cbcd6ffe0ed5e481bbf |
| Air upgrade before.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Air upgrade after.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Air upgrade ideck-madeira.old | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Air upgrade libsteam_api.so.old | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Post install owner.private | a1b4ba3a7423a8ff97d628bb8700f374962c6dea07cfadabfb886fe3c1dbfa40 |
| Post install check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| Post install current-startup.json | debc6f3a902d7b67e590ed2f79cef98c97c40a49232f9914320f541d4bae7054 |
| Post install game.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Activation first-health.json | ba457cb44efc96480c6624d0121ac77ffcfb099ef51e12bbe7ecd5d990fa93de |
| Activation first-startup.json | c895946a377530c9b0d3a6f85a7953c10e791a7b8c699b952254d94d131e6d95 |
| Activation owners.private | a1b4ba3a7423a8ff97d628bb8700f374962c6dea07cfadabfb886fe3c1dbfa40 |
| Empty shell owner.private | a1b4ba3a7423a8ff97d628bb8700f374962c6dea07cfadabfb886fe3c1dbfa40 |
| Empty shell current-health.json | 4cd04be581460cc2fd4a5da1a4f17ad176e701f13a61216bff242e09fdbe72ee |
| Empty shell before.jpg | 0304980f56dc1858466440fad2abdf496707902a3521e609156c86bb01a36b77 |
| Cold owners.private | aff7ef9601a06e6d2dcdf750f919c43f4fe68f12237c6fb16925d6d2eaa54502 |
| Cold shell.private | 5640e7921f4dc3c63d91a1da871af9ddd946c37520d71f2bd167900243a28014 |
| Cold latest-health.json | aed6aa836a651a2b16721c1f694b2ea895f12298dc6254f3ab397f2ee270b47e |
| Cold first-health.json | a981a6426a0f18e9b7b3c60e75b6179acc4cae0f78345e88074a00887f091909 |
| Cold first-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| Cold kernel.private | 74283804832cb7f45ea1cf506c26c8fc924dc39bbf553ad597e0fab3619cf00c |
| Cold launch.private | 673e84929a2931b1047fe7e5e09d6b1ebfa35c4c7497e286399b84749e3aa347 |
| view-7p4ehqsz current-health.json | 6fe21a56d1bc463430f2855f45fc8918d79c8288500c412693e6262b2a1b589f |
| view-7p4ehqsz before.jpg | 4c58c2efbeb56c0b1d7a9f8be1d01533b29c607b1ead6a5e3d96babcdf052dc6 |
| view-7p4ehqsz after.jpg | 4c58c2efbeb56c0b1d7a9f8be1d01533b29c607b1ead6a5e3d96babcdf052dc6 |
| view-47e29u9d current-health.json | 8f090d5cbd9dd0306951ac693e4ee4f6da0169054793aca7173505ae07fe59cb |
| view-47e29u9d before.jpg | 4c58c2efbeb56c0b1d7a9f8be1d01533b29c607b1ead6a5e3d96babcdf052dc6 |
| view-47e29u9d after.jpg | 4c58c2efbeb56c0b1d7a9f8be1d01533b29c607b1ead6a5e3d96babcdf052dc6 |
| view-r0si__2l current-health.json | d2272b05e307d1e0d048eab8cf0eadb190ed506e6fcf82ce7d8229046746b5b9 |
| view-r0si__2l before.jpg | a763cc2266a3512d11c38bbdb4718a87c6a3718721f1666ccf10466a18947a14 |
| view-r0si__2l after.jpg | a763cc2266a3512d11c38bbdb4718a87c6a3718721f1666ccf10466a18947a14 |
| view-1hv26zob current-health.json | 6e8dd293936a02babcc911bcd4c6020506534fe18b826deb9c1aa3b86517f6b3 |
| view-1hv26zob before.jpg | 9ad0ff8b201bd59e9129e60fedaaaa8c3ee9fd9e9a08df54720dce7e663199b7 |
| view-1hv26zob after.jpg | 9ad0ff8b201bd59e9129e60fedaaaa8c3ee9fd9e9a08df54720dce7e663199b7 |
| view-22t8bxtp current-health.json | 4b240f15a2c3cd4c09130eb4dfb07024693623f2fe961ec159ae0c09a40a5437 |
| view-22t8bxtp before.jpg | 131bb1c036f647a8225652cd634656c0803551055dfd56320684d5427b2380f9 |
| view-22t8bxtp after.jpg | 131bb1c036f647a8225652cd634656c0803551055dfd56320684d5427b2380f9 |
| Control tap198.py | 5c5530985161d3f59abc27a3638c897d4ec5b2e812c7d80340658640ae948ba8 |
| Control progress198.py | 25de447b0a4767816ec2491d8932078b8ff38cc4005284068f25526eb8e973a0 |
| Progress current-health.json | abbddeee12be8966de60b1b94a57214114ea3957be1d05a6915f93453a5b6627 |
| Progress bootstrap.private | c357c49ab93fe3b5b893dfe17d131e6ed5768c1557a63f762ca7d9c8f92c3014 |
| Air graphics gfx198.py | 6c81bd1f5e6d27a293f103e7732903f5173417dcf38e5c340302487c3c5831c3 |
| Guest web.private | 879294cc4d95cb979538619a84a45284f7d7d995cd1a03ac8e5138cdaee82c43 |
| Guest ideck-madeira.new | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| Guest libsteam_api.so.new | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| view-tkgcgn3l current-health.json | a209e20dbab9b9878277a12dcbc3060c5ee779daeb976f8946c32d2efd3df86e |
| view-tkgcgn3l before.jpg | b9131533a15837cf38c03eada5205a707002addbf41d7c7d9285dc06c2f78bb5 |
| view-tkgcgn3l result.private | 5952f292aaf9eb72acf8342453a6187dfdb13d8649d55fe0630670a7aa48d69c |
| view-1uthli59 current-health.json | 3778b2c164e214359398a6871ade6dc84e73e9c9e3ba4692b094f7943cae220c |
| view-1uthli59 before.jpg | 5b5d544ebfc9bbd4137a1620555ffa340628ba8f6e8998e6c134215d00129209 |
| view-1uthli59 result.private | d75371c89157a2fb95e488663086accfbd9913ceccc88d23e539e55e91f97b33 |
| view-0bfgn7tq current-health.json | 46791799b3920ff55b65051e4e2aa33460c5356653e96dfa89777e1b99d14017 |
| view-0bfgn7tq before.jpg | e634379619a9bfc80107023acaa67b93f4bfe2f05f2542e328fa163efa662331 |
| view-0bfgn7tq after.jpg | e634379619a9bfc80107023acaa67b93f4bfe2f05f2542e328fa163efa662331 |
| view-9gaf1wv0 current-health.json | a784d655e7e336620346f323f87d4487ac25827d650c2270032763927d47872b |
| view-9gaf1wv0 before.jpg | dca602c7d25e5fde7243dcf10c8937646f54582cc58046512cf19f84372c493d |
| view-9gaf1wv0 after.jpg | dca602c7d25e5fde7243dcf10c8937646f54582cc58046512cf19f84372c493d |
| view-nxucxjl_ current-health.json | 11156aca8acea6e3236989871932ab1aca8defdbfbce9e85079004559771182d |
| view-nxucxjl_ before.jpg | ffe90ecf186a8d9421be8d3152334360fb071a5ec09e49784b000fa8af3c495c |
| view-nxucxjl_ after.jpg | ffe90ecf186a8d9421be8d3152334360fb071a5ec09e49784b000fa8af3c495c |
| view-d12xiosc current-health.json | 002e5ce6d445a46b31d48cd227c4b9b250485116f979bb0cb45895a6d3d728e1 |
| view-d12xiosc before.jpg | d412da915025e25d7046a2b2c340b879478f454a72354ec34d5a745523831ad3 |
| view-d12xiosc after.jpg | d412da915025e25d7046a2b2c340b879478f454a72354ec34d5a745523831ad3 |
| view-te7h_m43 current-health.json | c442f873d9af1a6c4b9f08543468a350e0c5c6fd7b1572801a5361608ec16a6a |
| view-te7h_m43 before.jpg | 262eec3072c8ac27f56f696bc5bcef26bd2f82b7843f0ae807dd862450164367 |
| view-te7h_m43 after.jpg | 8e45cad3a71f8f0e325730f7a46606e79f86aa82ea2a31752df41c7217aa4630 |
| view-gegi1dw4 current-health.json | e69b63caa0a6c5a8b84dbd0a402243a83dc3b8cad6ed2b18b017ff06ed2dc7ce |
| view-gegi1dw4 before.jpg | e18e31c68f0d7901e21b2d0ed290572544c24f67a797b87effec40fb671bf473 |
| view-gegi1dw4 after.jpg | e18e31c68f0d7901e21b2d0ed290572544c24f67a797b87effec40fb671bf473 |
| view-le8_1j2z current-health.json | 94e215b8d53527dfdf3c9bce179807ec48279c92cfcf1f7da57a3b616501df10 |
| view-le8_1j2z before.jpg | 26a6f9b0a61fda4925bff2b173f93c4af32356d519b46dd7cfd8d059ff580281 |
| view-le8_1j2z after.jpg | 26a6f9b0a61fda4925bff2b173f93c4af32356d519b46dd7cfd8d059ff580281 |
| view-sriwh4xl current-health.json | 15c6bf684163268caeddc06e91c1cd3f23a5c7bb0a32ee30185a36890ffcb139 |
| view-sriwh4xl before.jpg | 9e805ab3c4d58e9dab5c8852abe02eb0ef0a5f09f8454ce45c708035ae119a3e |
| view-sriwh4xl after.jpg | 9e805ab3c4d58e9dab5c8852abe02eb0ef0a5f09f8454ce45c708035ae119a3e |
| view-gxbxase4 current-health.json | d6fb20bb5aefc158232450a2dcc9aa6d6ad062352742a5d464d25a9c1a9fabb4 |
| view-gxbxase4 before.jpg | 9e805ab3c4d58e9dab5c8852abe02eb0ef0a5f09f8454ce45c708035ae119a3e |
| view-gxbxase4 after.jpg | 9e805ab3c4d58e9dab5c8852abe02eb0ef0a5f09f8454ce45c708035ae119a3e |
| view-n_agvug0 current-health.json | 0bcc981ef7975b751a0f092a34a01cb009605fc98b05bfe55de0128633c6d25d |
| view-n_agvug0 before.jpg | e538ec4158928e22331ad276535d46788cca12eb7be98dd7161bae725d58489f |
| view-n_agvug0 after.jpg | 8e5bdb08609e0d2c94dcbfc6e82e1b9dfd795f8fc083976d7f31bff4a7dfcee7 |
| view-ine90jrs current-health.json | caa47ddfa7976104eacf4e182e149e5cf2749933ba0c62e1a47e339c96c6e6b5 |
| view-ine90jrs before.jpg | 5ae0a725485ee3384d5c22ae779725aa4d7791b3e6b7821fd11ea20e70d4ea81 |
| view-ine90jrs after.jpg | 272567d2825c6d02c16297c440207a74803ee6332b7d0679538bdcbc545139eb |
| view-ine90jrs second.jpg | 5ae0a725485ee3384d5c22ae779725aa4d7791b3e6b7821fd11ea20e70d4ea81 |
| view-ine90jrs tap.txt | 935e0987fc4f15449751a883c36921e41330ce72993b6f9d48f7b99a12207fab |
| view-ine90jrs one.py | 946f899889cd7a2272ca2790ba5babfb0e26ed4574b5bb2736cc570f7d1ca9f0 |
| view-_ij2kkus current-health.json | d4ed27540d3bffdf4629ae77d4f22ed84fb5c690f2d43924af5226e23b4ad68e |
| view-_ij2kkus before.jpg | db368b23409dbf98e857bedbf3807232055ddb73aeb19ddd637a7a3a00665357 |
| view-_ij2kkus after.jpg | db368b23409dbf98e857bedbf3807232055ddb73aeb19ddd637a7a3a00665357 |
| view-xqdczu37 current-health.json | cd7ccbca1debac84fb1260706d5a82507c30076041f4eb28bd566efaa063e307 |
| view-xqdczu37 before.jpg | db368b23409dbf98e857bedbf3807232055ddb73aeb19ddd637a7a3a00665357 |
| view-xqdczu37 after.jpg | 464feece54bb8e6abcb2c4c1b4ebbca80a85bc2f4170477eea7019d4905e8276 |
| view-xqdczu37 second.jpg | db368b23409dbf98e857bedbf3807232055ddb73aeb19ddd637a7a3a00665357 |
| view-xqdczu37 tap.txt | 90f38fb8ddbbb6f423b14782ad8da2df8500e82d23f60e58f596b147747345d4 |
| view-xqdczu37 one.py | acc4f26a0801ac3d8fdaf8a15fe21ff40e0cfd341047138031807149e07c88f2 |
| view-zk78pnti current-health.json | 12d8e08430dfa6af5e8a239ab59d32fdb2491ee9c2304d3a5a8721b4fd08087e |
| view-zk78pnti before.jpg | bcf731249050d42e6dd9f85739c1d6ea685111b8a3db9a7ce4b72e0cd210f2dd |
| view-zk78pnti after.jpg | bcf731249050d42e6dd9f85739c1d6ea685111b8a3db9a7ce4b72e0cd210f2dd |
| view-77oauu_a current-health.json | 370f6b4c21de982d4c525142955943e5127c1405f52a2e7350b0e96eb34dd9b9 |
| view-77oauu_a before.jpg | bcf731249050d42e6dd9f85739c1d6ea685111b8a3db9a7ce4b72e0cd210f2dd |
| view-77oauu_a after.jpg | ee180c64eb9eee256562b5a8d4a2fb1489d16eeb2f5bccd976533f18f38b00ff |
| view-77oauu_a second.jpg | bcf731249050d42e6dd9f85739c1d6ea685111b8a3db9a7ce4b72e0cd210f2dd |
| view-77oauu_a tap.txt | bcc961c23158b321ad255ff58e029ab9c489f1ddaeab1457232b202892fa4915 |
| view-77oauu_a one.py | 76378296c4b1c4308c67577477d21c7335ea218df78547958460f9b38bdcc288 |
| view-9gq06_qr current-health.json | a0dfde9bfbcd4e9a653c1b08f37f7a592c9a7ec0c25a428affaace0dab203a75 |
| view-9gq06_qr before.jpg | 29daf5fb094d0b3b9b290d46616dd0d0f675becf32ddbdb254578e2e4674a99a |
| view-9gq06_qr after.jpg | 7dfc51f548625cab4e263fa012eb29b8675c336fc616119e97060fe02596a030 |

#### Build 199 Windows Apps009 subscription query on the Linux Play pipe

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

| Evidence | SHA-256 |
| --- | --- |
| app/AirClientService.inc | 586033179878b1c01325d3b4c5d06b6e8bd45c7797d77919879397e89e29df83 |
| app/WineClientUnix.inc | 568077295e7366450d027d5f507be3a2a098fe99f28c5e133f9eecb220979684 |
| guest/PlayPipe.h | bd47de5274619d823b6491479b7ca7af3b29d99be6de4044f795e90e02c2fd21 |
| guest/PlayPipe.inc | d6957268c539e908a476db0a3f61ce4ccc76a10bb60d8dd0dd42f7a68dd0bef7 |
| guest/WindowsClientView.inc | 8660a9ad47f8c5baa316fa110f96b1144b25a540bc9848dcd9d1341bfe1a3af7 |
| tools/client_unix.py | aaa56d9a989df88b201218afe72ec073556b1bb9aae8b2d6e45cd9855907c022 |
| tools/test-client-unix.py | 1873a0cd0c02dd6158364832e609ed61811715ba15ff115b85a30f942912f9f9 |
| tests/client-unix-control.inc | 7204d367a73cdac183d06ade5022a10e91a10da36e7d78df94fa9b9d43012a2c |
| tests/pipe-control.c | a9db3f037422da693f2b0431b9ff183ec6b5b8a3d311c8dc61eca684d31a829b |
| tests/LabWineClient.swift | 0ac14eec3996b935d586cf51f71cabd78f52b67d0d4653759069555c8b32559e |
| app/ToolInstall.c | d4fd3373a965f72ab6f4937a9c5b45c99449f11ce4d657b473948f1f4468aece |
| tools/verify-hybrid-package.py | 3702164d65413f1a1ad402d91b0c06f53abb95ad062ef033e2c191886fecec2a |
| Input entry.patch | 46a760c1a5a6ef379730fce325236ac1867a06cf614e4ed256046c9932d698f7 |
| Input local.patch | dce457efecaf180e18735b040edf5a11e1e96d1532029fc8643aefd725eb7c12 |
| Input run.py | e56f32b976a8dc20f23af4203f67693a845afe3c43af2d9e47aa78f02ada39b3 |
| Input retest.py | 6cf920db1b14dfa76fa557aea765b4c315d55bfc3e0e4cd68705308d8122828b |
| Input linux.py | 78e3651a36f855bd770b963f65cf2f886dbbcbacf0596f46ba50821375a28c66 |
| Input lto.py | 8e8e171c35b32f8ec4dd6554f4a2b241e9699ae8cfa34c2a5f9391d3205e3d35 |
| Input method.py | 8973e41503e538c81b892dfe3f164b39524d0c85dd1807a3b4f4c9bffc9a9e60 |
| Input reuse.py | 09d2765618534ab3db07991d0caaab2f46afebd9e4ea4af07c2bef23f185d72d |
| Input native.py | 2c63f446c747471beb9bee1d34eb54c8d0ba8a908f73be24314204b9209bb922 |
| Input cross.py | 17a9b6763c990dd0017d91b72616186aa3f8e57bf957fda4eeaab4099a4e51ac |
| Input stage.py | 22cbe3b7ced78a4aed3dbd0d6c4d07694dfc2f9741acc6fcc62e23b36f57c0a5 |
| Input pins.py | d8b47e00492462823aef56fdb1b5ef2f9a5f3780d973e1bd9cb682bf3114a26e |
| Input admission.py | 040d067a85a67d87bce4972a90228f836bae75bc97872526f66f63a6cec828e0 |
| Input Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Input PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| Toolchain revision186/compile.py | 26f2042b41f403ac6b1c3c651c45ab0c80bfa52fc3e67dc1985db5c75572b047 |
| Toolchain paired195/cross.py | 29555894af4cc2590f00db207477a16f5e86cabb328f2e84af82bfe34028f59b |
| Toolchain revision154/check-ntdll-rebuild.py | 44db5895722d3be44c59966e9cfbf4972a0aafed62a05a29f4a394af3ba1611f |
| Reference winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| Reference winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| Reference unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Reference steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Reference LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Reference sources.json | fe82684099252151bd1be9caa92c60691ef30a8fcf741662432f7427817387c2 |
| Wine source virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Native virtual_ios.c | c7fa34e5b676bcf3bf44a01e6b1b3476858c5ef94d79be0c27169e5207024284 |
| Native virtual.o | 0a5898ed313c9c685fe9c83a2a1ec6a32c91fa573b5c5abed46ed69d583daa02 |
| Native LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native LabBridge.o | b92b62ea1e631e2e57879580e0f035bda6ca56b0d65fb8c538eb719c954e7786 |
| Native WineInitialJoin.c | d08202f1fef793502d47064d1197ebe5abd4141e830be20f17e203d1c95c33db |
| Native join.o | 1bd0e557e78cfb7d6812100929b0b745a81b3f2db9f08e17036a5dbbac25d2d9 |
| Host admission predicate.c | 281c2dc6dbb5df663e03a8ebbe21cfc7b424b2fa7741eba36024f0e9b9e21420 |
| Host admission predicate | 5560c24c68d89b672836ae97a5e461411ab007a6c1e94f31aad3cd6d78a813fa |
| Host admission admission-result.txt | eca26f76450ebb0f07e6a9e61adbd171b73a434bd8ddd65119790e4b4639b635 |
| check-6r6x76cp ClientUnixTypes.h | a7f8501b15dafbf23ed272d9b9516f1c0deeee8c2146fe6cafd327e286583937 |
| check-6r6x76cp ClientEntryCalls.inc | ed01eccea15a303a5415251a10fe5ef2681d6d5cc61add58b8305464866c2ead |
| check-6r6x76cp selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| check-6r6x76cp host.c | 002822667cefc3ed41b9b9d5697d383a8fe5e7d71b00b1976f51b64c9dfee4ab |
| check-6r6x76cp host.o | 8259ea96a907a5bb8dc2f4bffc86b174c428994b2ebd25ac853ee3148caa475a |
| check-6r6x76cp control | 64d9249dfdd21afde1ceaa587ccbbff60e2242a1bf5afcef6c9929f626b35851 |
| check-6r6x76cp results.json | 03e7d2fcf0376ed6ee90180a5efd16a1afbb057eee3c142d4dfa03c54ded3e51 |
| check-tvke5g9o ClientUnixTypes.h | a7f8501b15dafbf23ed272d9b9516f1c0deeee8c2146fe6cafd327e286583937 |
| check-tvke5g9o ClientEntryCalls.inc | ed01eccea15a303a5415251a10fe5ef2681d6d5cc61add58b8305464866c2ead |
| check-tvke5g9o selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| check-tvke5g9o host.c | 002822667cefc3ed41b9b9d5697d383a8fe5e7d71b00b1976f51b64c9dfee4ab |
| check-tvke5g9o host.o | 94183b3a27ef34056a6ae7d0b495dab388de6cf8a5c3498b3b98d71241b474cb |
| check-tvke5g9o control | b2075e4ba8b86d00a52c47320c26371de707133b7eec26e5be2bd94e02d25276 |
| check-tvke5g9o results.json | 03e7d2fcf0376ed6ee90180a5efd16a1afbb057eee3c142d4dfa03c54ded3e51 |
| check-3x_mh1_f ClientUnixTypes.h | a7f8501b15dafbf23ed272d9b9516f1c0deeee8c2146fe6cafd327e286583937 |
| check-3x_mh1_f ClientEntryCalls.inc | ed01eccea15a303a5415251a10fe5ef2681d6d5cc61add58b8305464866c2ead |
| check-3x_mh1_f selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| check-3x_mh1_f host.c | 002822667cefc3ed41b9b9d5697d383a8fe5e7d71b00b1976f51b64c9dfee4ab |
| check-3x_mh1_f host.o | db54b73868cfc20569bc57db9ddc91805e34cd54be05a96b47324ccefc54e277 |
| check-3x_mh1_f control | ad7c34fd7fad88603998809e742311a782d250357309482d0e96a8443ef73b98 |
| check-3x_mh1_f results.json | 03e7d2fcf0376ed6ee90180a5efd16a1afbb057eee3c142d4dfa03c54ded3e51 |
| cross-yhkpdd2y pair | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| cross-yhkpdd2y new | af80fb867c9e6afbb27c6273b9ee91d4199d66293bc0608d61ea6641875b6127 |
| cross-yhkpdd2y again | af80fb867c9e6afbb27c6273b9ee91d4199d66293bc0608d61ea6641875b6127 |
| cross-yhkpdd2y new.o | 4c03446cd62d2d0ad90439f92a6f2264e6691108aca12ea7975c1cdc6544e7ec |
| cross-1h5njgbf pair | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| cross-1h5njgbf new | f4659a2c71597cfd2731c6061ea1b26ea03ddd85508d63439720ff1d4f703d48 |
| cross-1h5njgbf again | f4659a2c71597cfd2731c6061ea1b26ea03ddd85508d63439720ff1d4f703d48 |
| cross-1h5njgbf new.o | 4c03446cd62d2d0ad90439f92a6f2264e6691108aca12ea7975c1cdc6544e7ec |
| cross-sjs7quvo pair | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| cross-sjs7quvo new | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| cross-sjs7quvo again | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| cross-sjs7quvo new.o | 50a0529c2661ef379c56cdda6e45e88da014bea104175ef45264b78dde8de20b |
| PE control/ideck-lab-rounds.exe | 4a642502917e4a4e65f7a987d98f37f13b51e5a1c2e5314b4553c7cc54ccd71e |
| PE candidate/ideck-lab-rounds.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| PE repeat/ideck-lab-rounds.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| Stage build.py | f6cc86687cb54f0cd6197d7656d8bd8fadf69c2393f21d472d4d26bd1e111d78 |
| Stage sign.py | cc6a8deed6e278ef40e80d5af7439a8212561cc6fce9379a91ad83fa37b1302d |
| Stage preflight.py | d394539b74d830867a55ca2b354e980eb1c0081f4683e87b7179c026e4bae869 |
| Stage linkage.py | 905d9a458bbe3337d9b21899f71d7d987205afddc8b67adcc5488ca0fb8d7611 |
| Stage unsigned-map.json | c9ce46ef6d6305e54f20932df456a13b5930d5bf9ba0f5e54e3d3dff460896cd |
| Stage signed-map.json | d0faaed9c54db76b11b1e756aeb508a06523e89d77e9c4ac130386c236a45350 |
| Stage app/ToolInstall.c | 85523ef77f1eb988996d5641876b9ee3d55994b79e4f85ab9e3bcf6c7462eba5 |
| Stage verify-hybrid-package.py | eea499a2691e0f962e6a1541852294bca31ad3e6fe77e000898e09b094525f0b |
| Stage LabBridge.o | b92b62ea1e631e2e57879580e0f035bda6ca56b0d65fb8c538eb719c954e7786 |
| Stage ToolInstall.o | 4cc587110a92420e97601a2f09547f40c989c5747dfca2c5b63de5d8e7c6285e |
| Stage WineInitialJoin.c | 141df59dba149200ce346f4b8e0840ab38ba3245dee33e3074dd12c32157f3ab |
| Stage WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| Stage native/libntdll_unix.a | 9ecf146bbbbfb323521a019ea02c52dbf471811c03998ff0e5c1578970926db6 |
| Stage GameFilePolicy.o | a6b90f39b826d1b38a07bd630dd36074007b5b00d6c944d692461e45af8ef8ca |
| Stage GameFiles.o | 39ed5825c8472dc181d89cdc60dcc441214ce8b3d78f65677b26466eaa44c661 |
| Stage SharedSteamLibrary.o | c8ea02413a8c0faaebada210ef0fb1eb10eb831056d2327eb137a858ae9d0564 |
| Stage LabTitleClient.c | c1a29fef79ed8e5e719e1a7544f5868d0e2e9d533893b0e000b7e2a38c19990d |
| Stage TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| Checks admit-199.py | 83cb0045582d4719601db18d4a842fc073615d6e07802c97d03ee2d760b1aaac |
| Checks verify-signed-199.py | 1b23cc235e6d1acd81def289072e970178514acb25964d78bdf8b56ec3d55bfa |
| Checks sign-199.py | 2b2732b3f0d8e8fe24c787e14f86be0c34b3a4f14ed6c304f93c7964c3a91d0b |
| Guest PlayPaired.cpp | c78d8eb473f44490ee7bb28dd8f3216f7bbde9ff520a1ff712ab13ebbf2be256 |
| Guest PlayFactoryWire.inc | 8e57884cfc9387fc59a0d408693c43edf2c4ed5314e3be80064e5642edb83a81 |
| Guest PlayFactoryCalls.inc | a8afaf0bcd9a26f6fbe37bfb664fabc794680a350d95294b944928d4130619ea |
| Guest compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| Guest steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Guest glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Guest PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| Guest windows-client-probe.c | e37535ec54b1beacd08da1f5b2a1f566b4ee5c611e867ce3b42891f97aed0bd2 |
| Guest WindowsWineDispatch.inc | 94c261c930cc046960dc65d969007d88f82d4f2c017dab820d6edb8c745d1061 |
| Package preparation.json | 48d6be7955416926cc45637ca4429558050a9fa6c9a3d0c63b1434636275da74 |
| Package prepare-evidence.json | 50818773f9445b061aa973f307b035ebd7e768fb7362e24a1551e2d4757088fd |
| Package libideck_linux_frontend.a | 076e415d47093f2b07187a39fa39b9602af9220b46bd68ea1388bc25790dcd0b |
| Package package-validation.json | 3d344a224b271c2579af148cf39e941511b422bbd5538e7484ab9bde91e33cfc |
| Package build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| Package linked-text.private.json | 6cb8aadce965d8db613b9d928b075c818e888822fe1363cbf3b9d28d6e960a1b |
| Package signed-owned-control/receipt.json | c1cfdd43cffcb656ce85b1cec639bd33ae7e5eb402f82b867979cfa5fd678b40 |
| Signed Madeira | b485d11dae981c443fe64edbd003d7004ff397d572a183a3cfff2122407fb383 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 2a34cc7c138c75c621c6dbd8c976b63a59232994d103d2372d9aca204de85cf5 |
| Signed LabCompatibility/ideck-madeira | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| Signed owned-title-path.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| Signed lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Signed lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Signed arm64ec-windows/xtajit64.dll | a3365a0d47f02efab8b31f4ae178e742769bcb827fd87c41c5db49de25ee590c |
| Signed arm64ec-windows/ntdll.dll | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| Signed prefix-template.tar.gz | 7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f |
| Readback inspect198.py | 60cf672a3e3aab7c33c63fa99b0825d708306b7b41e6155736465232454279f0 |
| Readback boot198.py | 5eb19c18b0b5fb75cb324482b671559d9b4d8b8aa13c506aad3c1d4eb796b74c |
| Readback retain.py | c829959f5f34728ad9a3bc4ac9ad295bc499dd079ef67282c4e07843c3fc46f1 |
| Controller iphone-control | 614426ff51a6b2de8b56b64465160ce23d541bed0f7af3bed0f148bafa5dc196 |
| check198-udlageu_ owner.private | aff7ef9601a06e6d2dcdf750f919c43f4fe68f12237c6fb16925d6d2eaa54502 |
| check198-udlageu_ current-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| check198-udlageu_ current-health.json | 4b7100953a8d0e30dccc37f8d4f5a2b0fbe29fc27c653b7d1154e4810fa0db6f |
| check198-udlageu_ game.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| check198-udlageu_ before.jpg | 1817426187832b73c6d81d35c365f310757df38cef570c86701bc989245c6ab8 |
| check198-5x0q2jgx owner.private | aff7ef9601a06e6d2dcdf750f919c43f4fe68f12237c6fb16925d6d2eaa54502 |
| check198-5x0q2jgx current-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| check198-5x0q2jgx current-health.json | dadb36e8e802e0c3171b5b0fb363832717c7faee7a705798f8505d0a156ec296 |
| check198-5x0q2jgx game.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| check198-5x0q2jgx before.jpg | d44ee45ba5bda12e37daab0fc4141c807ad392a492d8eac05c004ae2472d63b6 |

#### Air 4 Build 199 and Linux current client view checks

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayPaired.cpp | 1ae97d0d275fd9745ad4161a0e7984b2bfe83c603acb5ed6c4e6164e0d35ff54 |
| guest/PlayPipe.inc | 310b5f8be4dde25699cb8f84a9223aab00bb24009a748cfe60a98de420b91f67 |
| tools/paired_methods.py | 404fe2feb6c38361e76b1582c4d0da8a3efcfe00281ddd7d9d1ff2ff9967bef1 |
| tools/test-client017.py | 6928f64494bd76a115dff47b83cc9e194eeaa0d87aa0cab31cbc2e711257d34e |
| tools/test-client-unix.py | ef20bd2f15b42ac051391af7d135eb08fa5be5bbbdedf40b6ffc434441615612 |
| tests/pipe-control.c | 07016f1894cff298743849100866a2af40a7f025addce8d433c665a56b21475a |
| tests/paired-control.cpp | cd6170703a08375218c234ee9f1f47cd701a2a0081848a839d5b214e975fed44 |
| tests/client-unix-control.inc | 13b444e0959fb86fcdb8490bfdc4c8a2ea9ad9f38ca381dfccb408fdfed86884 |
| Input entry.patch | ef3162a0e1a488492d76dd0541dfe44f83ade3b6594907d3111447d96f6383fb |
| Input crosscheck.py | b5ee8e07ab183a852ee3c61778ecff92e04f8c717c208595a060aabe137a1bdd |
| Input tools/client017_abi.py | dea694e48c8e5bcc46217c76f2a1a501873445353c980828f87679992ace2cec |
| Input tools/client_unix.py | aaa56d9a989df88b201218afe72ec073556b1bb9aae8b2d6e45cd9855907c022 |
| Input guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| Input guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Input guest/glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Input app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Pinned LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Pinned cppISteamClient_SteamClient023.cpp | 6338e896cdf7a0bf350aac8c17a35293088f4cc848f490ada8c7cd466830bc27 |
| Pinned cppISteamUtils_SteamUtils011.cpp | 04d0713bceb4069f7bfdee4d597994ac818c6ab707819d5433dbaea3360f0622 |
| Pinned cppISteamUser_SteamUser023.cpp | 2f876b2beca8948d058d1d0a4138c35fc66dd8cac000067283e78a9ed90b4ff3 |
| Pinned cppISteamApps_STEAMAPPS_INTERFACE_VERSION009.cpp | 20e64818d61320bd98e52256725b920c7ee036d91939ad1d4b7268a40d6bdb1e |
| Pinned unix_private_generated.h | 7e5e6798fe54f649d35b000903436b77e8ff5ad2deae214a66ca0bf64a2c1cd0 |
| Pinned steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Pinned unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| SDK method fixtures Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| SDK method fixtures PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| SDK method fixtures Client017Fixtures.h | 7d7abc65b9364b16440b9b3c1efdb6549818ec80cd8bd2aff453fc8083a03438 |
| Final host host.c | 38ec1726664adbf1a720a0570e80596e0762331578615056f286072aff059c07 |
| Final host host.o | 835b56b1e2e75ed71c29cb0f94232ba86aa5b539ddd6665dc51cbe9a344f4ee4 |
| Final host control | 70cdf80c41985e7299ce095e5ebc5ab880604eacf15270a565b8eb283c2cc1fa |
| Final host selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| Final host ClientUnixTypes.h | a7f8501b15dafbf23ed272d9b9516f1c0deeee8c2146fe6cafd327e286583937 |
| Final host ClientEntryCalls.inc | ed01eccea15a303a5415251a10fe5ef2681d6d5cc61add58b8305464866c2ead |
| Final host results.json | f648b9368c58fa89eacf5714f0ff5c4b19b9fd7f7c0050b3f5682d8ff573a39f |
| Prior host unix2/results.json | f648b9368c58fa89eacf5714f0ff5c4b19b9fd7f7c0050b3f5682d8ff573a39f |
| Prior host standard/results.json | 03e7d2fcf0376ed6ee90180a5efd16a1afbb057eee3c142d4dfa03c54ded3e51 |
| Prior host legacy/PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| Cross previous | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| Cross new | 76767eaedeb3ea3afb23c90a92f1348ee12a0a2394597ae107672513c4dd49ff |
| Cross again | 76767eaedeb3ea3afb23c90a92f1348ee12a0a2394597ae107672513c4dd49ff |
| Wine loader virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Host pinned PE | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| 199 input signed-map.json | d0faaed9c54db76b11b1e756aeb508a06523e89d77e9c4ac130386c236a45350 |
| 199 input owned-title-path.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| 199 input lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| 199 input ideck-madeira | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| 199 input PairedMethods.h | d553554fe5d6f379a572d37297e7e9841d1e34c6ee816a3b052f1d8188c11a38 |
| 199 build build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| 199 build package-validation.json | 3d344a224b271c2579af148cf39e941511b422bbd5538e7484ab9bde91e33cfc |
| 199 build linked-text.private.json | 6cb8aadce965d8db613b9d928b075c818e888822fe1363cbf3b9d28d6e960a1b |
| Signed Madeira | b485d11dae981c443fe64edbd003d7004ff397d572a183a3cfff2122407fb383 |
| Signed PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | 2a34cc7c138c75c621c6dbd8c976b63a59232994d103d2372d9aca204de85cf5 |
| Signed LabCompatibility/ideck-madeira | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| Signed LabCompatibility/libsteam_api.so | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| CLI boot199.py | bc1e03a130aa600f1eedd5513a9b475632e2e8cec30f245d3132699e069e6d1a |
| CLI idle199.py | 33f302ea7d0e6a8ab9231e36a4fa24babcd84d77f0f9042340509829957b1cd3 |
| CLI upgrade199.py | ee2cbc5d6b5f3a2075e7829a1c2014c842fbbdb08a726d58582723c0ea5420e6 |
| CLI activate199.py | 93175a693c8179c129b9f172ba4282328f281a1a11885424caec7315d9fdc10f |
| CLI foreground199.py | 0021f7d33e25cfb1696e4ab2000258ce09786439b4d9812a2ac657977101515d |
| CLI cold199.py | 9abf5d1a5d65738b4623a861fe75a5ce252deafb870bcc7e2f443bee6a3a438e |
| CLI screen199.py | 50dddc9c419e1b6c949b294fb2ad8464982345316666dae0649c59a428ffb617 |
| CLI tap199.py | ffbd7835e22c519a1d92a48b631342dc8913e4ffb1ed0b36c5bd74fa774d6778 |
| CLI progress199.py | 53a85ae8d28cacc2807bbaebfa8c4285a3b8cdb0d95b5eb85fd0bbfa6ade78b3 |
| CLI owner199.py | 882a7e9b7402dd972e9bf69fdbabe769f78f9a59dfb29305feefdba6a86b6efd |
| pre199-5sdwvsf5 initial-health.json | 9cfbb372150f675e61e782442abc54a54885614c30b18342b170063438f86a29 |
| pre199-5sdwvsf5 last-health.json | ccb58db90a7c2b998e007d09c85b4b17b4ea838915683b69ed98ddfa5432981b |
| pre199-x2lwomgl owner.private | aff7ef9601a06e6d2dcdf750f919c43f4fe68f12237c6fb16925d6d2eaa54502 |
| pre199-x2lwomgl initial-health.json | 7cf7363aee149ca13a07899760f5621ac2f4a92526922bcee7eda2330398919b |
| pre199-x2lwomgl last-health.json | 2a92d9204991eac3f6746f83abc150dacc2818658478c19baa0e15da36de8953 |
| pre199-x2lwomgl last-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| pre199-x2lwomgl lastweb.private | f28c86ed84c6e5c8f832911a6b1e8ff54c85306c27fcb1c86c5842f8aed50380 |
| pre199-x2lwomgl before.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| pre199-x2lwomgl after.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| pre199-x2lwomgl ideck-madeira.old | 14e6cde43d905f7eb0b26488ee977ed80ebed439767808b933781423464b3bb1 |
| pre199-x2lwomgl libsteam_api.so.old | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| pre199-x2lwomgl version.json | 4c48dc1266fed0fe677c72742eb23abd1a06bd3b18e5f75265aa8b4fa8fb6574 |
| pre199-x2lwomgl usb-install.private | 3531773c2d39d46331da74bacb70c1f81664a38446ab70207e4d709021d44097 |
| pre199-x2lwomgl post-owner.private | 4f53cda18c2baa0c0354bb5f9a3ecbe5ed12ab4d8e11ba873c2f11161202b945 |
| pre199-x2lwomgl after-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| check199-ejq76ttj check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| check199-ejq76ttj owner.private | 4f53cda18c2baa0c0354bb5f9a3ecbe5ed12ab4d8e11ba873c2f11161202b945 |
| check199-ejq76ttj current-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| check199-6aref9r2 check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| check199-6aref9r2 owner.private | 9269dd90f27100b9218842f59c49d0ff1ea9438dc77f3bac763c10a4f202aa13 |
| check199-6aref9r2 current-startup.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| activation-af8pn01r previous.json | cd29f58bfcceba6516e3f975760a6ca7bbf434ece0d971657a5add853991814a |
| activation-okc24ifk owners.private | 9269dd90f27100b9218842f59c49d0ff1ea9438dc77f3bac763c10a4f202aa13 |
| activation-okc24ifk launch.private | 9c8fbcd593d9a68d37dbd7240adb91d9a5cb1ed6449675462327da5d1805306d |
| activation-okc24ifk first-startup.json | 4ae83ebc59413835aba79e3e73ce45208d6219333532cf575279a964d9d610a6 |
| activation-okc24ifk first-health.json | a82290161fbff5e45fe802c2f6278a7b3a90f1f806b81e82ec8462feddde1edd |
| check199-nqma8yn5 before.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| check199-nqma8yn5 current-health.json | 88fdc1efa80478dd2354539b5a6e9cbea0affb57a8633e601cbdebb94422ec1b |
| cold-b4sm5fvo before-health.json | 5a0ee69edffaded6a6b70a02da7b3ebb2f2688f8bc438162dda2dd2e8ed0990d |
| cold-b4sm5fvo latest-health.json | 5338ecec258749072bd38254a14ce2090a3aa4d42c48f7e535a9995598e5ce47 |
| cold-b4sm5fvo launch.private | d81af96d29de10340179a156096f07165d90682658ba2c5eb0ecd487afe2c7f4 |
| cold-b4sm5fvo first-startup.json | 9bd00d307b3c2ef425d5c6ab6cc9110588956d31eac8788e53e682e8f736a505 |
| cold-b4sm5fvo first-health.json | 9c96a15429ca276400102704f29b5291c79d9873343db6438bda60de3d85f921 |
| view-am2ttyqi ideck-madeira.new | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| view-am2ttyqi libsteam_api.so.new | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| progress-r6nkjf4b current-health.json | 7affb1cc688f6fac0d95d8e1de5451e5dd1966022babc7d3bc6fff557f33bbaf |
| progress-r6nkjf4b bootstrap.private | 5ef4a3cdecbfc9e7c5a60bd684f9a4c3b81b37a34cada095022310c46af644bd |
| progress-8hx4_d_a current-health.json | d67510532565fccadf80e76310db91e50b726003efa6b334ce6ceb9e283dda6f |
| progress-8hx4_d_a bootstrap.private | 5ef4a3cdecbfc9e7c5a60bd684f9a4c3b81b37a34cada095022310c46af644bd |
| progress-r_4fyrm4 current-health.json | 92fc79f5c02990e194493f6715d7af2f561e980a563776ef1f299a5f4430b17e |
| progress-r_4fyrm4 bootstrap.private | 5ef4a3cdecbfc9e7c5a60bd684f9a4c3b81b37a34cada095022310c46af644bd |
| progress-gzq6buv4 current-health.json | bf062cca12085cff12b408d5b7bfba80940997e9bbcd0c01f4130fe0999de151 |
| progress-gzq6buv4 bootstrap.private | 8ba47e9be08a7057b6ce4147d5acb5aaceede9f8bfa2831fcace3d20e58135a2 |
| view-f9mapctm current-health.json | 9cfbb372150f675e61e782442abc54a54885614c30b18342b170063438f86a29 |
| view-f9mapctm before.jpg | 0c08108d0768db77b425a9b264b4754aacbbbbb22778863afd6e08ebbb523509 |
| view-f9mapctm after.jpg | 0c08108d0768db77b425a9b264b4754aacbbbbb22778863afd6e08ebbb523509 |
| view-02vledc0 current-health.json | 7ef524f7fb5c9a9ec15209a8893db5931dd2ed98edd7abfc15058ecf01fecca1 |
| view-02vledc0 before.jpg | 132b09c4c05c08e3d19786c1bcd98f0a187c63dfd82825992c01d21488067ead |
| view-02vledc0 after.jpg | 132b09c4c05c08e3d19786c1bcd98f0a187c63dfd82825992c01d21488067ead |
| view-chtg4c7q current-health.json | 302ee43040b76af70944231ef2ee4f0da06a09fc3f23d764d8dcdf96f9614aac |
| view-chtg4c7q before.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| view-chtg4c7q after.jpg | 666a33c9285b6342896f53bb55be19713e9652eef0124ddd1cef6b593c881882 |
| view-am2ttyqi current-health.json | 528aca550469b8755a649269a54801b14899c8d5f72e12896ca55c58f11a5d10 |
| view-am2ttyqi before.jpg | b3ec13ca59e33672754b851b3e7a19adfbf0dccd39c383dd6a05bb0b4ef3afa1 |
| view-am2ttyqi after.jpg | b3ec13ca59e33672754b851b3e7a19adfbf0dccd39c383dd6a05bb0b4ef3afa1 |
| view-ev4ool8z current-health.json | 8c45311d0b27baa01ec4c1785f544991cb884270ba5a828f654739be320b972d |
| view-ev4ool8z before.jpg | 201a122159bf5e9615f3d41ec86c600039de3a8baf9c208299d2504cb2fd7d16 |
| view-ev4ool8z after.jpg | 201a122159bf5e9615f3d41ec86c600039de3a8baf9c208299d2504cb2fd7d16 |
| view-4wg2bbb5 current-health.json | 5834f67b566a7243281c95e8aa6976b1c6cb0b9cdc2a5a2879a1b2e57b35f433 |
| view-4wg2bbb5 before.jpg | 6c71e85f5b88be36ce80f83f844ec00a1ff37ec15562cb37822e97ce44fe9e9e |
| view-4wg2bbb5 after.jpg | 511f3adf702706169cbc558cb7741fad32d20f94b38bb258be0c2a6371db7cb8 |
| view-cx82oq6x current-health.json | c4a82b9e8a088f5f3b01a88682dd74c866142c8b5caa616c9e2e346c0bdf4d05 |
| view-cx82oq6x before.jpg | 57c313753f6548a03a0f63dd5e53066fd5650901873e5de9998c79b98a4595dc |
| view-cx82oq6x after.jpg | 7d395b3ebb1b7546253b767b9033dd77ceb2bb759c69513141bb7cff728eb150 |
| view-vet77c_w current-health.json | b1aeafd0531e911a4966c4519482208e6c416df8d21dbf05525128694f2e35e0 |
| view-vet77c_w before.jpg | 0d911dbca6d957856c00260a77ff78d2604bf97d7f8b6e349ebdd52e6f7e0186 |
| view-vet77c_w after.jpg | a9a7f7e7888ec1561d3760b4a98cbc2117b1bfc5c392dac59a1ff26f46867081 |
| view-t6va4as2 current-health.json | 8410fec74f6d644ea10a5f0bc6dc5f7bd4559e62e5717db33e742fdd2e82e071 |
| view-t6va4as2 before.jpg | ce2f20ab989859d2b7626457e61c43acc22668f8d49b3906c83b0d8d51c6121b |
| view-t6va4as2 after.jpg | ce2f20ab989859d2b7626457e61c43acc22668f8d49b3906c83b0d8d51c6121b |
| view-ka9rjkob current-health.json | e7d1c5fde0d79f9b041fb4d777f4c31a058678d1288e9cc37e46b33e6a8737fc |
| view-ka9rjkob before.jpg | ce2f20ab989859d2b7626457e61c43acc22668f8d49b3906c83b0d8d51c6121b |
| view-ka9rjkob after.jpg | 87a7785ab445dc166bd49339d90d4050b1b162db4dff34bd57fe25e2f0badfa1 |
| view-jeq3lbqs current-health.json | c0a28b817ea42a87793f9bca530d0fa0c8b68fb218da3d62d267a0cdd69d0774 |
| view-jeq3lbqs before.jpg | 02062d24086ca6f271f2207d58d7a84fe9f3430b13651081cee696e930c5dc15 |
| view-jeq3lbqs after.jpg | 02062d24086ca6f271f2207d58d7a84fe9f3430b13651081cee696e930c5dc15 |
| view-7cw7c2nu current-health.json | 643d39faa0fec0686a041e909b9bb2edb9c301cc45ddefb035b5e23c511ee6a3 |
| view-7cw7c2nu before.jpg | 8f61bbf597dac32b5c3677a615e47c58f6f7f2c8bae267b216e3cf96c4c955fc |
| view-7cw7c2nu after.jpg | 79956d897aab5a352f9b02ddbdad6ea0cc5fff907f125f4599d001911edfa2c3 |
| view-j0lk4h13 current-health.json | 28a659cb9c304cf1d83a6915880dc6430a63f7df240b35960dedefc90362455e |
| view-j0lk4h13 before.jpg | 79956d897aab5a352f9b02ddbdad6ea0cc5fff907f125f4599d001911edfa2c3 |
| view-j0lk4h13 after.jpg | b40c67e312e0a9f2a8ec33f519df983dcdd3c2362c3858aa4a52e1cc4343e73f |
| view-_vghabo8 current-health.json | ee1e3469bb13539919fa6808d23396b2353e2bef079d3765d44ae9bcf14c69f6 |
| view-_vghabo8 before.jpg | c0fcc1528e76592807062c3d89678c1dd1c9e39524d965eced5ed540d27f52b0 |
| view-_vghabo8 after.jpg | cdaa7b3e7462e31fac5162fb465fcd996418f1cfa37abfbbcd1fadde0a203a7f |
| view-1_tvuxe8 current-health.json | 8924e9a87202991a70d7c12b964d2542881ab98dde05641a2724ca16edbe695d |
| view-1_tvuxe8 before.jpg | db0ca3d3a9febaaaf3e045352ee124792edd1fa3f263471a9ce73171cde3d638 |
| view-1_tvuxe8 after.jpg | db0ca3d3a9febaaaf3e045352ee124792edd1fa3f263471a9ce73171cde3d638 |
| view-zh1hmuq8 current-health.json | ae7423a902314a6dc2c870077264db6350c08c469b17726c712694322cbe4b45 |
| view-zh1hmuq8 before.jpg | 3a990aec612ab9ebd91c074a008f87dc68624806f686c0e871afcb9fbd48337e |
| view-zh1hmuq8 after.jpg | 3a990aec612ab9ebd91c074a008f87dc68624806f686c0e871afcb9fbd48337e |
| view-k7v4rytk before.jpg | 0ee61f686e306c98c1e59548a17de90d9867b0e43237f567c83e30e19a8a30cd |
| view-k7v4rytk current-health.json | 8b614e144a02792998d3927799b04782c9effda9ecccc9a924fcc509a4b4f48b |
| view-vet77c_w tap.txt | 935e0987fc4f15449751a883c36921e41330ce72993b6f9d48f7b99a12207fab |
| view-vet77c_w second.jpg | 0d911dbca6d957856c00260a77ff78d2604bf97d7f8b6e349ebdd52e6f7e0186 |
| view-ka9rjkob tap.txt | 90f38fb8ddbbb6f423b14782ad8da2df8500e82d23f60e58f596b147747345d4 |
| view-ka9rjkob second.jpg | ce2f20ab989859d2b7626457e61c43acc22668f8d49b3906c83b0d8d51c6121b |
| view-j0lk4h13 tap.txt | bcc961c23158b321ad255ff58e029ab9c489f1ddaeab1457232b202892fa4915 |
| view-j0lk4h13 second.jpg | 79956d897aab5a352f9b02ddbdad6ea0cc5fff907f125f4599d001911edfa2c3 |
| status199-kh1jhylq current-startup.json | 9bd00d307b3c2ef425d5c6ab6cc9110588956d31eac8788e53e682e8f736a505 |
| status199-kh1jhylq current-health.json | e5a02e5e3aa564617154b5ef15e9019c1f823542ca7f70211f79f3ba71657460 |
| status199-kh1jhylq owner.private | 8a1081b5cc3526a26fdbb1c67510bcd4f4532d3567290a2a27ec6e10555d4f4f |
| status199-kh1jhylq connection.private | 7fd5d5be97e7fe98454c9c8d881f7babb9594fc8112ac57ab42ef71d701a462c |
| status199-kh1jhylq final.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |

#### Single Play client factory re-entry and Air 199 screensaver recovery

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayPipe.h | 7bf9e53ce7e556a29ea7d153612f6dde2d0a68617ed44f571a9acc12e97338fb |
| guest/PlayFactoryWire.inc | 7079cac4b87d950bdf51b8066158ff976aa1ffa3475442bf8c6a0d3791824af2 |
| guest/WindowsClientView.inc | 21dab8da9858c4cd53f4e5b78bbb02a9e35834f6f533077bd417c574a9d1cd5d |
| app/AirClientService.inc | 92fe05a3d7bc0c07929eab4a9145f6d094fe8e251f910589e63a332288c91ece |
| app/WineClientUnix.inc | 679829e1360890e30d8ba6fb8e25242a16a9bcba5cf19cb62778cb833c18554f |
| tests/client-cache-host.inc | 5a3708c010597b2c4f225543eab72347270164e8985f601345b83f066bfa3176 |
| tests/client-unix-control.inc | 7fed10769b2556b0519edaacaea1186966cacda231cb58da57c98881ac1f5bb2 |
| tools/test-client-unix.py | b70a7e28a7b396a0b989cf1bf1ab5bb4c0703311a5dc348cc12d8582b3b2f6b8 |
| Input entry.patch | 48d05055930c87c04a7d1859bd352456b0736b6bd2b5c986a5d50889275fd08d |
| Input scale.py | d4e7c314e9cec8db79d4f1017a294e1e7fbb03b70718f30fc101306c5fb629bf |
| Input pecross.py | d56e1319c1a7f39624e4d17bc496233b67211676477e0669da857e13d9eab1e6 |
| Input air.py | 1c2cb7ce6e21021ac2e45d29a81dd0261d51091ecc96aa9b15e464be606a635b |
| Input guest/PlayFactoryCalls.inc | a8afaf0bcd9a26f6fbe37bfb664fabc794680a350d95294b944928d4130619ea |
| Input guest/LoadedClientFactory.inc | 623db383320fc9c2b3583231ab65991970092adbbe974df4e1893754ec7a90a1 |
| Input guest/PlayPipe.inc | 310b5f8be4dde25699cb8f84a9223aab00bb24009a748cfe60a98de420b91f67 |
| Input guest/PlayPaired.cpp | 1ae97d0d275fd9745ad4161a0e7984b2bfe83c603acb5ed6c4e6164e0d35ff54 |
| Input guest/windows-client-probe.c | e37535ec54b1beacd08da1f5b2a1f566b4ee5c611e867ce3b42891f97aed0bd2 |
| Input guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| Input guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Input guest/glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Input app/AirPlayQuery.inc | 45c2740af62613c3d54e82135a0b569fed4d411817a2564002a28f71acbb08f0 |
| Input app/WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| Input app/WineClientSelector.inc | 51b68e9b1b61578ea24d8d638cd562b57146635bccea6010c4d6c9fa4e527e77 |
| Input tools/pe_entry.py | d3944ded690562c3b57ea447095ed3db71cacf3f734cd158581f7ebf46068911 |
| Input tools/client_unix.py | aaa56d9a989df88b201218afe72ec073556b1bb9aae8b2d6e45cd9855907c022 |
| Input tools/client_loader.py | 336eeb7789ad4f887fa5030fc57df5f9961d2d22af55d61bef856ae8676f2eb0 |
| Input tests/entry-host.h | bb51fb5f84d3112db3561dd0b57b2b2d027044083f4bab250e551ddc933629b6 |
| Input tests/pipe-control.c | 07016f1894cff298743849100866a2af40a7f025addce8d433c665a56b21475a |
| Input tests/paired-control.cpp | cd6170703a08375218c234ee9f1f47cd701a2a0081848a839d5b214e975fed44 |
| Upstream LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Upstream steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Upstream unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Upstream unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Upstream winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| Upstream winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| Upstream steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Host PE | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Paired Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Paired Client017Fixtures.h | 7d7abc65b9364b16440b9b3c1efdb6549818ec80cd8bd2aff453fc8083a03438 |
| Paired PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| Host host.c | 38ec1726664adbf1a720a0570e80596e0762331578615056f286072aff059c07 |
| Host host.o | a1a2becb011128bd68f31aec75311ca7da5a9c9ab1308547c1428de3d4ba795f |
| Host control | 27eb9dd9c3f3564e87777c75eb98d1e774b0f8a27a1f97d1d019c212b9bc5f14 |
| Host selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| Host ClientUnixTypes.h | a7f8501b15dafbf23ed272d9b9516f1c0deeee8c2146fe6cafd327e286583937 |
| Host ClientEntryCalls.inc | ed01eccea15a303a5415251a10fe5ef2681d6d5cc61add58b8305464866c2ead |
| Host PinnedClientCache.inc | 4e176e5ec7cc7f30a7864a1cc2f3725572a80a09ed83069847157825ca5c7e55 |
| Host lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Host results.json | b827a7ba6593bb6e0a2457280f8050bbcb5f9363eb5ace7f12cbbfbe26ee7bde |
| Previous checks host1/results.json | 1322822fe45d96cfd4b606be991564132c04cbfec42afd5270e333511b137ba3 |
| Previous checks host2/results.json | a00b2597481456c2eb75abb08289003221c66bed465288554f8bd9ecce6234e7 |
| Previous checks host3/results.json | b827a7ba6593bb6e0a2457280f8050bbcb5f9363eb5ace7f12cbbfbe26ee7bde |
| Previous checks baseline/results.json | 03e7d2fcf0376ed6ee90180a5efd16a1afbb057eee3c142d4dfa03c54ded3e51 |
| Previous Air inputs signed-map.json | d0faaed9c54db76b11b1e756aeb508a06523e89d77e9c4ac130386c236a45350 |
| Previous Air inputs owned-title-path.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| Previous Air inputs ideck-madeira | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| Previous Air inputs lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| ARM64 previous | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| ARM64 new | d40a056dfd46a3331fa404d36c0e1e0ceba2cb3e1ba1e468eb452b0444146665 |
| ARM64 again | d40a056dfd46a3331fa404d36c0e1e0ceba2cb3e1ba1e468eb452b0444146665 |
| x64 control ideck-lab-rounds.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| x64 candidate ideck-lab-rounds.exe | dcf28f6528c9083915b1fc86f259cd435957874756d505bb4467d7d17095fce5 |
| x64 repeat ideck-lab-rounds.exe | dcf28f6528c9083915b1fc86f259cd435957874756d505bb4467d7d17095fce5 |
| Wine virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Native virtual_ios.c | c7fa34e5b676bcf3bf44a01e6b1b3476858c5ef94d79be0c27169e5207024284 |
| Native virtual.o | 0a5898ed313c9c685fe9c83a2a1ec6a32c91fa573b5c5abed46ed69d583daa02 |
| Native LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native LabBridge.o | 97967c17abb74423360c9f39097272b459d9deea32465bfe12ccfea9c3fb883c |
| Native WineInitialJoin.c | 141df59dba149200ce346f4b8e0840ab38ba3245dee33e3074dd12c32157f3ab |
| Native join.o | 0a546e34bda76caef9a6a5bf0bdbbc4e7ccd1485e16a76c056b68ba2cbb23b40 |
| CLI owner199.py | 882a7e9b7402dd972e9bf69fdbabe769f78f9a59dfb29305feefdba6a86b6efd |
| CLI screen199.py | 50dddc9c419e1b6c949b294fb2ad8464982345316666dae0649c59a428ffb617 |
| CLI tap199.py | ffbd7835e22c519a1d92a48b631342dc8913e4ffb1ed0b36c5bd74fa774d6778 |
| CLI saver199.py | 18fa32317ca396e7244568bd131e36f4d9301fc65c071e8bca25551fc992c4fb |
| Air 111 current-startup.json | 9bd00d307b3c2ef425d5c6ab6cc9110588956d31eac8788e53e682e8f736a505 |
| Air 111 current-health.json | 1ab9c956fd1c8dedfeef5f722d484e43602eaefb5b286bca51253112edd4464e |
| Air 111 owner.private | 8a1081b5cc3526a26fdbb1c67510bcd4f4532d3567290a2a27ec6e10555d4f4f |
| Air 111 final.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Air 111 connection.private | 7fd5d5be97e7fe98454c9c8d881f7babb9594fc8112ac57ab42ef71d701a462c |
| Air 150 current-health.json | c5592b6de7ca8a0b598934acb4dd954126a0076156c1ad1ac311d9698610b917 |
| Air 150 before.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 150 after.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 153 current-health.json | 7c0bbe9521d871fa41ff4bb6d40f9badcf680df48b61095a7694fa8f14f49cf9 |
| Air 153 before.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 153 after.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 153 web.private | fcbd7c01ea65efad7e1aec576f6f0b8410a2fb4caf8798c85406d055349fc51c |
| Air 155 current-health.json | 046d25424c9496b511edcaa4338cb902c03d6a45c79bdb3b374b08fa72ff87c9 |
| Air 155 before.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 155 after.jpg | 469f1ec2f50b892095c572dd691f1a7bf922e9493dd54e15ee01b5e93470e20a |
| Air 155 second.jpg | 86031e63cf87828b0f6b26d08f466efdd207aea6ec42af9b7708d3fb5490d614 |
| Air 155 tap.txt | fe82f1ef1d98c6208f07319bf5bf9d3c961c40d60a4df72c68f316d1df2b0d8c |
| Air 158 current-health.json | d5c6b4328d6aab06e5dd311fe7c40f8e529b3ce76d29edafe68d84163f328a26 |
| Air 158 before.jpg | a5874bbc3d062c34092fdf679ea91ded5a44bdbd93a99aaf3151b5e9a15a9d0c |
| Air 158 after.jpg | a5874bbc3d062c34092fdf679ea91ded5a44bdbd93a99aaf3151b5e9a15a9d0c |
| Air 158 web.private | fcbd7c01ea65efad7e1aec576f6f0b8410a2fb4caf8798c85406d055349fc51c |
| Air 161 current-health.json | 42ec0652b838cd6d994e91811377dbf3320c8277a972d3fd955cbbfc94721113 |
| Air 161 before.jpg | b75e86996065c76996776f79e6f27029b8d78158b1c7d963718cd01327f5000c |
| Air 161 after.jpg | 454ac772ea59abcdfc81933049c6bb5417e02a3c3b4c3019be8dd9771bbc745d |
| Air 161 web.private | df7f333cfab0bde59002a6dea252932d37e84dc3d89f3b6be17286dbd1e924d9 |

#### Ask the retained Linux client about the Windows Apps009 interface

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

| Evidence | SHA-256 |
| --- | --- |
| guest/PlayPipe.h | 4f3872599abbd8593022d73f548e915d2c21b9681a0d5ad13faec11a0a555cdf |
| guest/PlayFactoryWire.inc | f477788dd9839dbe146896eb0f4442a0fb8d1cfc1105b799f1cad4afa38e098c |
| guest/WindowsClientView.inc | bb62f550af9a8930701eb3dbc26d752e8d9bfa478bdb008822661a47b6cdf704 |
| guest/windows-client-probe.c | b038d2814dd6262cf5cc30c4709627877fd782401244f7b90ac8f415f6f5121d |
| app/WineClientUnix.inc | 4503d544dab9fb4a579c279869fb805f15bbb8074e58b3db449976aaba9d66c9 |
| tests/pipe-control.c | 6ad754ee05b63f841bd5118dbe67fa1e0c828840b95fdde8cae9b69d5f50746c |
| tests/client-unix-control.inc | b83224b2abc63e13473882bc619b5e859a72ec4c3ec79c4f6edaf341ea6ec897 |
| tools/client_unix.py | da02adf4aba33dd018815f9aa64653949ca1bd6685e45462e348239209fd3ad4 |
| tools/test-client-unix.py | 927621de921ae2361945e1a527719bb763661b61cd7959ef08e6c0bd1dc359ba |
| Input entry.patch | 588f82671f661678641814353c9b594c22b7293fb289f9419223950367de9d07 |
| Input scale.py | d6a2357307730a66c01902abc5144ce78f6019221c298b7fc659de5379c9a821 |
| Input pecross.py | e6fd26af36bab31014f18a3743a907282a5ed089b1f9f30fd162b28d6d46ffe0 |
| Input native.py | 1da33520ab31f7bc18882bb4b826959b1aa7dc48488d1e9a87c5ff83d88ab4fc |
| Input guest/PlayFactoryCalls.inc | a8afaf0bcd9a26f6fbe37bfb664fabc794680a350d95294b944928d4130619ea |
| Input guest/LoadedClientFactory.inc | 623db383320fc9c2b3583231ab65991970092adbbe974df4e1893754ec7a90a1 |
| Input guest/PlayPipe.inc | 310b5f8be4dde25699cb8f84a9223aab00bb24009a748cfe60a98de420b91f67 |
| Input guest/PlayPaired.cpp | 1ae97d0d275fd9745ad4161a0e7984b2bfe83c603acb5ed6c4e6164e0d35ff54 |
| Input guest/windows-client-probe.c | b038d2814dd6262cf5cc30c4709627877fd782401244f7b90ac8f415f6f5121d |
| Input guest/compatibility.c | 4d99b9365c2e8db52c16b17eda5ed301a2dda54d74957b617e9021d94e7af3a0 |
| Input guest/steam-launch-sdk-observer.c | 3f915b350dccf43bf50b3eb4cc87a828ff6229b8ea0875270190212633ca3f47 |
| Input guest/glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Input app/AirPlayQuery.inc | 45c2740af62613c3d54e82135a0b569fed4d411817a2564002a28f71acbb08f0 |
| Input app/WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| Input app/WineClientSelector.inc | 51b68e9b1b61578ea24d8d638cd562b57146635bccea6010c4d6c9fa4e527e77 |
| Input tools/pe_entry.py | d3944ded690562c3b57ea447095ed3db71cacf3f734cd158581f7ebf46068911 |
| Input tools/client_unix.py | da02adf4aba33dd018815f9aa64653949ca1bd6685e45462e348239209fd3ad4 |
| Input tools/client_loader.py | 336eeb7789ad4f887fa5030fc57df5f9961d2d22af55d61bef856ae8676f2eb0 |
| Input tests/entry-host.h | bb51fb5f84d3112db3561dd0b57b2b2d027044083f4bab250e551ddc933629b6 |
| Input tests/pipe-control.c | 6ad754ee05b63f841bd5118dbe67fa1e0c828840b95fdde8cae9b69d5f50746c |
| Input tests/paired-control.cpp | cd6170703a08375218c234ee9f1f47cd701a2a0081848a839d5b214e975fed44 |
| Upstream LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Upstream steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| Upstream unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| Upstream unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| Upstream winISteamApps.c | 9925860d35b29cbf9010a4e092d2b0b1cca66133acfd4e561984bb91a8d71aaf |
| Upstream winISteamClient.c | 36a267e4bb3e290eee5f29f0fbbee3cec6bb344681edcb6091a3e62be186be50 |
| Upstream steamclient_structs.h | 8a8a761d5c5ace2e041043ba8756875e50ab63af16fa3410da36e678d659e688 |
| Host PE | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Paired Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| Paired Client017Fixtures.h | 7d7abc65b9364b16440b9b3c1efdb6549818ec80cd8bd2aff453fc8083a03438 |
| Paired PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| Host host.c | 744efd1a3947b759ca698a321f9e38a613b4fb985cd9b0574d1d7e3eddebd86f |
| Host host.o | e24c922e8e8506e497eaa6e019009f6dbdebc006fb36ba623998aabc9de5294f |
| Host control | 8fcff021a373cb795f591a951b11ec91b943f1d0cbacca52a0835a1bb34afa8e |
| Host selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| Host ClientUnixTypes.h | 3eb82621bd1918abd257dc2f56e3d9f7c7d0570c5bd10cf62a6858de9c36860d |
| Host ClientEntryCalls.inc | deee39a20f114076ee46217bd83b375d75d8a2f2880b61f1c0a0e82fa388bf63 |
| Host PinnedClientCache.inc | 4e176e5ec7cc7f30a7864a1cc2f3725572a80a09ed83069847157825ca5c7e55 |
| Host lsteamclient.LICENSE | 80fda9147f8ee707cd18d1d6d71b307063fa3a02057a7c789de47f7c003510f1 |
| Host results.json | 960bfaea5f57b0398ddede4f1153f204547dbad9aec17ec41cf2d7fd9ee0ccac |
| Previous checks host1/results.json | 960bfaea5f57b0398ddede4f1153f204547dbad9aec17ec41cf2d7fd9ee0ccac |
| Previous checks prior88/results.json | b827a7ba6593bb6e0a2457280f8050bbcb5f9363eb5ace7f12cbbfbe26ee7bde |
| Previous checks cross-bo4dyx6d/new | 7efe915961a09692a11beb7c1ecc09e9c18bf3196c49fe4d48925b0c2579fa80 |
| Previous Air inputs signed-map.json | d0faaed9c54db76b11b1e756aeb508a06523e89d77e9c4ac130386c236a45350 |
| Previous Air inputs owned-title-path.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| Previous Air inputs ideck-madeira | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| Previous Air inputs lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| ARM64 previous | 9f86d49bfe41f967751a24e701b9b2dd0222604cd0786b9f0a7c868cabcda35f |
| ARM64 new | d0a61c1ff4b5794075fb10359f6bc3d813776d20e4051c97126a5731bd0d5da1 |
| ARM64 again | d0a61c1ff4b5794075fb10359f6bc3d813776d20e4051c97126a5731bd0d5da1 |
| x64 control ideck-lab-rounds.exe | 56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0 |
| x64 candidate ideck-lab-rounds.exe | 340562fa3138fe0b92cda544abe802f4a392b5f4321bdce18197455f3becdf8c |
| x64 repeat ideck-lab-rounds.exe | 340562fa3138fe0b92cda544abe802f4a392b5f4321bdce18197455f3becdf8c |
| Wine virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| Native virtual_ios.c | c7fa34e5b676bcf3bf44a01e6b1b3476858c5ef94d79be0c27169e5207024284 |
| Native virtual.o | 0a5898ed313c9c685fe9c83a2a1ec6a32c91fa573b5c5abed46ed69d583daa02 |
| Native LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| Native LabBridge.o | 3e297ccce04e4ff1ca5a4470912b3f66422c2bebe627d695c7cbdc261e80c25b |
| Native WineInitialJoin.c | 141df59dba149200ce346f4b8e0840ab38ba3245dee33e3074dd12c32157f3ab |
| Native join.o | e6250d03ef26fee8af5a2df200298a7fda1df77123afbdedd7f2410921a1788f |
| CLI owner199.py | 882a7e9b7402dd972e9bf69fdbabe769f78f9a59dfb29305feefdba6a86b6efd |
| Air 191 current-startup.json | 9bd00d307b3c2ef425d5c6ab6cc9110588956d31eac8788e53e682e8f736a505 |
| Air 191 current-health.json | 044aed437e2da9975e0ad961a91c92a4eb24c87b8bb3262d6e4d7e37f8efb2c8 |
| Air 191 owner.private | 8a1081b5cc3526a26fdbb1c67510bcd4f4532d3567290a2a27ec6e10555d4f4f |
| Air 191 final.private | 2d7da5955cdfff798c18f231437d1773de6b7b79db61dc25be1b1697c7de3e9b |
| Air 191 connection.private | 7fd5d5be97e7fe98454c9c8d881f7babb9594fc8112ac57ab42ef71d701a462c |
| Client exports unixlib.cpp | f911d83bf6b161cb77154a90fb97c1e6863fc2c5f2467bf4c9cb98ce26f5ce8b |
| Client exports lsteamclient.spec | b50dfa66485c9aa99018915e16401c350da68a315580adcd226efe9146ca6cc3 |
| Signed PE | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |

#### Bound Linux SDK shutdown and Steam input recovery on one Play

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

| Evidence | SHA-256 |
| --- | --- |
| Scoped app/LaunchProtocol.h | d6719017716ec0e06e228380787c5f061a82e03c0a7a67cfb896b96be8a8ef49 |
| Scoped guest/SteamPlaySDK.h | 6528553039145f227fe6777958317b35205148eded37a894039b0a11da51e2df |
| Scoped guest/steam-launch-sdk-observer.c | 15e4c60e74add53f707b3a177148b959f1a5d323f301209009669dcda0abec19 |
| Scoped guest/compatibility.c | e793b1bfa0a96d83dddc2995716ada59da4bceec1e2fdd6739a88b49830af4e8 |
| Scoped app/AirPlayQuery.h | 4389dc49248d9fd829d68011beb4b0e40cbd3ab40470b593b57d7b485d389595 |
| Scoped app/AirPlayQuery.inc | d7a5f21a1e8468322fcaf59073e60aef08e4b0bb6e3e38131b61cf23f3638404 |
| Scoped app/LabBridge.c | 6a5bf96e003c1eb5129ab8fc0c75e96ccc5ebe2df6042cce3027a26a3e33a45e |
| Scoped tests/LabTitleClient.swift | a0c68ef1a765db6bc125b1b7eb229592025e9c50fbbbff6166826c28af3b9268 |
| Scoped tools/test-play-sdk-lifetime.py | 7369bf9183fd0fb045b91eb8a3f3ddd0d8754edf2c8468232c8042883eaef307 |
| Scoped tests/play-retirement.c | 599ab45ae55c963292ec905c99c2e9a6e1a8a5f0461b57033221bdb3defe9930 |
| Scoped tools/test-play-return.py | 3286ec364bd75ea8341c935e1f5253ac5613e5cfa4e2d5020f8f7e3cdba9e0d4 |
| Scoped tools/test-play-retirement.py | 423fa6159c8882d22071ad152385fea68270f193bd07bb74adb9e94b37fad762 |
| Candidate app/AirPlayQuery.h | 66a7da65645e71038d84e34831eccaa13bf0433072e86d84960dcdf1f9c3e491 |
| Candidate app/AirPlayQuery.inc | 7599406c2fcb73d1e5a1ca3c7298d06b4b35ce655a2623fdaf4d0b00f420dc0c |
| Candidate guest/compatibility.c | 8b9caab0a23331a4bf793d31b92009f18dda1b23b8004f62287c4bc4f3e596b5 |
| Candidate LabTitleClient.swift | c8d06c4406c086bfa490c42a9d6c61bc26b15a19d4817936a1c24b48f26c3c4f |
| Candidate compile.py | f76c598704f27577b309607374ead131d11d836f7c7d1ed349b0e68b8886db2c |
| Candidate swiftcheck.py | da266e99668a0c3bb1a08afe74881e63132bf1553d60c980c3f264bd9898340d |
| Candidate cross-wtz711i6/window.runtime | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| Candidate cross-wtz711i6/new.runtime | 67f347f7b5f5cd617082586af50f180f1816e84622c07bea55e6f51a2b8b8f08 |
| Candidate cross-wtz711i6/again.runtime | 67f347f7b5f5cd617082586af50f180f1816e84622c07bea55e6f51a2b8b8f08 |
| Candidate cross-wtz711i6/LabBridge.o | 3dcdd91c80c944ef193b2be11e50647911f8214de4b25b76bb8cbe44bc4f97d6 |
| Candidate swift-szfexi2m/summary.json | 867126dbd36eed7e908cdec37d970fe1f4ece8aad1eb70774bbf1a810328295b |
| Candidate swift-szfexi2m/typecheck.log | 34f140f7a2cd5d6ef9585d2b470cc27bb56df1c66db3972da6c023180462ab07 |
| Candidate standard/evidence.json | 9d40af89bc63e275c5a64cbaf87c2ba35bc32caab50a2f45e4e1cdedc9bf1563 |
| Candidate ordered/evidence.json | 816124ef1fd3cc3c917a9c6ee42e90c28b862ecd1f88d1f7897dfc45ecbbba4b |
| Candidate regression/results.json | ab2c41be1ade159b8b17d4514c0ebcb87d3b0684a064132f3b92ed86d75815b9 |
| Candidate worktree-suite/evidence.json | 890b1cd6242c07d0622eb4d16db55a697fd7cb931e524ec41ce4e7c491e8c7ec |
| Candidate worktree-swift/evidence.json | f6a9237a40e092ae50473a34d4cbccfdcb53e9f50264ddec8d75c7176c23474f |
| Candidate scoped-suite/evidence.json | a212caabdc1e7b5a89c6789de3df63575e8df6600f359b990a1939cbbedbc683 |
| Candidate scoped-sdk/evidence.json | da80726205bf11b0829c3de2df319fe560bfb909f99b819acd824a1dbfd9c2fe |
| Candidate scoped-swift/evidence.json | f6a9237a40e092ae50473a34d4cbccfdcb53e9f50264ddec8d75c7176c23474f |
| Original preparation.json | 8971c3e740e1c95accef8173be8402014edb725f7e01f2eb78f8f3a68aa198eb |
| Original signed-owned-control/receipt.json | e57dfe6247d298cd1b5ec5b428b2472d6d05b6b206ef1b8ec1c3b1644f927902 |
| Live current-startup.json | b84bb79b269f47051ecbc8982ad07c83a9371f67bb633cadcb18ddd031f2396a |
| Live current-health.json | af78c0f700368ff100c76e535b0495bb4d821d94666e8d35494a3399d37f3ec6 |
| Live terminal.json | d523f909e161717582d3af053c58632a825de7f19f24c02749112822348a03df |
| Live connection_log.private | 4262f4ad39405cf6c7cd496a97fff01bb41d523747777558469f91652412ec9f |
| Live gameprocess_log.private | 52229f38edbed066d735be4e99540a0e202fe0f44b025b240c32c1416b559d32 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| Linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| PE driver | 01d3738f04339f3144698bafebac96061649e431dc1f1dac647cd3e99048585c |
| Original ARM64 wrapper | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |

#### Air 4 Build 213 idle display loss and retained viewer command mismatch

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

| Evidence | SHA-256 |
| --- | --- |
| Installed preparation.json | 8971c3e740e1c95accef8173be8402014edb725f7e01f2eb78f8f3a68aa198eb |
| Installed signed-owned-control/Madeira.app/Madeira | 102e7acd9e64a3d17488807512a21e37821e243fd2471bb6b7f5d1115e4fd7dc |
| Installed signed-owned-control/receipt.json | e57dfe6247d298cd1b5ec5b428b2472d6d05b6b206ef1b8ec1c3b1644f927902 |
| Installed libideck_linux_frontend.a | 3acb1d78d8f15b27a09ecfede4c2c0d25e88651ddc478991bc7314698fd301f9 |
| First wake before.jpg | 46d84e13c0a2665b10a2346b396ac0e00d7956a3c4eab2679789efe10ae8983d |
| First wake second.jpg | 46d84e13c0a2665b10a2346b396ac0e00d7956a3c4eab2679789efe10ae8983d |
| First wake after.jpg | 27e74b749f9af81aa172b800c77f05277ce6556a42643e27100916ff45ba2578 |
| First wake current-startup.json | b84bb79b269f47051ecbc8982ad07c83a9371f67bb633cadcb18ddd031f2396a |
| First wake current-health.json | 64c523fd957e717ac4082e2922344ac94231ce7c9453043cf44d8a1d60155725 |
| First wake one.py | 9afa42d01581fed3598d8bf88b3d4c5f99c3cbbd078875efbcfb1a6029406655 |
| Before current-health.json | 6d7f94cc6b6a78cf8d22842a3eacee8fd279a420efff6ef9cf4a5f43b0626ca4 |
| Before console_log.private | 0aa3f2ab700ec785f4c441c59cbea369a137660e37efc25eee3e95d43135fded |
| Before webhelper.private | c0299ee860e6c247973e80ad2dc20189b60eb24d421e19d4bcee3ccdf847d7d4 |
| CoreDevice refresh.private | 308e886b1198920bee8df896c17f4ceea374275cfa2a084521dc0e48e7f2c983 |
| CoreDevice display.private | d933f7665cafc33920d4afe49d29fdebb6c7408a76089ba5c6b9187326d693cf |
| CoreDevice end-health.json | 6d85f30f3a6dfea07a9df7916acc0d18f37d0645067688436670c474a8a6d936 |
| Trusted USB current-health.json | 603ebc5d2af807e0017a748b58f143a0fa56dae23730b9e4d98ae3f57562cf84 |
| Trusted USB post-health.json | 4637c6e0c47806ff106a9eab0838189318a03990d99861ca52a3f636b255db66 |
| Trusted USB display.private | 2f1131f3c7a61b94608fae97ab95812c066c0bd15117c1d6911c4707eb686740 |
| Black X11 state.private | a3d6ed54d90c47bdc603af69a172a7331cc1731ea977284d349d5536340cfbd3 |
| Black X11 current-health.json | ed6173bd490af9387b879f499493ea4a9f2e251c8d74cb8262fe32159e227536 |
| No menu current-health.json | 8107fb4ef30ff66a2994c68f2d2db1d59e6ae5db8957f5f86cef6664b0c21db8 |
| No menu post-health.json | abcfe3ba94812ffede6d299455de1a2a9763dcdaab3d90737cb6313cd6251787 |
| No menu webhelper.private | f1db0c85aa95647292cb2cd632588a432d161cfecb209c0a7e200278ba221f9c |
| Back current-health.json | 2ec4f4561d3428dec230c03ebb13372cbf2fb8a501ceabbec9ce2920ce28cbdf |
| Back post-health.json | ef09565333acece6bae5b8060c63b61d16431940e64c7ec604dd2c2e4738a8cc |
| Back webhelper.private | 80367c2a154d7cff1fe8ef131c73b3ba34a1ff22c1232914559e71b40af82f13 |
| New BPM after.jpg | 035144b71383b53ba96884979a11ae9d3fee7f485107bc37608cde3f8447d897 |
| New BPM current-health.json | bc005efdc4871a7abc63c368dc0e18b60b1a8b9ea55714f89a43bd7e88b9b716 |
| New BPM webhelper.private | 3deb6e6c83bc29450a27f74786f67e1fae4ce9bc801159134b89d6d446c97183 |
| White after.jpg | 035144b71383b53ba96884979a11ae9d3fee7f485107bc37608cde3f8447d897 |
| White current-health.json | 878b70b001d2f405804513db6a22e2e90f3de6ea6d644afab403054b6057d3b0 |
| White webhelper.private | e678b8ad9406f3448186cfc491ae1f4c9bf850dcb7f4934b3ad94312a96a8c6d |
| White connection_log.private | 4262f4ad39405cf6c7cd496a97fff01bb41d523747777558469f91652412ec9f |
| White gameprocess_log.private | 52229f38edbed066d735be4e99540a0e202fe0f44b025b240c32c1416b559d32 |
| Transport notifycheck.py | bb982431301e55fdaedb52972f1ef8464965763888dba02807ede803a1e520cb |
| Transport menucheck.py | a4c7508167642bc73bffff4be1084da2f931538a85b6f2a33164c9e3509a4fd2 |
| Transport backcheck.py | 50782b03127ae8881d1aad8df9e194e5b6399b1d1fea9777e6a9bf130c2f3a3c |
| Transport post_refresh.py | 47787369128d51938d17d35d96e596de9db7e3819264f8134e593d46e00140a6 |
| Transport post_menu.py | 76e54d82d02967a2a29f52b231db2f872f470d293be6e41f3413fbe1503c59cc |
| Transport post_back.py | defc239f207abd78d2018e25c7c14e66e761bba483f8f680c89eb2719ab773ee |
| Transport notify-install.private | a14d91f1189a6610c847337b1eae479bf2680c72d6277645838b35a1e0ab15cb |
| Control viewer213.o | cde1fc36f4fd47f107c03dab01003326a5ed5c11ac18ad642f75e349196ea20b |
| Control kernel213.o | 62188fdabeb4e4b463fa4a8b08971d35f821ca3e8a74dc01e7c1d41b5c5f3b97 |
| Control viewer.py | 278b7d8a76118c586924941c5bcb521875fae5cb899cbc73cf8bbd81f9fb7c96 |
| Control viewer-hpmim33n/baseline.o | 96f47823f4aeb8beaf8cc7254de009eb3523e4c969902f6718f4df1b9379d854 |
| Control viewer-hpmim33n/menu.o | 27d8078dc1189a7daa55a12792e7ee2ebe0e0a8e6ad86da54f3dc7d45a5eccbe |
| Control viewer-hpmim33n/LinuxSteamViewController.m | f00174a06c3086a1f0d37025d3f97da677579d09b9ce0b825d631c178bdedb6a |
| Actual viewer source | 4a98576085765eb9791151c73bfe9cf28583f9ebe5e7d031dd88e53e2430d0e7 |
| Working viewer source | 8349755e4409ad005d3fb58cd6385b90579645d49fdcd8d83e8fed8de35790d7 |
| Telemetry source | c1b8f56ffa413ef801f63c060302a638c358d8843b7ee36ac0fdfcc197482276 |
| USB notifications | 702dc17d29d490553f5529c8c4636019caa1795373fb77b4bbb7764546d2e22b |
| White refresh display.private | 6255aa1246c9214b58d8e9732d31536847f3b08a65fbe2307eee2302a9b186f4 |
| White refresh current-health.json | 8c00dbd37efaf6e44449afc5d4fc2cb2b250852df9ba1cdf672beb2cce26f937 |
| White refresh post-health.json | 5ad816a6886156253a0087cd562b33ab8eac55ee08dc7a220af36edc9283afee |
| White refresh webhelper.private | ebdc5cbd641a72f264ecaf2c183802a4345f6efbfe769af0da26dd3caf96db9c |
| White refresh connection_log.private | 4262f4ad39405cf6c7cd496a97fff01bb41d523747777558469f91652412ec9f |
| White refresh gameprocess_log.private | 52229f38edbed066d735be4e99540a0e202fe0f44b025b240c32c1416b559d32 |
| One shot observer | 589afd87779c4ee270100355ac17a48c410d6443a61c78d39dddf26f4cf77b6e |

#### Air 4 Build 214 opens Big Picture and Installed Ratatan with the existing login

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

| Evidence | SHA-256 |
| --- | --- |
| previous executable | 102e7acd9e64a3d17488807512a21e37821e243fd2471bb6b7f5d1115e4fd7dc |
| signed Lab | 0f233005cf184e1c9e9d9a6c0c03e9b24dd291528c7ff79b95079ab063bd9c02 |
| signed JIT helper | e64adb8e3281c9e8fc0614fc42b55e196079360e99d4a6144951aa59eeaf05b3 |
| ntdll aarch64-windows | e97f6511d260ad50c8307ab00ea26e2e7b223786ef5c7220b5c564cbd74a1961 |
| ntdll arm64ec-windows | db85a43627162de1bc17d35cf3a4bb6a56af90e05afe37a368efa2350ce12410 |
| preparation.json | bf67637af20d175f45f2d06291862546e99341ab1221fc317122f363f47d6984 |
| prepare-evidence.json | 60e2af1e3255d5978347ecb0f82a5b0988edc4ae7bfc5488c651d5cdabecc2a8 |
| package-validation.json | a3f03e029e42931f36b82fa269fdb34567dddc1a14dc22ea6a4aa48b6e8cab85 |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| libideck_linux_frontend.a | bbfc1242ee1072e6a60c96eda5939a9f3de3fada5f45050577039684d23c6758 |
| linked-text.private.json | ed04a8618132207c5e7e6353b22f350c057b83076a335977fe711c996afed73f |
| signed-owned-control/receipt.json | c3b5a04ba6151af3811ec600482304538774bc503a5e0defe6a35c07429450de |
| LinuxSteamViewController.m | f00174a06c3086a1f0d37025d3f97da677579d09b9ce0b825d631c178bdedb6a |
| LinuxSteamViewController.o | 27d8078dc1189a7daa55a12792e7ee2ebe0e0a8e6ad86da54f3dc7d45a5eccbe |
| assemble.py | b2799d7231aaabf980ce8c83ab57ef0287345e04eebd05426b8389f9756e6b86 |
| build.py | d68cd050ee31edcc5a9599c67e1a3f6e753eff5b09917a3cb9fb030ee6fc2abf |
| native213.py | bd4bf96a26416437134b828a82caccf38135d41a7d5e93590ad71448c7ee6e06 |
| signed-map.json | f94381ef7904672572e5edc8d8c588a19de9ce034269e40c6588ef3b45255517 |
| unsigned-map.json | a549bea1c45ce8a7b3ca9c58597dcc870fb8346fdcecc6758aa059498a485e3c |
| owned-title-path.exe | 01d3738f04339f3144698bafebac96061649e431dc1f1dac647cd3e99048585c |
| lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| ideck-madeira | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| checkpoint tools/test-cli-navigation.py | fc985828bf40ea445d2ca1e489723d232d7d2e9ed4e9ffade12b190369d950be |
| checkpoint app/NativeKernelLog.c | 7f36a924e0905464a0f2221c35fa3d1c35e6d107d8cd4eab9c3e1215b20b25da |
| checkpoint tools/post-lab-navigation.py | 071c60e70ca1a36af367de2b989178debfc9debff2ebbdf63993ca47b29c2212 |
| scoped evidence.json | e32cdf3c5a9e056bd7412ede60f58f0edb542062fed318e34d3b3f890f2bba30 |
| scoped control.log | a9aa08c94dfb35842965f31a5457264e8a26e1b7ec1a117da69738b43991e9cf |
| worktree evidence.json | 0be806a0ebbc9712ba868a303eb7385cf5afd07676175633928e493ee21ae2ff |
| worktree control.log | 1a46c3da75fe9eff86c899d593b0ef7a7c086f7b899220dd1f2f9b78ef011bef |
| sign-214.py | dacd6bd5f5d9597f7ba73d29883cf878c01bcf26dee3c7d9a77bcb83309ea772 |
| verify-signed-214.py | 8f81453b42034a40b7dacd56badc835fc155cfc1a8dad020850bdbde5e468c32 |
| admit-214.py | 7c445831fc21c8bb6705e9162ebe25b576c0cf4a04043d13d435dce027b4a4e1 |
| retire213/post_menu.py | 76e54d82d02967a2a29f52b231db2f872f470d293be6e41f3413fbe1503c59cc |
| ipa209/Lab214.ipa | e9f4e22f79ae67b0c0b62a08421889393f2ddb095fac17047ba039bf693a52b4 |
| menu214.py | d8d1ab87457a38354995eb70e02bdc30fab6ba8a5ce62a736e8cd8079967e04d |
| tap214.py | 154a1248ba1f61cd303f360ebaa8252daa0b36019ba7cd27c71d346fd725c480 |
| after214.py | ce4101e9e4b2d692e3a1e958d644f2125e5d9b51d2e8298f02fd9f9ced843aae |
| boot214.py | 9aa1f8dfe7269f0a4ab1565de99740e0d1bec06eac2887f457626cfb92f65f23 |
| 213 white current-health.json | d106e1529d69a9a18435d141588d5d5123069695c264859c72d0965c2838ee50 |
| 213 white after.jpg | 035144b71383b53ba96884979a11ae9d3fee7f485107bc37608cde3f8447d897 |
| upgrade last-health.json | 888c7662691986257cc1578242a7fdb5f1bb96cbf518e6a57944adeccaca2eb3 |
| upgrade last-startup.json | b84bb79b269f47051ecbc8982ad07c83a9371f67bb633cadcb18ddd031f2396a |
| upgrade manifest.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| upgrade upgrade.private | b9f3e720b7b871a244c91477b09d428f9806ff946b0fffacaeb0e5fbd5f16b83 |
| upgrade version.json | 02d338ef290afe059b9b3c83fa937553cec2e5cf67b3636dba8c4fa270885ce5 |
| upgrade after.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| upgrade post-owner.private | 4f53cda18c2baa0c0354bb5f9a3ecbe5ed12ab4d8e11ba873c2f11161202b945 |
| activation first-health.json | 1098f0ee637c5f935396e36088fb65de404de3af8fce49e671e16442755851a7 |
| activation first-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| activation launch.private | 6e186d5945aecb432f382a52effb27c96d0071f470cc80b4a5b2187041da1507 |
| readback current-health.json | a5075806fc22bbf19291845008ebf4896ed9e8a4692f3da3fd1adbab2fb501e6 |
| readback ratatan.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| readback ideck-madeira.private | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| readback libsteam_api.so.private | 6010ff5049f0154a270092cb93729f1fc691d28e3b8a6f5fc6f8fcccfbd1e508 |
| update bootstrap_log.private | cc15ee8c64ee48e229c2260cd7ab17fa166dfb177db3123000074715d1235baf |
| update current-health.json | 4ccbddf2d683cb17f0507157bc67f4e9d675891b10cd186a5b96b31bfcb4349b |
| splash current-health.json | 3496766525a5da24bbd93e5c4c9d75c64c15492b62c2ef10265003ce11776a88 |
| splash after.jpg | 7b63ce236f216546642192ac0fc270a453f09c9de856b0d44972c277f71712fa |
| splash connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| splash gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| home current-health.json | d0d850d4efac895434520fad4eef4744fbac2abc9981e938f470909ec3ca20a5 |
| home after.jpg | 8649652e90f19dc29e0e68688b2cfb4991135b7e0f05e14bf1e5e9f93de82a96 |
| home connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| home gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| F1 post-health.json | 9c47b9e2af5584530cd01e8c32535fdb478e7206c5cd658190f66f67fb73da57 |
| F1 transport.private | 8110a5e4fedab8a4837e4038bd0d87385c8ed064e8152ec10d955a7f2b908583 |
| transition current-health.json | 48ad9ed2d0b0e8a86a88b59cc97aaae85e4597f8fbe55c98883dab0b08382641 |
| transition after.jpg | d5b86d50033253ebb99005d7f515da8e356c51947e830473de878fe837f8de61 |
| menu current-health.json | 197a314de455defe9a15e62d5626b4717042ca1837f762a371633590b5019a03 |
| menu after.jpg | 641cf9175169a76b64e4cc4bfc0a036e30b9400f18e1ff5f21cd93a4441ff1b5 |
| library input current-health.json | 6893bad8e562fdc55317286ddf8fed43c37d7dbd52ce6e598825f826ac9db120 |
| library input after.jpg | 4bba5107f39bbf8c1b5a66ed4df3f5da974b0691a795d80de6c8c64f272384c8 |
| library input before.jpg | 641cf9175169a76b64e4cc4bfc0a036e30b9400f18e1ff5f21cd93a4441ff1b5 |
| library input second.jpg | 641cf9175169a76b64e4cc4bfc0a036e30b9400f18e1ff5f21cd93a4441ff1b5 |
| library input tap.txt | 326a4ef59ad000a2508171effff996fa62cd96196ed1ca8e640dac03f9cb20dc |
| Installed current-health.json | 769dc6086974c3ff16b1a81a4904de37a171014421d58ea986758292488e3b9a |
| Installed after.jpg | e8455009ca3c48eb226d9a1408a495ffe0d9f54b901ae343cd1b8d71698363e8 |
| tile input current-health.json | d16c6a9f29203aa0f68129fe059ff04d82516b519ef2a2e34c1940c35055b932 |
| tile input after.jpg | 5e1a163d72384246795b4a75fb94819fae7d25d9e8564e92fda9a28da6421ea8 |
| tile input before.jpg | bcbb56559a8e7d9ee7f02cdaca3a6c5289b04f8b1f982810bb949e358099c6b5 |
| tile input second.jpg | bcbb56559a8e7d9ee7f02cdaca3a6c5289b04f8b1f982810bb949e358099c6b5 |
| tile input tap.txt | c46ac8ec667792ac015f9ebfe923ac384c43f17a01439adc711f17bc78e76864 |
| Ratatan current-health.json | 5aa6e986310431e04d3a72e02d586fa6c4d7101d6ee4ea8dd54130018b41f330 |
| Ratatan after.jpg | bd08ddbe636eecb7516b89dc2918f964fcd2903e4f14f03b7f2d50cd6304d1f1 |
| Ratatan connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| Ratatan gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |

#### Hold Steam input when a Play pipe or factory fails to close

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

| Evidence | SHA-256 |
| --- | --- |
| Air current-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| Air current-health.json | d9964b0c2d1e33409945847fbbbd1c682ac3968c965c80d5667715bf0f96a48b |
| Air connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| Air gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| Air owner.private | 04d2416cc814ee7a2efc1febb21550e2c86c443f0d0f81fc87a8b1c060fabb4c |
| scoped guest/SteamPlaySDK.h | 4adbc9708aae11e8583ab12f221516effae3f753b0354a42f1b629734a5924df |
| scoped guest/LoadedClientFactory.inc | 851a70d2f1bb0d19d46f1648c5447d362cc11f3446dafa1000208b1024e53b6d |
| scoped guest/PlayPipe.inc | 9ad86e3bbe973da274d3bdd85eb6602db2eb7daf7678d2841d08856f3d48d353 |
| scoped guest/PlayFactoryCalls.inc | 4fd2d11ae5db3c7326deb9c06ad312aaa5804e6fd3dbdc3fe43aea0f63031288 |
| scoped guest/steam-launch-sdk-observer.c | 931f5cbf0dffe063c50f5261eaaf4a2f3f35a7a011f65798ead947b9ebfad6b1 |
| scoped tests/pipe-retirement.c | 153cc9439f1d7c4caf54fbdef1722840b6b392071fb8bc574fd32bd3cde5fc8d |
| scoped tools/test-play-retirement.py | 7ff5ddbd338280f071b94b0ed5f7744fc67790f7223372de7f705ac0c60a7fae |
| working guest/PlayPipeReentry.inc | 0ac5220aae2a31d21d94af71bca8dfc186d2e7e93c065bc6709f33c1017f304e |
| working guest/PlayFactoryCalls.inc | 2027f5160ec81eb4cf3ec76c52805c5b5dbe0c1a4b209927d6cf447e5d5244da |
| ARM64 window.runtime | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| ARM64 new.runtime | 60a29fea2b741efe223b5ed349e3f2f0a5f8322cfd42ebdee63e3fd1148e6def |
| ARM64 again.runtime | 60a29fea2b741efe223b5ed349e3f2f0a5f8322cfd42ebdee63e3fd1148e6def |
| ARM64 new | 7935ad10fda395a1af21fa485bf5abeb2d423a65c4a74e9c33093c3066781eed |
| ARM64 again | 7935ad10fda395a1af21fa485bf5abeb2d423a65c4a74e9c33093c3066781eed |
| ARM64 new.o | bee66ce667fbfc20f1159f195e2c38d2cbba8665ced7fb40e4ca856560c58e27 |
| PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| ClientUnixTypes.h | 3eb82621bd1918abd257dc2f56e3d9f7c7d0570c5bd10cf62a6858de9c36860d |
| Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| cross.py | d45b4deb8a656a13bfec735d000e3f4a0cfc949c922415566b428c1c39b6ff5f |
| extra.py | 7871a142ea3c9e4defe2c353d3956df5be5a5e56b66a4a76c438dac719a89529 |
| nested0 | 6f473e347267959cb5310eb4059d86dc00aa1b85d40f170aa7903da185267f00 |
| nested1 | 8ad67621eb924c1368d1d6b246b70cf6fe287c10a7b9e31368de3b60144abd5a |
| nested2 | c1fb80d7efb1ca72ba4766ec950ffb58b5969b0d83d636d3d830a99158ff1c76 |
| nested0.c | a5cac8179b304fd78d03652fabbefd075d3f58f3dca9d28b7f86f8abaf6cfd1b |
| nested1.c | 90365cd96c92be9f9b8374510315b6d4b38e0aa568c98b01e0cf81b688fb1be4 |
| nested2.c | 90365cd96c92be9f9b8374510315b6d4b38e0aa568c98b01e0cf81b688fb1be4 |
| pre/result | 2f82a3eb0d07c41d60d77fd297cdb578163bdb0f6437fd39f413e287231b8902 |
| old-wire/prior.json | ea9b4e81fb595206a705aba57c9e17f6ce1782ee198b1825735e9898cb8ec246 |
| wire-result/evidence.json | 50a540e9d81012a9e4836de9eff825fbaec01988fa87af45ce2f00a29318cb1b |
| live-wire/evidence.json | 9d815f57af86d59cbf2e721b81cacebd17e02c9fbe16328229cbc31339c72de4 |
| applied/evidence.json | 9d815f57af86d59cbf2e721b81cacebd17e02c9fbe16328229cbc31339c72de4 |
| applied/control | 0b74367cf72b5b508c31ccec78590aa6f9787b1f41c14afd0e91f4b0fac8e3cb |
| applied/pipe-retirement | e6fb9aff6095f662958a6afef9cbf6082e29c69e85f06065974b8db056d724cc |
| applied/pipe-wrapper.o | 0d0952a54d04181a4faa142a359977a2f7b37e6208ae354ee873e7e7bb1ef3a4 |
| tools/test-play-pipe.py | d742360b783ba2bc8e9f717412d974e869957261904050e79a11c2e27870c251 |
| tests/pipe-reentry-control.c | af7aac00c00fc7879c4efc24c21d2b09b79f3c2c4f002632d9af4d156a82807a |
| tests/pipe-control.c | 4b1d80c540850c2d163bf4564fd56e6cb87eb74030044a9d95a1a8b0bf7801ed |
| legacy callback-scope | a0ff3cb71ddeb147e081ff07e3ad744bf9a94c72bf2f027ff71f5d2045c021f8 |
| legacy entry | 96b0d259bbe963543a445838852f6afd238c87e42e047a557a90e30fb5b5bec5 |
| legacy factory-calls | b2677c64a8cd965d8b4cbeb38179da01315ca622062e55ccdae97100e787bb71 |
| legacy joined | 80e5fd08273dbb839d6d0eea1177ced4f5ed6c367ba855fcc57c7a004c230a3f |
| legacy lifecycle | 676ed2d7b5a95fc05b994a63d67617a6fc3e124973b7cc0dd760a8c1ddc82991 |
| legacy reentry | 139ab782aa17ea68ebbd3050840866725b18271a82a4f520000f464831c3fba9 |
| legacy waiter | 9ce44a1f343462f7b782f1bdef9156ab6207c73929c3912d17a8667043474cda |
| legacy window | 1ff1d5dcfca72033197d257cf1c789da9e49030903a6edccae58cbcc76cb49b3 |
| legacy wine-pipe | e2f9ec4987c3b48c285e1070c4a3252a622551abd6a7cb84be9e1e50a86d7b5e |
| ARM64 source guest/compatibility.c | 8b9caab0a23331a4bf793d31b92009f18dda1b23b8004f62287c4bc4f3e596b5 |
| ARM64 source app/LaunchProtocol.h | d6719017716ec0e06e228380787c5f061a82e03c0a7a67cfb896b96be8a8ef49 |
| ARM64 source guest/PlayClientViews.h | 11976d7baf9f3cc72a9206683cec922b675268579ef752494dce5a8393f068f6 |
| ARM64 source guest/PlayClientViews.inc | 64a092e41f9af94a3d2c3d3cc5c81a3498c66d1535d474077af77fbd4f4718ab |
| ARM64 source guest/PlayPipe.h | 7c7bd1757954be24641240c83b63fa0c4587fbea710c82d29f753c839961d1dd |
| ARM64 source guest/PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| ARM64 source guest/PlayFactoryWire.inc | ac65e8a5c140ff11a5558cbb04bfe3b0f5b4330065d92ded365572967059e940 |
| ARM64 source guest/PlayRounds.inc | ca2eb2b2f24a9192553f3c2a2e445ca4fa514a98b7a37fe5a1decf49960e0c89 |
| ARM64 source guest/PlayPaired.cpp | 1ae97d0d275fd9745ad4161a0e7984b2bfe83c603acb5ed6c4e6164e0d35ff54 |
| ARM64 source guest/glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| objcopy | 107fd8c5a585243765cb78bd2ecf1d9e8a56ee4dbfd64ba1ea45652d7c83686e |
| clang | 04988adaddb282c8c074a1a55f8221452f18f64df3ca0006135f62031710377b |

#### Air 4 idle XIO failure and bounded Linux Play version checks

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

| Evidence | SHA-256 |
| --- | --- |
| initial owner.private | 04d2416cc814ee7a2efc1febb21550e2c86c443f0d0f81fc87a8b1c060fabb4c |
| initial connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| initial gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| initial current-health.json | 2353801c9846359416768f3e27035ec3feafa22c320a06a987722f5caf7ea325 |
| saver owner.private | 04d2416cc814ee7a2efc1febb21550e2c86c443f0d0f81fc87a8b1c060fabb4c |
| saver before.jpg | ba8192f60ffdb8c6024f32829685bc94c1bf0feebaa15f4e36eb193c6b6b33fe |
| saver after.jpg | ba8192f60ffdb8c6024f32829685bc94c1bf0feebaa15f4e36eb193c6b6b33fe |
| saver connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| saver gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| saver current-health.json | 1cddfd303bd81f09bc00a4a34b44d770588768e916cc64e390e898b9a560b0d6 |
| menu before.jpg | 6290a9cd7fe3bf8d8fb836be288c67d46feeb24dd093eaedaf86e4335979e0b4 |
| menu after.jpg | 6290a9cd7fe3bf8d8fb836be288c67d46feeb24dd093eaedaf86e4335979e0b4 |
| menu post-health.json | 3eb03c9d748a4722014d620f585e7e0c102d1f3e623306515082d15abf15472d |
| menu connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| menu gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| menu webhelper.private | b72d8a377a9c0bd1ca1cb4933c8e2a0459cc1518c8c426469f1d49fa0363f1e9 |
| menu console_log.private | c017418d680c052827b1f55e62ad0c55435204d3557cfced6b9971e5f27160ff |
| menu current-health.json | 6d22d09ae32fc28e8a93875e8e6fa078ef02b5912a956d587dbb6f3cacff67c2 |
| after before.jpg | 2d6efbd5fb35beb90a629879470149d4416c171ef5512e31d5b85a24e45925bf |
| after after.jpg | 2d6efbd5fb35beb90a629879470149d4416c171ef5512e31d5b85a24e45925bf |
| after connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| after gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| after webhelper.private | b72d8a377a9c0bd1ca1cb4933c8e2a0459cc1518c8c426469f1d49fa0363f1e9 |
| after console_log.private | 82dae94c1ac7b0742929700bc2172f004941b11c26c4abcf27291a76db2bc68f |
| after current-health.json | d7fc443c33048d0512441a95e10352e6ee92d59fc400b643fadb72617e0b4506 |
| refresh prior.private | 6255aa1246c9214b58d8e9732d31536847f3b08a65fbe2307eee2302a9b186f4 |
| refresh display.private | 6255aa1246c9214b58d8e9732d31536847f3b08a65fbe2307eee2302a9b186f4 |
| refresh post-health.json | a7f0364a538dccfc76515c060877da0a9f97309ff22e746098576b02d3d4aa28 |
| refresh refresh.py | 47787369128d51938d17d35d96e596de9db7e3819264f8134e593d46e00140a6 |
| refresh current-health.json | f0adcda78e5e916452aac78bf2fcaec327ded627633899c81262a1eda7981bb5 |
| display ideck-x11vnc.log.private | 49fa5bb44a0afcf7509341d6e6cc2779bc84a06f13ecd0caf84ef44104260db4 |
| display ideck-xvfb.log.private | 640917e816b32038b47763582e5ebc4b99dd30532f07e0a13eb736002e6f7e07 |
| display display.private | 6255aa1246c9214b58d8e9732d31536847f3b08a65fbe2307eee2302a9b186f4 |
| display current-health.json | b62b713d865cd5f3533eed6a700b53945c24ba9b560551276b6035817d9d3c9f |
| current-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| scoped guest/PlayPipe.h | b414e039e7741bc6463f4682af90138a48d76ad12a7700cccf592b8ab3b26c6c |
| working guest/PlayPipe.h | d7ce3a4a314360ef290a9bff8e7925c2213184a0bf816d6355ba152f11db20eb |
| scoped guest/PlayFactoryWire.inc | 8e8f15c58adc30a10fc5b075cff7feb1231a0487150014aff7eecb87e0caa884 |
| working guest/PlayFactoryWire.inc | 9178e1788b1e3e413a819634678fa4784438e1873e126048cd84cb055e6dd2ec |
| scoped app/WineClientUnix.inc | b27e95f0a350a0115eb0dd2c22fd67f0f8a0cf142756b7114f26fae83a718892 |
| working app/WineClientUnix.inc | 813398f220e04790133dc922a104d66ca9725d74fc8d7b87893f330aeb60cff7 |
| scoped tests/pipe-control.c | c5d5c6e08f60be4a8431ce4c2e2c358c9467f8c58bac7a10a81ce3f2e31f16cd |
| working tests/pipe-control.c | 08a1ca2c74f4ad05e8839ebc9296236258263cfba9b7b425508ab852d9c68427 |
| scoped tests/client-unix-control.inc | db6d47e105ed01683edafd4c40692d6a83f10a7433e4d87a5059bdb9cc4454da |
| working tests/client-unix-control.inc | 869f36f5ace50bc7bee1e319ced769932371370f8195c502e8a017560efdda76 |
| scoped tools/test-client-unix.py | 737e128ad9db9a3cb5339bde536d106cfe78f05b08f217e3c176ca5b136935d8 |
| working tools/test-client-unix.py | 969708c0cf4a4c4aba31bb31597caf52e35b5114615db9ec8645afb89ba6f3e7 |
| scoped tests/apps-session-wait.c | 622e60e268bf5c2ee0f2d4785456ff6445a174708d67dec380b7b788d269d436 |
| scoped tests/paired-control.cpp | 7ba8473df38d307078d3d48ea1f186db2bf018361b0eef4f8e3397aeb5a2fd8d |
| scoped app/AirPlayQuery.inc | 7599406c2fcb73d1e5a1ca3c7298d06b4b35ce655a2623fdaf4d0b00f420dc0c |
| scoped app/AirClientService.inc | 24b62cbcf6a4c731be484a4527ed3f882e0afa4f0722550461755f54c45a28f8 |
| scoped guest/PlayFactoryCalls.inc | 5c6c7f55e569d3460a432ec5da441211fc91ebd56594137251c3c36a1f0bb6df |
| working guest/PlayFactoryCalls.inc | 2027f5160ec81eb4cf3ec76c52805c5b5dbe0c1a4b209927d6cf447e5d5244da |
| scoped guest/compatibility.c | 47572117f819edb54968f36eda5025ee6c5bf49588a42a05091f9a4f6951e40d |
| working guest/compatibility.c | 8b9caab0a23331a4bf793d31b92009f18dda1b23b8004f62287c4bc4f3e596b5 |
| ARM64 window.runtime | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| ARM64 new.runtime | ea4d08439be5123805c53c86f590455ff297fdc4eb10e52519a8f413d9f09cef |
| ARM64 again.runtime | ea4d08439be5123805c53c86f590455ff297fdc4eb10e52519a8f413d9f09cef |
| ARM64 new | 1cf8a0d37ef4e38d22c8869f968abf6e999ae2cb0f9a1b7eb5ef508cd9d16536 |
| ARM64 again | 1cf8a0d37ef4e38d22c8869f968abf6e999ae2cb0f9a1b7eb5ef508cd9d16536 |
| ARM64 new.o | 62ed3ff3e11cb3a71c3f4b2f56b4ba865ad120894158cd08ae97cb42a51bb55b |
| PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| ClientUnixTypes.h | 3eb82621bd1918abd257dc2f56e3d9f7c7d0570c5bd10cf62a6858de9c36860d |
| Client017ABI.h | d276e913804b98799da10b8e90dc79461507a2f18de24c47e6c58562ea6eddf9 |
| cross.py | 626451390e3b6ad090285c79244b2400c50f00858a66df89504894ade1a667cc |
| ios.py | 12fc7d8fdc1cbf150a66de2d59bd71ad557dfb16610a320f3b88314368f80605 |
| test.sh | 7bc2ed4d378881672631f3b571f2bac4d31bee9775a7d876bb0727992804ce9c |
| scopetest.sh | 7e018eb4e3d77944cb5df55925e6a6eb45d5c27fe009ec7b0b14e847f2b1d0e4 |
| iOS LabBridge.o | 8095902f55fda2a130e6deee089603c20ba40ddf53a319b6058e16210e15c719 |
| iOS client.o | db6606ef25cd824e9bc1e448b57e193bf701db251a127f0df767ae3fede620a8 |
| old results.json | 88e51eca8463180f23f7db915cb96af27bb8e0cf8bdcb78f750073bce3614b29 |
| old control | ed112083e2974320519b42bc2367409eee22c5fda75f343a1f630fcbd82f3424 |
| old host.c | 638f94bc12444d1b6e2c6a848ac521c1529a25dfd04fe6290e8027fcb0403ead |
| old selector.inc | f40435402287388ff07674c1f7999b8199da80813040d781b57db50d17bff0cc |
| old wait | 4f1329f3d107e3df139f9848be76cea713c4684a1a1fc139a2984bc30b6d8743 |
| old wait.c | 1e33bfb87c48db3e3c9b15e04861f46de168dcc3899c2cc18632d738c13ca29a |
| ec results.json | 88e51eca8463180f23f7db915cb96af27bb8e0cf8bdcb78f750073bce3614b29 |
| ec control | c4893ce75a8aa57f485e62002f5627b593da6ab2f31423f7c82281dc0120523c |
| ec host.c | 638f94bc12444d1b6e2c6a848ac521c1529a25dfd04fe6290e8027fcb0403ead |
| ec selector.inc | f40435402287388ff07674c1f7999b8199da80813040d781b57db50d17bff0cc |
| ec wait | ede44c68e43e6490056c752ea4e7ae36687fe6941e084c4bb89b412fe80251d7 |
| ec wait.c | 1e33bfb87c48db3e3c9b15e04861f46de168dcc3899c2cc18632d738c13ca29a |
| nested results.json | f148f957c365652ff89947c091080bbbfda3fd6746e15042090042d005d23fe6 |
| nested control | 38c4dcf3d9fd651c06e84f17b023e498c1820cc4c469aa15d270ec8e334b8a71 |
| nested host.c | 638f94bc12444d1b6e2c6a848ac521c1529a25dfd04fe6290e8027fcb0403ead |
| nested selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| unchanged results.json | ab2c41be1ade159b8b17d4514c0ebcb87d3b0684a064132f3b92ed86d75815b9 |
| unchanged control | 462af08854545223e8e729eab39118fcb60a8e425bcbcbfcf6356836581b8fc0 |
| unchanged host.c | 638f94bc12444d1b6e2c6a848ac521c1529a25dfd04fe6290e8027fcb0403ead |
| unchanged selector.inc | f40435402287388ff07674c1f7999b8199da80813040d781b57db50d17bff0cc |
| unchanged wait | 9da5189633bca4eb5a5730222ab6e19a6b879c4a47c6e48741a0dd64033ee4e8 |
| unchanged wait.c | 1e33bfb87c48db3e3c9b15e04861f46de168dcc3899c2cc18632d738c13ca29a |
| versions results.json | ec6cd394515b9ff822ab4a7d5d586eb05934095a115561747bc0c37a06542d87 |
| versions control | e533a9d8e0e5f61264019640f4fbf3a819b76529dac798e6062a643a522fe0aa |
| versions host.c | 1579ed77f910c1e00b56eb908803b0e5be7e8c888f7d02b3173d134678eb98d0 |
| versions selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| versions wait | 4143052d779ec38fd8f1a4da89b9c158ea594196f43e26663a285f9b9b95a57a |
| versions wait.c | 7f9a05777aaa84b4a27ded1d72f32570ec1001d954fa56fbd8f40abc1e9abd03 |
| legacy results.json | 960bfaea5f57b0398ddede4f1153f204547dbad9aec17ec41cf2d7fd9ee0ccac |
| legacy control | 0de8eefda6de26acc2c6d51d444d4afab3952d535bc473bbf63ce0caf87401d1 |
| legacy host.c | 1579ed77f910c1e00b56eb908803b0e5be7e8c888f7d02b3173d134678eb98d0 |
| legacy selector.inc | f567ffc05fc07801bae322d7dea1bc74b8a4a5fe4c7482bdfb3a99722af0542c |
| pinned upstream steamclient_main.c | b8b621ef50defc545113a6f81236fff7bbf5ae430b7f62828a2d79eaabd35da9 |
| pinned upstream unixlib.cpp | f911d83bf6b161cb77154a90fb97c1e6863fc2c5f2467bf4c9cb98ce26f5ce8b |
| pinned upstream unixlib_generated.h | eced0e9a6bdaf4ad11b4f575b0e60a7a54f6a31c2ca7a8a61992cca11f779e15 |
| pinned upstream unixlib.h | 38c2e08e098694ea8a76e949b950a9c9b91fb379172470fd089497871e174787 |
| host PairedMethods.h | 8e946ba1f912d4b775a4c3e2d2b9a3d5c35f0dac13625bdd3bf8e61c7699ebff |
| ec1 lsteamclient.dll | fbac1326a8f336593abd0a331432428146fcdb68f4f2f136eae1e7942618864e |
| x64 lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| virtual_ios.c | 8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b |
| app/LinuxSteamSession.h | 27f800a2e82bf7ae25d428d66ca6f7574f79c545a4adc0a770f7eb4d010f3aa3 |
| app/LinuxSteamViewController.m | 8349755e4409ad005d3fb58cd6385b90579645d49fdcd8d83e8fed8de35790d7 |
| app/NativeKernelLog.c | c1b8f56ffa413ef801f63c060302a638c358d8843b7ee36ac0fdfcc197482276 |
| tools/build-rfb-lifetime.py | f61a29e65a9ea542edde5104e80749339c6bc7453244598ec4c941bed0919da1 |
| guest/steam-launch-sdk-observer.c | 931f5cbf0dffe063c50f5261eaaf4a2f3f35a7a011f65798ead947b9ebfad6b1 |
| guest/PlayPaired.cpp | 1ae97d0d275fd9745ad4161a0e7984b2bfe83c603acb5ed6c4e6164e0d35ff54 |
| guest/PlayPipe.inc | 9ad86e3bbe973da274d3bdd85eb6602db2eb7daf7678d2841d08856f3d48d353 |
| guest/glibc-start.S | 8aa4011f978a02769f5f647b99783bfabe6df0dd80415060eb88bf27bd9f5b10 |
| guest/PlayQuery.h | 5d0eee5c529f94a15eefa83860fc6cd4ac95728315cc38d1b221dffed8d3a83b |
| app/WinePlayTable.inc | a6d9f107ebf40b8754b3388986694a63e90427d4f6d5023833dbd8ca958e1960 |
| app/LabBridge.c | 6a5bf96e003c1eb5129ab8fc0c75e96ccc5ebe2df6042cce3027a26a3e33a45e |
| tools/client_unix.py | da02adf4aba33dd018815f9aa64653949ca1bd6685e45462e348239209fd3ad4 |
| tools/client_loader.py | 69fbd42eaa7e22b9655531404f59babbfbb31648e6c1624acb1c159a78184030 |
| Linux libc | 70fa4c4cf57eabeb96097cce47582d02379c4cd1de3db3e98ade4dd7089a1b13 |
| linker | 117357c987f9729429b07c7c8ad0fc059fa9973cbed1ad1bb557774854b8a8fa |
| objcopy | 107fd8c5a585243765cb78bd2ecf1d9e8a56ee4dbfd64ba1ea45652d7c83686e |
| clang | 04988adaddb282c8c074a1a55f8221452f18f64df3ca0006135f62031710377b |
| RFBClient.m | b49757d797cda38a7699470eb8790578ec0bb1db00f7f55bb88d8cb034251434 |
| menu sender | 76e54d82d02967a2a29f52b231db2f872f470d293be6e41f3413fbe1503c59cc |
| foreground capture | ce4101e9e4b2d692e3a1e958d644f2125e5d9b51d2e8298f02fd9f9ced843aae |

#### Build 215 reopens a lost local X display once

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

| Evidence | SHA-256 |
| --- | --- |
| scoped app/LinuxSteamSession.h | 067c5bb01896257c481975ed4ed880011a97104a4cbfa5f0ec8610ab92e00f11 |
| working app/LinuxSteamSession.h | 8961bcbcc38a65fddcf3efd2969210a3c0d64e5a7b762a63e452454dcf72573d |
| scoped tests/rfb-real-refresh-control.m | 9b6dbbe75560abc654e269d90c13766c32e09ef2c5dd727600b863273cbd4cd3 |
| scoped tools/test-real-x11-refresh.py | 72be8852e24e1ac9b0f5248b9469fb2ee89bd333ba951183f849b273063109ba |
| native.py | e4642742a5a3474c268ca835047a76929fb4e53a7d97c064b7d849d51f196559 |
| sections.py | c2a1407a3e7ffa021f7f3be18d00c7b80b02493304a3efefc75c2abcd8c38ab8 |
| assemble.py | f74e76d76fc72e5025d410c783ddd4fa4af5c4499910644ba904075a0b73cb31 |
| verify.py | a49718fa5cf4b698290683166397b5d87f2c8fa3a2616f4f751008371b19af3d |
| probe.py | b908db3fa454cc2150b4f0f0b21adb780743630346f23117ec8ed250d22c6271 |
| device.py | bb903060e07f0f4709b5bf0e4679246d82fe94a9728e85690d1b728d1a151615 |
| finalguard.py | 8c16dbe8d4e5113616480bcab8851bf138e796012f52a859423fe26eb7ceda5d |
| app/LabRFBClient.m | d4fb96ee859c14b7d3a133904b584ebae11ca2a12648361ece3fc2c31f3ed618 |
| app/FrameSnapshotPool.m | 3ff21cfbf2c2fb132267810001ab8a9bc30ac9dfbac7086880304338dd702077 |
| app/LabRFBCompletion.h | 4475f86f91c9fd295522f029466258f6cb0d93ec26f28a04118036e09882aff5 |
| tools/build-rfb-lifetime.py | f61a29e65a9ea542edde5104e80749339c6bc7453244598ec4c941bed0919da1 |
| guest/x11-control.sh | 439a6508a10ad529a7f544afc7cbff906f420e5fcb4d618ca962a3cbc611288b |
| RFBClient.m | b49757d797cda38a7699470eb8790578ec0bb1db00f7f55bb88d8cb034251434 |
| RFBProtocol.c | 5eee04757a3b59f53e712a75aadaf6a70ef7e43c5668b9003b2f3c83a0570744 |
| probe original result.json | 35ec7a70a62b3316ca5c7f8c02ead1130e35b854daac09412c3836d77e87625c |
| probe original fixture.sh | b844d19578721892449084edd16ae844ca37867ae5ee1cc4c54a0cc0f00bc45a |
| probe original host-display.log | 3db8f2351acdee107eaa15ead3824b1bf7f8433062f11204519eeb7917a73778 |
| probe original viewer.log | 29b78364014002c8dc77fec189dd77830480d01eaeacf1886d535f54f7d34394 |
| probe original viewer | 4b751cfcb98358e2944405e607e4f64102d5865d5bc38609270edd3712d0694d |
| probe original viewer.m | 5e2cf3e8546673c9ca26757ecd4369cecbe8d00ddec06a929a441a197338b834 |
| probe original root/data/tmp/ideck-x11vnc.log | 71e2854b87f872d1f6c20f94b58489912fc72219f6dccb06ab79525bc8ebd034 |
| original host-display.log | ac084ba5c037b69da9b3ae1a67d9e700858de6cff9d629e813d2b58c1ac3d1ef |
| original viewer.log | 29b78364014002c8dc77fec189dd77830480d01eaeacf1886d535f54f7d34394 |
| original viewer | ad624e93b454234a3dcd59e32a16f7ed5fa41202084e0ff61869aa4d96b21549 |
| original generated/LabRFBJoined.generated.inc | 4cfb4aaa50c105527eab4b7e4aaf7722f29611848af9a7c8b7accb35c2031370 |
| original evidence.json | b955227e470e42c9d59e3739da1499dab7fe069dcfbcfe6fcddcf7c41591dffc |
| original root/data/tmp/ideck-x11vnc.log | f23c7838eefa43b1ed46c262a8caf491d0e13e42ef9d496e203b9589e33c1c7e |
| probe reopen result.json | 2e60d0cceaaf631d3021b771cc336056bb1e77cde51bc5be8f978ecdd45115cb |
| probe reopen fixture.sh | 51610ebf24a585f17ffd69b039e9eaf1c81c2683b0b0c894d766d4ac1f889e87 |
| probe reopen host-display.log | 6df9d8f2301ad428d802a627f1eefa5bcfe17339e1be5faffaa1baecbaac66a8 |
| probe reopen viewer.log | e5a567433d84e7a4f31271ef97eb3f2fc9bb0420845e892605ff0078e790712d |
| probe reopen viewer | 20847410f0a0bbe89b3456b6531de4281372bde08a681f46f9d97bd9f224bf6a |
| probe reopen viewer.m | 5e2cf3e8546673c9ca26757ecd4369cecbe8d00ddec06a929a441a197338b834 |
| probe reopen root/data/tmp/ideck-x11vnc.log | 20401ba20e6a8aefa84d046aa50a442ea519cf282a39cb30f7bcf727c7f99867 |
| reopen host-display.log | 8165aa0bc4569b362edc1fb587c32ca20d22275c3692e10d88ecb801ddb395e3 |
| reopen viewer.log | b818244ad46bbb35444dd3f94d71d7354fcca412d955c6293b48ee3e5caed76d |
| reopen viewer | c5f593c0a23f2661adcbab66fca280eaf66d6a1320370fbbc2821bf5a9ad956c |
| reopen generated/LabRFBJoined.generated.inc | 4cfb4aaa50c105527eab4b7e4aaf7722f29611848af9a7c8b7accb35c2031370 |
| reopen evidence.json | 903533644a0724101782f0bae32283a2ed8a23570b5fcad919e7a799307bcd6f |
| reopen root/data/tmp/ideck-x11vnc.log | 22e630788718742ceca49222ae1751bdbab4aa246235f96c69dc44315f2223d6 |
| candidate LinuxSteamSession.h | 067c5bb01896257c481975ed4ed880011a97104a4cbfa5f0ec8610ab92e00f11 |
| candidate LinuxLabRuntime.c | f1d74817abfc1724697737a311ce54707c48a820f39170b27409dc96c4ff6b0f |
| candidate RetainedFrontend.c | bb1c04114a780d5512adbe6f56fc05709273b2d77d1daf1643798ee40ca96cf0 |
| candidate LinuxLabRuntime.o | f079b7682c9c217acb00fd56cafa066d715970e3d9e7e90d36164ca441d2b60e |
| candidate RetainedFrontend.o | 17f281cce8af37e069f033b17b5212c6eff5142483146dc10f0b090351db4707 |
| control LinuxSteamSession.h | 067c5bb01896257c481975ed4ed880011a97104a4cbfa5f0ec8610ab92e00f11 |
| control LinuxLabRuntime.c | f1d74817abfc1724697737a311ce54707c48a820f39170b27409dc96c4ff6b0f |
| control RetainedFrontend.c | bb1c04114a780d5512adbe6f56fc05709273b2d77d1daf1643798ee40ca96cf0 |
| control LinuxLabRuntime.o | 5790a6a3a90d69e5e8fde07af076cc97b3fc0f9788d20f60d968e93b87728032 |
| control RetainedFrontend.o | 59c546b656c1f11207e6868529e801254eca50a8ee112b9af9ff64ff402cdc66 |
| old LinuxSteamSession.h | b450496501badd68dcfa89d5f1c58a41f954356e4552be6b1a30552812f4b76f |
| old LinuxLabRuntime.c | f1d74817abfc1724697737a311ce54707c48a820f39170b27409dc96c4ff6b0f |
| old RetainedFrontend.c | bb1c04114a780d5512adbe6f56fc05709273b2d77d1daf1643798ee40ca96cf0 |
| old LinuxLabRuntime.o | 5790a6a3a90d69e5e8fde07af076cc97b3fc0f9788d20f60d968e93b87728032 |
| old RetainedFrontend.o | 59c546b656c1f11207e6868529e801254eca50a8ee112b9af9ff64ff402cdc66 |
| unsigned-map.json | dcb3ac3d6d16510ee6c9086412f84e6216e9be62abbe1d84cd18db50a0a8afbf |
| signed-map.json | f7d32755ca7bd486c3f243e49fed7a5c1579731a440744615363f00315c10f80 |
| preflight.py | f78b8140647627b5c8828baf361032b9875f7a919cc8a4a4f2867c0591c75c84 |
| build.py | aa0291443723a0f4824acc401381678858568258da6299d43188ac0908d374a4 |
| linkage.py | bb8dfc039caa9a3ebb64c8a2cdcf8146e7fcba4b6b9aeed2dfd8dc1482616019 |
| preparation.json | e1beb71faef8572b11659a4da01fadbb341f38ee7478364897190a6e8533ad06 |
| prepare-evidence.json | ea9b29c4862a557ea1db98e9e8c2d4f048cccbd852c38e24c909e74433176f1a |
| build-result.json | f161ea85c2a3a8ac2f901fcee4235eacb2f9c526983f6e0518d89efff7133286 |
| package-validation.json | 4d1df42fea4db8cf2d3aea0797a6de21ecf55c7d7941a1c9dfb04ec1f1cc013e |
| libideck_linux_frontend.a | 9a37e865f9a1f78879e8dc44a10148cbd0ddae945fbbeb02954e9f99ff210965 |
| signed-owned-control/Madeira.app/Madeira | c7c6be49a579aaf93cabebd255cee9d484a2782d39d2bfa124eaf7ca6fe83cec |
| signed-owned-control/Madeira.app/PlugIns/MadeiraJITHelper.appex/MadeiraJITHelper | ffe3c303bb5fffbc33492c3381af72ff293679a3968dd8f8baf4e70e68944531 |
| signed-owned-control/receipt.json | 274e2a1b08a63e3ce50c1542a7deb01b2470ab924be174b2da7c12e64c9462f3 |
| LabCompatibility/ideck-madeira | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |
| ipa209/Lab215.ipa | 3ef3a7fd5a19b6ed61a3b274d75b6fce6e1835e0676ada547c307c7c878ea29f |
| ipa209/transfer215.py | d42328ee7abd1deb8899150d88f8e147016d2dfc37100f1915b645a6d6773d33 |
| upgrade215.py | e283e69d27840092b4c7fa8f3237dbce029a518951280b959076358673fa74f7 |
| inspect215.py | 5aae32c878ff3f0fadc2459198da71a1a9f055444c826ea49dd4ae7b58980800 |
| launch215.py | 9f4fad56a6f93e71ebd2e9f5c4b74dfc3ff080a530e420a1e9ab55eac281828b |
| sign-215.py | fc130d6fd60d115f4ba5882f9ba130389e4ffb3e28116b8b30ebc15fdeb67f4c |
| admit-215.py | 27d66f440c3eb6ce8759d7f086d16a3aaf7af9e9f40b2246a8d58d98ea099ad2 |
| verify-signed-215.py | 407303e6d5a024b7c7e60a6b009d8de980bdd4d1a773eed014a25931edf3801d |
| host/ish | 935ea1c9291bd8fe870b9a8da3183226d33e5b5c71da8b493978dbab579750a3 |
| run52/x11-state-clean-root/meta.db | b27026b21fd443cf1638111f9209915c32494589f647b75820db2c402e59ab84 |
| run52/x11-state-clean-root/data/usr/bin/x11vnc | c02e72d9360580206ba69e562ed015f3633284e01188a754317e414d19c78bb2 |
| run52/x11-state-clean-root/data/usr/bin/Xvfb | d7e34c84456cb0325bc663121ac9b39d990ecfdab0854d834d4bb56c72118810 |
| resume215.py | c8a3eb5f3928f75ff441524d1b1e9f67a41aa2f9eb3b3e21ff8dbdba7972cf26 |
| guard215.py | 14d424ce6447e9f497d091b732d6f3107cb332379e30b8a3fc62d25550c05137 |
| recheck212.py | 93dadfe91fa593e31b1ab06edd3ae911f029d11af1fce9df37ad6b3a60e9e0aa |
| cache212.py | 6516439918edec8938c8f25b142e5ef7767724e2599c6d901c35b12b8ae28d74 |
| 214 retirement owner.private | 04d2416cc814ee7a2efc1febb21550e2c86c443f0d0f81fc87a8b1c060fabb4c |
| 214 retirement before.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| 214 retirement verified-latest-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| 214 retirement verified-latest-health.json | 1677d2fa955b6792d963af307286109924e04c34aa1a9c62a2b6038342ca8721 |
| 214 retirement ideck-x11vnc.log.private | 49fa5bb44a0afcf7509341d6e6cc2779bc84a06f13ecd0caf84ef44104260db4 |
| 214 retirement ideck-xvfb.log.private | 640917e816b32038b47763582e5ebc4b99dd30532f07e0a13eb736002e6f7e07 |
| 214 retirement connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| 214 retirement gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| 214 retirement post-retirement.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| 214 final before.jpg | da3c2c1bd5448afcdbcf11f2a42310ab1c893388e84d7b95cf2da1683aac9131 |
| 214 final after.jpg | da3c2c1bd5448afcdbcf11f2a42310ab1c893388e84d7b95cf2da1683aac9131 |
| idle 0 owner.private | 0e55a81626a0945cfa74289a9b009e3b614e1ef9e5e8c3ed74b7f1f3c4d09228 |
| idle 0 check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| idle 0 current-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| idle 0 current-health.json | 1677d2fa955b6792d963af307286109924e04c34aa1a9c62a2b6038342ca8721 |
| idle 0 game.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| idle 0 connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| idle 0 gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| idle 1 owner.private | 0e55a81626a0945cfa74289a9b009e3b614e1ef9e5e8c3ed74b7f1f3c4d09228 |
| idle 1 check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| idle 1 current-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| idle 1 current-health.json | 1677d2fa955b6792d963af307286109924e04c34aa1a9c62a2b6038342ca8721 |
| idle 1 game.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| idle 1 connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| idle 1 gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| upgrade before.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| upgrade after.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| upgrade version.json | 14967bb5bb473653e7c9c332d74532a0b2d489deaf46a956f62ea564c56bc19f |
| upgrade upgrade.private | 7975cffedc64a66b516fe5b0a98ff51db336b2816a1582489937f8472117703f |
| upgrade check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| upgrade owner.private | 0e55a81626a0945cfa74289a9b009e3b614e1ef9e5e8c3ed74b7f1f3c4d09228 |
| upgrade post-owner.private | 4f53cda18c2baa0c0354bb5f9a3ecbe5ed12ab4d8e11ba873c2f11161202b945 |
| upgrade now-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| upgrade now-health.json | 1677d2fa955b6792d963af307286109924e04c34aa1a9c62a2b6038342ca8721 |
| upgrade after-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| upgrade connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| upgrade gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| prior check.txt | dbdbda5544101eb722ef68d6b98f48c944e083b4fa28df2d826aeac5a1fc3190 |
| prior owner.private | 4f53cda18c2baa0c0354bb5f9a3ecbe5ed12ab4d8e11ba873c2f11161202b945 |
| prior current-startup.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| startup first-startup.json | c43104e7a93eacf937529e0dce3661f3e6bccda5d63deab06e6f033ee3a5e788 |
| startup first-health.json | 6c6a20aa740cd4ac573bc639ee6db0ac163aab5977911c33eeba190887458e19 |
| startup launch.private | 34e17637a9c089f7803fdfaba86f369654bff80e03a09904fef9d48eb738e48f |
| startup owners.private | 59a1321964e7bc48e4ff4cf5d83f58149095d75a27588ab454de6e3c568365f1 |
| startup previous.json | 4669523bd08ab2f50e65384af7f3053878782e68db061c9c65a18fba5e226eac |
| first wave current-health.json | dacd36be230cc83c49904631fe4dbfe11de0b9b3c901eff7a7c38b4d42b3583d |
| first wave bootstrap_log.private | fc40f9dc7bbb9922224c24c74406c9434020cdce1597d4af3f1886f4ad409812 |
| first wave connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| updater bootstrap_log.private | fc40f9dc7bbb9922224c24c74406c9434020cdce1597d4af3f1886f4ad409812 |
| updater connection_log.private | 13b6ee16021fd98ce128a03c789e0787153e332f8ed073348c4d29a9dcf85842 |
| updater gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| updater step0-health.json | 78f553ab7885acb48686baa7c0cd9c92c74553c48869e8dd7513aace475c69f8 |
| updater step1-health.json | 8a7a1d009d0aad2bee2aae226505f440dbb7bf8c97bc01385f000484e0361899 |
| updater step2-health.json | 13904451e7f82603ae937a99e1cc6da2e2906490c470168651625adbcde1de4f |
| updater step3-health.json | 092a5238a85f93b8dbfe4eed88a43dc55c13595c8d936e42a5cc46cd5f3711ce |
| updater step4-health.json | 5c31881b779b31beeed2d80da3fde4606b25847b950f0e93358e9e39be769ed8 |
| updater step5-health.json | 2612b36b9cb153bfce5303e4695c6b8d0fcf88ef0e108d22e05f46d3de5b1a6a |
| first X11 current-health.json | a8a4abcf762860ce6d8e1780bc58696e5e3946cdd0080cf0957b4eca2727cc92 |
| first X11 before.jpg | e84d88cc34370563ad6c1b898db0c06550c802dac16caba27881d8de7ae46801 |
| first X11 after.jpg | 44edb906ba0cd0ce520e0b0c9ad95138a2ba824eef358c36268a101d2198e5a3 |
| first X11 bootstrap_log.private | 6b6de4f49d439efd7333acf67b6e5d5440cb830c40232878e8c8ed3e037ab291 |
| first X11 connection_log.private | 5c0c98ce7663c0d6952cb05038cc0d053c7b363636577fbd80199a340d9cfe5b |
| first X11 gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| first X11 x11.private | 9a4ffe84fa5d012fa81be1317d966eee61363689f231fad4af1fa0f7611fdd51 |
| root cursor current-health.json | 25b1af76c01de5c92503aa2ef3e8daf827628de3702f5c115da83048754fb328 |
| root cursor before.jpg | a61ebe0b93df14111fab7e7b8033cd39c1cc31a9a7bcacd640ed36eaf918865c |
| root cursor after.jpg | a61ebe0b93df14111fab7e7b8033cd39c1cc31a9a7bcacd640ed36eaf918865c |
| root cursor bootstrap_log.private | 6b6de4f49d439efd7333acf67b6e5d5440cb830c40232878e8c8ed3e037ab291 |
| root cursor connection_log.private | 5c0c98ce7663c0d6952cb05038cc0d053c7b363636577fbd80199a340d9cfe5b |
| root cursor gameprocess_log.private | 6fcaaaff4b3cd46e5fc7c143d5921658a55cd0e09d89ee46a871fb494f35da73 |
| root cursor x11.private | 9a4ffe84fa5d012fa81be1317d966eee61363689f231fad4af1fa0f7611fdd51 |
| login current-health.json | aeff616a1b1b41cd69df1ac86f9cc1308585d127f5d2c6f0f3b33c5058c12215 |
| login before.jpg | 287a9e52639d86da5cf40b33a2663a58c411a5afd830ea3a6a0c6600af7532c5 |
| login after.jpg | 287a9e52639d86da5cf40b33a2663a58c411a5afd830ea3a6a0c6600af7532c5 |
| login bootstrap_log.private | 6b6de4f49d439efd7333acf67b6e5d5440cb830c40232878e8c8ed3e037ab291 |
| login connection_log.private | fe4b50b28cb2e6d40ff97d34c968f66e0c274b8160d2979e3374533d60754bb7 |
| login gameprocess_log.private | 908cbf269a8a32cb0556c9a7a2314b32b91c36816dd204943d3e3f3c5be63e75 |
| login x11.private | 9a4ffe84fa5d012fa81be1317d966eee61363689f231fad4af1fa0f7611fdd51 |
| wait step0-health.json | 34e8f44ec83dace34b98951e09b648e3fd5823ea65e9694b1df34dc37454a245 |
| wait step1-health.json | aff5819868da6ce0a3ba8413b4d7109f62cb0ce0ab5a6d55cb4d4a7922710252 |
| after215.py | 73f58e5f6bdf0002bc77fa0ff61c9d80a2dd94c865821bf1ee0d007bdfb22fb7 |
| tap215.py | c9caae680834d39958a45a1a798cd755c4542720f9c6c56c8a6d6a5cf7681541 |
| menu214.py | d8d1ab87457a38354995eb70e02bdc30fab6ba8a5ce62a736e8cd8079967e04d |
| post_menu.py | 76e54d82d02967a2a29f52b231db2f872f470d293be6e41f3413fbe1503c59cc |
| Steam animation current-health.json | aff5819868da6ce0a3ba8413b4d7109f62cb0ce0ab5a6d55cb4d4a7922710252 |
| Steam animation before.jpg | c155a578a92e05f3021057b3f4fe0af3b7f961ea093c92d0250593859791d037 |
| Steam animation after.jpg | ee9e1f77cd28f9381a503728f277eb2a3fb56f57ba7ab766f9a59008ede94938 |
| Steam animation bootstrap_log.private | 6b6de4f49d439efd7333acf67b6e5d5440cb830c40232878e8c8ed3e037ab291 |
| Steam animation connection_log.private | fe4b50b28cb2e6d40ff97d34c968f66e0c274b8160d2979e3374533d60754bb7 |
| Steam animation gameprocess_log.private | 908cbf269a8a32cb0556c9a7a2314b32b91c36816dd204943d3e3f3c5be63e75 |
| Steam animation x11.private | 3d59c29414c02d5f8d6ce138d664faa9458c5a166e287ce1a000f0f40feec730 |
| home before covers current-health.json | fc21ed6160ad33702c5874a89d8d8df7e8d4de1a2b10b0a5a1eea1cd5db449c2 |
| home before covers before.jpg | 26bc4668a72345477dabb314e87a48d578521ad74267d20138a12ef736acb9cb |
| home before covers after.jpg | c455446465c7dce2e5cc9dac288cc006eff810404a422c5d11fb6fad6c856fe6 |
| loaded home current-health.json | 1ebafa48c60eef97fd505f637ae44d8ba1bac083a2730bc7ca5a236580b9749f |
| loaded home before.jpg | 78e1fdee077644d1727e8c5b91a88b380a305145f9067685957670607ff1de54 |
| loaded home after.jpg | 0ef27eb79b94f9e883aacb7988b9a43dbbfb63b9c22f6f7b82da64191a3a7900 |
| matched home current-health.json | 90b5b3c867b44742f41616180afeee63f462523fc55fa85910c976fd55b1ad40 |
| matched home before.jpg | bb1d3c401d90ccf2f99c35343888090ef714eb88268a338f0b91f90151568f03 |
| matched home after.jpg | 4692206e87b3a3b910f8d70eabe797333a0cd4402f9ffa0192caac23f136839f |
| matched home post-health.json | b3cfbbec8fd17e0b2555a79654f4eadf16bb16d4e16437d02bd875034031b758 |
| matched home connection_log.private | fe4b50b28cb2e6d40ff97d34c968f66e0c274b8160d2979e3374533d60754bb7 |
| matched home gameprocess_log.private | 908cbf269a8a32cb0556c9a7a2314b32b91c36816dd204943d3e3f3c5be63e75 |
| sidebar current-health.json | cf464b7a5597be77bfb7a71f88c9a1e1efcef122d604400dc46164050c648ec0 |
| sidebar before.jpg | feb11599327e0ad64d9af07e0faf7c8f81d18400de39acde7b91c617381900db |
| sidebar after.jpg | feb11599327e0ad64d9af07e0faf7c8f81d18400de39acde7b91c617381900db |
| open Library current-health.json | 70a122857d8d7e59a4c1acc3cbb6f999f62f94c066ccc0aca3492c4f2d3ded13 |
| open Library before.jpg | feb11599327e0ad64d9af07e0faf7c8f81d18400de39acde7b91c617381900db |
| open Library after.jpg | f397cbe7270228ccba49099f91d9a9c00ab0c20a5140fb89df8bda0947ac1b37 |
| open Library second.jpg | feb11599327e0ad64d9af07e0faf7c8f81d18400de39acde7b91c617381900db |
| open Library tap.txt | 63fe4898862f3d4742715d85b46ec6a174c58d734a718cb174885ef5f230ecde |
| Installed current-health.json | 8fe98009d73a0367965f107bff2a2613df6836766e09cc25829cdcb0972b0420 |
| Installed before.jpg | 8d5838cd741a5f3d9e0a14a2e54c5f964d386768288ac2b43effa9db608d27f1 |
| Installed after.jpg | 2a5e79599779badb689ff94560a68b975d9e7c875f6516001a5120d0be0752cf |
| Ratatan tile current-health.json | 0df892306e2bc811336e40d3cc1717cb530a04cc7c8346c916187f594fd996ad |
| Ratatan tile before.jpg | 5390fab42da97a5157cc1c034365c1bff2e3bb3cf1b3e55fbd365f9a7101a947 |
| Ratatan tile after.jpg | 7dc13ad7f14c946aaa93f76d5afe4e57e230753219f4dbd8e2c808ad0a94e0e3 |
| Ratatan tile second.jpg | 5390fab42da97a5157cc1c034365c1bff2e3bb3cf1b3e55fbd365f9a7101a947 |
| Ratatan tile tap.txt | 5f65a194f015a7cdad974c48e4c8aea2892a11f3d395a3636a8add23335351c2 |
| details current-health.json | aa1fdf6312fb343f321238879b6c40a269ec747578dd4f595dc7ab6649d8d9fa |
| details before.jpg | 4b5de71585e624e522eef219b8ce8da8664d3614041a443afff8b4f03ada4203 |
| details after.jpg | 4b5de71585e624e522eef219b8ce8da8664d3614041a443afff8b4f03ada4203 |
| details bootstrap_log.private | cd4842961de377e472fc495c85350605c5cff8c6678ae51f750ccdd35d84e8b5 |
| details connection_log.private | fe4b50b28cb2e6d40ff97d34c968f66e0c274b8160d2979e3374533d60754bb7 |
| details gameprocess_log.private | 908cbf269a8a32cb0556c9a7a2314b32b91c36816dd204943d3e3f3c5be63e75 |
| details x11.private | 3d59c29414c02d5f8d6ce138d664faa9458c5a166e287ce1a000f0f40feec730 |
| details game.private | 934dba64d9fa53f4d0194f659580ea51bdc8606e2e7ca4f5558640882f04f675 |
| unchanged 214 to 215 TitleClient.inc | ddcf25fd2e88e21a1522d049801540d89f57f9bd823a6f28ea62c788b2ac8828 |
| unchanged 214 to 215 app/LabBridge.c | ae6f6bbc77b9a8d523242c3f4f8434491b6a05ea9d6d6f0170c11b6a7b56f50e |
| unchanged 214 to 215 LabBridge.o | 75e8cd2f0c692403a2cd83ee3865bcbf4ae7ab3262002172c8d0e96ba5be3b9d |
| unchanged 214 to 215 owned-title-path.exe | 01d3738f04339f3144698bafebac96061649e431dc1f1dac647cd3e99048585c |
| unchanged 214 to 215 lsteamclient.dll | e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c |
| unchanged 214 to 215 ideck-madeira | 0e56b5e5221a0db214ea63232d9a7e181d9dc86858b27e5c18f4b576fa6b3fe5 |

#### Air 4 resumed from the Steam saver and selected Game Info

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
See `run83.dec22_b215_pipe_views` for hashes.

#### Later Build 215 display check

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
See `run83.dec22_b215_late_display` for hashes.

#### Air 4 saver input and diagnostic tool readback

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
See `run83.dec23_b215_pipe_events` for hashes.
