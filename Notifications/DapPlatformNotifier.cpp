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
    QSettings settings;
    m_notificationsEnabled       = settings.value("notifications/enabled", true).toBool();
    m_systemNotificationsEnabled = settings.value("notifications/system",  true).toBool();
    m_soundEnabled               = settings.value("notifications/sound",   true).toBool();
}

DapPlatformNotifier::~DapPlatformNotifier() {
    if (m_initialized)
        saveHistory();
    platformCleanup();
    s_instance = nullptr;
}

// ─── Initialization ─────────────────────────────────────────────────

void DapPlatformNotifier::initialize(const QString& dataPath, const QString& appIcon) {
    if (m_initialized)
        return;

    m_initialized = true;
    m_dataPath    = dataPath;

    QDir dir(m_dataPath);
    if (!dir.exists())
        dir.mkpath(".");

    platformInit(appIcon);
    loadHistory();

    qInfo() << LOG_TAG << "Initialized, history:"
            << (m_historyModel ? m_historyModel->count() : 0);
}

// ═══════════════════════════════════════════════════════════════════
//  CORE API
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::notify(const QString& message, int type, int target) {
    notifyWithTitle(QString(), message, type, target);
}

void DapPlatformNotifier::notifyWithTitle(const QString& title,
                                           const QString& message,
                                           int type, int target)
{
    if (!m_notificationsEnabled)
        return;

    DapNotificationEntry entry;
    entry.id        = QUuid::createUuid().toString(QUuid::WithoutBraces);
    entry.title     = title;
    entry.message   = message;
    entry.type      = type;
    entry.timestamp = QDateTime::currentMSecsSinceEpoch();

    ensureGuiThread([this, entry, target]() {
        deliver(entry, target);
    });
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

void DapPlatformNotifier::systemNotify(const QString& title,
                                        const QString& message, int type)
{
    notifyWithTitle(title, message, type, static_cast<int>(System));
}

// ═══════════════════════════════════════════════════════════════════
//  HISTORY
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::clearHistory() {
    if (m_historyModel)
        m_historyModel->clear();
    saveHistory();
    emit historyChanged();
}

int DapPlatformNotifier::historyCount() const {
    return m_historyModel ? m_historyModel->count() : 0;
}

QAbstractListModel* DapPlatformNotifier::historyModel() const {
    return m_historyModel;
}

// ═══════════════════════════════════════════════════════════════════
//  PLATFORM HELPERS
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::bringToForeground() {
    platformBringToForeground();
}

void DapPlatformNotifier::alertWindow() {
    platformAlertWindow();
}

void DapPlatformNotifier::clearAllNotifications() {
    platformClearAll();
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
    if (m_notificationsEnabled == enabled) return;
    m_notificationsEnabled = enabled;
    QSettings().setValue("notifications/enabled", enabled);
    emit notificationsEnabledChanged();
}

bool DapPlatformNotifier::systemNotificationsEnabled() const {
    return m_systemNotificationsEnabled;
}

void DapPlatformNotifier::setSystemNotificationsEnabled(bool enabled) {
    if (m_systemNotificationsEnabled == enabled) return;
    m_systemNotificationsEnabled = enabled;
    QSettings().setValue("notifications/system", enabled);
    emit systemNotificationsEnabledChanged();
}

bool DapPlatformNotifier::soundEnabled() const {
    return m_soundEnabled;
}

void DapPlatformNotifier::setSoundEnabled(bool enabled) {
    if (m_soundEnabled == enabled) return;
    m_soundEnabled = enabled;
    QSettings().setValue("notifications/sound", enabled);
    emit soundEnabledChanged();
}

// ═══════════════════════════════════════════════════════════════════
//  TOAST STATE
// ═══════════════════════════════════════════════════════════════════

bool    DapPlatformNotifier::toastVisible() const { return m_toastVisible;          }
QString DapPlatformNotifier::toastMessage() const { return m_currentToast.message;  }
QString DapPlatformNotifier::toastTitle()   const { return m_currentToast.title;    }
int     DapPlatformNotifier::toastType()    const { return m_currentToast.type;     }

// ═══════════════════════════════════════════════════════════════════
//  PRIVATE — Delivery
// ═══════════════════════════════════════════════════════════════════

void DapPlatformNotifier::deliver(const DapNotificationEntry& entry, int target) {
    emit notificationReceived(entry.id, entry.message, entry.type);

    if (target & History)
        addToHistory(entry);

    if (target & System)
        deliverToSystem(entry);

    if (target & InApp)
        showToast(entry);
}

void DapPlatformNotifier::showToast(const DapNotificationEntry& entry) {
    m_currentToast = entry;
    m_toastVisible = true;
    emit toastMessageChanged();
    emit toastTitleChanged();
    emit toastTypeChanged();
    emit toastVisibleChanged();
}

void DapPlatformNotifier::addToHistory(const DapNotificationEntry& entry) {
    if (!m_historyModel)
        return;
    m_historyModel->addEntry(entry);
    saveHistory();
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

    if (!file.exists() || !file.open(QIODevice::ReadOnly))
        return;

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << LOG_TAG << "JSON parse error:" << parseError.errorString();
        return;
    }

    QJsonArray arr = doc.object().value("notifications").toArray();
    QVector<DapNotificationEntry> entries;
    entries.reserve(arr.size());

    for (const QJsonValue& val : arr)
        entries.append(DapNotificationEntry::fromJson(val.toObject()));

    m_historyModel->setEntries(entries);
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

    // Trim oldest entries if file exceeds size limit
    while (jsonData.size() > MAX_FILE_SIZE_BYTES && arr.size() > 1) {
        arr.removeLast();
        root["notifications"] = arr;
        jsonData = QJsonDocument(root).toJson(QJsonDocument::Compact);
    }

    QFile file(notificationsFilePath());
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        file.write(jsonData);
}

void DapPlatformNotifier::ensureGuiThread(std::function<void()> fn) {
    if (QThread::currentThread() == qApp->thread())
        fn();
    else
        QMetaObject::invokeMethod(this, std::move(fn), Qt::QueuedConnection);
}

} // namespace Dap
