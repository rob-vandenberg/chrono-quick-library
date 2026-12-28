# CSectionsWindow

A window with a list of pages at the left and one page at the right.

1. Every `CSection` in it is a page: `title`, and the contents. `parentSection` puts it under another one.
2. The search leaves the pages in the list that hold the words, and marks the words on the page.
3. Page Up and Page Down go to another page; in a list or a number field they keep their own work.
4. `message` with `messageHint` is a line at the bottom.
