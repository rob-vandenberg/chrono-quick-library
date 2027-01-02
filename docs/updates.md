# Updates

The update of every Chrono program, in `src/chrono_quick/updates/`. A program hands in its name, its GitHub repository and its version (`ProgramFacts`), and `CProgram::start()` makes the updater. A program that has its new versions on a server of its own hands in [that address](#a-server-of-the-programs-own) in the place of the repository. A program without both, without `settings`, or with `hasUpdater = false` has none: `CProgram.updater` is null then.

```qml
CWindow {
    id: window
    CUpdateSteps { window: window }
    Component.onCompleted: {
        open()
        if (CProgram.updater)
            CProgram.updater.startAutomaticChecks()
    }
}
```

and in `main()`, after `start()`:

```cpp
CUpdater* updater = CProgram::instance()->updater();
QObject::connect(updater, &CUpdater::restartRequested, [updater] {
    CProgramRestart::ask({}, updater->installedProgramFile());  // the install replaced the file this copy runs from
    QCoreApplication::quit();                                   // main() calls CProgramRestart::run() last
});
QObject::connect(updater, &CUpdater::quitRequested, [] { QCoreApplication::quit(); });
```

1. **`CUpdateCheck`** (`c_update_check.h`) reads GitHub's list of releases and chooses the offer: the newest release above the running and the skipped version that carries this copy's package (`-amd64.deb`, `-x86_64.rpm`, `-x64-setup.exe`), with GitHub's SHA-256 fingerprint. It needs neither the network nor a window. A release is found only when its tag is the version, and its files end so. A program that hands in [the name of its package](#the-name-of-the-package-and-its-program-file) gets only the file with exactly that name.
2. **`CUpdater`** (`c_updater.h`) does the work. It knows how this copy was installed: only a copy in `/opt/<package>/` with the system's package record can update itself, where `<package>` is the repository's own name, and so is the name of the program file; a program can hand in others. Another copy says that it was not installed from a package. It looks on GitHub by itself as Preferences says (Daily, Weekly, Monthly, Quarterly or
   Never; the first look ten seconds after the start, then every hour whether it is time), or when asked. It downloads into the Downloads folder, checks the fingerprint, installs through the system's software installer (PackageKit, which asks for the password) and asks for the restart. Its three records are in the settings under `update/`: how often, when GitHub last answered, and the skipped version.
3. **`CUpdateSteps`** (`CUpdateSteps.qml`) follows it, and opens a [dialog box](dialog-box.md) for each step: Update available (Skip This Update; Update, Close), Downloading update (Stop), Update downloaded (Install, Close), Installing update (Cancel) and Update complete (Restart, Later). Update available names the new version and the one that runs, with a link "What is new in version ... (on GitHub)" to the page of the release; Update downloaded has a link "Saved in ..." that opens the folder; the two in between have a progress bar. An offer that comes by itself blocks nothing and never takes the keyboard. It waits while the main window is hidden (in the tray) or minimized, and while a dialog waits for an answer; a window beside the main window, such as Preferences, doesn't hold it up. Cancel is disabled while the system's installer can't
   be stopped any more. After Later, any later check brings Update complete back. A program makes one, in its main window ([more than one main window](dialog-window.md#more-than-one-main-window)); it serves the About box and the General page too.
4. **The General page** shows Check for updates by itself: the list of how often, Check Now and its answer. Apply keeps the choice, Cancel puts it back, Restore Defaults sets Daily.
5. **A program with unsaved work** ends as at an ordinary Quit: its main window asks first. When the user stays, it calls `CProgram.stay()` ([restart](restart.md)).

## A server of the program's own

A program without a repository on GitHub can have its new versions on a server of its own, for example in the home network:

```cpp
CProgram::start({.name = "Chrono Example", .version = "1.0.0", .settings = &settings,
                 .updateAddress = "https://updates.example:8443/chrono-example/versions.json",
                 .updateCertificate = ":/certificates/updates.pem",
                 .updateSource = "Example Server",
                 .packageName = "chrono-example",
                 .programFile = "/usr/bin/chrono-example"});
```

1. **`updateAddress`**: the https address of the list of versions. It takes the place of `repository`: nothing leads to GitHub any more, also when both are given, and the About box has no link. An address without https is never asked.
2. **The list** has the form of GitHub's list of releases. This is all that is read:

   ```json
   [
     {
       "tag_name": "1.0.2",
       "html_url": "https://updates.example:8443/chrono-example/1.0.2.html",
       "assets": [
         {
           "name": "chrono-example-1.0.2-amd64.deb",
           "browser_download_url": "https://updates.example:8443/chrono-example/chrono-example-1.0.2-amd64.deb",
           "size": 64172882,
           "digest": "sha256:<64 lower-case hexadecimal characters>"
         }
       ]
     }
   ]
   ```

   `tag_name` is the version. A file without `https://`, `size` or `digest` is left out, and the fingerprint is always checked before anything is installed. A version with `"draft": true` or `"prerelease": true` is passed over.
3. **`html_url`**, the release notes, can be left out: then there is no link. It is shown only when it is https and on the same server, with the same port, as `updateAddress`.
4. **`updateCertificate`**: a file, or a resource, with a certificate in PEM form: the one of the server when it signed it itself, else the one of the authority that signed it. For this server, its name and port, it takes the place of the certificates of the system. It is used for no other server, also not when an answer sends the program on to one or a file of the list stands there: those need a certificate that the system trusts. The name in the certificate and its dates are always checked, and no error is ever passed over. So the address has the name, or the number, that is in the certificate, and a program needs a new version before its certificate ends. Without `updateCertificate` the certificates of the system count.
5. **`updateSource`**: what the texts call the place, written as at the beginning of a sentence: "Example Server could not be reached. Is this computer connected to the network?" Without it that is the name of the server in the address. Use a name, not words like "the home server": it is the same in every language.

## The name of the package and its program file

1. **`packageName`**: the name of the package in the records of the system, when it isn't the name of the repository. With an own address there is no such name to take, so without `packageName` a copy on Linux counts as not installed from a package.
2. With `packageName` only these files of a version are the update, whatever else stands there, in whatever order: `<packageName>-<version>-amd64.deb`, `<packageName>-<version>-x86_64.rpm` and, for Windows, `<packageName>-<version>-x64-setup.exe`. So `chrono-example-server-1.0.2-amd64.deb` can stand beside `chrono-example-1.0.2-amd64.deb`. A version without the file isn't offered.
3. **`programFile`**: the program file as the package installs it, such as `/usr/bin/chrono-example`; without it `/opt/<package>/<package>`. A copy that runs from its folder, and whose package the system has on record, can update itself, and Restart starts that file.

Both also serve a program on GitHub.

## A silent check

A program can ask for a check itself, at any moment, for example when its own server tells it that there is a new version:

```cpp
QObject::connect(&connection, &Connection::newVersionAnnounced, updater, &CUpdater::checkSilently);
```

or `CProgram.updater.checkSilently()` in QML. It works with GitHub and with a server of the program's own.

1. It looks at once, also when the next automatic check isn't due yet. Its answer counts as one: the next automatic check comes a day, a week or so after it.
2. Only a new version is seen: Update available appears as for an offer that comes by itself. That it is up to date, can't reach the server or wasn't installed from a package is never said, and nothing changes beside Check Now. A skipped version stays skipped. With Never it does nothing.
3. While an offer stands on which the user hasn't clicked Update, it looks too, and the open window then offers the newest version. When there is nothing newer, nothing moves.
4. While another check runs it waits, and looks once after it, however often it was asked. At the start of the program it waits for the package records.
5. From the click on Update until the restart it does nothing.

## Tests

The tests never reach the network or install anything: `answerForTests`, `setInstallKindForTests`, `downloadingForTests`, `downloadedForTests`, `installAnsweredForTests` and the others in `c_updater.h` stand in for GitHub, the package records, the timer and the installer. `tests/test_own_update_address.cpp` has a small https server on the computer itself, and saves in a folder of its own (`downloadToForTests`).

## What the package needs

The update reaches GitHub over HTTPS. Qt does that with its TLS plugin, which loads OpenSSL when the program runs, and checks GitHub's certificate against the system's certificates. So a program's package carries the TLS plugins and requires the certificates and OpenSSL:

1. `packaging/builder/build_in_container.sh`, beside the other `copy_plugins` lines:

   ```bash
   copy_plugins tls '*.so'
   ```

2. `packaging/nfpm.yaml`, in the `depends` of the `.deb`:

   ```yaml
         - ca-certificates
         - libssl3 | libssl3t64
   ```

3. `packaging/nfpm.yaml`, in the `depends` of the `.rpm`:

   ```yaml
         - ca-certificates
         - libssl.so.3()(64bit)
   ```

   A program that carries an OpenSSL of its own needs only `ca-certificates`.

Without them the check answers that GitHub can't be reached, on every computer. A package is tried by asking it once. A program can have an option for that, in `main()` after `start()` and before the first window:

```cpp
if (QCoreApplication::arguments().contains("--check-for-update")) {
    CUpdater* updater = CProgram::instance()->updater();
    QObject::connect(updater, &CUpdater::stateChanged, &application, [updater] {
        if (updater->state() == CUpdater::State::Checking)
            return;
        std::printf("%s\n", qPrintable(updater->message()));
        QCoreApplication::exit(updater->state() == CUpdater::State::Unreachable ? 1 : 0);
    });
    updater->checkNow();
    return updater->state() == CUpdater::State::Checking ? QGuiApplication::exec() : 0;
}
```

The check has ended when the state is `Current`, `Available`, `NotInstalled` (this copy doesn't come from a package, so GitHub isn't asked) or `Unreachable` (it failed). `QT_QPA_PLATFORM=offscreen` runs it without a screen.

## Windows and phones

On Windows a copy counts as installed when `unins000.exe` stands beside the program file. Install starts the setup and gives `quitRequested()`, so that the setup can replace the program; starting the new version is the work of the setup. When the program stays open after all, the downloaded update is offered again.

A whole update was tried on Windows with a small program of its own and a server with its own certificate. Its setup was made for one user only, with these lines of Inno Setup:

```ini
PrivilegesRequired=lowest
DefaultDirName={autopf}\Chrono Example

[Run]
Filename: "{app}\chrono-example.exe"; Description: "Start the program"; Flags: postinstall nowait
```

1. The program found version 2, downloaded and checked it, started the setup and ended. The setup replaced the program in `%LOCALAPPDATA%\Programs`, and the new version started from its last page.
2. The program and both setups ran without administrator rights from beginning to end. User Account Control was switched off on that computer, so its question could not have appeared there. What shows that it isn't needed: a setup with `PrivilegesRequired=lowest` carries the request `asInvoker`, which asks for no more rights than the program has.
3. The buttons of the setup were clicked by another program, on a screen that wasn't visible.

On a phone programs come from the system's own store: `hasUpdater = false` there.
