# CColourPicker

```qml
CColourPicker { id: picker; transientParent: window; onAccepted: use(picker.colour) }
```

1. `askFor(colour)` opens it. `picked(colour)` comes with every change, `accepted` with OK. After Cancel the program puts its old color back.
2. With `worksWithHsv: true` the numbers for hue, saturation and value that the user enters are what counts, and
   `askForHsv({hue, saturation, value, alpha})` opens it. `pickedHsv` gives them back.
3. The 16 custom colors are kept in the settings as `colour-picker/custom-colours`.
4. Pick Screen Color is there only where the system lets a program read the screen.
