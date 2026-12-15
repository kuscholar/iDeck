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
