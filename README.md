[English](README.md) · [简体中文](README.zh-CN.md)

<p align="center">
  <img src="docs/assets/ideck/icon.png" width="124" alt="iDeck">
</p>
<h1 align="center">iDeck</h1>
<p align="center"><strong>Steam Big Picture and compatible Windows games on your iPhone</strong></p>
<p align="center">
  <a href="https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1">Beta 1 · Build 811</a> ·
  <a href="https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build811.ipa"><strong>Download IPA</strong></a> ·
  <a href="https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SHA256SUMS">SHA-256</a>
</p>
<p align="center">
  <a href="https://discord.gg/KUjM7fkshY"><img src="https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv10%2Finvites%2FKUjM7fkshY%3Fwith_counts%3Dtrue&amp;query=%24.approximate_presence_count&amp;suffix=%20online&amp;label=Discord&amp;logo=discord&amp;logoColor=white&amp;color=5865F2" alt="Join the iDeck community on Discord"></a>
</p>

iDeck runs Steam Big Picture locally. Sign in through Steam, open your library and play with touch controls or a controller. You don't need a gaming PC to stream from.

**[Install and sign](docs/INSTALL_IPA.md) · [First launch and JIT](docs/GETTING_STARTED.md) · [Play, save and quit](docs/USAGE.md) · [Build from source](docs/BUILDING.md)**

## Before you install

- **iPhone with iOS 27 or later.** Sign the IPA and its `Unlock.appex` extension together with a development profile that supports debugging and Increased Memory Limit. Install iDeck as a standalone app. LiveContainer cannot launch the helper.
- **Check your VPN first.** Beta 1 uses LocalDevVPN to reach the iPhone's developer services. Keep an existing installation. The App Store link in Build 811 returned 404 on December 31, 2026. Without a [working local tunnel](docs/GETTING_STARTED.md#2-connect-localdevvpn), setup stops before JIT.
- **Testing Beta 2 (Build 812)?** This development build adds [local VPN setup](docs/GETTING_STARTED.md#beta-2-vpn-setup) with WireGuard on Wi-Fi, Clash Mi, Clash Meta or an existing LocalDevVPN installation. The IPA linked above is Build 811.
- **Coming from Alpha?** Keep the old app, let Steam Cloud finish syncing and back up local saves. With a free signing slot, install Beta 1 alongside Alpha using a different app identifier. Games, logins and saves do not migrate automatically. Deleting the old app can erase local data.

## From Setup to your first game

Once the signed app opens, follow the highlighted card under **Set up and play**. Skip completed steps.

| Step | Action |
| --- | --- |
| 1 · Install Steam | Tap **Install Steam**. Keep iDeck open while it prepares the included Windows runtime and downloads Steam from Valve. |
| 2 · Connect LocalDevVPN | Connect the local tunnel, return to iDeck and tap **Check again** if needed. |
| 3 · Pair this device | Tap **Pair in iDeck**, allow Local Network access, then open **Settings → Privacy & Security → Developer Mode**. Confirm the [pairing name shown in Setup](docs/GETTING_STARTED.md#3-pair-this-device) and return to iDeck. |
| 4 · Enable JIT | Tap **Enable JIT**. Keep iDeck in front until **Launch Steam Big Picture** becomes available. Repeat JIT activation after a full restart. |

Turn your phone sideways, tap **Launch Steam Big Picture** and sign in through Steam. Open **Library**, choose a game, then **Install** and **Play**. Tap the floating gamepad for **Steam**, **Keyboard** and **Touch controls**. Save and quit in the game, then wait for **Play** and any cloud sync to finish before switching devices.

Stuck on a card? Open **Advanced options → Runtime diagnostics** and follow the [setup troubleshooting table](docs/GETTING_STARTED.md#troubleshooting). For controller settings, returning to Steam and the next launch, see [Playing games](docs/USAGE.md).

## What's new in Beta 1

The [native Steam backend](docs/IDECK.md) runs Valve's Mac client through an iOS compatibility layer. Compatible Windows games use the Madeira-based runtime with Wine, FEX and graphics translation. The display follows the active window size. The iDeck controller layout has 18 controls and four optional rear buttons.

Game compatibility varies. On an iPhone 15 Pro Max running iOS 27, we used iLoader to install Build 811 in a fresh app container with a test bundle ID. We verified pairing, JIT and the Steam Big Picture home screen. We haven’t verified installation with the public bundle ID or five consecutive game sessions. See the [release notes](BUILD-811.md).

<details>
<summary>Earlier experimental build · landscape demo at 1.5×</summary>

<img src="docs/assets/ideck/demo-landscape-ccw90-1.5x.gif" width="831" alt="An earlier iDeck build opening Steam and launching a PC game on iPhone">

[Alpha 8 release](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.8) · [Earlier Steam64 setup](docs/STEAM64_SETUP.md)

</details>

## Feedback

[Report an issue](https://github.com/kuscholar/iDeck/issues/new) with your iPhone model, iOS version, iDeck build, signing tool, last successful step and exact error. Redact account and device identifiers. Keep passwords, Steam Guard codes, pairing files, profiles and tokens private.

I maintain iDeck independently in my spare time. Join the [iDeck Discord](https://discord.gg/KUjM7fkshY) for informal discussion. GitHub issues are the best place for reproducible reports. See [Contributing](CONTRIBUTING.md).

## Source and credits

For the exact release, start with the [Beta 1 build guide](docs/BUILDING.md), [tagged source](https://github.com/kuscholar/iDeck/tree/v0.2.0-beta.1) and [source, relinking and license downloads](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1).

Thanks to **Kurt Himebauch and the [DroidDeck-iOS contributors](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb)** for the host, pairing helper, Steam integration, controller transport and Windows runtime used in Beta 1. **Will Faust and the [Madeira contributors](https://github.com/willfaust/Madeira)** built the underlying iOS runtime. Thanks also to the Wine, FEX, DXMT, Mesa, Proton and idevice contributors.

[Credits](CREDITS.md) · [Sources and modifications](app/NativeSteam/PROVENANCE.md) · [Third-party notices](THIRD-PARTY-NOTICES.md) · [Component licenses](app/NativeSteam/Notices/README.md)

iDeck-authored additions use [GPL-3.0-or-later](COPYING) with the [Madeira Converter Exception](LICENSE-EXCEPTION.md) where granted. Upstream components keep their own licenses. Read the [distribution notes](docs/DISTRIBUTION.md) before sharing binaries.

Steam, SteamOS and Steam Deck are Valve trademarks. iPhone, iPad, iOS and Metal are Apple trademarks. iDeck is independent of Valve, Apple, Madeira and DroidDeck.
