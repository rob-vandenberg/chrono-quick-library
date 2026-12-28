# Development log of Chrono Quick Library

Append-only: one entry per finished task.

## 0.0.1 (28 December 2026)

The project folder prepared: rules, settings, delivery scripts, license, requirements and documents.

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
