# Look and UI scaling

1. Every color comes from the UI theme in use: `CStyle.colours.windowBackground`, `CStyle.colours.fieldText` and so on, by the
   names of the UI theme file. A test refuses a color in the code.
2. Built in are Light, Dark, High-contrast light and High-contrast dark. In high contrast every text has at least 7:1 and
   every line and mark at least 3:1. "Custom" is a file of the user's.
3. A window can have colors of its own: `CStyle.colours: someColours` on the window holds for everything in it. The UI Theme
   Editor uses it for its samples.
4. Sizes are written at 100% and multiplied by `CScale.factor`. A text (`CText`) is drawn at 100% and then enlarged, so
   110% is exactly 110%; its font size is written at 100% too.
5. The font is Noto Sans 10 pt, and the library holds the font files. The desktop's font isn't used.
6. `CProgram.stepScale(1)`, `(-1)` and `(0)` make the UI larger, smaller and 100%, for the program's own keys.
7. Icons: `CIcon { name: "folder" }`; the light and dark drawings are in `art/`.
8. The letter after "&" in a text is pressed with Alt, and underlined while Alt is held. A real & is "&&".
