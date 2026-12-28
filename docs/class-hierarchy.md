# Class overview

"A < B" means: A is a B. C++ classes stand in `src/chrono_quick/`, in the folder that is named; the rest is QML.

## Windows

1. `CWindow` (`dialog`): a main window; remembers its place and size.
2. `CDialog` (`dialog`): the base of every window that opens over another one: buttons, Esc and Enter, blocking, place.
   1. `CDialogBox` < `CDialog`: a question or a message.
   2. `CDialogWindow` < `CDialog`: a window with contents of its own.
      1. `CSectionsWindow` (`sections_window`) < `CDialogWindow`: a list of pages, a search, one page at a time.
         1. `CSettingsWindow` < `CSectionsWindow`: OK, Apply, Cancel, Restore Defaults, Import and Export.
            1. `CPreferencesWindow` < `CSettingsWindow`
            2. `CShortcutsWindow` < `CSettingsWindow`
      2. `CAboutBox` (`about_box`), `CFileDialog` (`files`), `CPartsDialog` (`import_export`) < `CDialogWindow`
   3. `CColourPicker` (`color_picker`) < `CDialog`
3. `CSection` (`sections_window`): a page. `CSettingsSection` < `CSection`: a page with settings; `CGeneralSection`,
   `CRegionalFormatsSection` and `CKeyboardShortcutsSection` < `CSettingsSection`.

## Controls (`controls`)

1. Texts: `CText`, `CLabel`, `CIconText`, `CIcon`, `CToolTip`.
2. Buttons: `CButton`, `CIconButton`, `CTickBox`, `CRadioButton`, `CSwitch`.
3. Fields: `CTextField`, `CSearchField`, `CTextArea`, `CNumberField`, `CDropDown`, `CSlider`; `CScaleSlider`.
4. Menus: `CMenuBar`, `CMenuBarItem`, `CMenu`, `CMenuItem`, `CMenuSeparator`, `CTextMenu`.
5. Lists: `CListRow`, `CTable`, `CTree`, `CScrollView`, `CScrollBar`.
6. Larger parts: `CGroupBox`, `CTabBar`, `CTabButton`, `CSplitView`, `CSplitHandle`, `CPreviewPanel` with `CPreviewSwitch`.
7. Work under way: `CProgressBar`, `CBusyIndicator`.
8. Rows and columns that give every item exactly the size it asks for: `CExactRow`, `CExactColumn`.
9. Parts the others are made of: `CButtonPanel`, `CFieldPanel`, `CPopupPanel`, `CArrow`, `CTickMark`, `CDialogButtons`.

## Objects for QML

1. `CProgram` (`program`): what the program is; language, theme, scaling, updates.
2. `CStyle` (`look`): `CStyle.colours`, the colors of the window an item is in (`CColours`).
3. `CScale` (`look`): the UI scaling. `CIcons`: the icons. `CMnemonics`: the letters after "&".
4. `CWindowTools`, `CWindowPlace` (`look`), `CWindowBlocker`, `CClipboard`, `CStandardButton` (`dialog`).
5. `CShortcuts` (`sections_window`): the keys of the commands. `CFormats` (`regional_formats`): dates, times, numbers.
6. `CImportExport`, `CExchange` (`import_export`), `CUpdateSteps`, `CUpdater` (`updates`).
7. `CFiles`, `CFolderModel` (`files`), `CColourTools`, `CScreenColourPicking` (`color_picker`), `CDropArea` (`drag_and_drop`).

## C++ without windows

`ColourTable`, `loadUiTheme()`, `CRegionalFormats`, `CUpdateCheck`, `CProgramRestart`, `ExportFile`, `CShortcutProgram`,
`CCommandKeys`, `CProgramParts`, `QtArguments`.
