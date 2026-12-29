# Development log of Chrono Quick Library

One entry per version, newest first. An entry is never changed later.

## 0.0.10 (29 December 2026)

After a change of language the standard buttons (OK, Cancel, Close), the names of the keys, the names of days and months and what the updater says stayed in the old language in
every window that was there already. What it taught: Qt works a binding out again only for `qsTr` and for properties it reads, never for what a C++ function gives back; so
`CStandardButton.words` is a property that holds the function, and is still written `CStandardButton.words(button)`.

## 0.0.9 (29 December 2026)

Ctrl+1 and Ctrl+Shift+1 are two shortcuts on a French keyboard too, where a digit needs Shift; a kept key with a digit is never dropped for it.

## 0.0.8 (29 December 2026)

A shortcut typed with Shift and a sign is kept by its key, Ctrl+Shift+8, and runs; before, Ctrl+Shift+* was kept, which Qt never runs. On Windows a file name on the command line keeps all its
letters, because Qt gets the arguments unchanged there. What it taught: Qt itself knows the key under a sign, but on Wayland only once the first window has the keyboard.

## 0.0.7 (28 December 2026)

The documents, written in full: README.md as the whole instruction for switching a program of any kind, a page for every group in `docs/`, the decisions of the Chrono C++ library that hold here, the
requirements, the architecture and the guide for contributors. The library also builds on Windows, where all its tests pass. What it taught: the instruction for the next program comes before the first program, not after it; and reading the old decisions one by one shows what the code does differently.

## 0.0.6 (28 December 2026)

While a dialog waits for an answer, one shortcut can go on working, such as the one of Quit; and logging out or shutting down is
never held up by a dialog. A name with "&" is shown as it is in lists and drop-downs.

## 0.0.5 (28 December 2026)

A number field goes on following the setting it shows after a number was typed and Enter pressed. What it taught: a property set from a
script inside a control ends what it was given in QML; the control's own step function does not.

## 0.0.4 (28 December 2026)

What Chrono Vault 2.0 needed, found by converting it: buttons a program makes itself in a dialog, a restart taken back when the user
cancels the end of the program, and the places of the desktop's file manager in the file windows. What the conversion taught: without a
graphics card Qt draws a Shape past the edge of a page that scrolls, so ticks and arrows are pictures now; and a row with nothing visible
in it still takes its share of the height, so the row above the pages says that it does not fill.
The main window has its place however it is shown first, also minimized or from the tray. And a program without Qt Widgets must be tried
with KDE's own plugin loaded: that plugin can make a widget itself, such as the menu of a tray icon, and that ends the program.

## 0.0.3 (28 December 2026)

The UI Theme Editor on this library, one on one with the editor made with Qt Widgets: the same files, the sample windows with the new
controls, every color role on screen. Three rounds of review. What they taught: a window declared inside another belongs to it, closes with
it and stays in front of it, so a window that must stand on its own says `transientParent: null`; one window that refuses to close stops
the end of the whole program; and a factory reset must also keep the closing windows from writing their places back.

## 0.0.2 (28 December 2026)

The library itself: the controls, dialog boxes, the windows for files and folders, the window with sections, Preferences, Keyboard
Shortcuts, the About box, updates, import and export, the color picker, the preview panel, tabs, trees and tables, on Qt Quick alone. Eighteen
rounds of review. What the rounds taught: a page that is not shown says of everything on it that it is not shown either, so a search in it
first shows what hides it; and a list that gets new rows must keep its place and its chosen rows itself.

## 0.0.1 (28 December 2026)

The project folder prepared: rules, settings, delivery scripts, license, requirements and documents.
