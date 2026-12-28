# CFileDialog

The library's own windows for opening and saving files and for choosing a folder. On a phone the phone's own window comes.

```qml
CFileDialog {
    id: opening
    transientParent: window
    mode: CFileDialog.Open            // OpenSeveral, Save, Folder
    nameFilters: [qsTr("Images (*.png *.jpg)"), qsTr("All files (*)")]
    folder: CFiles.lastFolder("images")
    onChosen: paths => { CFiles.keepFolder("images", opening.shownFolder); open(paths[0]) }
}
```

1. `ask()` shows it. `chosen(paths)` gives full paths; the window itself never writes a file.
2. Save asks before it gives the name of a file that is there. `overwriteQuestion` is a `function(path, answer)` that asks in another way.
   It calls `answer` with "replace", "stay" or "leave".
   `defaultSuffix` is added to a name without one.
3. Items in `extra` stand above the name.
4. A name, a full path, `~` and `..` can be typed. Backspace goes a folder up, Alt+Left and Alt+Right go back and forward, F5 reads the
   folder again, Ctrl+H shows hidden files, Ctrl+L goes to the name.
