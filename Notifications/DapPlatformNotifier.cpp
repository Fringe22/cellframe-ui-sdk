/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 *
 * Common (platform-independent) implementation of DapPlatformNotifier.
 * Platform-specific methods (platform*) live in per-platform .cpp files.
 */

#include "DapPlatformNotifier.h"
#include "DapNotificationHistoryModel.h"

#include <QGuiApplication>
#include <QThread>
#include <QMetaObject>
#include <QUuid>
#include <QDateTime>
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSettings>
#include <QDebug>

static const char* LOG_TAG = "[PlatformNotifier]";

namespace Dap {

// ─── Singleton ──────────────────────────────────────────────────────

DapPlatformNotifier* DapPlatformNotifier::s_instance = nullptr;

DapPlatformNotifier* DapPlatformNotifier::instance() {
    if (!s_instance)
        s_instance = new DapPlatformNotifier(qApp);
    return s_instance;
}

// ─── Constructor / Destructor ───────────────────────────────────────

DapPlatformNotifier::DapPlatformNotifier(QObject* parent)
    : QObject(parent)
    , m_historyModel(new DapNotificationHistoryModel(this))
{
    // Restore persisted settings
    QSettings settings;
    m_notificationsEnabled       = settings.value("notifications/enabled", true).toBool();
    m_systemNotificationsEnabled = settings.value("notifications/system",  true).toBool();
    m_soundEnabled               = settings.value("notifications/sound",   true).toBool();

    // Display timer — fires when current toast's duration expires
    m_displayTimer = new QTimer(this);
    m_displayTimer->setSingleShot(true);
    connect(m_displayTimer, &QTimer::timeout, this, &DapPlatformNotifier::hideToast);

    qInfo() << LOG_TAG << "Created, notifications:" << m_notificationsEnabled
            << "system:" << m_systemNotificationsEnabled
            << "sound:" << m_soundEnabled;
}

DapPlatformNotifier::~DapPlatformNotifier() {
    if (m_initialized)
        saveHistory();
    platformCleanup();
    s_instance = nullptr;
}

// ─── Initialization ─────────────────────────────────────────────────

void DapPlatformNotifier::initialize(const QString& dataPath, const QString& appIcon) {
    if (m_initialized) {
        qDebug() << LOG_TAG << "Already initialized";
        return;
    }

    m_initialized = true;
    m_dataPath = dataPath;

    // Ensure data directory exists
    QDir dir(m_dataPath);
    if (!dir.exists())
        dir.mkpath(".");

    // Initialize platform-specific subsystem (tray icon, native notifications, etc.)
    platformInit(appIcon);

    // Load persisted history
    loadHistory();

    qInfo() << LOG_TAG << "Initialized, data path:" << m_dataPath
            << ", history entries:" << (m_historyModel ? m_historyModel->count() : 0);
}

// ═══════════════════════════════════════════════════════════════════
//  MAIN NOTIFICATION API
// ═══════════════════════════════════════════════════════════════════

QString DapPlatformNotifier::notify(
    const QString& message,
    int type,
    int target,
    int displayDurationMs)
{
    return notifyWithTitle(QString(), message, type, target, displayDurationMs);
}

QString DapPlatformNotifier::notifyWithTitle(
    const QString& title,
    const QString& message,
    int type,
    int target,
    int displayDurationMs)
{
    if (!m_notificationsEnabled)
        return QString();

    DapNotificationEntry entry;
    entry.id                = QUuid::createUuid().toString(QUuid::WithoutBraces);
    entry.title             = title;
    entry.message           = message;
    entry.type              = type;
    entry.timestamp         = QDateTime::currentMSecsSinceEpoch();
    entry.displayDurationMs = (displayDurationMs > 0) ? displayDurationMs : defaultDuration(type);

    // Thread-safe: route to GUI thread
    ensureGuiThread([this, entry, target]() {
        enqueue(entry, target);
    });

    return entry.id;
}

// ─── Convenience shortcuts ──────────────────────────────────────────

void DapPlatformNotifier::info(const QString& message, int target) {
    notify(message, static_cast<int>(Type::Info), target);
}

void DapPlatformNotifier::error(const QString& message, int target) {
    notify(message, static_cast<int>(Type::Error), target);
}

void DapPlatformNotifier::warning(const QString& message, int target) {
    notify(message, static_cast<int>(Type::Warning), target);
}

// ─── System-only notification ───────────────────────────────────────

void DapPlatformNotifier::systemNotify(const QString& title, const QString& message, int type) {
    notifyWithTitle(title, message, type, static_cast<int>(System));
}

// ═══════════════════════════════════════════════════════════════════
//  WEB3 / dApp SPECIFIC
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::showApprovalRequired(
    const QString& dAppName,
    const QString& method,
    const QString& requestId,
    const QVariantMap& params)
{
    if (!m_notificationsEnabled) {
        qDebug() << LOG_TAG << "Notifications disabled, skipping approval notification";
        return;
    }

    m_pendingRequestId = requestId;

    QString title   = tr("Approval Required");
    QString message = tr("%1 requests approval for '%2'").arg(dAppName, method);

    if (params.contains("network"))
        message += QString("\nNetwork: %1").arg(params["network"].toString());
    if (params.contains("amount"))
        message += QString("\nAmount: %1").arg(params["amount"].toString());

    qInfo() << LOG_TAG << "Showing approval notification for" << dAppName << method;
    platformShowApproval(title, message);
}

void DapPlatformNotifier::showSessionProposal(
    const QString& dAppName,
    const QString& dAppUrl,
    const QString& proposalId)
{
    if (!m_notificationsEnabled)
        return;

    m_pendingProposalId = proposalId;

    QString title   = tr("Connection Request");
    QString message = tr("%1 wants to connect\n%2").arg(dAppName, dAppUrl);

    qInfo() << LOG_TAG << "Showing session proposal notification for" << dAppName;
    platformShowProposal(title, message);
}

// ═══════════════════════════════════════════════════════════════════
//  QUEUE CONTROL
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::dismissCurrent() {
    ensureGuiThread([this]() {
        hideToast();
    });
}

void DapPlatformNotifier::clearQueue() {
    QMutexLocker locker(&m_mutex);
    m_queue.clear();
}

void DapPlatformNotifier::clearAll() {
    clearQueue();
    dismissCurrent();
    clearHistory();
    clearAllNotifications();
}

// ═══════════════════════════════════════════════════════════════════
//  HISTORY
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::clearHistory() {
    if (m_historyModel)
        m_historyModel->clear();
    scheduleSave();
    emit historyChanged();
}

int DapPlatformNotifier::historyCount() const {
    return m_historyModel ? m_historyModel->count() : 0;
}

QAbstractListModel* DapPlatformNotifier::historyModel() const {
    return m_historyModel;
}

// ═══════════════════════════════════════════════════════════════════
//  PLATFORM HELPERS (delegate to platform*)
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::bringToForeground() {
    qDebug() << LOG_TAG << "Bringing app to foreground";
    platformBringToForeground();
}

void DapPlatformNotifier::alertWindow() {
    qDebug() << LOG_TAG << "Alerting window";
    platformAlertWindow();
}

void DapPlatformNotifier::clearAllNotifications() {
    qDebug() << LOG_TAG << "Clearing all platform notifications";
    platformClearAll();
    m_pendingRequestId.clear();
    m_pendingProposalId.clear();
}

void DapPlatformNotifier::requestPermissions() {
    platformRequestPermissions();
}

bool DapPlatformNotifier::hasPermissions() const {
    return platformHasPermissions();
}

// ═══════════════════════════════════════════════════════════════════
//  SETTINGS
// ═══════════════════════════════════════════════════════════════════

bool DapPlatformNotifier::notificationsEnabled() const {
    return m_notificationsEnabled;
}

void DapPlatformNotifier::setNotificationsEnabled(bool enabled) {
    if (m_notificationsEnabled != enabled) {
        m_notificationsEnabled = enabled;
        QSettings settings;
        settings.setValue("notifications/enabled", enabled);
        emit notificationsEnabledChanged();
        qInfo() << LOG_TAG << "Notifications" << (enabled ? "enabled" : "disabled");
    }
}

bool DapPlatformNotifier::systemNotificationsEnabled() const {
    return m_systemNotificationsEnabled;
}

void DapPlatformNotifier::setSystemNotificationsEnabled(bool enabled) {
    if (m_systemNotificationsEnabled != enabled) {
        m_systemNotificationsEnabled = enabled;
        QSettings settings;
        settings.setValue("notifications/system", enabled);
        emit systemNotificationsEnabledChanged();
    }
}

bool DapPlatformNotifier::soundEnabled() const {
    return m_soundEnabled;
}

void DapPlatformNotifier::setSoundEnabled(bool enabled) {
    if (m_soundEnabled != enabled) {
        m_soundEnabled = enabled;
        QSettings settings;
        settings.setValue("notifications/sound", enabled);
        emit soundEnabledChanged();
    }
}

// ═══════════════════════════════════════════════════════════════════
//  TOAST STATE (read by QML)
// ═══════════════════════════════════════════════════════════════════

bool DapPlatformNotifier::toastVisible() const {
    return m_toastVisible;
}

QString DapPlatformNotifier::toastMessage() const {
    return m_currentToast.message;
}

QString DapPlatformNotifier::toastTitle() const {
    return m_currentToast.title;
}

int DapPlatformNotifier::toastType() const {
    return m_currentToast.type;
}

// ═══════════════════════════════════════════════════════════════════
//  PRIVATE — Queue & Toast
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::enqueue(const DapNotificationEntry& entry, int target) {
    emit notificationReceived(entry.id, entry.message, entry.type);

    // Deliver to requested channels
    if (target & History)
        addToHistory(entry);

    if (target & System)
        deliverToSystem(entry);

    if (target & InApp) {
        QMutexLocker locker(&m_mutex);
        m_queue.enqueue(entry);
        // If no toast is currently showing, process immediately
        if (!m_toastVisible) {
            locker.unlock();
            processQueue();
        }
    }
}

void DapPlatformNotifier::processQueue() {
    QMutexLocker locker(&m_mutex);

    if (m_queue.isEmpty() || m_toastVisible)
        return;

    m_currentToast = m_queue.dequeue();
    locker.unlock();

    showToast(m_currentToast);
}

void DapPlatformNotifier::showToast(const DapNotificationEntry& entry) {
    m_toastVisible = true;
    emit toastVisibleChanged();
    emit toastMessageChanged();
    emit toastTitleChanged();
    emit toastTypeChanged();

    m_displayTimer->setInterval(entry.displayDurationMs);
    m_displayTimer->start();
}

void DapPlatformNotifier::hideToast() {
    m_displayTimer->stop();
    m_toastVisible = false;
    emit toastVisibleChanged();

    // Delay before next toast to avoid flickering
    QTimer::singleShot(300, this, &DapPlatformNotifier::processQueue);
}

void DapPlatformNotifier::addToHistory(const DapNotificationEntry& entry) {
    if (!m_historyModel)
        return;
    m_historyModel->addEntry(entry);
    scheduleSave();
    emit historyChanged();
}

void DapPlatformNotifier::deliverToSystem(const DapNotificationEntry& entry) {
    if (!m_systemNotificationsEnabled)
        return;
    platformShowNotification(entry.title, entry.message, entry.type);
}

// ═══════════════════════════════════════════════════════════════════
//  PRIVATE — Persistence
// ═══════════════════════════════════════════════════════════════════

QString DapPlatformNotifier::notificationsFilePath() const {
    return m_dataPath + QDir::separator() + QStringLiteral("notifications.json");
}

void DapPlatformNotifier::loadHistory() {
    const QString filePath = notificationsFilePath();
    QFile file(filePath);

    if (!file.exists())
        return;

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << LOG_TAG << "Failed to open" << filePath;
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << LOG_TAG << "JSON parse error:" << parseError.errorString();
        return;
    }

