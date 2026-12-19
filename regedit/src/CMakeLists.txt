# The logic is linked against Qt::Core and dconf alone, and the helper
# that runs as root uses nothing else.
add_library(slate-regedit-logic STATIC
    settingsfile.cpp settingsfile.h
    edits.cpp edits.h
    locations.cpp locations.h
    dconfstore.cpp dconfstore.h
    regfile.cpp regfile.h
    helperargs.cpp helperargs.h)
target_include_directories(slate-regedit-logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(slate-regedit-logic PUBLIC Qt6::Core PkgConfig::DCONF)

add_executable(slate-regedit-helper helper.cpp)
target_link_libraries(slate-regedit-helper PRIVATE slate-regedit-logic)
# pkexec and the policy name /usr/libexec/slate-regedit-helper
install(TARGETS slate-regedit-helper DESTINATION libexec)
install(FILES org.slate.regedit.policy DESTINATION ${KDE_INSTALL_DATADIR}/polkit-1/actions)

# the window's model, apart so tests reach it without loading any QML
add_library(slate-regedit-model STATIC registry.cpp registry.h)
target_include_directories(slate-regedit-model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(slate-regedit-model PRIVATE
    TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}"
    SLATE_REGEDIT_HELPER="${CMAKE_INSTALL_PREFIX}/libexec/slate-regedit-helper")
target_link_libraries(slate-regedit-model PUBLIC slate-regedit-logic Qt6::Core Qt6::Qml KF6::I18n)

add_executable(slate-regedit)
qt_add_qml_module(slate-regedit
    URI org.slate.regedit
    VERSION 1.0
    SOURCES
        main.cpp
        registry.h
    QML_FILES
        Main.qml
        Glyph.qml
        MenuButton.qml
        ContextMenu.qml
        Sheet.qml
        TextBox.qml
        CheckRow.qml
        TreeRow.qml
        ValueRow.qml)
target_compile_definitions(slate-regedit PRIVATE TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}")
target_link_libraries(slate-regedit PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
    KF6::I18n KF6::DBusAddons Slate::Version slate-regedit-model)

install(TARGETS slate-regedit ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES org.slate.regedit.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES org.slate.regedit.mime.xml DESTINATION ${KDE_INSTALL_MIMEDIR})
install(FILES org.slate.regedit.svg DESTINATION ${KDE_INSTALL_ICONDIR}/hicolor/scalable/apps)
