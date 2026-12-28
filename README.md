# The Chrono Quick library

The windows and controls that Chrono programs share, made with Qt Quick, for computers and phones. C++20, Qt 6.10 or
later, nothing of Qt Widgets. The version is in `CMakeLists.txt`.

Every part has its page in `docs/`; the [class overview](docs/class-hierarchy.md) names them all. `example/` shows every
control and window: `build/example/chrono_quick_example`. The [UI Theme Editor](docs/ui-theme-editor.md) makes the colors:
`build/ui-theme-editor/chrono-ui-theme-editor`.

## Using it in a program

### 1. CMake

From a folder beside the program, as now:

```cmake
add_subdirectory(../chrono-quick-library chrono-quick-library)
target_link_libraries(chrono-example PRIVATE chrono_quick chrono_quickplugin)
```

From a tag on GitHub, once there is a repository:

```cmake
include(FetchContent)
FetchContent_Declare(chrono_quick GIT_REPOSITORY <the repository> GIT_TAG <the tag>)
FetchContent_MakeAvailable(chrono_quick)
target_link_libraries(chrono-example PRIVATE chrono_quick chrono_quickplugin)
```

The target is `chrono_quick`, the C++ namespace `chrono_quick`, the QML module `Chrono.Quick`, and its files are under
`:/chrono_quick`. A program can link it beside the Chrono C++ library, which has other names for all four.

### 2. main()

```cpp
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"
#include "chrono_quick/program_restart/c_program_restart.h"
#include "chrono_quick/updates/c_updater.h"

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);  // -nograb: no menu takes the keyboard of the desktop
    QGuiApplication application(arguments.count(), arguments.values());
    QSettings settings("chrono-example", "chrono-example");
    chrono_quick::CProgram::start({.name = "Chrono Example", .version = "1.0.0", .repository = "owner/chrono-example",
                                   .firstReleaseYear = 2026, .icon = ":/art/chrono-example.svg",
                                   .licenseFile = "/opt/chrono-example/LICENSE", .settings = &settings,
                                   .translations = ":/i18n/chrono-example_"});
    // Factory reset, and Restart after an update: end, and start again.
    using chrono_quick::CProgram;
    using chrono_quick::CProgramRestart;
    using chrono_quick::CUpdater;
    QObject::connect(CProgram::instance(), &CProgram::restartRequested, [] { CProgramRestart::ask(); QCoreApplication::quit(); });
    QObject::connect(CProgram::instance()->updater(), &CUpdater::restartRequested, [] {
        CProgramRestart::ask({}, CProgram::instance()->updater()->installedProgramFile());
        QCoreApplication::quit();
    });
    // On Windows the setup needs the program closed
    QObject::connect(CProgram::instance()->updater(), &CUpdater::quitRequested, [] { QCoreApplication::quit(); });
    int result = 0;
    {
        QQmlApplicationEngine engine;
        engine.loadFromModule("Chrono.Example", "Main");
        result = QGuiApplication::exec();
    }
    CProgramRestart::run();  // last, with every window gone
    return result;
}
```

`start()` puts the font, the language, the UI theme and the UI scaling in use. The program reads its own options from
`argc` and `argv`, never from the arguments that Qt gets.

### 3. The windows

```qml
import Chrono.Quick

CWindow {
    id: window
    placeKey: "main"
    title: CProgram.name
    CButton { text: qsTr("&Preferences..."); onClicked: preferences.open() }

    CPreferencesWindow { id: preferences; transientParent: window; importExport: exchange; CGeneralSection {}; CRegionalFormatsSection {} }
    CShortcutsWindow { id: shortcuts; transientParent: window; importExport: exchange }
    CImportExport { id: exchange; preferences: preferences; shortcuts: shortcuts }
    CAboutBox { id: about; transientParent: window }
    CUpdateSteps { window: window }
    Component.onCompleted: { open(); CProgram.updater.startAutomaticChecks() }
}
```

## A program that switches from the Chrono C++ library

1. The classes keep their names and their family. What was `new CDialogBox(...)` in C++ is `CDialogBox { }` in QML, with
   the same names for its types, buttons and texts.
2. `CMessageBox` has no successor: use `CDialogBox`.
3. Qt's own `QFileDialog` and `QColorDialog` become [`CFileDialog`](docs/file-windows.md) and
   [`CColourPicker`](docs/color-picker.md).
4. The settings keep their names, so a user's language, theme, scaling, shortcuts and regional formats stay. The places of
   windows are kept under new names.
5. UI theme files, exports and VS Code themes are the same files in both libraries.
6. Colors come from `CStyle.colours` by the names of the UI theme, never from a number in the code; sizes are at 100% and
   are multiplied by `CScale.factor`.
7. The code without windows is the same: regional formats, themes, the update check, restart. Only the namespace is another.

## Building and testing

```bash
cmake -S . -B build -G Ninja && cmake --build build
```

```bash
ctest --test-dir build --output-on-failure
```

The tests draw on a screen of their own. Every build, and a test, refuses anything of Qt Widgets.
