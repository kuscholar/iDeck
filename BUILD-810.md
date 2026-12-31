# iDeck 0.2.0 Beta 1 · Build 810

[Release and downloads](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) · [Install](docs/INSTALL_IPA.md) · [Setup](docs/GETTING_STARTED.md) · [Controls and games](docs/USAGE.md) · [中文指南](README.zh-CN.md)

Beta 1 brings the native Steam backend to iDeck. The familiar Setup screen guides you through installing Steam, connecting LocalDevVPN, pairing the phone and enabling JIT.

- The in-game controller uses iDeck’s 18-control layout, with four optional rear buttons.
- Steam uses the active window size to reduce letterboxing on wider displays.
- The Windows compatibility files are included. The installer downloads Steam from Valve and can resume interrupted downloads.

## Installation

Use an iPhone running iOS 27 or later. Sign the app and its Unlock extension together with a compatible signing tool. Keep the Increased Memory Limit entitlement enabled. Install alongside Alpha 8 under a separate app identity if you have a free signing slot. Save files and logins from Alpha 8 do not migrate automatically. Keep your existing installation and back up your saves.

Check the [local connection requirements](docs/GETTING_STARTED.md#2-connect-localdevvpn) before sideloading. Keep an existing copy of LocalDevVPN.

In Setup, choose **Install Steam**. Connect LocalDevVPN, tap **Pair in iDeck** and allow local network access. Open **Settings → Privacy & Security → Developer Mode** and choose **Pair with DroidDeck**. The name comes from the pairing helper. If it does not appear after you first allow local network access, return to iDeck and tap **Pair in iDeck** again. Return to iDeck to enable JIT and launch Steam Big Picture.

Build 810 received a positive hands-on report after an in-place upgrade. A clean install and five consecutive game sessions have not been verified for this build.

## Source and credits

[Build instructions](docs/BUILDING.md) · [Runtime source and relinking](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SOURCE-ACCESS.md) · [License archive](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-licenses.tar.gz)

Thanks to Kurt Himebauch and the [DroidDeck-iOS contributors](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb) for the host, pairing, client integration, controller transport and Windows runtime. Thanks also to [Madeira](https://github.com/willfaust/Madeira) and the Wine, FEX, DXMT, Mesa and Proton contributors. iDeck is independently maintained. Component notices are available under **Runtime diagnostics → Credits and licenses**.
