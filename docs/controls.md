# The controls

They have the names and properties of the Qt Quick controls they are made of (`QtQuick.Templates`), and the look of the library.

1. `CTickBox` has `tristate`, `CDropDown` has `model`, `textRole` and `valueRole`, and is as wide as its widest choice.
2. `CNumberField`: the arrows, the wheel, Page Up and Page Down, and typing. `CSlider`: `tickEvery` and `largerTick` draw ticks.
3. `CLabel` stands beside a field, and its letter after "&" brings the keyboard to `buddy`.
4. `CTable`: `columns: [{title, role, width, isRight}]`, `model` a list model, `selected` the chosen rows, `isMultiple`. It tells
   `sortAsked(role)`, `activated(row)` for a double click or Enter, and `menuAsked(row, at)`.
5. `CTree`: `nodes: [{key, text, icon, isOpen, children}]`, `currentKey`. It tells `chosen`, `activated` and `menuAsked`.
6. `CTabBar` with `CTabButton`: the page of `currentIndex` stands below it, for example in a `StackLayout`.
7. `CSplitView`: a bar with a grip between its items. `CScrollView`: scroll bars that show only when needed.
8. Menus, dropdowns and tooltips are drawn inside their window. They never take the keyboard of the desktop, and they stay inside
   the window's edges.
