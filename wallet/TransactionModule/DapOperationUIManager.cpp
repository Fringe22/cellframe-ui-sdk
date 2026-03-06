/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapOperationUIManager.h"
#include "DataManager/DapDataManager.h"
#include "UIFormatters/DapUIFormatterFactory.h"
#include "handlers/Core/IExecutionSession.h"
#include <DapJsonCpp/DapJsonDocument.h>

#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaMethod>

#define LOG_TAG "[DapOperationUIManager]"

DapOperationUIManager* DapOperationUIManager::m_instance = nullptr;

DapOperationUIManager::DapOperationUIManager(QObject* parent)
    : QObject(parent)
{
    qInfo() << LOG_TAG << "Initialized";
}

DapOperationUIManager::~DapOperationUIManager()
{
    if (m_instance == this) {
        m_instance = nullptr;
    }
    clearOperation();
}

DapOperationUIManager* DapOperationUIManager::instance()
{
    if (!m_instance) {
        m_instance = new DapOperationUIManager();
    }
    return m_instance;
}

void DapOperationUIManager::setDataManager(DapDataManager* dataManager)
{
    m_dataManager = dataManager;
}

bool DapOperationUIManager::setOperation(IOperationProcessor* processor)
{
    if (!processor) {
        qWarning() << LOG_TAG << "Received null processor";
        return false;
    }
    
    if (m_processor) {
        qWarning() << LOG_TAG << "Another operation is pending, rejecting new operation:" 
                   << processor->commandName();
        return false;
    }
    
    m_processor = processor;
    
    // Get QObject for signal connections if available
    m_processorQObject = processor->asQObject();
    
    // Connect to finished signal if processor is QObject-based
    if (m_processorQObject) {
        connect(m_processorQObject, &QObject::destroyed, 
                this, &DapOperationUIManager::operationFinished);
        
        // Connect to finished() signal using meta-object system
        // All processors (ReadOperationProcessor, QueuedWriteProcessor, NoQueueWriteProcessor)
        // have finished() signal
        const QMetaObject* meta = m_processorQObject->metaObject();
        int finishedIndex = meta->indexOfSignal("finished()");
        if (finishedIndex != -1) {
            QMetaMethod finishedSignal = meta->method(finishedIndex);
            connect(m_processorQObject, finishedSignal, 
                    this, QMetaMethod::fromSignal(&DapOperationUIManager::operationFinished));
        }
    }
    
    QString typeStr;
    switch (processor->operationType()) {
        case OperationType::Read: typeStr = "Read"; break;
        case OperationType::WriteQueued: typeStr = "WriteQueued"; break;
        case OperationType::WriteNoQueue: typeStr = "WriteNoQueue"; break;
    }
    
    qInfo() << LOG_TAG << "Operation set:" << processor->commandName() 
            << "type:" << typeStr;
    
    // NOTE: Enrichment is done by CommandRouter BEFORE this method is called.
    // UIManager is only responsible for UI display and user interaction.
    
    sendDataToUI();
    return true;
}

void DapOperationUIManager::sendDataToUI()
{
    if (!m_processor) {
        qWarning() << LOG_TAG << "No processor set";
        return;
    }
    
    QString commandName = m_processor->commandName();
    const auto& ctx = m_processor->operationContext();
    
    // Format using UIFormatter system
    qDebug() << LOG_TAG << "Formatting with UIFormatter for:" << commandName;
    QVariantMap data = formatWithFormatter(commandName, ctx);
    
    // Add technical details
    QVariantMap technicalDetails;
    QJsonObject ctxObj;
    ctxObj["commandName"] = QString::fromStdString(ctx.commandName);
    ctxObj["nodeUrl"] = QString::fromStdString(ctx.nodeUrl);
    ctxObj["requestId"] = QString::fromStdString(ctx.requestId);
    ctxObj["sessionId"] = QString::fromStdString(ctx.sessionId);
    QJsonObject paramsObj;
    for(const auto& [key, value] : ctx.effectiveParams)
        paramsObj[QString::fromStdString(key)] = QString::fromStdString(value);
    ctxObj["effectiveParams"] = paramsObj;
    technicalDetails["operationContext"] = ctxObj;
    
    auto* session = m_processor->session();
    if (session) {
        DapJsonDocument dapDoc(session->toJson());
        QJsonDocument qDoc = QJsonDocument::fromJson(QByteArray::fromStdString(dapDoc.toJson()));
        technicalDetails["session"] = qDoc.object().toVariantMap();
    } else {
        QVariantMap uiSession;
        uiSession["source"] = "UI";
        uiSession["displayName"] = "Wallet UI";
        technicalDetails["session"] = uiSession;
    }
    data["rawParams"] = technicalDetails;
    
    // Add operation metadata
    // WriteQueued and WriteNoQueue are both "write" for UI purposes
    data["operationType"] = (m_processor->operationType() == OperationType::Read) 
        ? "read" : "write";
    data["commandName"] = commandName;
    
    qInfo() << LOG_TAG << "Sending operation data to UI:" << commandName;
    emit sendOperationData(data);
}

QVariantMap DapOperationUIManager::formatWithFormatter(const QString& commandName,
                                                        const OperationContext& ctx)
{
    return DapUIFormatterFactory::instance()->format(commandName, ctx);
}

void DapOperationUIManager::operationFinished()
{
    qInfo() << LOG_TAG << "Operation finished";
    clearOperation();
}

void DapOperationUIManager::clearOperation()
{
    if (m_processorQObject) {
        disconnect(m_processorQObject, nullptr, this, nullptr);
    }
    m_processor = nullptr;
    m_processorQObject.clear();
}

void DapOperationUIManager::userOperationApproved(bool approved)
{
    if (!m_processor) {
        qWarning() << LOG_TAG << "No operation pending";
        return;
    }
    
    qInfo() << LOG_TAG << "User" << (approved ? "approved" : "rejected") 
            << "operation:" << m_processor->commandName();
    
    m_processor->handleUserConfirmation(approved);
}
