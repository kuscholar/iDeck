# Install iDeck 0.2.0 Beta 1 · Build 811

[简体中文](INSTALL_IPA.zh-CN.md) · [Beta 1 release](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) · [Older Alpha guide](INSTALL_IPA_ALPHA8.md)

Use an **iPhone running iOS 27 or later**, a computer and a USB data cable. Install iDeck directly on the phone. **LiveContainer is unsupported** because iOS cannot register iDeck’s embedded Unlock extension there.

> **Before you install** · The LocalDevVPN App Store listing was unavailable when we checked. Keep any installed copy. If you don’t have it, read the [local tunnel and JIT requirements](GETTING_STARTED.md#2-connect-localdevvpn) first. You can open Setup without the tunnel, but launching Steam requires a working connection to the phone’s developer service.
>
> **Beta 2 (Build 812) is in development.** The download and checksum below apply to 811. If you have 812, use [Set up local VPN](GETTING_STARTED.md#beta-2-vpn-setup) at step 2. New users can choose WireGuard on Wi-Fi without installing LocalDevVPN.

## Keep your existing installation

**Updating from 810?** Back up your saves and install over the existing Beta using the same signing account, team and final bundle ID. Keep a working pairing. There’s no need to pair again just to change the displayed name.

- **Coming from Alpha 8?** Quit your game, let Steam Cloud finish syncing and back up local saves outside iDeck, especially for games without cloud saves. Keep Alpha installed. Beta uses a separate app identity and does not automatically import Alpha’s login, games or saves. Make sure you have a free signing slot. Cancel if your signer proposes replacing Alpha or uninstalling an existing app.
- **Renewing Beta?** Keep the same signing account, team and final bundle ID. Install over the existing Beta. Apple’s [Personal Team limits](https://developer.apple.com/help/account/basics/about-your-developer-account/) include three apps per device and seven-day profiles. Renew before expiry to avoid interruptions.

## Download and verify

Download [iDeck-0.2.0-build811.ipa](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build811.ipa) and [SHA256SUMS](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SHA256SUMS). The IPA is 61,517,337 bytes and includes the Windows compatibility files. Steam downloads later in Setup. You can skip the source archives.

Check the original IPA before signing. Run the command for your computer from the download folder.

| System | Command |
|---|---|
| macOS Terminal | `shasum -a 256 iDeck-0.2.0-build811.ipa` |
| Windows PowerShell | `Get-FileHash .\iDeck-0.2.0-build811.ipa -Algorithm SHA256` |
| Linux terminal | `sha256sum iDeck-0.2.0-build811.ipa` |

Compare the result with this release digest, ignoring letter case.

```text
f6b4dc09dce16419c53de84df1da374e3e8425e0ccd6ed0b92a4d215a92b5c9d
```

If it differs, download the IPA again from the release page.

## Sign and install over USB

The IPA has ad hoc signatures and no device profiles. Your signer must sign the app, its nested libraries and **Unlock.appex** together for your phone. Use development signing with debugging allowed (`get-task-allow`) and [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) on the main app.

1. Install [iloader](https://iloader.app/) on your computer. Follow its [platform prerequisites](https://github.com/nab138/iloader#how-to-use), including iTunes on Windows.
2. Connect and unlock the iPhone. Tap **Trust** if prompted and enter the device passcode. Open iloader, select the correct phone and sign in with your own Apple Account.
3. Choose **Import IPA** and select the verified file. If offered, keep the extension and enable **Increased Memory Limit**. Let signing and installation finish. If the tool asks to revoke certificates, check which other apps use them before proceeding.
4. If iOS reports an untrusted developer, open **Settings → General → VPN & Device Management**. Under **Developer App**, choose your own account and follow the trust prompts.
5. Turn on **Settings → Privacy & Security → Developer Mode**. Restart when prompted, unlock the phone and confirm **Enable**. If the switch is missing, complete device pairing with your computer first. See [Apple’s Developer Mode guide](https://developer.apple.com/documentation/xcode/enabling-developer-mode-on-a-device).

## Check the first launch

Open iDeck. Look for **Set up and play** with **Install Steam** as the first step. In **Advanced options → Runtime diagnostics**, confirm `iDeck 811 · Native Steam`, `Signing: OK` and `Browser address space: OK`.

| If you see | What to do |
|---|---|
| Device missing or installation fails | Unlock the phone, reconnect over USB and confirm trust. Check available space, signing slots and profile validity. Keep the existing app installed. |
| `Signing: check profile and extension` | Re-sign the original IPA with a compatible tool. Keep Unlock and the main app’s memory entitlement. For manual signing, check the [profile requirements](../tools/resign-app.py). The supplied IDs are `com.kuscholar.ideck.native` and `com.kuscholar.ideck.native.JITHelper`. |
| `Browser address space: unavailable` | Fully quit iDeck and reopen it. If the warning persists, record the iPhone model, iOS version and diagnostic message. Leave your app data intact. |

On an iPhone 15 Pro Max running iOS 27, we used iLoader to install Build 811 in a fresh app container with a test bundle ID. We verified pairing, JIT and the Steam Big Picture home screen. We haven’t verified installation with the public bundle ID or five consecutive game sessions.

**Next** · [Install Steam, pair the phone and enable JIT](GETTING_STARTED.md) · [Game controls and usage](USAGE.md)
