# First launch and JIT · Beta 1

[简体中文](GETTING_STARTED.zh-CN.md) · [Install the IPA](INSTALL_IPA.md) · [Play a game](USAGE.md) · [Build from source](BUILDING.md)

This guide covers **iDeck 0.2.0 Beta 1, Build 810**, installed directly on an iPhone running iOS 27 or later. Start on **Set up and play**. Follow the **Next** marker. The device checks run when you return to iDeck. **Check again** refreshes them without starting a download or changing VPN settings.

## 1. Install Steam

1. Connect to Wi-Fi and make room for Steam and the games you want to install. The IPA size only covers iDeck and the bundled runtime.
2. Tap **Install Steam**. Keep iDeck open while it prepares the Windows compatibility files, downloads the Steam client and browser from Valve, and verifies them.
3. Wait for the first card to show a checkmark. If you need to stop, use **Cancel installation**. Wait for it to finish stopping. Tap **Install Steam** again to retry. iDeck can reuse verified packages.

If the first card is already complete, leave the existing installation in place. An Alpha install lives in a different app container. Keep it until you have accounted for your local saves.

## 2. Connect LocalDevVPN

**Check this before you sideload.** Build 810 opens LocalDevVPN or tries its [built-in App Store link](../app/NativeSteam/Launcher.swift#L18-L39). On December 31, 2026 the link returned 404. Keep an installed copy. If you have no working local tunnel, you can install the app but you cannot finish setup on this build.

1. Tap **Connect LocalDevVPN**. In LocalDevVPN, tap **Connect** if needed. Only approve a VPN configuration you recognize. Switching VPNs may disconnect an existing tunnel.
2. Return to iDeck. Wait for the connection check. If the card is still highlighted, tap **Check again**.
3. Continue when the connection card is checked. Leave the connection active through pairing and JIT activation.

**Already using a local tunnel?** Connect it in its own app and return to iDeck. Tap **Check again**. You can skip opening LocalDevVPN if this card passes. The VPN icon alone cannot confirm that the phone can reach its own developer services.

<details>
<summary>What Build 810 checks</summary>

The [connection check](../app/Madeira/JITNetwork.swift#L33-L52) looks for a VPN interface with a local `10.7.x.x` address routing to `10.7.0.1`, then [checks TCP port 62078](../app/Madeira/JITNetwork.swift#L104-L132). The [helper](../app/NativeSteam/Unlock.m#L122-L129) separately discovers the local developer service port. A connection check can pass while JIT still fails. These are on-device checks. No router port forwarding is needed. We have not verified another VPN app as a replacement for LocalDevVPN on Build 810.

</details>

## 3. Pair this device

1. Tap **Pair in iDeck** and allow **Local Network** access. If iOS opens Settings, continue there.
2. Go to **Settings → Privacy & Security → Developer Mode**. Select the name shown by Setup. The released **Beta 1 (810)** shows **Pair with DroidDeck**. Builds from the updated source show **Pair with iDeck** for new requests. Both use the built-in helper.
3. Confirm on this iPhone. If prompted for your passcode, enter it only in the iOS system prompt. Return to iDeck and check that the pairing card is complete.

Pairing is usually a one-time step. Keep a working pairing even if iOS still lists the earlier name. If the entry is missing after you first grant access, return to iDeck, let any pending attempt finish, then tap **Pair in iDeck** again. Start pairing before looking for the entry in Settings.

## 4. Enable JIT and open Steam

1. Check **Automatic device checks**. If signing or the browser address space needs attention, see the table below.
2. Tap **Enable JIT**. Keep iDeck in the foreground. The helper may need internet access to prepare Apple's developer image. Wait for **JIT is ready** or a checkmark.
3. Turn the phone sideways. Tap **Launch Steam Big Picture** and stay in iDeck while Steam opens.
4. Sign in inside Steam and complete Steam Guard yourself. Continue to [Library, touch controls and quitting a game](USAGE.md).

**On the next launch**, skip completed cards. After iOS ends the app process, reconnect the local tunnel if needed and enable JIT again. For an automatic attempt, enable **Advanced options → Open Big Picture automatically next time**. The switch takes effect on the next cold start. Setup still waits for any missing prerequisites.

## Troubleshooting

Open **Advanced options → Runtime diagnostics** after the pending action finishes. Check for `iDeck 810 · Native Steam`. If the button says **Install Steam64**, you are using an [earlier build](STEAM64_SETUP.md).

| What you see | What to do |
| --- | --- |
| `Signing: check profile and extension` | [Re-sign the app and Unlock extension](INSTALL_IPA.md) with development signing, debugging and Increased Memory Limit. Preserve the existing Beta app identity. |
| `Browser address space: unavailable` | Fully close iDeck in the app switcher and reopen it. If the check keeps failing, report the device, OS and signing setup. Reinstalling Steam cannot fix the address layout. |
| Steam download or verification failed | Check free storage and network access to Valve. Retry **Install Steam**. For a Windows inventory mismatch, leave existing files untouched and report the message. |
| Connection stays unchecked | Connect on Wi-Fi, check which VPN is active, then tap **Check again**. If diagnostics report another VPN, review the [local connection requirements](#2-connect-localdevvpn). |
| No pairing entry, timeout or rejected pairing | Enable **Settings → Apps → iDeck → Local Network**, confirm Developer Mode, then start a new pairing attempt from iDeck. |
| Developer image unavailable | Check the internet connection and retry **Enable JIT**. If the helper timed out, fully close and reopen iDeck first. |
| Steam asks for landscape or stalls on launch | Allow landscape rotation, turn the phone sideways and keep iDeck in front. If asked to reopen, close iDeck fully, reopen it and enable JIT again. |

[Report a problem](https://github.com/kuscholar/iDeck/issues/new) with the last completed step and redacted diagnostics. Do not upload profiles, pairing records, device IDs, passwords, Steam Guard codes or account details.
