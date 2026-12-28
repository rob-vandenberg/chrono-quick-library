# Requirements of Chrono Quick Library

1. The library holds the code that every Chrono program shares, once, made with Qt Quick: the controls, the Preferences window and its pages, the keyboard shortcuts, the dialog boxes and dialog windows, the blocking of the windows behind them, the windows for files and colors, the answer to a drop, the About box, the look and the UI scaling, the placing of menus and dropdown lists, the
   regional formats, the import and the export, the restart, the update and the preview panel.
2. It works on computers and on phones, with a mouse, a keyboard and touch. So nothing of Qt Widgets is in it. Linux and Windows come first.
3. It stands beside the Chrono C++ library, which has the same windows made with Qt Widgets. New work is done here. Programs that use the other library are switched to this one in time.
4. Its parts follow the C... classes of the Chrono C++ library. Parts that Qt Quick lacks, or that do not do what is wanted, are made here and fit in that model.
5. The windows and controls of Chrono Vault are the starting point of its look.
6. It is generic: nothing in it names a program that uses it, stands in that program's namespace, or includes that program's headers.
7. A program takes it with CMake FetchContent: the folder beside the program first, else a tagged version on GitHub, never the main branch.
8. README.md is the complete guide with which any program is switched to it, without a question left; `docs/` has a page per group.
9. Its texts are translated into the same 13 languages as the Chrono programs.
10. Every group has its own tests, which run without a screen.
11. The UI color table: every color on screen comes from a named role of the UI theme; nothing on screen is a color that Qt calculates. Dark, light, high-contrast dark and high-contrast light are built-in UI themes, kept as files. A color that only one application has stands in UI theme files of that application, never in the code.
12. The UI Theme Editor shows a sample main window, a sample Preferences window and a sample About box, with every role on screen, and edits, loads and saves UI themes. Its files work here and in the Chrono C++ library; the editor of that library stays, and each opens the files of the other.
13. No dropdown or menu ever takes the keyboard of the desktop.
