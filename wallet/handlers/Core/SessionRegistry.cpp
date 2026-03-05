/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "SessionRegistry.h"
#include "IExecutionSession.h"
#include <DapLogCpp/DapLog.h>
#include <cassert>

#define LOG_TAG "[SessionRegistry]"

namespace CommandExecution {

SessionRegistry* SessionRegistry::s_instance = nullptr;
const std::string SessionRegistry::UI_SESSION_ID = "ui-session";
const std::string SessionRegistry::SYSTEM_SESSION_ID = "system-session";

SessionRegistry::SessionRegistry()
{
    dapInfo() << LOG_TAG << "Initializing session registry";

    m_uiSession = std::make_unique<UISession>();
    m_sessions[UI_SESSION_ID] = m_uiSession.get();
    dapInfo() << LOG_TAG << "UI session registered:" << UI_SESSION_ID;

    m_systemSession = std::make_unique<SystemSession>();
    m_sessions[SYSTEM_SESSION_ID] = m_systemSession.get();
    dapInfo() << LOG_TAG << "System session registered:" << SYSTEM_SESSION_ID;
}

SessionRegistry::~SessionRegistry()
{
    std::lock_guard<std::mutex> lk(m_mutex);
    m_sessions.clear();
    m_uiSession.reset();
    m_systemSession.reset();
}

SessionRegistry* SessionRegistry::instance()
{
    if(!s_instance)
    {
        s_instance = new SessionRegistry();
    }
    return s_instance;
}

IExecutionSession* SessionRegistry::findSession(const std::string& sessionId)
{
    std::lock_guard<std::mutex> lk(m_mutex);

    auto it = m_sessions.find(sessionId);
    if(it == m_sessions.end())
    {
        dapDebug() << LOG_TAG << "Session not found:" << sessionId;
        return nullptr;
    }

    IExecutionSession* session = it->second;
    if(session && session->state() != SessionState::Active)
    {
        dapDebug() << LOG_TAG << "Session found but not active:" << sessionId;
        return nullptr;
    }

    return session;
}

bool SessionRegistry::isSessionActive(const std::string& sessionId)
{
    std::lock_guard<std::mutex> lk(m_mutex);

    auto it = m_sessions.find(sessionId);
    if(it == m_sessions.end())
        return false;

    IExecutionSession* session = it->second;
    return session && session->state() == SessionState::Active;
}

std::vector<std::string> SessionRegistry::registeredSessionIds() const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    std::vector<std::string> ids;
    ids.reserve(m_sessions.size());
    for(const auto& pair : m_sessions)
    {
        ids.push_back(pair.first);
    }
    return ids;
}

UISession* SessionRegistry::uiSession()
{
    return m_uiSession.get();
}

SystemSession* SessionRegistry::systemSession()
{
    return m_systemSession.get();
}

void SessionRegistry::registerSession(IExecutionSession* session)
{
    assert(session != nullptr);

    std::string sessionId = session->sessionId();

    {
        std::lock_guard<std::mutex> lk(m_mutex);

        if(m_sessions.find(sessionId) != m_sessions.end())
        {
            dapWarning() << LOG_TAG << "Session already registered:" << sessionId;
            return;
        }

        m_sessions[sessionId] = session;
    }

    dapInfo() << LOG_TAG << "Session registered:" << sessionId
              << "source:" << static_cast<int>(session->source())
              << "displayName:" << session->displayName();

    if(m_onRegistered)
        m_onRegistered(sessionId);
}

void SessionRegistry::unregisterSession(const std::string& sessionId)
{
    if(sessionId == UI_SESSION_ID)
    {
        dapWarning() << LOG_TAG << "Cannot unregister UI session";
        return;
    }
    if(sessionId == SYSTEM_SESSION_ID)
    {
        dapWarning() << LOG_TAG << "Cannot unregister System session";
        return;
    }

    {
        std::lock_guard<std::mutex> lk(m_mutex);

        auto it = m_sessions.find(sessionId);
        if(it == m_sessions.end())
        {
            dapDebug() << LOG_TAG << "Session not found for unregister:" << sessionId;
            return;
        }

        m_sessions.erase(it);
    }

    dapInfo() << LOG_TAG << "Session unregistered:" << sessionId;

    if(m_onUnregistered)
        m_onUnregistered(sessionId);
}

void SessionRegistry::unregisterAllSessions()
{
    std::vector<std::string> toRemove;

    {
        std::lock_guard<std::mutex> lk(m_mutex);

        for(const auto& pair : m_sessions)
        {
            if(pair.first != UI_SESSION_ID && pair.first != SYSTEM_SESSION_ID)
            {
                toRemove.push_back(pair.first);
            }
        }
    }

    for(const auto& sessionId : toRemove)
    {
        unregisterSession(sessionId);
    }

    dapInfo() << LOG_TAG << "Unregistered" << toRemove.size() << "sessions";
}

} // namespace CommandExecution
