/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "ReadOperationProcessor.h"
#include "handlers/DapRequestBoundary.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Core/IExecutionSession.h"
#include "handlers/Factory/DapTaskRunner.h"
#include "UIFormatters/DapUIFormatterFactory.h"

#include <QDebug>

#define LOG_TAG "[ReadOperationProcessor]"

ReadOperationProcessor::ReadOperationProcessor(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig,
    QObject* parent)
    : QObject(parent)
    , m_commandName(request.commandName)
    , m_workerClassName(descriptor ? QString::fromStdString(descriptor->workerClassName()) : request.commandName)
    , m_params(request.params)
    , m_session(request.session)
    , m_descriptor(descriptor)
    , m_nodeConfig(nodeConfig)
    , m_onSuccess(request.onSuccess)
    , m_onError(request.onError)
{
    // Initialize operation context
    m_context.commandName = request.commandName.toStdString();
    m_context.bootstrapParams = Dap::toParamMap(request.params);
    m_context.effectiveParams = Dap::toParamMap(request.params);
    m_context.nodeUrl = nodeConfig.nodeUrl.toStdString();
    m_context.nodeMode = nodeConfig.nodeMode.toStdString();
    m_context.requestId = request.requestId.toStdString();
    
    Q_ASSERT_X(m_session, "ReadOperationProcessor", "Session is required for all commands");
    Q_ASSERT_X(descriptor, "ReadOperationProcessor", "Descriptor is required for all commands");
    m_context.sessionId = m_session->sessionId().toStdString();
    
    qInfo() << LOG_TAG << "Created for:" << m_commandName;
}

ReadOperationProcessor::~ReadOperationProcessor()
{
    qDebug() << LOG_TAG << "Destroyed:" << m_commandName;
}

QString ReadOperationProcessor::displayName() const
{
    if(!m_descriptor->description().empty())
    {
        return QString::fromStdString(m_descriptor->description());
    }
    return m_commandName;
}

void ReadOperationProcessor::execute(ResultCallback callback)
{
    qInfo() << LOG_TAG << "Executing:" << m_workerClassName;
    
    m_pendingCallback = callback;
    
    // Use weak pointer to prevent crashes if processor is deleted during async execution
    QPointer<ReadOperationProcessor> self = this;
    
    DapTaskRunner::run(
        m_workerClassName.toStdString(),
        Dap::toJsonObject(m_params),
        m_context,
        m_session,
        [self, callback, commandName = m_commandName,
         onSuccess = m_onSuccess](const DapJsonValue& jsonResult)
        {
            if(!self)
            {
                qCritical() << LOG_TAG << "CALLBACK_LOST processor deleted before callback,"
                            << "command:" << commandName
                            << "(onSuccess will NOT be called - Web3 response lost!)";
                return;
            }

            QVariant result = Dap::toQVariant(jsonResult);

            qInfo() << LOG_TAG << "Command completed:" << self->m_commandName;

            if(onSuccess)
            {
                onSuccess(result);
            }

            if(callback)
            {
                callback(ExecutionResult::ok(result));
            }

            emit self->finished();
            self->deleteLater();
        });
}

void ReadOperationProcessor::cancel(const QString& reason)
{
    qInfo() << LOG_TAG << "Cancelled:" << m_commandName << "reason:" << reason;
    
    m_lastError = reason.isEmpty() ? tr("Operation cancelled") : reason;
    
    if (m_onError) {
        m_onError(-32001, m_lastError);
    }
    
    if (m_pendingCallback) {
        m_pendingCallback(ExecutionResult::error(-32001, m_lastError));
    }
    
    emit finished();
    deleteLater();
}

void ReadOperationProcessor::handleUserConfirmation(bool approved)
{
    if (!approved) {
        cancel(tr("User rejected the operation"));
        return;
    }
    
    qInfo() << LOG_TAG << "User approved:" << m_commandName;
    execute(m_pendingCallback);
}

QVariantMap ReadOperationProcessor::uiDisplayData() const
{
    return DapUIFormatterFactory::instance()->format(m_commandName, m_context);
}
