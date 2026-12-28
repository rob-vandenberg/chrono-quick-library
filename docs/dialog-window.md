# CWindow, CDialog and CDialogWindow

1. `CWindow` is a main window, `CDialogWindow` a window over it with contents of its own. `open()` shows it.
2. `placeKey` keeps its place and size under that name in the settings; `firstSize` is its size the first time, at 100%.
   A window never opens larger than the screen or outside it, and grows and shrinks with the UI scaling. `firstPlace` is where it opens the first time; without it, centred.
3. `smallestSize`, at 100%. Without it a window is never smaller than what shows all its contents.
4. `isBlocking: true` lets everything behind it wait.
5. Buttons, Enter and Esc work as in a [CDialogBox](dialog-box.md). In a row of buttons the left and right arrow go to the next.
6. `openQuietly()` shows it and leaves the keyboard where the user types.
7. A main window that closes, closes its windows first; one that still asks something keeps it open. A program that settles this
   itself sets `closesOthersFirst: false`. A window with buttons of its own and no Cancel names one of them in `escapeButton`: its
   title bar closes it with that one.
8. Buttons a program makes itself go in `ownAtLeft` and `ownAtRight`, beside those of the lists and as wide. `defaultItem` names the
   one of them that Enter presses. With `enterNeedsButton: true` Enter presses only the button that has the keyboard.
