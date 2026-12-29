# Status of Chrono Quick Library

Version 0.0.13: every program has its own copy of the library inside its project, fetched from GitHub ([the CMake lines](README.md#the-cmake-lines)); the documents say so everywhere. The code is that of 0.0.12, in which `CWebReader` came: it reads pages and files from the web, with Qt's own network or as a browser with curl-impersonate, which a program switches on with one line in CMake ([reading websites](docs/web-reader.md)). The documents are complete: README.md is the whole instruction for switching a program, and every group has its page.

What there is: everything the Chrono C++ library 7.1.112 has with windows, in Qt Quick, in 13 languages, with an example program and the UI Theme Editor, which reads and writes the same files as the editor made with Qt Widgets. All tests pass on Linux. On Windows those of `CWebReader` passed with 0.0.12, and all others passed with 0.0.11.

Not there yet:

1. Windows: the windows on a real desktop with a mouse and a keyboard, a real restart and a real update have not been tried there.
2. Phones: nothing has been tried there.
3. The method Browser of `CWebReader` is there for Linux and Windows on x86_64 only. It was tried with web servers of the tests, never with a website on the internet; on Windows it was not tried yet with the name of a site, only with its number.
