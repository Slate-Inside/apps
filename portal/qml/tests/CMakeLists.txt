# Tests of the share picker, and a harness to look at it (not installed).

set(picker_test_defines
    SLATE_THEME_QML_DIR="${PROJECT_SOURCE_DIR}/../theme/qml"
    SLATE_UI_STUB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/stub"
    SLATE_PICKER_TESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    SLATE_PICKER_MO="${CMAKE_BINARY_DIR}/portal/po/po/fr/${SLATE_APP_DOMAIN}.mo")

add_library(slate-portal-picker-testlib STATIC
    fakesources.cpp fakesources.h
    pickerloader.cpp pickerloader.h)
target_compile_definitions(slate-portal-picker-testlib PUBLIC ${picker_test_defines})
target_link_libraries(slate-portal-picker-testlib PUBLIC
    Qt::Core Qt::Gui Qt::Qml Qt::Quick KF6::I18n slate-portal-pickerplugin)

slate_add_qtest(sharepicker SOURCES test_sharepicker.cpp LIBRARIES slate-portal-picker-testlib)
if(TARGET ${SLATE_APP_DOMAIN}-translations)
    add_dependencies(${SLATE_APP_PACKAGE}-test-sharepicker ${SLATE_APP_DOMAIN}-translations)
endif()
set_tests_properties(${SLATE_APP_PACKAGE}/sharepicker PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;LC_ALL=C.UTF-8")

add_executable(slate-portal-picker-harness picker-harness.cpp)
target_link_libraries(slate-portal-picker-harness PRIVATE slate-portal-picker-testlib)
