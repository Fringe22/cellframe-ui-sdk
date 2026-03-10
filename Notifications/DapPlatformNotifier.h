/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef DAP_PLATFORM_NOTIFIER_H
#define DAP_PLATFORM_NOTIFIER_H

#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QAbstractListModel>

#include "DapNotificationEntry.h"

class DapNotificationHistoryModel;

namespace Dap {

/**
 * @brief Cross-platform notification dispatcher.
 *
 * Responsibilities (single):
 *   Deliver notifications to one or more targets: InApp toast, OS system
 *   tray, persistent history.
 *
 * What this class does NOT do (by design):
 *   - Business logic (Web3 approvals, transaction results, etc.)
 *   - QML UI layout — the toast is just a data signal; QML decides how to show it.
 *
 * Platform-specific behaviour lives in per-platform .cpp files:
 *   - DapPlatformNotifier.cpp               — common (all platforms)
 *   - os/DapPlatformNotifierDesktop.cpp      — Windows / Linux
 *   - os/macos/DapPlatformNotifierMacOS.cpp  — macOS
 *   - os/android/DapPlatformNotifierAndroid.cpp — Android
 *   - os/ios/DapPlatformNotifierIOS.cpp      — iOS
 */
class DapPlatformNotifier : public QObject {
    Q_OBJECT

    // ── Toast state for QML binding ──
    Q_PROPERTY(bool    toastVisible READ toastVisible NOTIFY toastVisibleChanged)
    Q_PROPERTY(QString toastMessage READ toastMessage NOTIFY toastMessageChanged)
    Q_PROPERTY(QString toastTitle   READ toastTitle   NOTIFY toastTitleChanged)
    Q_PROPERTY(int     toastType    READ toastType    NOTIFY toastTypeChanged)

    // ── History model for QML ListView ──
    Q_PROPERTY(QAbstractListModel* historyModel READ historyModel CONSTANT)

    // ── Settings ──
    Q_PROPERTY(bool notificationsEnabled       READ notificationsEnabled
               WRITE setNotificationsEnabled   NOTIFY notificationsEnabledChanged)
    Q_PROPERTY(bool systemNotificationsEnabled READ systemNotificationsEnabled
               WRITE setSystemNotificationsEnabled NOTIFY systemNotificationsEnabledChanged)
    Q_PROPERTY(bool soundEnabled               READ soundEnabled
               WRITE setSoundEnabled           NOTIFY soundEnabledChanged)

public:
    // ── Notification type ──
    enum class Type { Info = 0, Error = 1, Warning = 2 };
    Q_ENUM(Type)

    // ── Delivery target flags ──
    enum TargetFlag {
        None    = 0x0,
        InApp   = 0x1,
        System  = 0x2,
        History = 0x4,
        All     = InApp | System | History
    };
    Q_DECLARE_FLAGS(Target, TargetFlag)
    Q_FLAG(Target)

    // ── Singleton access ──
    static DapPlatformNotifier* instance();

    // ── One-time init (call from app startup) ──
    Q_INVOKABLE void initialize(const QString& dataPath,
                                const QString& appIcon = QString());

    // ── Core API ──
    Q_INVOKABLE void notify(const QString& message,
                            int type   = 0,      // Type::Info
                            int target = 0x7);   // All = InApp | System | History

    Q_INVOKABLE void notifyWithTitle(const QString& title,
                                     const QString& message,
                                     int type   = 0,
                                     int target = 0x7);

    // ── Convenience shortcuts ──
    Q_INVOKABLE void info   (const QString& message, int target = 0x7);
    Q_INVOKABLE void error  (const QString& message, int target = 0x7);
    Q_INVOKABLE void warning(const QString& message, int target = 0x7);

    // ── System-only shortcut ──
    Q_INVOKABLE void systemNotify(const QString& title,
                                  const QString& message,
                                  int type = 0);

    // ── History ──
    Q_INVOKABLE void clearHistory();
    Q_INVOKABLE int  historyCount() const;
    QAbstractListModel* historyModel() const;

    // ── Platform helpers ──
    Q_INVOKABLE void bringToForeground();
    Q_INVOKABLE void alertWindow();
    Q_INVOKABLE void clearAllNotifications();
    Q_INVOKABLE void requestPermissions();
    Q_INVOKABLE bool hasPermissions() const;

    // ── Settings accessors ──
    bool notificationsEnabled() const;
    void setNotificationsEnabled(bool enabled);

    bool systemNotificationsEnabled() const;
    void setSystemNotificationsEnabled(bool enabled);

    bool soundEnabled() const;
    void setSoundEnabled(bool enabled);

    // ── Toast state (read by QML) ──
    bool    toastVisible() const;
    QString toastMessage() const;
    QString toastTitle()   const;
    int     toastType()    const;

signals:
    // Toast
    void toastVisibleChanged();
    void toastMessageChanged();
    void toastTitleChanged();
    void toastTypeChanged();

    // General
    void notificationReceived(const QString& id, const QString& message, int type);
    void notificationClicked();
    void historyChanged();

    // Settings
    void notificationsEnabledChanged();
    void systemNotificationsEnabledChanged();
    void soundEnabledChanged();

    // Platform
    void permissionsChanged(bool granted);

private:
    explicit DapPlatformNotifier(QObject* parent = nullptr);
    ~DapPlatformNotifier() override;

    static DapPlatformNotifier* s_instance;

    // ── State ──
    DapNotificationHistoryModel* m_historyModel = nullptr;
    DapNotificationEntry m_currentToast;
    bool    m_toastVisible              = false;
    bool    m_initialized               = false;
    bool    m_notificationsEnabled      = true;
    bool    m_systemNotificationsEnabled = true;
    bool    m_soundEnabled              = true;
    QString m_dataPath;

    // ── Private helpers ──
    void deliver(const DapNotificationEntry& entry, int target);
    void showToast(const DapNotificationEntry& entry);
    void addToHistory(const DapNotificationEntry& entry);
    void deliverToSystem(const DapNotificationEntry& entry);
    void loadHistory();
    void saveHistory();
    void ensureGuiThread(std::function<void()> fn);
    QString notificationsFilePath() const;

    static constexpr int MAX_HISTORY_ENTRIES  = 200;
    static constexpr int MAX_FILE_SIZE_BYTES  = 32 * 1024; // 32 KB

    // ── Platform-specific private API (per-platform .cpp) ──
    void platformInit(const QString& appIcon);
    void platformCleanup();
    void platformShowNotification(const QString& title, const QString& message, int type);
    void platformBringToForeground();
    void platformAlertWindow();
    void platformClearAll();
    void platformRequestPermissions();
    bool platformHasPermissions() const;
};

} // namespace Dap

Q_DECLARE_OPERATORS_FOR_FLAGS(Dap::DapPlatformNotifier::Target)

// ─── Convenience macros ─────────────────────────────────────────────
#define dapNotifyInfo(msg)    Dap::DapPlatformNotifier::instance()->info(msg)
#define dapNotifyError(msg)   Dap::DapPlatformNotifier::instance()->error(msg)
#define dapNotifyWarning(msg) Dap::DapPlatformNotifier::instance()->warning(msg)

#endif // DAP_PLATFORM_NOTIFIER_H
