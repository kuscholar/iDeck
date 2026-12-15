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
