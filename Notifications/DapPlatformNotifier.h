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
#include <QMutex>
#include <QQueue>
#include <QTimer>
#include <QAbstractListModel>

#include "DapNotificationEntry.h"

class DapNotificationHistoryModel;

namespace Dap {

/**
 * @brief Unified cross-platform notification system.
 *
 * Manages:
 *  - In-app toast queue (QML-driven)
 *  - OS-level system notifications (platform-specific)
 *  - Persistent notification history (JSON)
 *  - Web3 approval / session-proposal notifications
 *
 * Platform-specific behaviour is implemented in separate .cpp files
 * compiled only for their target OS (see CMakeLists.txt):
 *   - DapPlatformNotifier.cpp               — common (all platforms)
 *   - os/DapPlatformNotifierDesktop.cpp      — Windows / Linux
 *   - os/macos/DapPlatformNotifierMacOS.cpp  — macOS
 *   - os/android/DapPlatformNotifierAndroid.cpp — Android
 *   - os/ios/DapPlatformNotifierIOS.cpp      — iOS
 */
class DapPlatformNotifier : public QObject {
    Q_OBJECT

    // --- Toast state for QML binding ---
    Q_PROPERTY(bool toastVisible    READ toastVisible    NOTIFY toastVisibleChanged)
    Q_PROPERTY(QString toastMessage READ toastMessage    NOTIFY toastMessageChanged)
    Q_PROPERTY(QString toastTitle   READ toastTitle      NOTIFY toastTitleChanged)
    Q_PROPERTY(int toastType        READ toastType       NOTIFY toastTypeChanged)

    // --- History model for QML ListView ---
    Q_PROPERTY(QAbstractListModel* historyModel READ historyModel CONSTANT)

    // --- Settings ---
    Q_PROPERTY(bool notificationsEnabled READ notificationsEnabled
               WRITE setNotificationsEnabled NOTIFY notificationsEnabledChanged)
    Q_PROPERTY(bool systemNotificationsEnabled READ systemNotificationsEnabled
               WRITE setSystemNotificationsEnabled NOTIFY systemNotificationsEnabledChanged)
    Q_PROPERTY(bool soundEnabled READ soundEnabled
               WRITE setSoundEnabled NOTIFY soundEnabledChanged)

public:
    // --- Enums ---
    enum class Type { Info = 0, Error = 1, Warning = 2 };
    Q_ENUM(Type)

    enum TargetFlag {
        None    = 0x0,
        InApp   = 0x1,
        System  = 0x2,
        History = 0x4,
        All     = InApp | System | History
    };
    Q_DECLARE_FLAGS(Target, TargetFlag)
    Q_FLAG(Target)

    // --- Singleton ---
    static DapPlatformNotifier* instance();

    // --- Initialization (call once at app startup) ---
    Q_INVOKABLE void initialize(const QString& dataPath, const QString& appIcon = QString());

    // ─── Main notification API ──────────────────────────────────────
    Q_INVOKABLE QString notify(
        const QString& message,
        int type   = 0,     // Type::Info
        int target = 0x5,   // InApp | History
        int displayDurationMs = 0);

    Q_INVOKABLE QString notifyWithTitle(
        const QString& title,
        const QString& message,
        int type   = 0,
        int target = 0x5,
        int displayDurationMs = 0);

    // --- Convenience shortcuts ---
    Q_INVOKABLE void info(const QString& message, int target = 0x5);
    Q_INVOKABLE void error(const QString& message, int target = 0x5);
    Q_INVOKABLE void warning(const QString& message, int target = 0x5);

    // --- System-only notification ---
    Q_INVOKABLE void systemNotify(const QString& title, const QString& message, int type = 0);

    // ─── Web3 / dApp specific ───────────────────────────────────────
    Q_INVOKABLE void showApprovalRequired(
        const QString& dAppName,
        const QString& method,
        const QString& requestId,
        const QVariantMap& params = QVariantMap());

    Q_INVOKABLE void showSessionProposal(
        const QString& dAppName,
        const QString& dAppUrl,
        const QString& proposalId);

