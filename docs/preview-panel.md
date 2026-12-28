# CPreviewPanel

A list with a panel beside it that the user opens and closes.

1. `list` is the list, `panel` what stands in the panel. `panelSwitch: CPreviewSwitch { key: "files" }` keeps whether it is open and
   how wide, under that name.
2. Opened, the window grows by the panel's width; closed, it shrinks back. On Wayland a
   program can't move its window, so there the panel takes its room from the list. `keepsWindowWidth: true` lets both share the width.
3. `followsPage: true` on a page of a window with pages: the window is wider only while the page shows.
