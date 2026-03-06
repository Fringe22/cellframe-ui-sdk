/*
 * DapPlatformNotifier — macOS implementation.
 *
 * Uses native UNUserNotificationCenter via C helpers in
 * DapPlatformNotifier_macos.mm (same directory).
 */

#include "DapPlatformNotifier.h"

#include <QGuiApplication>
#include <QWindow>
#include <QIcon>
#include <QAction>
#include <QDebug>
#include <QSystemTrayIcon>
#include <QMenu>

extern "C" void macOSRequestUserAttention();
extern "C" void macOSActivateApp();
extern "C" void macOSShowNotification(const char* title, const char* message,
                                       const char* identifier);
extern "C" void macOSRequestNotificationPermissions();
extern "C" bool macOSHasNotificationPermissions();

static QSystemTrayIcon* s_trayIcon = nullptr;
static QMenu*           s_trayMenu = nullptr;
static int              s_notifId  = 0;

namespace Dap {

// ─── Helpers ────────────────────────────────────────────────────────

static bool isAppInForeground() {
    for (QWindow* w : QGuiApplication::topLevelWindows())
        if (w && w->isActive())
            return true;
    return false;
}

// ─── Platform interface ─────────────────────────────────────────────

void DapPlatformNotifier::platformInit(const QString& appIcon) {
    macOSRequestNotificationPermissions();

    if (!QSystemTrayIcon::isSystemTrayAvailable())
        return;

    QIcon icon;
    if (!appIcon.isEmpty())
        icon = QIcon(appIcon);
    if (icon.isNull())
        icon = QGuiApplication::windowIcon();
    if (icon.isNull())
        icon = QIcon(":/icons/app_icon.png");

    s_trayIcon = new QSystemTrayIcon(icon, this);

    s_trayMenu = new QMenu();
    auto* showAction = s_trayMenu->addAction(tr("Show Wallet"));
    connect(showAction, &QAction::triggered, this, &DapPlatformNotifier::bringToForeground);

    s_trayMenu->addSeparator();
    auto* quitAction = s_trayMenu->addAction(tr("Quit"));
    connect(quitAction, &QAction::triggered, qApp, &QGuiApplication::quit);

    s_trayIcon->setContextMenu(s_trayMenu);
    s_trayIcon->setToolTip(tr("Cellframe Wallet"));

    connect(s_trayIcon, &QSystemTrayIcon::messageClicked, this, [this]() {
        bringToForeground();
        emit notificationClicked();
    });
    connect(s_trayIcon, &QSystemTrayIcon::activated, this,
            [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::DoubleClick || reason == QSystemTrayIcon::Trigger)
            bringToForeground();
    });

    s_trayIcon->show();
}

void DapPlatformNotifier::platformCleanup() {
    delete s_trayIcon;
    s_trayIcon = nullptr;
    delete s_trayMenu;
    s_trayMenu = nullptr;
}

void DapPlatformNotifier::platformShowNotification(const QString& title,
                                                    const QString& message,
                                                    int /*type*/)
{
    if (isAppInForeground())
        return;

    QString identifier = QString("notification_%1").arg(++s_notifId);
    macOSShowNotification(title.toUtf8().constData(),
                          message.toUtf8().constData(),
                          identifier.toUtf8().constData());
}

void DapPlatformNotifier::platformBringToForeground() {
    macOSActivateApp();
    QWindowList windows = QGuiApplication::topLevelWindows();
    if (!windows.isEmpty()) {
        windows.first()->raise();
        windows.first()->requestActivate();
    }
}

void DapPlatformNotifier::platformAlertWindow() {
    macOSRequestUserAttention();
}

void DapPlatformNotifier::platformClearAll() {
    // macOS notifications auto-dismiss.
}

void DapPlatformNotifier::platformRequestPermissions() {
    macOSRequestNotificationPermissions();
}

bool DapPlatformNotifier::platformHasPermissions() const {
    return macOSHasNotificationPermissions();
}

} // namespace Dap
