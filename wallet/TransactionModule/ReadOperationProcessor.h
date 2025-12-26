/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IOperationProcessor.h"
#include "DataManager/NodeConfig.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include <QObject>
#include <QPointer>

namespace CommandExecution {
    class ICommandDescriptor;
}

/**
 * @brief Processor for read operations
 * 
 * Characteristics:
 * - No enrichment needed (prepare() is no-op)
 * - No transaction queue
 * - Direct execution via DapTaskRunner
 * 
 * Examples: DapGetWalletInfoCommand, DapGetNetworkListCommand, etc.
 */
class ReadOperationProcessor : public QObject, public IOperationProcessor
{
    Q_OBJECT
    
public:
    /**
     * @brief Construct read operation processor
     * @param request Command request with params and callbacks
     * @param descriptor Command metadata
     * @param nodeConfig Node configuration for routing
     */
    ReadOperationProcessor(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig,
        QObject* parent = nullptr
    );
    
    ~ReadOperationProcessor() override;
    
    // ==================== IOperationProcessor ====================
    
    QString commandName() const override { return m_commandName; }
    OperationType operationType() const override { return OperationType::Read; }
    QString displayName() const override;
    
    QVariantMap userParams() const override { return m_params; }
    QVariantMap effectiveParams() const override { return m_params; }  // No enrichment
    const OperationContext& operationContext() const override { return m_context; }
    CommandExecution::IExecutionSession* session() const override { return m_session; }
    
    bool prepare(DapDataManager*) override { return true; }  // No-op for read
    bool isReady() const override { return true; }
    QString lastError() const override { return m_lastError; }
    
    void execute(ResultCallback callback) override;
    void cancel(const QString& reason) override;
    void handleUserConfirmation(bool approved) override;
    
    QVariantMap uiDisplayData() const override;
    QObject* asQObject() override { return this; }
    
signals:
    void finished();
    
private:
    QString m_commandName;
    QString m_workerClassName;
    QVariantMap m_params;
    CommandExecution::IExecutionSession* m_session;
    const CommandExecution::ICommandDescriptor* m_descriptor;
    NodeConfig m_nodeConfig;
    OperationContext m_context;
    
    std::function<void(const QVariant&)> m_onSuccess;
    std::function<void(int, const QString&)> m_onError;
    
    QString m_lastError;
    ResultCallback m_pendingCallback;
};
