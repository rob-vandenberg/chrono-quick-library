# Status of Chrono Quick Library

Version 0.0.7: the documents are complete. README.md is the whole instruction for switching a program, and every group has its page. The code of the library is that of 0.0.6; its build files and tests work on Windows too.

What there is: everything the Chrono C++ library 7.1.112 has with windows, in Qt Quick, in 13 languages, with an example program and the UI Theme Editor, which reads and writes the same files as the editor made with Qt Widgets. All tests pass on Linux and on Windows.

Not there yet:

1. The repository on GitHub. Until then a program finds the library only in the folder beside its own.
2. Windows: the windows on a real desktop with a mouse and a keyboard, a real restart and a real update have not been tried there.
3. Phones: nothing has been tried there.
4. A few points where the library does something else than was decided: the busy progress bar ([D-032](decisions/D-032.md)), the colors of an icon button ([D-033](decisions/D-033.md)), the smallest size of Preferences ([D-041](decisions/D-041.md)) and the place of Preview in the import ([D-047](decisions/D-047.md)).
5. A fault: a key with a sign that the user types with Shift, such as Ctrl+Shift+*, can be chosen in Keyboard Shortcuts, but the command then doesn't run on it.
6. A fault on Windows: with `QtArguments` a file name on the command line loses letters that the language of the computer doesn't have. The [README](README.md#-nograb-every-qt-program) has the way around it.
