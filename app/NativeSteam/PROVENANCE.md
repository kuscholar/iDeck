# Native Steam source and modification record

**iDeck 0.2.0 · Build 810 · 2026-12-30**

iDeck builds on [DroidDeck-iOS 0.3.22](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb)
by Kurt Himebauch and the DroidDeck contributors. Thank you for the original
implementation. iDeck retains its own interface, identity and release
decisions. See [credits](../../CREDITS.md) and [bundled notices](Notices/README.md).
The [experiment record](../../docs/experiments/IDECK_NEXT.md) covers earlier
development builds. This record describes the Build 810 package for local signing.

## Changes after the 810 release

On 2026-12-31 iDeck added [Host.patch](Host.patch) for the pinned DroidDeck-iOS
sources by Kurt Himebauch and contributors. The patch adapts the pairing name
in `unlock/src/lib.rs` and the host messages in `app/shell.m` and
`app/OwnGames.m`. [Presentation.patch](Presentation.patch) also adapts the
messages and shared log filename in `app/App.m` and `app/Games.m`. The patches
apply to temporary copies under the original GPL-3.0-only terms. Existing
pairing files and saved game identifiers are retained. The [Beta 1 tag](https://github.com/kuscholar/iDeck/tree/v0.2.0-beta.1) now points to Build 811.

## Beta 2 local connections

On 2027-01-01 iDeck added [spwg.swift](spwg.swift) from
[slashplayed](https://github.com/paulstraw/slashplayed/blob/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f/apps/client/spwg.swift)
by Straw Dynamics (2026, [MIT](Notices/Slashplayed-MIT.txt)). The imported
file after its four attribution lines is Git blob
`9f1cd714a55a059a27d504f97fe4b8f53c436b77`.
[WireGuardTunnel.swift](WireGuardTunnel.swift) adapts the [launcher design](https://github.com/paulstraw/slashplayed/blob/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f/apps/client/spwireguard.swift)
for iDeck. It generates keys on demand, excludes them from backups, exports
a device-specific profile and uses loopback UDP ports 51940 and 51941. Only
10.7.0.1/32 is routed. This peer is for local developer services only.
[HelperTunnel.patch](HelperTunnel.patch) changes the pinned DroidDeck
`unlock/helper.m` (GPL-3.0-only) in the temporary build tree. The helper
runs the peer while the launcher is paused and releases it before replying.

[LocalTunnel.swift](LocalTunnel.swift) implements a separate Clash profile
and a TCP loopback check. References include DroidDeck's `app/loopback.yaml`
(direct proxy entry for Clash Mi), [iLoader X's client guide](https://iamgasgass.github.io/iLoaderX/loopback.html)
and [sing-tun v0.4.30](https://github.com/MetaCubeX/sing-tun/blob/v0.4.30/stack_gvisor_tcp.go)
(address swap with unchanged TCP ports). iDeck exports the YAML offline.

The pairing fix in `Unlock.m` and `PairingAnnouncement.m` keeps the original
host identity and socket during transient Bonjour failures. The Settings
handoff waits for stable publication and an active app. An additional
`Host.patch` change to `unlock/src/lib.rs` and `unlock/unlock.h` releases
an unused host when the listener stops without a connection. Existing
pairing records are retained.

## Source and binary inputs

The upstream source revision is `59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb`
dated 2026-12-26. The archive identities below allow local verification
even when an upstream URL becomes unavailable. The two Mac shim digests identify the inputs before final app signing.

| Input | Bytes | SHA-256 |
|---|---:|---|
| [DroidDeck.ipa, build 131](https://github.com/Droid-Deck/DroidDeck-iOS/releases/tag/v0.3.22) | 5,392,034 | `a6b764f321ca0d1e39014d68f5d76b2f9b07f8613f62c77003fc7845451e79eb` |
| IPA · `libMacShim.dylib` | 970,144 | `e9fe0071c32df6cc28d950c16403da30657f6b3bfc8681baf8ec631d3119adec` |
| iDeck · Mac shim built with iPhoneOS 27.2 | 969,872 | `734c776fda93fb7e37ecf11ad2efcb4c8c72c1c09cd721724f9cb1d19593042a` |
| IPA · `angle.metal`, identical to the source tree | 175,215 | `4ea8bafa57e10488fcb7f44a4c74746d6c055c970278b8f1a756ab67d2bb0863` |
| [Original Windows ZIP](https://github.com/Droid-Deck/DroidDeck-iOS/releases/download/windows-6a2cbeba77b7/windows-6a2cbeba77b7.zip) | 55,420,218 | `6a2cbeba77b752bae2e47dcc60096674d2b8cf9c8baff68ae6590c90aa4adc62` |
| iDeck baseline `DuoWindows.zip` | 55,648,885 | `a4fcf05f1aa28f585224c4cca0ba4749f79b9ea4281cc597ac147d3f9fa0aa4c` |

## Changes made on 2026-12-30

| Upstream files | Build 810 |
|---|---|
| `app/shell.m`, `app/OwnGames.m`, `unlock/helper.m`, `unlock/src`, `unlock/Cargo.lock` | [build-native-steam.sh](../../tools/build-native-steam.sh) adapts startup and resource lookup, compiles the host and builds the Unlock extension locally. The host and extension use the same locked Rust library. |
| `app/Setup.m`, `app/App.m`, `app/Unlock.h`, `app/Unlock.m` | [Runtime.m](Runtime.m), [Scene.m](Scene.m), [Unlock.h](Unlock.h) and [Unlock.m](Unlock.m) adapt lifecycle, browser checks and device setup to iDeck's [local service resolver](../Madeira/rsd_local_port.c). |
| `app/ValveUpdate.m` | [ValveUpdate.m](ValveUpdate.m) adds offline Windows installation, verification of existing files, cancellation and staged updates. The Steam client comes separately from Valve. |
| `build.sh`, `app/App.m`, `app/CefHost.m`, `app/Gamescope.m`, `app/Controls.m`, `app/steam-gamescope.js` | [build-native-presentation.sh](../../tools/build-native-presentation.sh) builds `app.dylib` from the pinned source. [Presentation.patch](Presentation.patch) adapts window and browser geometry, game sizing, input routing and controller integration. |
| `app/mangohud/build.sh` | [build-native-meter.sh](../../tools/build-native-meter.sh) pins six source archives and links the locally compiled meter into the presentation library. [MangoHud.txt](Notices/MangoHud.txt) gives source commits and archive checksums. |
| Release IPA | [package-native-steam.py](../../tools/package-native-steam.py) can use upstream plist templates and the Metal shader directly from source with a locally built Mac shim. The original IPA is an optional comparison input. It sets iDeck identifiers, names, icons and version metadata. Both executables and the presentation library come from the local build. |
| `wine/make.sh`, `wine/inside.sh`, `wine/pack.py` | The packager accepts either verified Windows archive above. It can reproduce the iDeck archive from the original ZIP by sorting paths and setting ZIP metadata. Build 810 retains all 154 original files. The optional `--relinked` mode replaces only `libwindows.dylib` and `windows.state` using the checksums from the same link step. |

Build 810 uses the upstream Windows pair without a local relink. Its
`libwindows.dylib` has SHA-256 `1e968104e71404363bf45963a438728e542055555d8a8b770e06c48dcade615f`.
The matching `windows.state` has SHA-256 `00312134eb0e0e1580086fa7b751f3b7e0283067ede6b51e3629c5c5cae49660`.

### Optional relink for separate experimental builds

[relink-native-steam.py](../../tools/relink-native-steam.py) adapts the link
order from `wine/link.sh` for Apple clang. The link kit uses `wine/state.py`
with the [Apple link map fix](AppleLinkMap.patch) to include Mesa objects
whose relative paths begin with `mesa-ios/obj/`. Use this fix before
generating the per-session reset table. Apply it from the upstream source
root with `git apply --unidiff-zero /path/to/AppleLinkMap.patch` on a copy.
It targets iOS 18 or later for the library because of the LLVM input.
The host and extension require iOS 27. See the matching build inventory for
the exact runtime pair. Never reuse a state table from another library.

The touch layout and button faces in [iDeckPadLayout.h](iDeckPadLayout.h)
and [iDeckPadFaces.inc](iDeckPadFaces.inc) adapt iDeck's existing controller
to UIKit. DroidDeck supplies controller transport. [NativePad.inc](NativePad.inc)
adds temporary Steam actions. iDeck also supplies the [launcher](Launcher.swift),
[floating menu](Overlay.swift), [input bridge](ControlsBridge.m),
[display geometry](Display.h) and [session state machine](Lifecycle.h).

The original archive digest comes from
[windows-pack.json](https://github.com/Droid-Deck/DroidDeck-iOS/blob/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb/app/windows-pack.json).
Re-archiving the payload with the upstream ZIP recipe reproduced that digest.
The packager creates a separate archive identity and a per-file SHA-256
manifest for the installer. These checks establish payload identity only.
They do not establish compilation or relinking of the runtime from source.

## Terms and provenance of notices

The upstream README specifies GPL-3.0 and `unlock/Cargo.toml` specifies
GPL-3.0-only. Preserve [GPLv3](Notices/DroidDeck-LICENSE.txt) for upstream
code and the file-level terms of adaptations. Original iDeck contributions
follow [CONTRIBUTING.md](../../CONTRIBUTING.md). The Madeira Converter
Exception and any “or later” grant apply only to files whose rights holders
granted them. No upstream endorsement is implied.

- DroidDeck's `LICENSE`, `NOTICE.md` and `app/cef/LICENSE.txt` are preserved
  in [Notices](Notices/README.md). The [ANGLE license](https://github.com/google/angle/blob/a0ccea1e8d1f2b7620db08c7cbbac7d01cfc38d6/LICENSE)
  identifies the text for the generated shaders. The generator revision
  remains unverified.
- [Rust.md](Notices/Rust.md) maps the 134 packages in the iOS dependency
  tree to license texts, including the three packages that omitted separate
  license files. The older iDeck pairing inventory describes a different build.
- The Mac shim uses DroidDeck's SDL controller integration. Its pinned
  [SDL release](https://github.com/libsdl-org/SDL/tree/release-3.4.22) and
  local joystick substitution are recorded in [SDL.txt](Notices/SDL.txt).
  The release binary has not been independently reproduced.
- [Fonts.txt](Notices/Fonts.txt) records the decoded MangoHud font identities,
  the [Fork Awesome OFL](https://github.com/ForkAwesome/Fork-Awesome/blob/1.2.0/LICENSES)
  and the [Unispace designer's public-domain statement](https://typodermicfonts.com/between-the-lines/stories/unispace/).
  It also credits the ProggyClean font in Dear ImGui.

## Windows runtime source references

These are the inputs named by the DroidDeck build scripts and their
submodule records. An upstream release can reuse existing build trees.
Exact correspondence to the packaged binaries requires separate evidence.

| Source | Revision or release | Relevant notices |
|---|---|---|
| [Madeira](https://github.com/willfaust/Madeira/tree/fbad430410b4075192166172447c859714726de9) | `fbad430410b4075192166172447c859714726de9` | [Madeira and D3D12](Notices/Runtime-Madeira.txt) |
| [Madeira Wine](https://github.com/willfaust/wine/tree/ddf92babc5ba71f4586cc4713f5a8eb39f63d39b) | `ddf92babc5ba71f4586cc4713f5a8eb39f63d39b` | The fork's own LGPL-2.1-or-later declaration and [Wine authors](Notices/Runtime-Wine-Authors.txt) |
| [FEX](https://github.com/willfaust/FEX/tree/1dc6ed4932bd231df1c53dd7b8043ffdee0ac34a) | `1dc6ed4932bd231df1c53dd7b8043ffdee0ac34a` | MIT upstream, GPL-3.0-or-later fork changes and [nested components](Notices/Runtime-Dependencies.txt) |
| [DXMT](https://github.com/willfaust/dxmt/tree/3d62913b75fb8b21ad6494f9d9f9853b19d9a014) | `3d62913b75fb8b21ad6494f9d9f9853b19d9a014` | MIT upstream, GPL fork changes and LGPL-2.1-or-later D3D9/DXSO portions |
| [Proton](https://github.com/ValveSoftware/Proton/tree/e78e12322b45bb31e95420a98d41e9aa13c2c07f) | `e78e12322b45bb31e95420a98d41e9aa13c2c07f` | [Proton and compatibility helpers](Notices/Runtime-Proton.txt) |
| [Valve Wine](https://github.com/ValveSoftware/wine/tree/957ac7cfa4f533fe995b3cccdddf9646b25f16f0) | `957ac7cfa4f533fe995b3cccdddf9646b25f16f0` | Changes relative to [Wine 11.0](https://github.com/wine-mirror/wine/tree/db11d0fe6a169c457e23d007e20404643d067aa8) |
| [Madeira media](https://github.com/willfaust/Madeira/blob/fbad430410b4075192166172447c859714726de9/build/ffmpeg/build.sh) and [TLS](https://github.com/willfaust/Madeira/blob/fbad430410b4075192166172447c859714726de9/build/gnutls-ios/build.sh) | FFmpeg 7.1.5, GnuTLS 3.8.9, GMP 6.3.0, Nettle and Hogweed 3.10.1 | [Library notices](Notices/Runtime-Libraries.txt) |
| Graphics, Lua and CA data | Mesa 25.0.7, KosmicKrisp from Mesa 26.3.3, MoltenVK v1.4.2, LuaJIT `b82d612fe6d4d9901e63cb9fb9d7ddd201b03180`, [curl CA extract](https://curl.se/docs/caextract.html) | [Graphics and LuaJIT](Notices/Runtime-Graphics.txt) and [MPL 2.0](Notices/MPL-2.0.txt) |

The recipe builds `arm64ec-windows/steam.exe` from Proton's
`steam_helper` and uses `lsteamclient` for compatibility. The helper is
distinct from Valve's separately obtained Steam client. Proton's
[lsteamclient directory terms](https://github.com/ValveSoftware/Proton/blob/e78e12322b45bb31e95420a98d41e9aa13c2c07f/lsteamclient/LICENSE)
include a Steamworks SDK agreement. The DroidDeck recipe compiles top-level
sources and generated wrappers. Verify the scope of any SDK material
separately before redistributing sources or binaries.

## Evidence and distribution limits

These credits and hashes identify inputs. They do not demonstrate that a
third party can reproduce, install or run the candidate. Follow the
[distribution review](../../docs/DISTRIBUTION.md) for the actual artifacts.

1. Provide the exact corresponding source, local changes, generated inputs,
   lockfiles, build and installation instructions for the shipped components.
   Include applicable relinking materials. In particular, verify a compatible
   `libwindows.dylib` link and regeneration of `windows.state` from its map.
   Alpha 8's relink package targets another library.
2. Match the final inventory to the source, notices and license grants.
   Review optional libraries, font identities, SDK terms and any platform
   permissions. Keep credentials, pairing records, saves, games and Valve's
   downloaded client out of the build and source companions.
3. Verify the final archive, extension, re-signing and installation path.
   Host checks and diagnostic reports cannot establish a successful
   on-device launch or repeated game and Steam transitions.
