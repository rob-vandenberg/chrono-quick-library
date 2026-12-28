# Architecture of Chrono Quick Library

C++20, Qt 6.10 or later with Qt Quick, built with CMake.

1. `src/chrono_quick/` holds a folder per group, with its C++ and its QML together. All of it is one static library, `chrono_quick`,
   and one QML module, `Chrono.Quick`. The [class overview](docs/class-hierarchy.md) names every class.
2. The controls are made on `QtQuick.Templates`, which has behavior and no look. No style of Qt is used.
3. Colors: `ColourTable` (C++) holds the roles of a UI theme, `CColours` gives them to QML, and `CStyle` finds the ones of the window an
   item is in.
4. Scaling: sizes are multiplied by `CScale.factor`; a text is drawn at 100% and enlarged.
5. What the settings pages change is kept in one C++ object per subject (`CProgram`, `CShortcuts`, `CFormats`), each with `hasChanges`,
   `save()`, `revert()`, `restoreDefaults()`, `values()` and `use()`. Preferences, Import and Export work with these.
6. The code without windows is taken over from Chrono Cpp Library.
7. `cmake/check_no_widgets.cmake` runs in every build and as a test: nothing of Qt Widgets gets in.
8. `CMakeLists.txt` names every file; `translations/` holds the catalogs, `art/` the icons, `src/ui-themes/` the built-in themes.
