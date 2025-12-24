/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "SessionPersistence.h"
#include "IExecutionSession.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QStandardPaths>
#include <QMutex>
#include <QMutexLocker>
#include <QDebug>

#define LOG_TAG "[SessionPersistence]"

namespace CommandExecution {

const QString SessionPersistence::SESSIONS_FILE_NAME = "DapSessions.bin";

static SessionPersistence* s_instance = nullptr;
static QMutex s_mutex;

SessionPersistence* SessionPersistence::instance() {
    QMutexLocker locker(&s_mutex);
    if (!s_instance) {
        s_instance = new SessionPersistence();
    }
    return s_instance;
}

SessionPersistence::SessionPersistence(QObject* parent)
    : QObject(parent)
{
    // Default storage directory
    m_storageDirectory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    
    qDebug() << LOG_TAG << "Initialized with storage directory:" << m_storageDirectory;
}

void SessionPersistence::setStorageDirectory(const QString& path) {
    QMutexLocker locker(&s_mutex);
    m_storageDirectory = path;
    qDebug() << LOG_TAG << "Storage directory set to:" << path;
}

QString SessionPersistence::storageDirectory() const {
    return m_storageDirectory;
}

void SessionPersistence::setSessionFactory(SessionFactory factory) {
    QMutexLocker locker(&s_mutex);
    m_sessionFactory = std::move(factory);
    qDebug() << LOG_TAG << "Session factory configured";
}

QString SessionPersistence::filePath() const {
    return QDir(m_storageDirectory).filePath(SESSIONS_FILE_NAME);
}

QJsonArray SessionPersistence::loadJsonArray() const {
    QString path = filePath();
    QFile file(path);
    
    if (!file.exists()) {
        return QJsonArray();
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << LOG_TAG << "Failed to open file for reading:" << path;
        return QJsonArray();
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        qWarning() << LOG_TAG << "JSON parse error:" << error.errorString();
        return QJsonArray();
    }
    
    if (!doc.isArray()) {
        qWarning() << LOG_TAG << "Expected JSON array in sessions file";
        return QJsonArray();
    }
    
    return doc.array();
}

void SessionPersistence::saveJsonArray(const QJsonArray& array) {
    QString path = filePath();
    
    // Ensure directory exists
    QDir dir(m_storageDirectory);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qWarning() << LOG_TAG << "Failed to create storage directory:" << m_storageDirectory;
            return;
        }
    }
    
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << LOG_TAG << "Failed to open file for writing:" << path;
        return;
    }
    
    QJsonDocument doc(array);
    file.write(doc.toJson(QJsonDocument::Compact));
    file.close();
    
    qDebug() << LOG_TAG << "Saved" << array.size() << "sessions to:" << path;
}

int SessionPersistence::findSessionIndex(const QJsonArray& array, const QString& sessionId) const {
    for (int i = 0; i < array.size(); ++i) {
        QJsonObject obj = array[i].toObject();
        if (obj["sessionId"].toString() == sessionId) {
            return i;
        }
    }
    return -1;
}

void SessionPersistence::saveSession(const IExecutionSession* session) {
    if (!session) {
        qWarning() << LOG_TAG << "Cannot save null session";
        return;
    }
    
    if (!session->supportsPersistence()) {
        qDebug() << LOG_TAG << "Session does not support persistence:" << session->sessionId();
        return;
    }
    
    QMutexLocker locker(&s_mutex);
    
    QJsonArray sessions = loadJsonArray();
    QJsonObject sessionJson = session->toJson();
    QString sessionId = session->sessionId();
    
    int index = findSessionIndex(sessions, sessionId);
    if (index >= 0) {
        // Update existing
        sessions[index] = sessionJson;
        qDebug() << LOG_TAG << "Updated session:" << sessionId;
    } else {
        // Add new
        sessions.append(sessionJson);
        qDebug() << LOG_TAG << "Added new session:" << sessionId;
    }
    
    saveJsonArray(sessions);
    
    emit sessionSaved(sessionId);
}

void SessionPersistence::removeSession(const QString& sessionId) {
    if (sessionId.isEmpty()) {
        return;
    }
    
    QMutexLocker locker(&s_mutex);
    
    QJsonArray sessions = loadJsonArray();
    int index = findSessionIndex(sessions, sessionId);
    
    if (index < 0) {
        qDebug() << LOG_TAG << "Session not found for removal:" << sessionId;
        return;
    }
    
    sessions.removeAt(index);
    saveJsonArray(sessions);
    
    qDebug() << LOG_TAG << "Removed session:" << sessionId;
    emit sessionRemoved(sessionId);
}

bool SessionPersistence::hasSession(const QString& sessionId) const {
    if (sessionId.isEmpty()) {
        return false;
    }
    
    QMutexLocker locker(&s_mutex);
    QJsonArray sessions = loadJsonArray();
    return findSessionIndex(sessions, sessionId) >= 0;
}

QList<std::shared_ptr<ExecutionSessionBase>> SessionPersistence::loadSessions() {
    QMutexLocker locker(&s_mutex);
    
    QList<std::shared_ptr<ExecutionSessionBase>> result;
    
    if (!m_sessionFactory) {
        qWarning() << LOG_TAG << "Session factory not set, cannot load sessions";
        return result;
    }
    
    QJsonArray sessions = loadJsonArray();
    qDebug() << LOG_TAG << "Loading" << sessions.size() << "sessions from disk";
    
    for (const QJsonValue& value : sessions) {
        if (!value.isObject()) {
            qWarning() << LOG_TAG << "Invalid session entry (not object)";
            continue;
        }
        
        QJsonObject json = value.toObject();
        QString sessionId = json["sessionId"].toString();
        
        if (sessionId.isEmpty()) {
            qWarning() << LOG_TAG << "Session missing sessionId, skipping";
            continue;
        }
        
        // Create session using factory
        auto session = m_sessionFactory(json);
        if (!session) {
            qWarning() << LOG_TAG << "Factory failed to create session:" << sessionId;
            continue;
        }
        
        // Restore state including quotas
        if (!session->restoreFromJson(json)) {
            qWarning() << LOG_TAG << "Failed to restore session state:" << sessionId;
            continue;
        }
        
        qDebug() << LOG_TAG << "Restored session:" << sessionId 
                 << "quotas:" << session->quotas().size();
        result.append(session);
    }
    
    qDebug() << LOG_TAG << "Successfully loaded" << result.size() << "sessions";
    emit sessionsLoaded(result.size());
    
    return result;
}

QJsonObject SessionPersistence::getSessionJson(const QString& sessionId) const {
    if (sessionId.isEmpty()) {
        return QJsonObject();
    }
    
    QMutexLocker locker(&s_mutex);
    QJsonArray sessions = loadJsonArray();
    int index = findSessionIndex(sessions, sessionId);
    
    if (index < 0) {
        return QJsonObject();
    }
    
    return sessions[index].toObject();
}

void SessionPersistence::clearAllSessions() {
    QMutexLocker locker(&s_mutex);
    
    QString path = filePath();
    QFile file(path);
    
    if (file.exists()) {
        if (file.remove()) {
            qDebug() << LOG_TAG << "Cleared all sessions";
        } else {
            qWarning() << LOG_TAG << "Failed to remove sessions file";
        }
    }
}

int SessionPersistence::sessionCount() const {
    QMutexLocker locker(&s_mutex);
    return loadJsonArray().size();
}

} // namespace CommandExecution

