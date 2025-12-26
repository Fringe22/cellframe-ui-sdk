/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef SESSION_REGISTRY_H
#define SESSION_REGISTRY_H

#include <QObject>
#include <QMap>
#include <QMutex>
#include <memory>
#include <functional>

namespace CommandExecution {

class IExecutionSession;
class UISession;
class SystemSession;

/**
 * @brief Central registry for all execution sessions
 * 
 * SessionRegistry provides:
 * - Centralized session lookup by sessionId
 * - Session lifecycle management (register/unregister)
 * - UI session singleton access
 * - Session state tracking for queue restoration
 * 
 * Usage:
 * - UISession is auto-registered on creation
 * - Web3 sessions register via registerSession() when established
 * - Sessions unregister when closed/expired
 * - Queue controller uses findSession() to restore operations
 * 
 * Thread-safe for concurrent access.
 */
class SessionRegistry : public QObject {
    Q_OBJECT
    
public:
    static SessionRegistry* instance();
    
    // ==================== Session Lookup ====================
    
    /**
     * @brief Find session by ID
     * @param sessionId Session identifier
     * @return Session pointer or nullptr if not found/inactive
     */
    IExecutionSession* findSession(const QString& sessionId);
    
    /**
     * @brief Check if session exists and is active
     */
    bool isSessionActive(const QString& sessionId);
    
    /**
     * @brief Get all registered session IDs
     */
    QStringList registeredSessionIds() const;
    
    // ==================== UI Session ====================
    
    /**
     * @brief Get UI session singleton
     * 
     * UI session is always available and never expires.
     * Used for direct user interactions via wallet UI.
     */
    UISession* uiSession();
    
    /**
     * @brief UI session ID constant
     */
    static const QString UI_SESSION_ID;
    
    // ==================== System Session ====================
    
    /**
     * @brief Get System session singleton
     * 
     * System session is always available and never expires.
     * Used for internal wallet operations:
     * - Timer-based polling (history, network status)
     * - Startup initialization commands
     * - Background maintenance tasks
     */
    SystemSession* systemSession();
    
    /**
     * @brief System session ID constant
     */
    static const QString SYSTEM_SESSION_ID;
    
    // ==================== Session Registration ====================
    
    /**
     * @brief Register a session
     * 
     * Called when session is established (e.g., Web3 connection approved).
     * Session will be findable by sessionId until unregistered.
     * 
     * @param session Session to register (takes weak reference)
     */
    void registerSession(IExecutionSession* session);
    
    /**
     * @brief Unregister a session
     * 
     * Called when session is closed/disconnected/expired.
     * Pending operations for this session should be cancelled.
     * 
     * @param sessionId Session ID to unregister
     */
    void unregisterSession(const QString& sessionId);
    
    /**
     * @brief Unregister all sessions (except UI)
     * 
     * Called on shutdown or reset.
     */
    void unregisterAllSessions();
    
signals:
    /**
     * @brief Emitted when a session is registered
     */
    void sessionRegistered(const QString& sessionId);
    
    /**
     * @brief Emitted when a session is unregistered
     * 
     * Queue controller should cancel pending operations for this session.
     */
    void sessionUnregistered(const QString& sessionId);
    
private:
    explicit SessionRegistry(QObject* parent = nullptr);
    ~SessionRegistry() override;
    
    static SessionRegistry* s_instance;
    
    mutable QMutex m_mutex;
    QMap<QString, IExecutionSession*> m_sessions;
    std::unique_ptr<UISession> m_uiSession;
    std::unique_ptr<SystemSession> m_systemSession;
};

} // namespace CommandExecution

#endif // SESSION_REGISTRY_H

