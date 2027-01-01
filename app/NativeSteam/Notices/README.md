# Native Steam credits and licenses

Thank you to **Kurt Himebauch and the DroidDeck contributors** for
[DroidDeck for iOS 0.3.22](https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb).
Their launcher, device setup, Steam integration, controller transport and
Windows runtime made this version of iDeck possible. We also thank
**Will Faust and the Madeira contributors** for bringing the underlying
compatibility and graphics components to iOS.

Thank you to **Straw Dynamics** for the [slashplayed WireGuard peer](https://github.com/paulstraw/slashplayed/tree/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f)
and handoff design. See [Slashplayed-MIT.txt](Slashplayed-MIT.txt). The
Clash instructions draw on DroidDeck and [iLoader X](https://iamgasgass.github.io/iLoaderX/loopback.html).

iDeck is independently maintained. No endorsement by DroidDeck, Madeira,
Valve or Apple is implied. Steam and games are obtained separately under
their owners' terms.

In iDeck, open **Runtime diagnostics → Credits and licenses** to read the
files offline. The [source and modification record](../PROVENANCE.md) identifies
the build inputs, iDeck changes and limits of the available evidence.
Upstream notices retain the wording and file references of their own
projects. Individual licenses govern the components listed below.

## Application and interface

| Component | Included notices |
|---|---|
| DroidDeck-iOS, including the GPL-3.0-only Rust helper | [GNU GPL version 3](DroidDeck-LICENSE.txt) and [original third-party notices](DroidDeck-NOTICE.md) |
| Jackson Coxson and the idevice contributors | [idevice 0.1.68 MIT license](idevice-MIT.txt) and [all 134 Rust build dependencies](Rust.md) |
| Chromium Embedded Framework interfaces | [CEF license](CEF-LICENSE.txt) |
| ANGLE Project Authors, generated Metal shaders in `angle.metal` | [ANGLE license](ANGLE-LICENSE.txt) |
| Sam Lantinga and SDL contributors, controller support in the Mac shim | [SDL 3.4.22 and supporting notices](SDL.txt) |
| flightlessmango, Omar Cornut, Evan Pezent, Gabi Melman, Victor Zverovich and contributors | [MangoHud, Dear ImGui, ImPlot, spdlog, fmt and Khronos dependencies](MangoHud.txt) |
| Ray Larabie, Typodermic Fonts, Fork Awesome contributors, Dave Gandy and Tristan Grimmer | [Unispace, Fork Awesome including SIL OFL 1.1, and ProggyClean](Fonts.txt) |
| Valve, NVIDIA, Qualcomm and AMD graphics contributions | [gamescope, Snapdragon GSR and FidelityFX Super Resolution](DroidDeck-NOTICE.md) |

## Windows compatibility runtime

| Component | Included notices |
|---|---|
| Madeira, Wine, FEX, DXMT, David Acevedo's D3D9 work and Madeira D3D12 | [Fork terms and file-level credits](Runtime-Madeira.txt) and [Wine authors](Runtime-Wine-Authors.txt) |
| Valve's Proton compatibility helpers | [Proton, steam_helper and the separate lsteamclient SDK terms](Runtime-Proton.txt) |
| Source dependencies of FEX, DXMT and related libraries | [Dependency and LLVM notices](Runtime-Dependencies.txt) |
| Mesa, MoltenVK, SPIR-V, Vulkan headers, bcdec and LuaJIT | [Graphics and LuaJIT notices](Runtime-Graphics.txt) and [Apache 2.0](Apache-2.0.txt) |
| FFmpeg, GnuTLS, GNU MP, Nettle and Hogweed | [Media and library credits](Runtime-Libraries.txt), [LGPL 2.1](LGPL-2.1.txt) and [LGPL 3.0](LGPL-3.0.txt) |
| Mozilla CA data distributed via curl | [MPL 2.0](MPL-2.0.txt) |

The runtime notices follow the releases and build scripts identified in
the source record. Some dependencies are optional or used only at build
time. Keep the notices with the applicable source and relinking materials.
The Madeira Converter Exception applies only where the rights holders
grant it.
