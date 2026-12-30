# Selah game overlay for Windows

The overlay is an optional reading card for breaks and queues. Try it over the test scene below first. Use it only where the game and event rules allow external overlays. Selah has no anti-cheat certification.

## Read by section

1. Start Selah. The **Insert** shortcut is ready automatically. Open a passage in the Bible reader to choose a starting point. In Compare, the card uses the translation on the left.
2. Press **Insert** over the main Selah window to try it, or focus a windowed or borderless game and press **Insert** there. The card opens to the page containing your selected verse. Mouse clicks pass through it.

Uncheck **View → Game overlay** to free Insert for the rest of this session. If another app already has Insert, Selah leaves the option unchecked and shows a message. Free the key, then check the option to retry.

| Key | Action |
| --- | --- |
| **Insert** | Show or hide the card. Hiding it releases all four arrows. |
| **← / →** | Jump to the start of the previous or next section. From the last section, Right opens the next chapter. From the first, Left opens the previous chapter’s last section. |
| **↑ / ↓** | Read one page at a time, continuing into the neighboring section at either end. |

The header shows your section within the chapter. The gold segment marks that section. **Page** in the footer counts the screens of text in the current section. For example, Genesis 14:17–24 starts at **Section 3/3** and **Page 1**. Resizing the window can change the number of pages without changing sections.

The card follows the same boundaries as **One section** in the reader, even in Whole chapter mode. Both pairs of arrows continue across books and stop at the ends of the Bible.

Switching windows or minimizing the game hides the card. Press Insert to return to your page during the same session. Choosing a different verse or translation in the reader gives the card a new starting point. Only the main reader writes study progress.

If the card does not appear, check the Selah status bar for an unavailable shortcut. Allow at least 320 × 240 logical pixels of visible space on one monitor. Exclusive fullscreen can cover desktop windows. If a title restricts overlays, leave this feature off and use Selah between sessions. Full desktop recordings may include the card.

## Test without a game

Use a Windows desktop, a build of Selah with this feature and the [standalone test scene](../tests/overlay-lab/scene.ps1). Run one command at a time from the source folder. Press **Esc** to close the scene.

```powershell
powershell.exe -NoProfile -STA -File .\tests\overlay-lab\scene.ps1
powershell.exe -NoProfile -STA -File .\tests\overlay-lab\scene.ps1 -Borderless
```

| Try | Expected result |
| --- | --- |
| Start Selah, open John 14:1, focus the scene and tap an arrow | The Arrows counter advances and shows the direction. |
| Press Insert | John 14:1–14 and the edition appear over the moving scene. The focus loss count stays unchanged. |
| Click through the verse text and press Space | Both counters advance. The scene keeps focus. |
| Press → three times, then ← | The card shows John 14:15–24, 14:25–31, 15:1–8 and 14:25–31. The scene's Arrows counter stays unchanged. |
| Press →, ↑, then ↓ | Move from the first page of John 15 back to the last page of John 14 and forward again. |
| Press Insert again and tap all four arrows | The card hides and the Arrows counter advances four times. |
| Press Insert to reopen | The card resumes at John 15:1–8. |
| Open Esther 8:9 in Selah and repeat at a large font size | Navigate all pages forward and back without cutting off any text. |
| Move or resize the window, including across monitors with different scaling | The card follows the visible part of the window. |
| Alt+Tab, minimize or close the scene | The card disappears. It stays hidden when the scene regains focus. |
| Disable the feature in View and try the shortcut again | Selah leaves the key combination free. |

The Qt UI tests cover section and page counts, card sizing, navigation, window flags, theme contrast and progress. The Windows smoke test runs the scene's `-SelfTest` mode, starts the packaged reader and checks that only Insert is reserved at launch. The table above requires an interactive desktop. These checks cannot establish approval by a game or anti-cheat provider.

## How it works

Selah uses [registered Windows shortcuts](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerhotkey) and a [Qt display-only window](https://doc.qt.io/qt-6/qt.html#WindowType-enum). Pressing Insert selects the foreground window. Only while the card is visible, Selah checks that window's focus and client rectangle about eight times per second. It retains no list of applications. All four arrows are released on dismissal. If an arrow is unavailable, Selah releases any others it just registered and leaves the overlay closed.

The card draws Scripture from Selah's offline database. It needs no administrator access, screen capture, game memory, injected code, graphics hooks or changes to security settings.

### Compatibility research

| Reference | Implication for Selah |
| --- | --- |
| [OBS Game Capture](https://obsproject.com/kb/game-capture-source) and [capture certificate changes](https://obsproject.com/kb/capture-hook-certificate-update) | OBS's capture option depends on compatibility with particular games and signing certificates. Selah cannot inherit those permissions. |
| [Discord's overlay redesign](https://discord.com/blog/player-release-q12025) and [fullscreen limits](https://support.discord.com/hc/en-us/articles/25289844838551--Known-Issue-Game-Overlay) | Discord moved away from direct game hooking. Its experience supports targeting windowed and borderless modes. |
| [Xbox Game Bar widgets](https://learn.microsoft.com/en-us/xbox/game-bar/overview) and [click-through](https://learn.microsoft.com/en-us/xbox/game-bar/guide/click-through) | Pinned widgets offer a similar interaction. Game Bar would require a separate UWP XAML view. The current card uses Selah's Qt window. |
| [BattlEye FAQ](https://www.battleye.com/support/faq/) and [Bungie's compatibility guide](https://help.bungie.net/hc/en-us/articles/360049199891-Destiny-2-PC-and-Third-Party-Application-Feature-Compatibility) | Individual titles can restrict overlays and capture features. Check the publisher's rules before using Selah. |
