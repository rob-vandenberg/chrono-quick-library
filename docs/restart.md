# Restart

`CProgramRestart::ask()` notes that the program must start again, and the program quits. After `exec()` its `main()`
calls `CProgramRestart::run()`, which starts it when it was asked. A program that asks before it ends, and stays at Cancel, calls `CProgram.stay()` (`CProgramRestart::takeBack()`): otherwise it
would start again at a later, ordinary end.

`ask(files, program)` takes two things more. **`files` are deleted before the restart**: a factory reset gives the settings file here, and
nothing else belongs in it. `program` is the file to start, the installed one after an update (`CUpdater::installedProgramFile`).
