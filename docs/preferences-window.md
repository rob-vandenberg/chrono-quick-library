# CSettingsWindow, CPreferencesWindow

1. Every change is in use at once. Apply keeps it, OK keeps it and closes, Cancel asks what to do with changes.
2. A page is a `CSettingsSection`. Give it `settings`: an object with `hasChanges`, `save()`, `revert()`, `restoreDefaults()`,
   `values()` and `use(values)`; or write these functions in the page.
3. `CGeneralSection` has Language, User-interface theme, User-interface scaling, Check for updates and Factory reset. Items in it are
   groups of the program, above Factory reset. A program without translations sets `hasLanguages = false` in `ProgramFacts`.
4. Factory reset deletes the program's settings and asks for a restart: `CProgram.restartRequested`. `CProgram.settingsDeleted`
   comes just before, for what else has to go.
5. `importExport` gives the window its Import and Export buttons: see [import-and-export.md](import-and-export.md).
