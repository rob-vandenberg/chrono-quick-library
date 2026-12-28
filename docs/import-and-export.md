# CImportExport

`CImportExport { preferences: preferences; shortcuts: shortcuts }` gives both windows their Import and Export buttons.
`importFiles(window)` and `exportFile(window)` are for the program's own menu.

1. One file holds what the user ticks: settings, UI theme, shortcuts, and the program's own parts.
2. An import can show the colors first, before anything is kept, and can put a theme in use at once.
3. It reads UI theme files of every version, themes of VS Code and its shortcut files.
4. A program with parts of its own, such as editor themes, gives `CExchange::setParts()` its `CProgramParts`.
