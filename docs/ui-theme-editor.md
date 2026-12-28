# UI Theme Editor

`chrono-ui-theme-editor` makes the UI themes: the colors of every window of a Chrono program. It is built with the library
(`build/ui-theme-editor/chrono-ui-theme-editor`), and reads and writes the same files as the editor of the library made with Qt Widgets.

## Its windows

1. **The editor**: the groups of colors at the left, the colors of the open group at the right.
2. **The sample main window**: menus, a toolbar, tabs, a list, a preview panel, a table, message buttons and a status bar.
3. **The sample Preferences window**: every kind of field, button and choice, the key colors, the message colors, a tree with tick boxes,
   and the pages General, Regional Formats and Keyboard Shortcuts of the library.
4. **The sample About box** and five message boxes. They block nothing.

Every change shows at once in the samples. The editor keeps its own colors, those of its Preferences. The samples save nothing.

## Choose a color

1. A row that is ticked has colors of its own: click one to choose it. A row that is not ticked follows a base color, which is chosen in
   the row.
2. A click on anything in a sample window shows all its colors in the editor; those of the part that was clicked have a frame, and the
   groups they are in are bold.
3. The color picker shows each color at once; Cancel puts the old one back.
4. The names of the colors in the code stand behind the names of the rows; Edit > Preferences leaves them out, and then a tip shows them,
   which a click copies.

## Files

1. File > Open and Save as ask for the color space: HSV keeps the numbers as they were entered, RGB is what every program reads. A file
   always has the RGB table.
2. Files with `.xml` and `.ini` can be opened; a theme is saved as `.json`.
3. File > Load application theme opens the light and the dark theme in `src/ui-themes` of a project, with the colors of its own.
4. The dark and the light theme that were open last open again at the next start.
5. Changes that are not saved are asked about before another theme takes their place and before the program ends.

## Keys

| Key | What it does |
| --- | --- |
| Ctrl+O, Ctrl+S, Ctrl+Shift+S | Open, Save, Save as |
| Ctrl+Z, Ctrl+Y or Ctrl+Shift+Z | Undo, Redo |
| Ctrl+A, Ctrl+Shift+A | Tick all, Untick all rows of the open group |
| F1 | About |
| Ctrl+Q | Quit |

## Start

`--light` starts on the light theme. `--picture <file> --window <name>` saves a picture of a window and ends; the names are `editor`, `main`,
`preferences:<page>`, `about`, `message:<number>`, `group:<number>`, `picker`, `open` and `settings`. Its settings are in
`~/.config/chrono-quick-ui-theme-editor/chrono-quick-ui-theme-editor.ini`. On Wayland it runs through Xwayland, because only there a program
can put its windows side by side.
