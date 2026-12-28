# Regional formats

`CFormats` writes dates, times and numbers as the user chose on the page `CRegionalFormatsSection`: `CFormats.date(when)`,
`longDate`, `time`, `number(value, decimals)`. In a binding read `CFormats.revision` too, so that a change shows at once. In C++:
`CFormats::instance()->formats()`, a `CRegionalFormats`.
