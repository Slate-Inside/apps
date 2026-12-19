// SPDX-FileCopyrightText: 2026 Raye Linux
// SPDX-License-Identifier: GPL-3.0-or-later

// slate-taskmanager. Started by its desktop file,
// org.slate.taskmanager.desktop -- the name the Slate shell asks for from
// the taskbar menu, the clock menu, the desktop menu, Run (taskmgr,
// resmon, perfmon) and the Ctrl+Alt+Delete screen.

#include "processmodel.h"
#include "slate-apps-version.h"

#include <KDBusService>
#include <KLocalizedContext>
#include <KLocalizedString>

#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QWindow>

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("slate-taskmanager"));
    // the window's own choices go to ~/.config/slate/slate-taskmanager.conf
    QGuiApplication::setOrganizationName(QStringLiteral("slate"));
    QGuiApplication::setApplicationVersion(QStringLiteral(SLATE_APPS_VERSION));
    QGuiApplication::setApplicationDisplayName(i18n("Task Manager"));
    QGuiApplication::setDesktopFileName(QStringLiteral("org.slate.taskmanager"));
    QGuiApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("utilities-system-monitor")));

    KLocalizedString::setApplicationDomain(QByteArrayLiteral(TRANSLATION_DOMAIN));

    // one window: Ctrl+Shift+Esc a second time brings this one forward.
    // A second copy hands over here and exits, before loading any QML.
    QGuiApplication::setOrganizationDomain(QStringLiteral("slate.org"));
    KDBusService service(KDBusService::Unique | KDBusService::NoExitOnFailure);

    QQmlApplicationEngine engine;
    // the same line Slate Settings uses: it is what gives i18n() and
    // i18nc() to the QML of this package, in this package's catalogue
    engine.rootContext()->setContextObject(new KLocalizedContext(&engine));
    engine.loadFromModule("org.slate.taskmanager", "Main");
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }
    QObject::connect(&service, &KDBusService::activateRequested, &engine, [&engine]() {
        if (auto *window = qobject_cast<QWindow *>(engine.rootObjects().constFirst())) {
            window->show();
            window->raise();
            window->requestActivate();
        }
    });

    return QGuiApplication::exec();
}
