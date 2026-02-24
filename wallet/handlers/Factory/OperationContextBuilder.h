/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef OPERATION_CONTEXT_BUILDER_H
#define OPERATION_CONTEXT_BUILDER_H

#include <string>
#include <chrono>
#include <cassert>
#include "DapAbstractCommand.h"
#include "Core/SessionRegistry.h"
#include "Core/IExecutionSession.h"

namespace CommandExecution {

/**
 * @brief Builder for creating OperationContext with required fields
 *
 * Usage:
 *   auto ctx = OperationContextBuilder::create("DapGetWalletInfoCommand")
 *       .withSession(session)
 *       .withParams(params)
 *       .build();
 *
 * Automatically fills:
 * - createdAt with current timestamp
 * - sessionId from session
 */
class OperationContextBuilder
{
public:
    static OperationContextBuilder create(const std::string& commandName)
    {
        return OperationContextBuilder(commandName);
    }

    OperationContextBuilder& withSession(IExecutionSession* session)
    {
        m_session = session;
        if(session)
        {
            m_context.sessionId = session->sessionId().toStdString();
        }
        return *this;
    }

    OperationContextBuilder& withUISession()
    {
        return withSession(SessionRegistry::instance()->uiSession());
    }

    OperationContextBuilder& withSystemSession()
    {
        return withSession(SessionRegistry::instance()->systemSession());
    }

    OperationContextBuilder& withParams(const Dap::ParamMap& params)
    {
        m_context.bootstrapParams = params;
        m_context.effectiveParams = params;
        return *this;
    }

    OperationContextBuilder& withNodeUrl(const std::string& nodeUrl)
    {
        m_context.nodeUrl = nodeUrl;
        return *this;
    }

    OperationContextBuilder& withNodeMode(const std::string& nodeMode)
    {
        m_context.nodeMode = nodeMode;
        return *this;
    }

    OperationContextBuilder& withDataPath(const std::string& dataPath)
    {
        m_context.dataPath = dataPath;
        return *this;
    }

    OperationContextBuilder& withWallet(const std::string& walletPath, const std::string& walletAddress)
    {
        m_context.walletPath = walletPath;
        m_context.walletAddress = walletAddress;
        return *this;
    }

    OperationContextBuilder& withNeedsSign(bool needsSign)
    {
        m_context.needsSign = needsSign;
        return *this;
    }

    /**
     * @brief Build the context
     * @return Pair of (context, session) for use with DapTaskRunner::run
     */
    std::pair<OperationContext, IExecutionSession*> build()
    {
        assert(m_session != nullptr && "Session is required. Use withSession() or withUISession()");
        return {m_context, m_session};
    }

    OperationContext buildContext() const
    {
        return m_context;
    }

    IExecutionSession* session() const
    {
        return m_session;
    }

private:
    explicit OperationContextBuilder(const std::string& commandName)
    {
        m_context.commandName = commandName;
        m_context.createdAt = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        m_session = nullptr;
    }

    OperationContext m_context;
    IExecutionSession* m_session;
};

} // namespace CommandExecution

#endif // OPERATION_CONTEXT_BUILDER_H
