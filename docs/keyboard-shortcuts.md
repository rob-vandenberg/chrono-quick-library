# Keyboard shortcuts

1. A program tells its commands once, before its first window:

```cpp
CCommandKeys keys([] { return commands(); }, defaults, &settings);  // {id, heading, name}; id -> "Ctrl+S"
CShortcuts::setProgram(&keys);
```

2. `CShortcutsWindow` shows and changes them; a command can have several keys, and pairs such as Ctrl+K, Ctrl+C. A key in use is
   taken over only after a question, and the first key of a pair is in the way of a single key.
3. In QML: `Shortcut { sequences: { CShortcuts.revision; return CShortcuts.keys("save") } }`, and `CShortcuts.shown("save")` for a menu.
4. The keys are kept as `shortcuts/<id>`. A program with other needs makes its own `CShortcutProgram`.
