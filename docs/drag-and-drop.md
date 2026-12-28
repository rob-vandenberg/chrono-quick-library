# CDropArea

An area that takes files and other things dropped on it, and that tells the program they come from what was done with them.

1. `over(x, y, urls, formats)` comes on every move. The program sets `isTaking`, and the pointer shows whether it can be dropped.
2. `taken(x, y, urls, text)` comes when it is dropped. The sender hears "copied", never "moved", so it deletes nothing.
