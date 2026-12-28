# Requirements of Chrono Quick Library

1. The library holds the windows and the parts of windows that every Chrono program shares, made with Qt Quick.
2. It works on computers and on phones, with a mouse, a keyboard and touch. So nothing of Qt Widgets is in it.
3. It stands beside Chrono Cpp Library, which has the same windows made with Qt Widgets. New work is done here. Programs
   that use the other library are converted to this one in time.
4. Its parts follow the C... classes of Chrono Cpp Library (CDialogWindow, CSettingsWindow, CAboutBox and so on). Parts
   that Qt Quick lacks, or that do not do what is wanted, are made here and fit in that model.
5. Chrono Vault's windows and controls are the starting point.
6. The UI theme files that the UI Theme Editor of Chrono Cpp Library makes work here too. This library has no UI Theme
   Editor of its own.
