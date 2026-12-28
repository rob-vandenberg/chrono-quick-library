# Translations

1. The library is translated in 13 languages and carries its translations itself. A program adds its own with `translations` in
   `ProgramFacts`. A change of language is seen at once.
2. The texts are written in American English in the code. `cmake --build build --target update_quick_library_translations` gathers them in
   `translations/chrono-quick-library.pot`; every language is a `.po` file for Poedit. A test refuses a missing translation.
