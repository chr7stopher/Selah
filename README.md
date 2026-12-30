# Selah

Selah is a free Bible reader for Windows. All 12 translations and four commentaries work offline. You don’t need an account.

The Bible reader is inspired by [bible-tui](https://github.com/codysechelski/bible-tui) by [Cody Sechelski](https://github.com/codysechelski). [Credits](SOURCES.txt) · [MIT notice](windows/licenses/bible-tui%20MIT.txt)

## [Download Selah for Windows](https://github.com/chr7stopher/Selah/releases/download/v2.0/Selah-v2.0-Windows-x64.zip)

**Version 2.0 · 64-bit Windows · 35 MB**

1. Click the download link above. In **Downloads**, find **Selah-v2.0-Windows-x64.zip**.
2. Right-click the ZIP, choose **Extract All**, then **Extract**.
3. In the new folder, open **Selah** and double-click **Selah.exe**. Windows may show it as **Selah** with the file type **Application**.

There’s no installer. Keep the files together. To open Selah from your desktop, create a shortcut to **Selah.exe**.

<details>
<summary>Can’t find the download?</summary>

Press **Ctrl+J** in your browser. Find **Selah-v2.0-Windows-x64.zip** and choose **Show in folder**.

If you have **Selah-main.zip**, you downloaded the source code. [Get the Windows app here](https://github.com/chr7stopher/Selah/releases/download/v2.0/Selah-v2.0-Windows-x64.zip).

</details>

## Preview the next version

The screenshots below show the [upcoming update](https://github.com/chr7stopher/Selah/pull/1). The current v2.0 download has the original four themes and does not include the game overlay.

Open **Theme** and choose **Ocean dark** or **Ocean light**. Both use the colors of the [Read Gospel Bible reader](https://readgospel.com/bible/). Verse numbers appear in gold, selected text in blue and your saved word keeps its gold marker. New readers start in Ocean dark. If you already chose a theme, Selah keeps it.

![John 3 in Ocean dark, with highlighted verses, a gold word and notes](docs/reader.png)

### Game overlay

Open a passage in Selah and press **Insert**. The card shows the entire section containing your verse. For example, Genesis 14:17–24 appears together as **Section 3/3**. A gold line marks the current section of the chapter.

| Key | In the overlay |
| --- | --- |
| **Insert** | Show or hide the card. The shortcut is ready when Selah starts. |
| **←** or **↑** | Previous section |
| **→** or **↓** | Next section |

Keep going across chapters and books in either direction. Hide the card to return the arrow keys to the game. Reopen it to resume your section in the same session. Choosing another verse or translation in Selah changes the starting point.

![The entire third section of Genesis 14 in Selah’s overlay](docs/overlay.png)

Use the overlay with windowed or borderless games that allow it. Mouse clicks pass through the card. Uncheck **View → Game overlay** to release Insert for the rest of the session. [Overlay guide and compatibility](https://github.com/chr7stopher/Selah/blob/feature/ocean-reader-overlay/docs/overlay.md)

[See Ocean light, Compare, Bookshelf and more](docs/guide.md) · [Read Gospel](https://readgospel.com/#selah)

## Read your first passage

Click **Start reading**. On the **What Jesus promises** page, click **John 3:16** in the first answer. The verse opens in **Bible reader**. Choose **Read the whole chapter** to see what Jesus said to Nicodemus.

To go straight to a passage, type **Psalm 23** in the search box at the top and press **Enter**. Open **Compare** to read a second translation alongside the first.

![Psalm 23 in the American King James Version and Berean Study Bible, with commentary on the right](docs/compare.png)

## Save your place

Point at a word and press **K**. It turns gold, and Selah opens there next time. Click **Resume** to return to it while you’re reading elsewhere.

When you finish a chapter or section, click **Mark as read**. You can see your progress in **Bookshelf**.

## Shortcuts

Point at a verse, then press a key.

| Key | Action |
| --- | --- |
| **C** | Highlight the verse. Press again to clear it. |
| **M** | Bookmark the verse. |
| **I** | Write a note. |
| **Y** twice | Copy the verse with its reference and translation. |

Open **Saved** for your bookmarks, highlights and notes. Press **F1** for all shortcuts.

## Moving from v1.0

1. In v1.0, choose **Bible reader → Menu → Study backup → Save study file**.
2. In v2.0, choose **File → Bring in a study backup** and select the file you saved.

Keep [v1.0](https://github.com/chr7stopher/Selah/releases/tag/v1.0) if you use **Listen**, **reminders** or the **saved passages list**. These are only in v1.0. Both versions can stay on the same computer.

[Reading and backups](docs/reading.md) · [Screenshots](docs/guide.md) · [Release notes and checksum](https://github.com/chr7stopher/Selah/releases/tag/v2.0)

---

Selah uses Qt 6 and [PhantomStyle](https://github.com/randrew/phantomstyle) by cancel. [Build from source](docs/build.md) · [License](LICENSE) · [Sources and credits](SOURCES.txt) · [Report a problem](https://github.com/chr7stopher/Selah/issues/new)
