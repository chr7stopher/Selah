# Selah game overlay for Windows

The overlay is an optional verse card for breaks and queues. Try it over the test scene below first. Use it only where the game and event rules allow external overlays. Selah has no anti-cheat certification.

## Read a verse

1. Open a passage in the Bible reader. Choose the translation you want on the left in Compare.
2. Check **View → Game overlay**. Selah reserves **F8** until you uncheck the option or exit. You can minimize Selah.
3. Focus a windowed or borderless game and press **F8**. A verse appears near the lower right of the window. Mouse clicks continue to the game.

| Key | Action |
| --- | --- |
| **F8** | Show or hide the card. Hide it to return the arrows to the game. |
| **↑ / ↓** | Go back or forward one verse. Long verses turn one page at a time. |
| **← / →** | Start the previous or next chapter at verse 1, including across books. |

Switching windows or minimizing the game dismisses the card. Reopening it starts at the main reader's selected verse. Only that reader writes your study progress. The overlay never opens automatically.

If the card does not appear, check the Selah status bar for an unavailable shortcut. Allow at least 320 × 240 logical pixels of visible space on one monitor. Exclusive fullscreen can cover desktop windows. If a title restricts overlays, leave this feature off and use Selah between sessions. Full desktop recordings may include the card.

## Test without a game

Use a Windows desktop, a build of Selah with this feature and the [standalone test scene](../tests/overlay-lab/scene.ps1). Run one command at a time from the source folder. Press **Esc** to close the scene.

```powershell
powershell.exe -NoProfile -STA -File .\tests\overlay-lab\scene.ps1
powershell.exe -NoProfile -STA -File .\tests\overlay-lab\scene.ps1 -Borderless
```

| Try | Expected result |
| --- | --- |
| Open John 14:6 in Selah, enable the overlay, focus the scene and tap an arrow | The Arrows counter advances and shows the direction. |
| Press F8 | The verse and edition appear over the moving scene. The focus loss count stays unchanged. |
| Click through the verse text and press Space | Both counters advance. The scene keeps focus. |
| Press ↓, ↑, →, then ← | The card shows John 14:7, 14:6, 15:1 and 14:1. The scene's Arrows counter stays unchanged. |
| Press F8 again and tap all four arrows | The card hides and the Arrows counter advances four times. |
| Open Esther 8:9 in Selah and repeat at a large font size | Navigate all pages forward and back without cutting off any text. |
| Move or resize the window, including across monitors with different scaling | The card follows the visible part of the window. |
| Alt+Tab, minimize or close the scene | The card disappears. It stays hidden when the scene regains focus. |
| Disable the feature in View and try the shortcut again | Selah leaves the key combination free. |

The Qt UI tests cover card sizing, pagination, navigation, window flags, theme contrast and progress. The Windows smoke test runs the scene's `-SelfTest` mode, which checks five rendered frames offscreen, then starts the packaged reader. The table above requires an interactive desktop. These checks cannot establish approval by a game or anti-cheat provider.

## How it works

Selah uses [registered Windows shortcuts](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerhotkey) and a [Qt display-only window](https://doc.qt.io/qt-6/qt.html#WindowType-enum). Pressing F8 selects the foreground window. Only while the card is visible, Selah checks that window's focus and client rectangle about eight times per second. It retains no list of applications. All four arrows are released on dismissal. If an arrow is unavailable, Selah releases any others it just registered and leaves the overlay closed.

The card draws Scripture from Selah's offline database. It needs no administrator access, screen capture, game memory, injected code, graphics hooks or changes to security settings.

### Compatibility research

| Reference | Implication for Selah |
| --- | --- |
| [OBS Game Capture](https://obsproject.com/kb/game-capture-source) and [capture certificate changes](https://obsproject.com/kb/capture-hook-certificate-update) | OBS's capture option depends on compatibility with particular games and signing certificates. Selah cannot inherit those permissions. |
| [Discord's overlay redesign](https://discord.com/blog/player-release-q12025) and [fullscreen limits](https://support.discord.com/hc/en-us/articles/25289844838551--Known-Issue-Game-Overlay) | Discord moved away from direct game hooking. Its experience supports targeting windowed and borderless modes. |
| [Xbox Game Bar widgets](https://learn.microsoft.com/en-us/xbox/game-bar/overview) and [click-through](https://learn.microsoft.com/en-us/xbox/game-bar/guide/click-through) | Pinned widgets offer a similar interaction. Game Bar would require a separate UWP XAML view. The current card uses Selah's Qt window. |
| [BattlEye FAQ](https://www.battleye.com/support/faq/) and [Bungie's compatibility guide](https://help.bungie.net/hc/en-us/articles/360049199891-Destiny-2-PC-and-Third-Party-Application-Feature-Compatibility) | Individual titles can restrict overlays and capture features. Check the publisher's rules before using Selah. |
