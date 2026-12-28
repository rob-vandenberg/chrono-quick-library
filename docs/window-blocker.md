# Blocking the windows behind

`CWindowBlocker` lets the windows behind a dialog wait: no mouse, no keys, no shortcuts, no drops, and a click there brings the
dialog to the front. Every `CDialog` with `isBlocking: true` uses it by itself. `CWindowBlocker.current` is the dialog that waits
for an answer, so that a program doesn't open something else over it.
