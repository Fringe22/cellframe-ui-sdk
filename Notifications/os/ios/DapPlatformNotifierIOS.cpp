/*
 * DapPlatformNotifier — iOS implementation.
 *
 * Uses UNUserNotificationCenter via C helpers in IOSLocalNotification.mm.
 */

#include "DapPlatformNotifier.h"

#include <QGuiApplication>
#include <QDebug>
#include <QMetaObject>

extern "C" {
    void ios_initNotifications();
    void ios_requestNotificationPermissions();
    bool ios_hasNotificationPermissions();
    void ios_showLocalNotification(const char* title, const char* body,
                                   const char* identifier, int badge, double delaySeconds);
    void ios_clearNotifications();
}

static int s_notifId = 0;

namespace Dap {

// ─── Platform interface ─────────────────────────────────────────────

void DapPlatformNotifier::platformInit(const QString& /*appIcon*/) {
    ios_initNotifications();
}

void DapPlatformNotifier::platformCleanup() {
    // Nothing to clean up.
}

void DapPlatformNotifier::platformShowNotification(const QString& title,
                                                    const QString& message,
                                                    int /*type*/)
{
    if (QGuiApplication::applicationState() == Qt::ApplicationActive)
        return;

    QString identifier = QString("notification_%1").arg(++s_notifId);
    ios_showLocalNotification(title.toUtf8().constData(),
                              message.toUtf8().constData(),
                              identifier.toUtf8().constData(),
                              0, 0.0);
}

void DapPlatformNotifier::platformBringToForeground() {
    // iOS doesn't allow programmatic foreground bringing.
}

void DapPlatformNotifier::platformAlertWindow() {
    // iOS uses badges; nothing else to do.
}

void DapPlatformNotifier::platformClearAll() {
    ios_clearNotifications();
}

void DapPlatformNotifier::platformRequestPermissions() {
    ios_requestNotificationPermissions();
}

bool DapPlatformNotifier::platformHasPermissions() const {
    return ios_hasNotificationPermissions();
}

// ─── C callback for iOS notification tap ────────────────────────────

extern "C" void iosNotificationCallback(const char* identifier) {
    QString id = QString::fromUtf8(identifier);
    DapPlatformNotifier* notifier = DapPlatformNotifier::instance();

    if (notifier) {
        QMetaObject::invokeMethod(notifier, [notifier]() {
            notifier->bringToForeground();
            emit notifier->notificationClicked();
        }, Qt::QueuedConnection);
    }
}

} // namespace Dap
