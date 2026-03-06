/*
 * DapPlatformNotifier — Desktop (Windows / Linux) implementation.
 */

#include "DapPlatformNotifier.h"

#include <QGuiApplication>
#include <QWindow>
#include <QIcon>
#include <QAction>
#include <QDebug>
#include <QSystemTrayIcon>
#include <QMenu>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

static QSystemTrayIcon* s_trayIcon = nullptr;
static QMenu*           s_trayMenu = nullptr;

namespace Dap {

// ─── Helpers ────────────────────────────────────────────────────────

static QSystemTrayIcon::MessageIcon typeToIcon(int type) {
    switch (type) {
    case 1:  return QSystemTrayIcon::Critical;
    case 2:  return QSystemTrayIcon::Warning;
    default: return QSystemTrayIcon::Information;
    }
}

static bool isAppInForeground() {
    for (QWindow* w : QGuiApplication::topLevelWindows())
        if (w && w->isActive())
            return true;
    return false;
}

// ─── Platform interface ─────────────────────────────────────────────

void DapPlatformNotifier::platformInit(const QString& appIcon) {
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
                                                    int type)
{
    if (isAppInForeground() || !s_trayIcon)
        return;
    s_trayIcon->showMessage(title, message, typeToIcon(type), 10000);
}

void DapPlatformNotifier::platformBringToForeground() {
    QWindowList windows = QGuiApplication::topLevelWindows();
    if (windows.isEmpty())
        return;

    QWindow* w = windows.first();
    if (!w) return;

#ifdef Q_OS_WIN
    HWND hwnd = reinterpret_cast<HWND>(w->winId());
    if (hwnd) {
        if (w->windowState() == Qt::WindowMinimized)
            w->showNormal();
        SetForegroundWindow(hwnd);
        SetActiveWindow(hwnd);
        BringWindowToTop(hwnd);
    }
#else
    if (w->windowState() == Qt::WindowMinimized)
        w->showNormal();
    w->show();
    w->raise();
    w->requestActivate();
#endif
}

void DapPlatformNotifier::platformAlertWindow() {
    QWindowList windows = QGuiApplication::topLevelWindows();
    if (windows.isEmpty()) return;
    QWindow* w = windows.first();
    if (!w) return;

#ifdef Q_OS_WIN
    w->alert(0);
#else
    w->alert(5000);
#endif
}

void DapPlatformNotifier::platformClearAll() {
    // Desktop balloon notifications auto-dismiss.
}

void DapPlatformNotifier::platformRequestPermissions() {
    emit permissionsChanged(true);
}

bool DapPlatformNotifier::platformHasPermissions() const {
    return QSystemTrayIcon::isSystemTrayAvailable();
}

} // namespace Dap
