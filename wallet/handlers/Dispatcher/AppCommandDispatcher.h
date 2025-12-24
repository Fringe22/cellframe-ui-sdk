/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef APP_COMMAND_DISPATCHER_H
#define APP_COMMAND_DISPATCHER_H

#include "Core/ICommandDescriptor.h"
#include "Core/IExecutionSession.h"
#include "Core/ISessionQuota.h"
#include "Core/CommandRegistry.h"
#include "Core/INodeConfigProvider.h"
#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QJsonObject>
#include <QDateTime>
#include <functional>
#include <memory>

namespace CommandExecution {

// Forward declaration
enum class QuotaDecision;

/**
 * @brief Request context for command execution
 */
struct CommandRequest {
    QString requestId;
    QString commandName;
    QVariantMap params;
    IExecutionSession* session = nullptr;
    
    std::function<void(const QVariant&)> onSuccess;
    std::function<void(int, const QString&)> onError;
    
    QDateTime createdAt;
    
    CommandRequest() : createdAt(QDateTime::currentDateTime()) {}
};

/**
 * @brief Central command dispatcher - routes commands based on metadata
 * 
 * Single entry point for ALL command execution in the wallet.
 * 
 * This is a lightweight coordinator that:
 * 1. Looks up command metadata in CommandRegistry
 * 2. Checks session permissions and quotas
 * 3. Determines if approval is needed
 * 4. Calls registered handlers for actual execution
 * 
 * Execution handlers are registered by higher-level modules:
 * - TransactionModule registers handler for Write commands
 * - DapTaskRunner handles direct execution
 * 
 * This design avoids circular dependencies by using callbacks
 * instead of direct module dependencies.
 */
class AppCommandDispatcher : public QObject {
    Q_OBJECT
    
public:
    /**
     * @brief Handler for command execution
     * 
     * The handler is responsible for:
     * - Creating appropriate processor/runner
     * - Routing based on quotaDecision:
     *   - Denied: return error (should not reach handler normally)
     *   - ApprovalRequired: show approval UI
     *   - AutoApproved: execute directly
     * - Calling DapTaskRunner for actual execution
     * - Calling callbacks with result
     */
    using CommandHandler = std::function<void(const CommandRequest& request, 
                                               const ICommandDescriptor* descriptor,
                                               QuotaDecision quotaDecision)>;
    
    static AppCommandDispatcher* instance();
    
    /**
     * @brief Get default UI session
     */
    UISession* uiSession() const { return m_uiSession.get(); }
    
    /**
     * @brief Set node config provider for node configuration access
     * Must be called before using dispatcher for commands
     */
    void setNodeConfigProvider(INodeConfigProvider* provider) { m_nodeConfigProvider = provider; }
    
    // ==================== Handler Registration ====================
    
    /**
     * @brief Register handler for write commands (transactions)
     * 
     * This handler should use DapTransactionProcessor and DapOperationUIManager.
     * Called by TransactionModule during initialization.
     */
    void setWriteCommandHandler(CommandHandler handler);
    
    /**
     * @brief Register handler for read commands
     * 
     * This handler should use DapTaskRunner directly.
     * Called by Factory module during initialization.
     */
    void setReadCommandHandler(CommandHandler handler);
    
    // ==================== Dispatch ====================
    
    /**
     * @brief Main dispatch method
     * 
     * Routes command through permission check → approval check → handler
     */
    void dispatch(const CommandRequest& request);
    
    /**
     * @brief Simple dispatch with UI session
     */
    void execute(const QString& commandName,
                 const QVariantMap& params,
                 std::function<void(const QVariant&)> onResult);
    
    /**
     * @brief Dispatch with explicit session
     */
    void executeWithSession(const QString& commandName,
                            const QVariantMap& params,
                            IExecutionSession* session,
                            std::function<void(const QVariant&)> onResult,
                            std::function<void(int, const QString&)> onError = nullptr);
    
signals:
    /**
     * @brief Command completed
     */
    void commandCompleted(const QString& requestId, bool success);
    
private:
    explicit AppCommandDispatcher(QObject* parent = nullptr);
    
    // Pipeline
    void processRequest(CommandRequest request);
    bool checkPermissions(const CommandRequest& request, const ICommandDescriptor* descriptor);
    void handleError(const CommandRequest& request, int code, const QString& message);
    
    QString generateRequestId();
    
private:
    static AppCommandDispatcher* s_instance;
    
    std::unique_ptr<UISession> m_uiSession;
    INodeConfigProvider* m_nodeConfigProvider = nullptr;
    
    CommandHandler m_writeHandler;
    CommandHandler m_readHandler;
    
    int m_requestCounter = 0;
};

} // namespace CommandExecution

#endif // APP_COMMAND_DISPATCHER_H
