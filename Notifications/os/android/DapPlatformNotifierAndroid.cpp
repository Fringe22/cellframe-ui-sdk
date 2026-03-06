/*
 * DapPlatformNotifier — Android implementation.
 */

#include "DapPlatformNotifier.h"

#include <QGuiApplication>
#include <QDebug>
#include <QJniObject>
#include <QJniEnvironment>

namespace Dap {

// ─── Helpers ────────────────────────────────────────────────────────

static QJniObject getActivity() {
    return QJniObject::callStaticObjectMethod(
        "org/qtproject/qt/android/QtNative",
        "activity",
        "()Landroid/app/Activity;");
}

static void showAndroidNotification(const QString& title, const QString& message,
                                     const QString& channelId, bool highPriority)
{
    QJniObject activity = getActivity();
    if (!activity.isValid())
        return;

    QJniObject::callStaticMethod<void>(
        "com/cellframe/wallet/WalletConnectNotifier",
        "showNotification",
        "(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Z)V",
        activity.object<jobject>(),
        QJniObject::fromString(title).object<jstring>(),
        QJniObject::fromString(message).object<jstring>(),
        QJniObject::fromString(channelId).object<jstring>(),
        static_cast<jboolean>(highPriority));
}

static void bringAndroidToForeground() {
    QJniObject activity = getActivity();
    if (!activity.isValid())
        return;

    QJniObject::callStaticMethod<void>(
        "com/cellframe/wallet/WalletConnectNotifier",
        "bringToForeground",
        "(Landroid/content/Context;)V",
        activity.object<jobject>());
}

// ─── Platform interface ─────────────────────────────────────────────

void DapPlatformNotifier::platformInit(const QString& /*appIcon*/) {
    // No tray on Android.
}

void DapPlatformNotifier::platformCleanup() {
    // Nothing to clean up.
}

void DapPlatformNotifier::platformShowNotification(const QString& title,
                                                    const QString& message,
                                                    int /*type*/)
{
    showAndroidNotification(title, message, "general_channel", false);
}

void DapPlatformNotifier::platformBringToForeground() {
    bringAndroidToForeground();
}

void DapPlatformNotifier::platformAlertWindow() {
    // Android handles alerting via notification.
}

void DapPlatformNotifier::platformClearAll() {
    // TODO: clear via NotificationManager JNI.
}

void DapPlatformNotifier::platformRequestPermissions() {
    // TODO: runtime permission for Android 13+.
}

bool DapPlatformNotifier::platformHasPermissions() const {
    // TODO: check POST_NOTIFICATIONS permission.
    return true;
}

} // namespace Dap
