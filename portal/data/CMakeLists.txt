# How xdg-desktop-portal finds this backend, and how it is started.

set(SLATE_PORTAL_INTERFACES
    org.freedesktop.impl.portal.ScreenCast
    org.freedesktop.impl.portal.RemoteDesktop
    org.freedesktop.impl.portal.Clipboard)
if(SLATE_PORTAL_ACCESS)
    list(APPEND SLATE_PORTAL_INTERFACES org.freedesktop.impl.portal.Access)
endif()
list(JOIN SLATE_PORTAL_INTERFACES ";" SLATE_PORTAL_INTERFACE_LIST)

configure_file(slate.portal.in slate.portal @ONLY)
configure_file(org.freedesktop.impl.portal.desktop.slate.service.in
               org.freedesktop.impl.portal.desktop.slate.service @ONLY)
configure_file(org.freedesktop.impl.portal.desktop.slate.desktop.in
               org.freedesktop.impl.portal.desktop.slate.desktop @ONLY)
configure_file(xdg-desktop-portal-slate.service.in xdg-desktop-portal-slate.service @ONLY)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/slate.portal
        DESTINATION ${KDE_INSTALL_DATADIR}/xdg-desktop-portal/portals)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.freedesktop.impl.portal.desktop.slate.service
        DESTINATION ${KDE_INSTALL_DBUSSERVICEDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.freedesktop.impl.portal.desktop.slate.desktop
        DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/xdg-desktop-portal-slate.service
        DESTINATION ${KDE_INSTALL_SYSTEMDUSERUNITDIR})
install(FILES xdg-desktop-portal-slate.notifyrc DESTINATION ${KDE_INSTALL_KNOTIFYRCDIR})
