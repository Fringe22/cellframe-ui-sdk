/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IOperationProcessor.h"
#include "handlers/DapRequestBoundary.h"
#include "DataManager/NodeConfig.h"
#include "DataManager/WalletInfo.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include <QObject>
#include <QPointer>

class DapDataManager;

namespace CommandExecution {
    class ICommandDescriptor;
}

/**
 * @brief Processor for write operations that use transaction queue
 * 
 * Characteristics:
 * - Requires enrichment (fee, wallet address, path)
 * - Uses transaction queue to prevent UTxO conflicts
 * - Persisted in queue file for recovery
 * 
 * Examples: DapTxCreate, DapTxStakeLock, DapTxDexOrderCreate, etc.
 */
class QueuedWriteProcessor : public QObject, public IOperationProcessor
{
    Q_OBJECT
    
public:
    /**
     * @brief Construct queued write processor
     * @param request Command request with params and callbacks
     * @param descriptor Command metadata
     * @param nodeConfig Node configuration for routing
     */
    QueuedWriteProcessor(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig,
        QObject* parent = nullptr
    );
    
    ~QueuedWriteProcessor() override;
    
    // ==================== IOperationProcessor ====================
    
    QString commandName() const override { return m_commandName; }
    OperationType operationType() const override { return OperationType::WriteQueued; }
    QString displayName() const override;
    
    QVariantMap userParams() const override { return m_userParams; }
    QVariantMap effectiveParams() const override { return Dap::toVariantMap(m_context.effectiveParams); }
    const OperationContext& operationContext() const override { return m_context; }
    CommandExecution::IExecutionSession* session() const override { return m_session; }
    
    bool prepare(DapDataManager* dataManager) override;
    bool isReady() const override { return m_prepared; }
    QString lastError() const override { return m_lastError; }
    
    void execute(ResultCallback callback) override;
    void cancel(const QString& reason) override;
    void handleUserConfirmation(bool approved) override;
    
    QVariantMap uiDisplayData() const override;
    QObject* asQObject() override { return this; }
    
    /// Set wallet info (for UI display)
    void setWalletInfo(const CommonWallet::WalletInfo& walletInfo) { m_walletInfo = walletInfo; }
    
signals:
    void finished();
    
private:
    bool enrichWalletData(DapDataManager* dm);
    bool enrichFeeData(DapDataManager* dm);
    void sendToQueue(ResultCallback callback);
    void finishWithError(int code, const QString& message);
    
    QString m_commandName;
    QString m_workerClassName;
    QVariantMap m_userParams;       // Original (immutable)
    CommandExecution::IExecutionSession* m_session;
    const CommandExecution::ICommandDescriptor* m_descriptor;
    NodeConfig m_nodeConfig;
    OperationContext m_context;
    
    std::function<void(const QVariant&)> m_onSuccess;
    std::function<void(int, const QString&)> m_onError;
    
    bool m_prepared = false;
    QString m_lastError;
    CommonWallet::WalletInfo m_walletInfo;
    ResultCallback m_pendingCallback;
};
