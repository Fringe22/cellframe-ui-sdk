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
#include "Core/SessionRegistry.h"
#include "Core/INodeConfigProvider.h"
#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QJsonObject>
#include <QDateTime>
#include <functional>
#include <memory>

namespace CommandExecution {

// Forward declarations
enum class QuotaDecision;
class AppCommandDispatcher;

/**
 * @brief Request context for command execution
 * 
 * Use factory methods to create requests with proper session:
 * - forUI() - for user-initiated commands from QML/UI
 * - forSystem() - for background/timer commands
 * - forSession() - for commands with explicit session (Web3, etc.)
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
    CommandRequest(const QString& name, const QVariantMap& p, IExecutionSession* s,
                   std::function<void(const QVariant&)> success,
                   std::function<void(int, const QString&)> error)
        : commandName(name), params(p), session(s)
        , onSuccess(success), onError(error)
        , createdAt(QDateTime::currentDateTime()) {}
    
    // ==================== Factory Methods ====================
    
    /**
     * @brief Create request for UI-initiated command
     * 
     * Uses UISession - for commands triggered by user interaction.
     * Has auto-approve for most operations.
     */
    static CommandRequest forUI(const QString& commandName,
                                const QVariantMap& params,
                                std::function<void(const QVariant&)> onSuccess,
                                std::function<void(int, const QString&)> onError = nullptr);
    
    /**
     * @brief Create request for system/background command
     * 
     * Uses SystemSession - for timers, startup, polling.
     * Has auto-approve for read operations.
     */
    static CommandRequest forSystem(const QString& commandName,
                                    const QVariantMap& params,
                                    std::function<void(const QVariant&)> onSuccess,
                                    std::function<void(int, const QString&)> onError = nullptr);
    
    /**
     * @brief Create request with explicit session
     * 
     * Use when you have a specific session (Web3ExecutionSession, etc.)
     * Session MUST NOT be nullptr!
     */
    static CommandRequest forSession(const QString& commandName,
                                     const QVariantMap& params,
                                     IExecutionSession* session,
                                     std::function<void(const QVariant&)> onSuccess,
                                     std::function<void(int, const QString&)> onError = nullptr);
};

/**
 * @brief Central command dispatcher - routes commands based on metadata
 * 
 * SINGLE entry point for ALL command execution in the wallet.
 * 
 * Usage:
 *   // UI command:
 *   AppCommandDispatcher::instance()->dispatch(
 *       CommandRequest::forUI("DapTxCreate", params, callback));
 * 
 *   // System command:
 *   AppCommandDispatcher::instance()->dispatch(
 *       CommandRequest::forSystem("DapGetListNetworksCommand", params, callback));
 * 
 *   // Web3 command (with Web3ExecutionSession):
 *   AppCommandDispatcher::instance()->dispatch(
 *       CommandRequest::forSession("DapTxCreate", params, web3Session, callback));
 * 
 * This is a lightweight coordinator that:
 * 1. Looks up command metadata in CommandRegistry
 * 2. Checks session permissions and quotas
 * 3. Determines if approval is needed
 * 4. Calls registered handlers for actual execution
 */
class AppCommandDispatcher : public QObject {
    Q_OBJECT
    
public:
    /**
     * @brief Handler for command execution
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

    /**
     * @brief Callback to check if network exists
     * @param networkName Network name to check
     * @return true if network exists
     */
    using NetworkExistsChecker = std::function<bool(const QString& networkName)>;

    /**
     * @brief Set network existence checker
     * Called from application layer where network manager is available.
     */
    void setNetworkExistsChecker(NetworkExistsChecker checker) { m_networkExistsChecker = std::move(checker); }

    /**
     * @brief Callback to check if wallet exists in the wallet manager
     * @param walletName Wallet name to check
     * @return true if wallet exists
     */
    using WalletExistsChecker = std::function<bool(const QString& walletName)>;

    /**
     * @brief Set wallet existence checker
     * Called from application layer where wallet manager is available.
     */
    void setWalletExistsChecker(WalletExistsChecker checker) { m_walletExistsChecker = std::move(checker); }
    
    /**
     * @brief Check if dispatcher is initialized (handlers registered)
     * 
     * Returns true if CommandRouter::initialize() was called.
     * Commands dispatched before initialization will return error.
     */
    bool isInitialized() const { return m_writeHandler != nullptr && m_readHandler != nullptr; }
    
    // ==================== Handler Registration ====================
    
    /**
     * @brief Register handler for write commands (transactions)
     */
    void setWriteCommandHandler(CommandHandler handler);
    
    /**
     * @brief Register handler for read commands
     */
    void setReadCommandHandler(CommandHandler handler);
    
    // ==================== Dispatch ====================
    
    /**
     * @brief Dispatch command for execution
     * 
     * This is the ONLY entry point for command execution.
     * Session is REQUIRED - use CommandRequest factory methods:
     * - CommandRequest::forUI() - for user-initiated commands
     * - CommandRequest::forSystem() - for background/timer commands  
     * - CommandRequest::forSession() - for explicit session (Web3, etc.)
     * 
     * If no session provided, returns error immediately.
     */
    void dispatch(const CommandRequest& request);
    
signals:
    /**
     * @brief Command completed
     */
    void commandCompleted(const QString& requestId, bool success);
    
private:
    explicit AppCommandDispatcher(QObject* parent = nullptr);
    
    // Pipeline
    void processRequest(CommandRequest request);
    QString checkPermissions(const CommandRequest& request, const ICommandDescriptor* descriptor);
    void handleError(const CommandRequest& request, int code, const QString& message, int historyIndex = -1);
    
    QString generateRequestId();
    
private:
    static AppCommandDispatcher* s_instance;
    
    std::unique_ptr<UISession> m_uiSession;
    INodeConfigProvider* m_nodeConfigProvider = nullptr;
    
    CommandHandler m_writeHandler;
    CommandHandler m_readHandler;
    NetworkExistsChecker m_networkExistsChecker;
    WalletExistsChecker m_walletExistsChecker;
    
    int m_requestCounter = 0;
};

} // namespace CommandExecution

#endif // APP_COMMAND_DISPATCHER_H
