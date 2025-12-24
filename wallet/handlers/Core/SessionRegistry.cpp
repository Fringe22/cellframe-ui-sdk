/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "SessionRegistry.h"
#include "IExecutionSession.h"
#include "SessionPersistence.h"
#include <QMutexLocker>
#include <QDebug>
#include <QJsonObject>

#define LOG_TAG "[SessionRegistry]"

namespace CommandExecution {

SessionRegistry* SessionRegistry::s_instance = nullptr;
const QString SessionRegistry::UI_SESSION_ID = "ui-session";
const QString SessionRegistry::SYSTEM_SESSION_ID = "system-session";

SessionRegistry::SessionRegistry(QObject* parent)
    : QObject(parent)
{
    qInfo() << LOG_TAG << "Initializing session registry";
    
    // Create UI session - always available
    m_uiSession = std::make_unique<UISession>(this);
    m_sessions[UI_SESSION_ID] = m_uiSession.get();
    qInfo() << LOG_TAG << "UI session registered:" << UI_SESSION_ID;
    
    // Create System session - for internal operations
    m_systemSession = std::make_unique<SystemSession>(this);
    m_sessions[SYSTEM_SESSION_ID] = m_systemSession.get();
    qInfo() << LOG_TAG << "System session registered:" << SYSTEM_SESSION_ID;
}

SessionRegistry::~SessionRegistry() {
    QMutexLocker locker(&m_mutex);
    m_sessions.clear();
    m_uiSession.reset();
    m_systemSession.reset();
}

SessionRegistry* SessionRegistry::instance() {
    if (!s_instance) {
        s_instance = new SessionRegistry();
    }
    return s_instance;
}

IExecutionSession* SessionRegistry::findSession(const QString& sessionId) {
    QMutexLocker locker(&m_mutex);
    
    auto it = m_sessions.find(sessionId);
    if (it == m_sessions.end()) {
        qDebug() << LOG_TAG << "Session not found:" << sessionId;
        return nullptr;
    }
    
    IExecutionSession* session = it.value();
    
    // Check if session is still active
    if (session && session->state() != SessionState::Active) {
        qDebug() << LOG_TAG << "Session found but not active:" << sessionId;
        return nullptr;
    }
    
    return session;
}

bool SessionRegistry::isSessionActive(const QString& sessionId) {
    QMutexLocker locker(&m_mutex);
    
    auto it = m_sessions.find(sessionId);
    if (it == m_sessions.end()) {
        return false;
    }
    
    IExecutionSession* session = it.value();
    return session && session->state() == SessionState::Active;
}

QStringList SessionRegistry::registeredSessionIds() const {
    QMutexLocker locker(&m_mutex);
    return m_sessions.keys();
}

UISession* SessionRegistry::uiSession() {
    return m_uiSession.get();
}

SystemSession* SessionRegistry::systemSession() {
    return m_systemSession.get();
}

void SessionRegistry::registerSession(IExecutionSession* session) {
    if (!session) {
        qWarning() << LOG_TAG << "Attempted to register null session";
        return;
    }
    
    QString sessionId = session->sessionId();
    
    {
        QMutexLocker locker(&m_mutex);
        
        if (m_sessions.contains(sessionId)) {
            qWarning() << LOG_TAG << "Session already registered:" << sessionId;
            return;
        }
        
        m_sessions[sessionId] = session;
    }
    
    qInfo() << LOG_TAG << "Session registered:" << sessionId 
            << "source:" << static_cast<int>(session->source())
            << "displayName:" << session->displayName();
    
    // Auto-persist if enabled
    if (m_autoPersistenceEnabled && session->supportsPersistence()) {
        SessionPersistence::instance()->saveSession(session);
    }
    
    emit sessionRegistered(sessionId);
}

void SessionRegistry::unregisterSession(const QString& sessionId) {
    // Don't allow unregistering UI or System sessions
    if (sessionId == UI_SESSION_ID) {
        qWarning() << LOG_TAG << "Cannot unregister UI session";
        return;
    }
    if (sessionId == SYSTEM_SESSION_ID) {
        qWarning() << LOG_TAG << "Cannot unregister System session";
        return;
    }
    
    {
        QMutexLocker locker(&m_mutex);
        
        if (!m_sessions.contains(sessionId)) {
            qDebug() << LOG_TAG << "Session not found for unregister:" << sessionId;
            return;
        }
        
        m_sessions.remove(sessionId);
        
        // Remove from owned sessions if present
        for (int i = m_ownedSessions.size() - 1; i >= 0; --i) {
            if (m_ownedSessions[i] && m_ownedSessions[i]->sessionId() == sessionId) {
                m_ownedSessions.removeAt(i);
                break;
            }
        }
    }
    
    // Remove from persistence if enabled
    if (m_autoPersistenceEnabled) {
        SessionPersistence::instance()->removeSession(sessionId);
    }
    
    qInfo() << LOG_TAG << "Session unregistered:" << sessionId;
    
    emit sessionUnregistered(sessionId);
}

void SessionRegistry::unregisterAllSessions() {
    QStringList toRemove;
    
    {
        QMutexLocker locker(&m_mutex);
        
        for (auto it = m_sessions.begin(); it != m_sessions.end(); ++it) {
            // Skip built-in sessions
            if (it.key() != UI_SESSION_ID && it.key() != SYSTEM_SESSION_ID) {
                toRemove.append(it.key());
            }
        }
    }
    
    for (const QString& sessionId : toRemove) {
        unregisterSession(sessionId);
    }
    
    qInfo() << LOG_TAG << "Unregistered" << toRemove.size() << "sessions";
}

// ==================== Persistence ====================

void SessionRegistry::setAutoPersistenceEnabled(bool enabled) {
    m_autoPersistenceEnabled = enabled;
    qInfo() << LOG_TAG << "Auto persistence" << (enabled ? "enabled" : "disabled");
}

void SessionRegistry::setSessionFactory(SessionFactory factory) {
    QMutexLocker locker(&m_mutex);
    m_sessionFactory = std::move(factory);
    
    // Also configure SessionPersistence with the same factory
    SessionPersistence::instance()->setSessionFactory(m_sessionFactory);
    
    qInfo() << LOG_TAG << "Session factory configured";
}

int SessionRegistry::loadPersistedSessions() {
    if (!m_sessionFactory) {
        qWarning() << LOG_TAG << "Cannot load sessions: factory not set";
        return 0;
    }
    
    qInfo() << LOG_TAG << "Loading persisted sessions...";
    
    auto sessions = SessionPersistence::instance()->loadSessions();
    
    for (auto& session : sessions) {
        if (!session) {
            continue;
        }
        
        QString sessionId = session->sessionId();
        
        // Skip if already registered
        if (isSessionActive(sessionId)) {
            qDebug() << LOG_TAG << "Session already active, skipping:" << sessionId;
            continue;
        }
        
        {
            QMutexLocker locker(&m_mutex);
            
            // Store owned reference
            m_ownedSessions.append(session);
            
            // Register in lookup map
            m_sessions[sessionId] = session.get();
        }
        
        qInfo() << LOG_TAG << "Restored session:" << sessionId 
                << "quotas:" << session->quotas().size();
        
        emit sessionRegistered(sessionId);
    }
    
    qInfo() << LOG_TAG << "Loaded" << sessions.size() << "persisted sessions";
    return sessions.size();
}

void SessionRegistry::persistSession(const QString& sessionId) {
    IExecutionSession* session = findSession(sessionId);
    if (!session) {
        qWarning() << LOG_TAG << "Cannot persist: session not found:" << sessionId;
        return;
    }
    
    if (!session->supportsPersistence()) {
        qDebug() << LOG_TAG << "Session does not support persistence:" << sessionId;
        return;
    }
    
    SessionPersistence::instance()->saveSession(session);
    qDebug() << LOG_TAG << "Session persisted:" << sessionId;
}

} // namespace CommandExecution

