/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef OPERATION_CONTEXT_BUILDER_H
#define OPERATION_CONTEXT_BUILDER_H

#include "DapAbstractCommand.h"
#include "Core/SessionRegistry.h"
#include "Core/IExecutionSession.h"
#include <QDateTime>

namespace CommandExecution {

/**
 * @brief Builder for creating OperationContext with required fields
 * 
 * Usage:
 *   auto ctx = OperationContextBuilder::create("DapGetWalletInfoCommand")
 *       .withSession(session)               // or .withUISession()
 *       .withParams(params)
 *       .build();
 * 
 * Note: nodeUrl and nodeMode are filled automatically by DapTaskRunner::start()
 * if not set explicitly via withNodeUrl()/withNodeMode().
 * 
 * Automatically fills:
 * - createdAt with current timestamp
 * - sessionId from session
 */
class OperationContextBuilder {
public:
    /**
     * @brief Create builder with command name
     */
    static OperationContextBuilder create(const QString& commandName) {
        return OperationContextBuilder(commandName);
    }
    
    /**
     * @brief Set session (REQUIRED)
     */
    OperationContextBuilder& withSession(IExecutionSession* session) {
        m_session = session;
        if(session) {
            m_context.sessionId = session->sessionId().toStdString();
        }
        return *this;
    }
    
    /**
     * @brief Use UI session (convenience method)
     * For commands initiated by direct user interaction
     */
    OperationContextBuilder& withUISession() {
        return withSession(SessionRegistry::instance()->uiSession());
    }
    
    /**
     * @brief Use System session (convenience method)
     * For commands initiated by timers, startup, background tasks
     */
    OperationContextBuilder& withSystemSession() {
        return withSession(SessionRegistry::instance()->systemSession());
    }
    
    /**
     * @brief Set bootstrap parameters (converts QVariantMap to Dap::ParamMap at boundary)
     */
    OperationContextBuilder& withParams(const QVariantMap& params) {
        Dap::ParamMap cppParams;
        for(auto it = params.constBegin(); it != params.constEnd(); ++it)
        {
            cppParams[it.key().toStdString()] = it.value().toString().toStdString();
        }
        m_context.bootstrapParams = cppParams;
        m_context.effectiveParams = cppParams;
        return *this;
    }
    
    /**
     * @brief Set node URL explicitly (optional - auto-filled by DapTaskRunner if empty)
     */
    OperationContextBuilder& withNodeUrl(const QString& nodeUrl) {
        m_context.nodeUrl = nodeUrl.toStdString();
        return *this;
    }
    
    /**
     * @brief Set node mode explicitly (optional - auto-filled by DapTaskRunner if empty)
     */
    OperationContextBuilder& withNodeMode(const QString& nodeMode) {
        m_context.nodeMode = nodeMode.toStdString();
        return *this;
    }
    
    /**
     * @brief Set data path (optional, has default)
     */
    OperationContextBuilder& withDataPath(const QString& dataPath) {
        m_context.dataPath = dataPath.toStdString();
        return *this;
    }
    
    /**
     * @brief Set wallet info
     */
    OperationContextBuilder& withWallet(const QString& walletPath, const QString& walletAddress) {
        m_context.walletPath = walletPath.toStdString();
        m_context.walletAddress = walletAddress.toStdString();
        return *this;
    }
    
    /**
     * @brief Set if command needs signing
     */
    OperationContextBuilder& withNeedsSign(bool needsSign) {
        m_context.needsSign = needsSign;
        return *this;
    }
    
    /**
     * @brief Build the context
     * @return Pair of (context, session) for use with DapTaskRunner::runWithContext
     */
    std::pair<OperationContext, IExecutionSession*> build() {
        Q_ASSERT_X(m_session != nullptr, 
                   "OperationContextBuilder::build", 
                   "Session is required. Use withSession() or withUISession()");
        
        return {m_context, m_session};
    }
    
    /**
     * @brief Get just the context (when session is managed separately)
     */
    OperationContext buildContext() const {
        return m_context;
    }
    
    /**
     * @brief Get the session
     */
    IExecutionSession* session() const {
        return m_session;
    }

private:
    explicit OperationContextBuilder(const QString& commandName) {
        m_context.commandName = commandName.toStdString();
        m_context.createdAt = QDateTime::currentMSecsSinceEpoch();
        m_session = nullptr;
    }
    
    OperationContext m_context;
    IExecutionSession* m_session;
};

} // namespace CommandExecution

#endif // OPERATION_CONTEXT_BUILDER_H