    // ─── Queue control ──────────────────────────────────────────────
    Q_INVOKABLE void dismissCurrent();
    Q_INVOKABLE void clearQueue();
    Q_INVOKABLE void clearAll();

    // ─── History ────────────────────────────────────────────────────
    Q_INVOKABLE void clearHistory();
    Q_INVOKABLE int  historyCount() const;
    QAbstractListModel* historyModel() const;

    // ─── Platform helpers ───────────────────────────────────────────
    Q_INVOKABLE void bringToForeground();
    Q_INVOKABLE void alertWindow();
    Q_INVOKABLE void clearAllNotifications();
    Q_INVOKABLE void requestPermissions();
    Q_INVOKABLE bool hasPermissions() const;

    // ─── Settings ───────────────────────────────────────────────────
    bool notificationsEnabled() const;
    void setNotificationsEnabled(bool enabled);

    bool systemNotificationsEnabled() const;
    void setSystemNotificationsEnabled(bool enabled);

    bool soundEnabled() const;
    void setSoundEnabled(bool enabled);

    // ─── Toast state (read by QML) ──────────────────────────────────
    bool toastVisible() const;
    QString toastMessage() const;
    QString toastTitle() const;
    int toastType() const;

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

    // Web3
    void approvalNotificationClicked(const QString& requestId);
    void proposalNotificationClicked(const QString& proposalId);
    void permissionsChanged(bool granted);

private:
    explicit DapPlatformNotifier(QObject* parent = nullptr);
    ~DapPlatformNotifier();

    static DapPlatformNotifier* s_instance;

    // ── Sub-systems ──
    DapNotificationHistoryModel* m_historyModel = nullptr;

    // ── Toast queue ──
    mutable QMutex m_mutex;
    QQueue<DapNotificationEntry> m_queue;
    DapNotificationEntry m_currentToast;
    bool m_toastVisible = false;
    QTimer* m_displayTimer = nullptr;
    QTimer* m_saveTimer    = nullptr;

    // ── Storage ──
    QString m_dataPath;
    static constexpr int MAX_STORED_NOTIFICATIONS = 200;
    static constexpr int MAX_FILE_SIZE_BYTES = 32 * 1024; // 32 KB

    // ── Settings ──
    bool m_initialized = false;
    bool m_notificationsEnabled = true;
    bool m_systemNotificationsEnabled = true;
    bool m_soundEnabled = true;

    // ── Web3 pending IDs ──
    QString m_pendingRequestId;
    QString m_pendingProposalId;

    // ── Private methods ──
    void enqueue(const DapNotificationEntry& entry, int target);
    void processQueue();
    void showToast(const DapNotificationEntry& entry);
    void hideToast();
    void addToHistory(const DapNotificationEntry& entry);
    void deliverToSystem(const DapNotificationEntry& entry);
    void loadHistory();
    void saveHistory();
    void scheduleSave();
    int  defaultDuration(int type) const;
    void ensureGuiThread(std::function<void()> fn);
    QString notificationsFilePath() const;

    // ── Platform-specific private API ──
    // Implemented in per-platform .cpp files.
    void platformInit(const QString& appIcon);
    void platformCleanup();
    void platformShowNotification(const QString& title, const QString& message, int type);
    void platformShowApproval(const QString& title, const QString& message);
    void platformShowProposal(const QString& title, const QString& message);
    void platformBringToForeground();
    void platformAlertWindow();
    void platformClearAll();
    void platformRequestPermissions();
    bool platformHasPermissions() const;
};

} // namespace Dap

Q_DECLARE_OPERATORS_FOR_FLAGS(Dap::DapPlatformNotifier::Target)

// ─── Convenience macros (à la dapDebug / dapWarning / dapError) ─────
#define dapNotifyInfo(msg)    Dap::DapPlatformNotifier::instance()->info(msg)
#define dapNotifyError(msg)   Dap::DapPlatformNotifier::instance()->error(msg)
#define dapNotifyWarning(msg) Dap::DapPlatformNotifier::instance()->warning(msg)

#endif // DAP_PLATFORM_NOTIFIER_H
