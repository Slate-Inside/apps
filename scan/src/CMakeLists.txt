# The logic is a library linked against Qt Core and Gui alone (images and
# the PDF writer need no display), so the tests reach it without a screen.
# It says no word to the user: the window words come from ki18n.
add_library(slate-scan-logic STATIC
    scanlogic.cpp scanlogic.h
    scandocument.cpp scandocument.h
    scancontroller.cpp scancontroller.h)
target_include_directories(slate-scan-logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(slate-scan-logic PRIVATE TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}")
target_link_libraries(slate-scan-logic PUBLIC Qt6::Core Qt6::Gui KF6::I18n)

add_executable(slate-scan main.cpp)
qt_add_qml_module(slate-scan
    URI org.slate.scan
    VERSION 1.0
    QML_FILES
        qml/Main.qml)
target_compile_definitions(slate-scan PRIVATE TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}")
target_link_libraries(slate-scan PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::Widgets
    KF6::I18n KF6::I18nLocaleData KF6::DBusAddons Slate::Version slate-scan-logic)

install(TARGETS slate-scan ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES org.slate.scan.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES org.slate.scan.svg DESTINATION ${KDE_INSTALL_ICONDIR}/hicolor/scalable/apps)
