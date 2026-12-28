# --- Version ------------------------------------------------------------
# CMakeLists.txt 0.0.7

# --- Version history ----------------------------------------------------
# v0.0.7: Without the warnings of Qt's own headers on Windows
# v0.0.3: Initial release: the UI Theme Editor

# The parts are a library of their own, so the test checks the very windows the program shows.
file(GLOB editor_qml_files RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS *.qml)
set_source_files_properties(EditorWork.qml PickerWidths.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(${editor_qml_files} PROPERTIES QT_QML_SKIP_CACHEGEN "${CHRONO_QUICK_FAST_BUILD}")
qt_add_library(chrono_ui_theme_editor_parts STATIC)
qt_add_qml_module(chrono_ui_theme_editor_parts
    URI Chrono.UiThemeEditor
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/Chrono/UiThemeEditor"
    SOURCES
        application_theme.cpp application_theme.h
        click_to_find.cpp click_to_find.h
        colour_names.cpp colour_names.h
        edited_theme.cpp edited_theme.h
        editor_settings.cpp editor_settings.h
        element_roles.cpp element_roles.h
        hsv_table_file.cpp hsv_table_file.h
        last_themes.cpp last_themes.h
        qt_platform.cpp qt_platform.h
        role_layout.cpp role_layout.h
        theme_editor.cpp theme_editor.h
    QML_FILES ${editor_qml_files})
qt_add_resources(chrono_ui_theme_editor_parts chrono_ui_theme_editor_license PREFIX "/ui-theme-editor" BASE "${PROJECT_SOURCE_DIR}"
    FILES "${PROJECT_SOURCE_DIR}/LICENSE")
qt_add_resources(chrono_ui_theme_editor_parts chrono_ui_theme_editor_icon PREFIX "/ui-theme-editor" BASE "${PROJECT_SOURCE_DIR}/art"
    FILES "${PROJECT_SOURCE_DIR}/art/chrono-ui-theme-editor.svg")
target_compile_options(chrono_ui_theme_editor_parts PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4;/wd4702,-Wall;-Wextra;-Wpedantic>")
target_include_directories(chrono_ui_theme_editor_parts PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(chrono_ui_theme_editor_parts PUBLIC chrono_quick)

qt_add_executable(chrono-ui-theme-editor WIN32 main.cpp)
target_compile_definitions(chrono-ui-theme-editor PRIVATE UI_THEME_EDITOR_VERSION="${PROJECT_VERSION}")
target_compile_options(chrono-ui-theme-editor PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4;/wd4702,-Wall;-Wextra;-Wpedantic>")
target_link_libraries(chrono-ui-theme-editor PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin chrono_quickplugin)
