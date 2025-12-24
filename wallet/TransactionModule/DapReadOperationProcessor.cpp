/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapReadOperationProcessor.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Core/IExecutionSession.h"
#include "handlers/Factory/DapTaskRunner.h"
#include "handlers/Factory/OperationContextBuilder.h"

#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

#define LOG_TAG "[DapReadOperationProcessor]"

DapReadOperationProcessor::DapReadOperationProcessor(
    const QString& commandName,
    const QVariantMap& params,
    CommandExecution::IExecutionSession* session,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig,
    ResultCallback onSuccess,
    ErrorCallback onError,
    QObject* parent)
    : QObject(parent)
    , m_commandName(commandName)
    , m_workerClassName(descriptor ? descriptor->workerClassName() : commandName)
    , m_params(params)
    , m_session(session)
    , m_descriptor(descriptor)
    , m_nodeConfig(nodeConfig)
    , m_onSuccess(std::move(onSuccess))
    , m_onError(std::move(onError))
{
    qInfo() << LOG_TAG << "Created for command:" << commandName;
}

DapReadOperationProcessor::~DapReadOperationProcessor()
{
    qDebug() << LOG_TAG << "Destroyed:" << m_commandName;
}

QVariantMap DapReadOperationProcessor::formatOperationInfo()
{
    QVariantMap data;
    
    // Head - operation title
    QString headText = tr("Read Operation Confirmation");
    if (m_descriptor && !m_descriptor->description().isEmpty()) {
        headText = m_descriptor->description();
    }
    data["head"] = headText;
    
    // Body - operation details
    QJsonArray bodyArray;
    
    // Command name
    QJsonObject cmdObj;
    cmdObj["name"] = tr("Command:");
    cmdObj["info"] = m_commandName;
    cmdObj["copyButton"] = false;
    bodyArray.append(cmdObj);
    
    // Category if available
    if (m_descriptor && !m_descriptor->category().isEmpty()) {
        QJsonObject catObj;
        catObj["name"] = tr("Category:");
        catObj["info"] = m_descriptor->category();
        catObj["copyButton"] = false;
        bodyArray.append(catObj);
    }
    
    // Session source
    if (m_session) {
        QJsonObject sourceObj;
        sourceObj["name"] = tr("Requested by:");
        sourceObj["info"] = m_session->displayName();
        sourceObj["copyButton"] = false;
        bodyArray.append(sourceObj);
    }
    
    // Show relevant parameters (filter sensitive ones)
    for (auto it = m_params.constBegin(); it != m_params.constEnd(); ++it) {
        // Skip internal/sensitive params
        if (it.key().startsWith("_") || it.key() == "password") {
            continue;
        }
        
        QJsonObject paramObj;
        paramObj["name"] = it.key() + ":";
        paramObj["info"] = it.value().toString();
        paramObj["copyButton"] = false;
        bodyArray.append(paramObj);
    }
    
    data["body"] = bodyArray.toVariantList();
    
    return data;
}

void DapReadOperationProcessor::handleUserConfirmation(bool approved)
{
    if (!approved) {
        qInfo() << LOG_TAG << "User rejected read operation:" << m_commandName;
        finishWithError(-32001, tr("User rejected the operation"));
        return;
    }
    
    qInfo() << LOG_TAG << "User approved read operation:" << m_commandName;
    executeCommand();
}

void DapReadOperationProcessor::executeCommand()
{
    qInfo() << LOG_TAG << "Executing:" << m_workerClassName;
    
    // Build operation context with session
    auto [opContext, session] = CommandExecution::OperationContextBuilder::create(m_workerClassName)
        .withSession(m_session)
        .withParams(m_params)
        .withNodeUrl(m_nodeConfig.nodeUrl)
        .withNodeMode(m_nodeConfig.nodeMode)
        .build();
    
    // Use weak pointer to prevent crashes if processor is deleted during async execution
    QPointer<DapReadOperationProcessor> self = this;
    
    DapTaskRunner::runWithContext(
        m_workerClassName, 
        m_params,
        opContext,
        session,
        [self](const QVariant& result) {
            if (!self) {
                qWarning() << LOG_TAG << "Processor deleted before callback";
                return;
            }
            
            qInfo() << LOG_TAG << "Command completed:" << self->m_commandName;
            
            if (self->m_onSuccess) {
                self->m_onSuccess(result);
            }
            
            emit self->finished();
            self->deleteLater();
        });
}

void DapReadOperationProcessor::finishWithError(int code, const QString& message)
{
    qWarning() << LOG_TAG << "Error:" << code << message;
    
    if (m_onError) {
        m_onError(code, message);
    } else if (m_onSuccess) {
        // Return error as result if no error callback
        QJsonObject errorObj;
        errorObj["error"] = message;
        errorObj["errorCode"] = code;
        errorObj["success"] = false;
        
        QJsonDocument doc;
        doc.setObject(errorObj);
        m_onSuccess(doc.toJson());
    }
    
    emit finished();
    deleteLater();
}

