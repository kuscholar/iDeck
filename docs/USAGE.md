# Playing games in iDeck

[简体中文](USAGE.zh-CN.md) · [iDeck](../README.md) · [Install the IPA](INSTALL_IPA.md) · [Getting started](GETTING_STARTED.md)

**0.2.0 Beta 1 · Build 810** · Start here once Steam Big Picture opens. Keep your iPhone in landscape.

## Find and launch a game

1. Sign in inside Steam. Tap a field to type, swipe to scroll, and tap an item to open it. With a controller, use the D-pad or left stick to move. Follow Steam’s button prompts, usually **A** to select and **B** to go back.
2. Tap the floating gamepad icon, then **Steam** → **Library**. Choose a Windows game you own. For a first try, pick one with controller support.
3. Choose **Install** if needed. Wait for the download and any updates, then choose **Play**. Keep iDeck in the foreground while the game starts. Compatibility varies by game.

If Steam reports another session or a cloud save conflict, cancel the launch. Finish the session on the other device and check which save is current before continuing.

## Use the floating controls

Tap the **round gamepad icon** to open the panel. Drag the icon to either edge to move it. Tap **×** to close the panel. Touches outside it still reach Steam or the game.

| You want to… | What to do |
|---|---|
| Open Steam over a game | Tap **Steam**. Opening a menu may leave the game running. |
| Type | Tap **Keyboard** for Steam’s keyboard. Close it to bring back the touch controls. You can also use a connected keyboard. |
| See frame rate | Tap **Quick menu** (sometimes **Quick**), open **Performance** and raise the overlay level if available. |
| Return to a running game | While Steam is in front, reopen the floating panel and tap **Resume** if shown. |

Use **Touch controls** to show or hide the virtual controller. By default it’s hidden in Steam and visible in games. iDeck remembers each choice separately. To change the game setting, look for **In game** at the top of the panel. Connecting a physical controller can hide the virtual one. Turn **Touch controls** back on if needed.

- Drag **LS** or **RS** to move a stick. Tap **L3** or **R3** to click it. For game menus that accept mouse input, try tapping or dragging away from the buttons.
- Adjust **Size**, **Opacity** and **Touch feedback** in the panel. Tap the sliders icon for **Settings**. **Right trackpad** replaces **RS** with **PAD**. **Back buttons** adds **L4/L5** and **R4/R5**. **Device rumble** controls vibration from the game.
- If a button or the trackpad does the wrong thing, check the game’s controller layout in Steam Input. Each game can map these controls differently.

## Save, quit and play again

Save in the game, wait for saving to finish, then use the game’s **Quit** or **Exit to Desktop** command. If needed, open **Steam**, select the running game and use its exit option. Wait for Steam to show **Play** again and for any Steam Cloud sync to finish before switching devices or closing iDeck. Keep a separate backup of local saves.

If an alert says the previous game didn’t close completely, fully close iDeck in the app switcher and reopen it. In the released Build 810 the button may still say **Close DroidDeck**. In builds from the updated source it says **Close iDeck**. Both close iDeck.

## Next time you open iDeck

After fully closing iDeck, enable JIT again. If Setup needs a connection, reconnect LocalDevVPN, return to Setup and tap **Check again**. Choose **Enable JIT**, then **Launch Steam Big Picture**.

To have iDeck try enabling JIT and opening Steam when the other checks pass, turn on **Settings** → **Start Steam automatically** in the floating panel. Setup shows the same switch under **Advanced options** → **Open Big Picture automatically next time**.

## Report a problem

In Setup, open **Advanced options** → **Runtime diagnostics**. In an [iDeck issue](https://github.com/kuscholar/iDeck/issues), include your iPhone model, iOS version, build, game, input method and the last step that worked. Mention whether Steam returned to **Play**. Share only relevant, redacted text. Keep account details, pairing files, device identifiers and saves private.