    QJsonObject root = doc.object();
    QJsonArray arr = root.value("notifications").toArray();

    QVector<DapNotificationEntry> entries;
    entries.reserve(arr.size());

    for (const QJsonValue& val : arr)
        entries.append(DapNotificationEntry::fromJson(val.toObject()));

    m_historyModel->setEntries(entries);
    qDebug() << LOG_TAG << "Loaded" << entries.size() << "history entries";
}

void DapPlatformNotifier::saveHistory() {
    if (!m_historyModel || m_dataPath.isEmpty())
        return;

    const auto& entries = m_historyModel->entries();

    QJsonArray arr;
    for (const auto& entry : entries)
        arr.append(entry.toJson());

    QJsonObject root;
    root["version"]       = 1;
    root["notifications"] = arr;

    QJsonDocument doc(root);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // Enforce max file size — trim oldest entries if needed
    while (jsonData.size() > MAX_FILE_SIZE_BYTES && arr.size() > 1) {
        arr.removeLast();
        root["notifications"] = arr;
        doc = QJsonDocument(root);
        jsonData = doc.toJson(QJsonDocument::Compact);
    }

    const QString filePath = notificationsFilePath();
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << LOG_TAG << "Failed to write" << filePath;
        return;
    }

    file.write(jsonData);
    file.close();

    qDebug() << LOG_TAG << "Saved" << arr.size() << "entries," << jsonData.size() << "bytes";
}

void DapPlatformNotifier::scheduleSave() {
    if (!m_saveTimer) {
        m_saveTimer = new QTimer(this);
        m_saveTimer->setSingleShot(true);
        m_saveTimer->setInterval(2000); // 2-second debounce
        connect(m_saveTimer, &QTimer::timeout, this, &DapPlatformNotifier::saveHistory);
    }
    m_saveTimer->start();
}

int DapPlatformNotifier::defaultDuration(int type) const {
    switch (type) {
    case static_cast<int>(Type::Info):    return 3000;
    case static_cast<int>(Type::Warning): return 4000;
    case static_cast<int>(Type::Error):   return 5000;
    default:                              return 3000;
    }
}

void DapPlatformNotifier::ensureGuiThread(std::function<void()> fn) {
    if (QThread::currentThread() == qApp->thread())
        fn();
    else
        QMetaObject::invokeMethod(this, std::move(fn), Qt::QueuedConnection);
}

} // namespace Dap
