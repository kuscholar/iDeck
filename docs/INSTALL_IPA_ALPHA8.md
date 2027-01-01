# Install or update iDeck Alpha 7

> **Earlier versions** · This archived Alpha 7 guide was retained in the Alpha 8 source tree.
>
> **Beta 1 · Build 811** · [Install](INSTALL_IPA.md) · [Setup and JIT](GETTING_STARTED.md) · [中文教程](GETTING_STARTED.zh-CN.md)

[Release and all seven files](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.7) ·
[Alpha 7 中文安装指南](https://github.com/kuscholar/iDeck/blob/v0.1.3-alpha.7/README.zh-CN.md) · [Device results](release/ALPHA7_VALIDATION.md)

## Before installing

- Use a trusted USB connection. Download
  [iDeck-0.1.3-alpha.7-build791.ipa](https://github.com/kuscholar/iDeck/releases/download/v0.1.3-alpha.7/iDeck-0.1.3-alpha.7-build791.ipa)
  and [SHA256SUMS](https://github.com/kuscholar/iDeck/releases/download/v0.1.3-alpha.7/SHA256SUMS)
  into the same folder. In Terminal, from that folder, run the commands
  below. Continue only if the verification line ends in `OK`.
- **Updating an existing installation?** Exit the game, wait for Steam
  Cloud, and back up local saves, including games without cloud support.
  Keep the installed app and use the same signing team and final bundle
  ID. If your signer would uninstall iDeck, create a second app or change
  ownership, stop and review its settings. Uninstalling can erase the
  local library. The public IPA uses the Alpha 6 identity. A lab build or
  an Xcode build with another ID has a separate container.

```sh
grep -F '  iDeck-0.1.3-alpha.7-build791.ipa' SHA256SUMS | shasum -a 256 -c -
```

## Sign and install

1. Select your iPhone in iLoader and choose **Import IPA**. Use your
   own development signing account. The published IPA has ad-hoc
   signatures and contains no developer profile. Keep the main app,
   `MadeiraJITHelper.appex` and nested signatures together. Use matching
   profiles with debugging permission (`get-task-allow`).
2. The test installation used iLoader 2.4.5 over USB with Memory+
   enabled and extended virtual addressing disabled. Verify the actual
   signing and address checks in iDeck. Other tools, profiles and devices
   can behave differently. Complete iOS trust and Developer Mode prompts
   as required. See [iLoader and JIT](JIT.md#updating-ideck-with-iloader).
3. Open iDeck. Keep a working Steam64 installation. On a new install,
   choose **Install Steam64**, keep iDeck open and follow its restart
   prompt. The launcher downloads the matching client from Valve.
   [Steam64 setup and repair](STEAM64_SETUP.md) covers separate legacy
   environments and rollback.
4. Connect LocalDevVPN and pair if needed. On-device pairing uses iOS 27.
   On iOS 26, import your own pairing file. Allow Local Network access.
   With **Built-in StikJIT** selected, tap **Enable JIT**, wait for
   confirmation and tap **Launch Steam Big Picture**. Each new app
   process needs JIT again. Complete Steam Guard in Valve's UI.

## Return from a game

If Steam reports another device or a pending upload, cancel the launch.
Exit and sync on that device before trying again. Do not overwrite a
save when you are unsure which copy is current.

Use **Exit game → Steam**, confirm and handle any in-game save prompt.
Wait for **Play** and current cloud status before the next launch.
If Steam stalls before login, check that no game is running, reopen iDeck
and enable JIT again. The test device encountered a small JIT pool on one
launch. Reinstalling Steam or deleting account data is unnecessary for
this failure. A long idle session may also prevent later launches.

The test covered one iPhone 15 Pro Max on iOS 27.0 with a separate test
identity. It covered menu entry and exit in Crab Game. Other games,
multiplayer, iPad, save restoration and the final public re-signing
workflow on your device remain unverified. Never share credentials,
pairing files, profiles or unredacted logs in reports.

## Modify and re-sign on macOS

The release's source and relink assets preserve component licenses. To modify
an LGPL static library, rebuild it for the matching iOS arm64 ABI, replace the
archive in the relink kit and run `python3 relink.py`. Replace the extracted
IPA's `Madeira.debug.dylib` with the output. Obtain your own main/helper development
profiles and use `tools/resign-app.py` from the source asset; see
[the audit](IPA_RELEASE_AUDIT.md). Recipients can modify and debug those changes.
Your own identity/profiles are required; the maintainer's key is not.
