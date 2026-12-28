# Updates

1. `CProgram.updater` looks on GitHub for a newer release that has the package this copy was installed from, as often as the user
   chose, downloads it, checks its SHA-256, and installs it with the system's installer.
2. `CUpdateSteps { window: window }` in the main window shows the steps. An offer that comes by itself never takes the keyboard.
3. `CProgram.updater.startAutomaticChecks()` starts the checks, once the main window is there.
4. On `CProgram.updater.restartRequested` the program ends its work and calls `CProgramRestart::ask()`: see [restart.md](restart.md).
5. On `CProgram.updater.quitRequested` the program ends: on Windows the setup has started and needs it closed.
