# Blocking the windows behind

`CWindowBlocker` lets the windows behind a dialog wait: no mouse, no keys, no shortcuts, no drops, and a click there brings the
dialog to the front. Every `CDialog` with `isBlocking: true` uses it by itself. `CWindowBlocker.current` is the dialog that waits
for an answer, so that a program doesn't open something else over it.

One shortcut can go on working, such as the one of Quit: a `Shortcut` with `property bool worksBehind: true`. What it runs closes the
main window with `CWindowBlocker.close(mainWindow)`; its own `close()` counts as the user's, which a dialog in front refuses.

When the person logs out or shuts down, no close is refused.
