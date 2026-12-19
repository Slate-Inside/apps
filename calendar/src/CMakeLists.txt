# The logic is a library linked against Qt::Core alone, so the tests reach
# it without a display or a session bus. It says no word to the user.
add_library(slate-calendar-logic STATIC
    ical.cpp ical.h
    recurrence.cpp recurrence.h
    reminders.cpp reminders.h
    holidays.cpp holidays.h
    calstore.cpp calstore.h)
target_include_directories(slate-calendar-logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(slate-calendar-logic PUBLIC Qt6::Core)

# The words of the holidays, shared by the window and the tool
add_library(slate-calendar-names STATIC holidaynames.cpp holidaynames.h)
target_compile_definitions(slate-calendar-names PRIVATE TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}")
target_link_libraries(slate-calendar-names PUBLIC Qt6::Core KF6::I18n)

set(SLATE_CALENDAR_TOOL_PATH "${KDE_INSTALL_FULL_LIBEXECDIR}/slate-calendar-tool")

# Reminders, the agenda of the clock's calendar, and the timer: no window,
# so no Qt Gui. It is what runs at the time of a reminder.
add_executable(slate-calendar-tool tool.cpp)
target_compile_definitions(slate-calendar-tool PRIVATE
    TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}"
    SLATE_CALENDAR_APP="${KDE_INSTALL_FULL_BINDIR}/slate-calendar")
target_link_libraries(slate-calendar-tool PRIVATE Qt6::Core Qt6::DBus KF6::I18n slate-calendar-logic slate-calendar-names)
install(TARGETS slate-calendar-tool DESTINATION ${KDE_INSTALL_LIBEXECDIR})

configure_file(slate-calendar-reminder.service.in ${CMAKE_CURRENT_BINARY_DIR}/slate-calendar-reminder.service @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/slate-calendar-reminder.service DESTINATION ${KDE_INSTALL_SYSTEMDUSERUNITDIR})

add_executable(slate-calendar)
qt_add_qml_module(slate-calendar
    URI org.slate.calendar
    VERSION 1.0
    SOURCES
        main.cpp
        calendarmodel.cpp calendarmodel.h
    QML_FILES
        qml/Main.qml
        qml/datelogic.js
        qml/Glyph.qml
        qml/FlatButton.qml
        qml/ViewSwitch.qml
        qml/MiniMonth.qml
        qml/MonthView.qml
        qml/TimeGrid.qml
        qml/AgendaView.qml
        qml/EventChip.qml
        qml/EventSheet.qml
        qml/ChoiceBox.qml
        qml/DateField.qml
        qml/TimeField.qml
        qml/MenuPopup.qml)
target_compile_definitions(slate-calendar PRIVATE
    TRANSLATION_DOMAIN="${SLATE_APP_DOMAIN}"
    SLATE_CALENDAR_TOOL="${SLATE_CALENDAR_TOOL_PATH}")
target_link_libraries(slate-calendar PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
    KF6::I18n KF6::DBusAddons Slate::Version slate-calendar-logic slate-calendar-names)

install(TARGETS slate-calendar ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES org.slate.calendar.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES org.slate.calendar.svg DESTINATION ${KDE_INSTALL_ICONDIR}/hicolor/scalable/apps)
