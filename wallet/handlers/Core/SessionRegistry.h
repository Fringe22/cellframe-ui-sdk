/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef SESSION_REGISTRY_H
#define SESSION_REGISTRY_H

#include <map>
#include <mutex>
#include <memory>
#include <functional>
#include <vector>
#include <string>

namespace CommandExecution {

class IExecutionSession;
class UISession;
class SystemSession;

/**
 * @brief Central registry for all execution sessions
 *
 * Thread-safe for concurrent access.
 */
class SessionRegistry
{
public:
    static SessionRegistry* instance();

    // ==================== Session Lookup ====================

    IExecutionSession* findSession(const std::string& sessionId);
    bool isSessionActive(const std::string& sessionId);
    std::vector<std::string> registeredSessionIds() const;

    // ==================== UI Session ====================

    UISession* uiSession();
    static const std::string UI_SESSION_ID;

    // ==================== System Session ====================

    SystemSession* systemSession();
    static const std::string SYSTEM_SESSION_ID;

    // ==================== Session Registration ====================

    void registerSession(IExecutionSession* session);
    void unregisterSession(const std::string& sessionId);
    void unregisterAllSessions();

    // Callbacks (replaces Qt signals)
    using SessionCb = std::function<void(const std::string& sessionId)>;
    void setOnSessionRegistered(SessionCb cb) { m_onRegistered = std::move(cb); }
    void setOnSessionUnregistered(SessionCb cb) { m_onUnregistered = std::move(cb); }

private:
    SessionRegistry();
    ~SessionRegistry();

    SessionRegistry(const SessionRegistry&) = delete;
    SessionRegistry& operator=(const SessionRegistry&) = delete;

    static SessionRegistry* s_instance;

    mutable std::mutex m_mutex;
    std::map<std::string, IExecutionSession*> m_sessions;
    std::unique_ptr<UISession> m_uiSession;
    std::unique_ptr<SystemSession> m_systemSession;

    SessionCb m_onRegistered;
    SessionCb m_onUnregistered;
};

} // namespace CommandExecution

#endif // SESSION_REGISTRY_H
