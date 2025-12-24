/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IOperationProcessor.h"
#include "DataManager/NodeConfig.h"
#include <QObject>
#include <functional>

namespace CommandExecution {
    class IExecutionSession;
    class ICommandDescriptor;
}

/**
 * @brief Processor for read operations that require user approval
 * 
 * Unlike transaction processors, this doesn't need:
 * - Fee enrichment
 * - Queue management
 * - Wallet path resolution
 * 
 * It simply shows confirmation popup and either:
 * - Executes the read command on approval
 * - Returns error on rejection
 */
class DapReadOperationProcessor : public QObject, public IOperationProcessor
{
    Q_OBJECT
public:
    using ResultCallback = std::function<void(const QVariant&)>;
    using ErrorCallback = std::function<void(int, const QString&)>;
    
    /**
     * @brief Construct read operation processor
     * @param commandName Command to execute
     * @param params User parameters
     * @param session Execution session
     * @param descriptor Command descriptor (for metadata)
     * @param nodeConfig Node configuration for command routing
     * @param onSuccess Success callback
     * @param onError Error callback
     */
    DapReadOperationProcessor(
        const QString& commandName,
        const QVariantMap& params,
        CommandExecution::IExecutionSession* session,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig,
        ResultCallback onSuccess,
        ErrorCallback onError = nullptr,
        QObject* parent = nullptr);
    
    ~DapReadOperationProcessor() override;
    
    // ==================== IOperationProcessor Implementation ====================
    
    QString commandName() const override { return m_commandName; }
    QVariantMap userParams() const override { return m_params; }
    CommandExecution::IExecutionSession* session() const override { return m_session; }
    QVariantMap formatOperationInfo() override;
    void handleUserConfirmation(bool approved) override;
    OperationType operationType() const override { return OperationType::Read; }
    QObject* asQObject() override { return this; }

signals:
    void finished();

private:
    void executeCommand();
    void finishWithError(int code, const QString& message);

    QString m_commandName;
    QString m_workerClassName;
    QVariantMap m_params;
    CommandExecution::IExecutionSession* m_session;
    const CommandExecution::ICommandDescriptor* m_descriptor;
    NodeConfig m_nodeConfig;
    ResultCallback m_onSuccess;
    ErrorCallback m_onError;
};

