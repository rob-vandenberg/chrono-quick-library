# Status of Chrono Quick Library

Version 0.0.10: every text follows a change of language at once, also the words of the standard buttons, the names of the keys and what the updater says; a shortcut with Shift and a sign, such as Ctrl+Shift+8, works, on other keyboards than the US one too (a key that waits for a letter, such as an accent, can't be a shortcut), and on Windows a file name on the command line keeps all its letters. The documents are complete: README.md is the whole instruction for switching a program, and every group has its page.

What there is: everything the Chrono C++ library 7.1.112 has with windows, in Qt Quick, in 13 languages, with an example program and the UI Theme Editor, which reads and writes the same files as the editor made with Qt Widgets. All tests pass on Linux and on Windows.

Not there yet:

1. Windows: the windows on a real desktop with a mouse and a keyboard, a real restart and a real update have not been tried there.
2. Phones: nothing has been tried there.
3. A few points where the library does something else than was decided: the busy progress bar ([D-032](decisions/D-032.md)), the colors of an icon button ([D-033](decisions/D-033.md)), the smallest size of Preferences ([D-041](decisions/D-041.md)) and the place of Preview in the import ([D-047](decisions/D-047.md)).
