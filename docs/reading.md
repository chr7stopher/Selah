# Reading and study guide

[Move from v1.0](#move-from-v10) · [Save your place](#save-your-place) · [Shortcuts](#shortcuts) · [Backups](#keep-a-backup) · [Screenshots](guide.md)

## Update from v2.0

Close Selah and extract [v2.1](https://github.com/chr7stopher/Selah/releases/download/v2.1/Selah-v2.1-Windows-x64.zip) into a new folder. Open **Selah.exe** under the same Windows account. Your study data and reading progress carry over automatically.

## Move from v1.0

Selah v1.0 keeps your study data in a separate folder. To bring your notes and progress into v2.1, make a backup in v1.0 first.

1. In v1.0, open **Bible reader → Menu → Study backup → Save study file**. Keep a copy of `Selah-study.json` somewhere private. Note the verse where you stopped.
2. [Download v2.1](https://github.com/chr7stopher/Selah/releases/download/v2.1/Selah-v2.1-Windows-x64.zip). Extract the ZIP into a new folder. Open **Selah.exe** in that folder.
3. Choose **File → Bring in a study backup** and select the JSON file from step 1.
4. Check **Saved** for your notes, highlights and bookmarks. Open **Bookshelf** to check your progress. Mark your word again with **K**.

Selah combines the verses you’ve marked as read in both versions. If you wrote two different notes on the same verse, the v2.1 note stays in place. The same rule applies to highlight colors.

Keep your original backup. V2.1 preserves your old saved passages in the backup file, but you’ll need [v1.0](https://github.com/chr7stopher/Selah/releases/tag/v1.0) to browse that list. If you move a backup back to v1.0, it can cut notes off after 12,000 characters.

## Read a chapter or a section

Select **Bible reader**. In the search box above the text, type **Psalm 23** and press **Enter**. You can also choose a book and chapter from the lists on the left.

- **Whole chapter** is the default. **One section** divides the chapter into shorter readings. Selah remembers your choice.
- **Mark as read** counts the verses you have open. **Undo** reverses that change. Reading chapters in a different order is fine.
- **Bookshelf** groups the 66 books by testament and type. Select a book to pick up at its first unread verse.
- Choose **Theme → Ocean dark** or **Ocean light** for the colors of the [Read Gospel Bible reader](https://readgospel.com/bible/). New profiles start in Ocean dark. Selah keeps your saved theme, including Lamplight, Olive grove, Vineyard and Parchment. Use **−** and **+** to adjust the text size.

The book groups follow Lifeway’s Bible Bookshelf and Cru’s study guide. Section boundaries use OpenBible.info’s pericope data. [Sources and credits](../SOURCES.txt)

## Read over a game on Windows

Start Selah and press **Insert** to show or hide the card. You can try it over Selah or switch to a windowed or borderless game that allows overlays. Each card shows one complete section. Use **←** or **↑** for the previous section and **→** or **↓** for the next. Both directions continue across chapters and books. Hide the card to give the game its arrow keys back.

Switching away hides the card. Reopening it resumes your section during this session unless you change the selected verse or translation in the main reader. The card ignores clicks and leaves your notes, progress and saved word alone. Uncheck **View → Game overlay** to release Insert for this session. It is enabled automatically the next time you launch Selah.

See [compatibility and the test scene](overlay.md) before using it with a game.

## Save your place

Point at a word and press **K**. That word turns gold. The next time you open Selah, it returns to that word and translation. Select **Resume** or press **Shift+K** to return while reading elsewhere. Press **K** over the gold word again to clear it.

There’s one gold word. For places you want to keep, point at each verse and press **M** to bookmark it. Marking a passage as read clears a gold word inside it.

## Search and compare

Press **/** and enter a word or phrase. Use quotation marks for an exact phrase such as **"living water"**. Narrow the search to a testament or book, then select a result. **Ctrl+F** searches inside your current reading.

Use **Compare** to read another edition beside the first. Point at an edition and tap **Y** twice to copy its verse, including the reference and translation. With a single edition open, hold **E** to see the Berean Study Bible if you’re reading a different edition.

## Highlight and take notes

Point at a verse and press **C**. Press **C** again to remove the highlight. Use **1** through **6** to set or change the color directly. **0** clears it.

Press **I** to type a note about the verse. **U** opens or closes **Study**, which shows your note separately from the commentary. Choose G. Campbell Morgan, Arthur S. Peake, Joseph Sutcliffe or William Burkitt. Burkitt covers the New Testament. Coverage varies by passage.

## Shortcuts

| To do this | Press |
| --- | --- |
| Open What Jesus promises, Bible reader or Bookshelf | **Ctrl+1**, **Ctrl+2** or **Ctrl+3** |
| Switch between the reader and your previous tab | **B** |
| Choose a verse | **↑** or **↓** |
| Move one chapter or section | **←** or **→** in the text |
| Go to a reference | **G** |
| Search the Bible or find in this reading | **/** or **Ctrl+F** |
| Mark this reading as read | **Ctrl+R** |
| Open saved items or recent passages | **Ctrl+D** or **Shift+H** |
| Show all shortcuts | **F1** |

## Keep a backup

Choose **File → Save a study backup**. Save the JSON file in a private location, preferably on another drive. It includes notes, bookmarks, highlights, progress and any saved passages from older copies. Use **File → Bring in a study backup** to merge a backup.

Your gold word, reading history and settings stay on this computer. The backup leaves them out.

Windows stores your study data in `%LOCALAPPDATA%\Selah Desktop\study.db`. The `selah.db` file beside the program contains Bible texts and study material. Keep those two files separate.

If a save warning appears, leave Selah open, check the disk space and use the retry option. Save a backup to another location before closing if the warning persists.

[Back to Selah](../README.md)
