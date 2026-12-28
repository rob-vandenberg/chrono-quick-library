# CDialogBox

A question or a message, with an icon, a text that can be copied, and buttons.

```qml
CDialogBox {
    id: question
    transientParent: window
    type: CDialogBox.Confirmation
    title: qsTr("Save the changes?")
    text: qsTr("The file has changes that are not saved.")
    leftButtons: [CStandardButton.Discard]
    buttons: [CStandardButton.Save, CStandardButton.Cancel]
    onFinished: button => { if (button === CStandardButton.Save) save() }
}
```

1. Types: `Information`, `Confirmation`, `Success`, `Warning`, `Critical`, `Generic` (no icon).
2. A button is a `CStandardButton`, a text of its own, or `{button: CStandardButton.Ok, text: "...", enabled: false}`.
3. `defaultButton` is what Enter presses, `escapeButton` what Esc presses. Without them the library chooses: OK or Yes, and Cancel
   or No.
4. `finished(button)` comes after it has closed. `mayClose` is a function that can keep it open.
5. While it is open every window behind it waits: see [window-blocker.md](window-blocker.md).
