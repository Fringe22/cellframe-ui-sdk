/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapOperationUIManager.h"
#include "DapTransactionProcessor.h"
#include "handlers/Core/IExecutionSession.h"

#include <QDebug>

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
        
        // Also try to connect to finished signal if it's a DapTransactionProcessor
        if (auto* txProcessor = qobject_cast<DapTransactionProcessor*>(m_processorQObject)) {
            connect(txProcessor, &DapTransactionProcessor::finished, 
                    this, &DapOperationUIManager::operationFinished);
        }
    }
    
    qInfo() << LOG_TAG << "Operation set:" << processor->commandName() 
            << "type:" << (processor->operationType() == OperationType::Write ? "Write" : "Read");
    
    // NOTE: Enrichment is done by OperationRouter BEFORE this method is called.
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
    
    QVariantMap data = m_processor->formatOperationInfo();
    
    // Add operation metadata
    data["operationType"] = (m_processor->operationType() == OperationType::Write) 
        ? "write" : "read";
    data["commandName"] = m_processor->commandName();
    
    // Add technical details
    QVariantMap technicalDetails;
    // Note: command is already in data["commandName"], no need to duplicate
    
    // Add operation context for transaction processors (contains bootstrapParams and effectiveParams)
    if (auto* txProcessor = dynamic_cast<DapTransactionProcessor*>(m_processor)) {
        technicalDetails["operationContext"] = txProcessor->operationContext().toVariantMap();
    }
    
    // Add session info
    auto* session = m_processor->session();
    if (session) {
        technicalDetails["session"] = session->toVariantMap();
    } else {
        QVariantMap uiSession;
        uiSession["source"] = "UI";
        uiSession["displayName"] = "Wallet UI";
        technicalDetails["session"] = uiSession;
    }
    
    data["rawParams"] = technicalDetails;
    
    qInfo() << LOG_TAG << "Sending operation data to UI:" << m_processor->commandName();
    emit sendOperationData(data);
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
