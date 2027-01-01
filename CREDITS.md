# Credits

## Primary foundation — Madeira

**Will Faust and the Madeira contributors** created the iOS runtime, integration
and build system on which iDeck depends. Their work is the substantial foundation
of this repository, not merely an incidental dependency.

- [Madeira upstream](https://github.com/willfaust/Madeira)
- [Source snapshot history](https://github.com/kuscholar/Madeira/tree/b6ea0dc11543973148c3f54ef81f44724333d4da)
- [Pinned source and components](docs/PROVENANCE.json)
- [Original README retained](docs/MADEIRA_UPSTREAM_README.md)

## Compatibility, graphics and device tooling

| Project / contributors | Role | Terms / notices |
|---|---|---|
| [slashplayed](https://github.com/paulstraw/slashplayed/tree/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f), Straw Dynamics | WireGuard loopback peer and the host-to-helper handoff design | [MIT](app/NativeSteam/Notices/Slashplayed-MIT.txt) |
| [iLoader X](https://iamgasgass.github.io/iLoaderX/loopback.html), [DroidDeck](app/NativeSteam/PROVENANCE.md) and [sing-tun](https://github.com/MetaCubeX/sing-tun/tree/v0.4.30) | Clash client setup, profile compatibility and loopback behavior | References for iDeck's own exporter and connectivity check |
| [Wine](https://www.winehq.org/), Wine authors, and [Will Faust's iOS branch](https://github.com/willfaust/wine/tree/madeira-lgpl) | Windows API and process compatibility | Pinned branch LGPL-2.1-or-later; `wine/LICENSE-MADEIRA.md`, file notices, `docs/wine-lgpl-provenance.md` |
| [FEX-Emu](https://github.com/FEX-Emu/FEX), Ryan Houdek and contributors; Will Faust's port | x86/x64 instruction translation on ARM64 | MIT upstream; Madeira modifications GPL-3.0-or-later as specified in `FEX/LICENSE-MADEIRA.md` |
| [DXMT](https://github.com/3Shain/dxmt), Feifan He and contributors; Will Faust's port | Direct3D to Metal | MIT upstream plus fork notices; `dxmt/LICENSE-MADEIRA.md` |
| David Acevedo and other DXMT/DXSO contributors | Direct3D9 frontend | LGPL-2.1-or-later parts; detailed file-level notices retained |
| Madeira D3D12 / Will Faust | Experimental D3D12 runtime | `madeira-d3d12/LICENSE` and original file notices |
| [Madeira Dock](https://github.com/willfaust/madeira-dock), Jfishin / SwiftSteam contributors | Inherited Steam library/sign-in infrastructure | Component/file licenses and documented permission provenance in `docs/STEAM_SIGNIN.md` |
| [StikJIT / StikDebug](https://github.com/StikDebug/StikJIT) | Authorized JIT/debug tooling | MPL-2.0; source/version links in `docs/JIT.md` |
| [idevice](https://github.com/jkcoxson/idevice), Jackson Coxson and contributors | Device pairing | MIT; pinned Rust dependency notices in `app/Madeira/legal/` |
| GnuTLS, GMP, Nettle, FFmpeg, Wine Mono, libxml2, libxslt and their contributors | Crypto, media, .NET and XML support | Per-component LGPL/MIT/BSD/zlib/other terms in `THIRD-PARTY-NOTICES.md`, `LICENSES/` and component source |
| fmt, SoftFloat, Cephes, xxHash, zstd, rpmalloc and other bundled libraries | Runtime utilities | Original notices retained; see component inventory |

This table is an overview, not a replacement for exhaustive inherited notices.
No whole-directory authorship is claimed. Copyright holders named in individual
files retain their rights. FEX's no-AI-contribution policy is respected: the iDeck
experiment does not modify FEX.

The GetMachineTypeAttributes compatibility backport is adapted from Brendan
Shanks' LGPL Wine MR10558, posted 2026-04-03. Original authorship and LGPL terms
are retained in `build/wine-pe/steam-ui-machine-attributes.patch` and documented
in [the 64-bit installation investigation](docs/IDECK_64BIT_INSTALL.md).

## Native Steam backend

Thank you to **Kurt Himebauch and the DroidDeck contributors** for
[DroidDeck for iOS 0.3.22](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb).
Their work underpins iDeck's native Steam launcher, pairing, client updates,
window presentation and controller transport. The [Beta 1 release](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1)
builds the host, Unlock extension, presentation library, Mac shim and
MangoHud integration locally. The Metal shader and Windows inputs come
from the pinned upstream version. The relink tool follows the upstream
Wine link order and uses its state table generator. iDeck supplies the SwiftUI interface,
floating menu, adapted iDeck touch controls, window sizing and local service
resolver. The projects are independently maintained.

We also thank **Jackson Coxson and the Rust contributors** for device
communication, **Sam Lantinga and the SDL contributors** for controller
support, and **flightlessmango and the MangoHud contributors** for the
performance overlay. The [component credits and licenses](app/NativeSteam/Notices/README.md)
include the font designers, graphics libraries, Windows compatibility
projects and [134 Rust dependencies](app/NativeSteam/Notices/Rust.md).

The [source and modification record](app/NativeSteam/PROVENANCE.md) covers
the native backend introduced on 2026-12-30. Alpha 8 used the Windows
Steam backend. No upstream endorsement is implied.

## Research and experience inspiration

- [deezhizyu/madeira](https://github.com/deezhizyu/madeira): historical Steam/CEF
  architecture research; historical observations are distinguished from new tests.
- [DroidDeck for Android](https://github.com/Droid-Deck/DroidDeck) inspired
  the original iDeck snapshot's handheld experience. The iOS source and
  runtime used by iDeck Beta 1 are credited separately above.
- **Valve**: Steam, Big Picture and PC gaming ecosystem. Valve's proprietary
  client, games and authentication materials are not licensed by this repository
  and are not included in the public source payload.

## iDeck changes

The kuscholar iDeck derivative adds the product launcher, Steam UI experiments,
controller/input integration, movable menu, diagnostic tests and original branding.
Changes and evidence are recorded in `docs/BIG_PICTURE_POC_RESULTS.md` and the
`IDECK_*` documents. Current iD app icon supplied by the project owner; the previous Imagegen design
is retained as design history. Asset provenance is in `docs/assets/ideck/README.md`.
