/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "TransactionDispatcherIntegration.h"
#include "DapTransactionRunner.h"
#include "Dispatcher/AppCommandDispatcher.h"

#include <QDebug>

#define LOG_TAG "[TransactionDispatcherIntegration]"

TransactionDispatcherIntegration* TransactionDispatcherIntegration::s_instance = nullptr;

TransactionDispatcherIntegration* TransactionDispatcherIntegration::instance() {
    if (!s_instance) {
        s_instance = new TransactionDispatcherIntegration();
    }
    return s_instance;
}

TransactionDispatcherIntegration::TransactionDispatcherIntegration(QObject* parent)
    : QObject(parent)
{
}

void TransactionDispatcherIntegration::initialize(DapDataManager* dataManager) {
    if (m_initialized) {
        qWarning() << LOG_TAG << "Already initialized";
        return;
    }
    
    if (!dataManager) {
        qWarning() << LOG_TAG << "DataManager is null";
        return;
    }
    
    m_dataManager = dataManager;
    
    qInfo() << LOG_TAG << "Initializing...";
    
    // Setup DapTransactionUIManager with data manager
    auto* uiManager = DapTransactionUIManager::instance();
    uiManager->setDataManger(dataManager);
    
    // Register write command handler in AppCommandDispatcher
    // This handler uses the existing DapTransactionRunner which already:
    // 1. Creates processor via DapTransactionProcessorFactory
    // 2. Calls updateTransactionData() for enrichment (fee, wallet_path, etc.)
    // 3. Shows confirmation popup via DapTransactionUIManager
    // 4. Executes command after user confirmation
    auto* dispatcher = CommandExecution::AppCommandDispatcher::instance();
    
    dispatcher->setWriteCommandHandler(
        [](const CommandExecution::CommandRequest& request,
           const CommandExecution::ICommandDescriptor* descriptor,
           bool needsApproval) {
            
            QString commandClass = descriptor ? descriptor->workerClassName() : request.commandName;
            
            qInfo() << LOG_TAG << "Routing write command to DapTransactionRunner:" << commandClass
                   << "needsApproval:" << needsApproval
                   << "session:" << (request.session ? request.session->displayName() : "null");
            
            // Use DapTransactionRunner with session context
            // Session travels through the entire pipeline to:
            // - Provide source info for approval popup
            // - Allow runners to access session methods
            // - Track execution in session quotas
            DapTransactionRunner::runWithSession(
                commandClass, 
                request.params, 
                request.session,
                request.onSuccess);
        }
    );
    
    m_initialized = true;
    qInfo() << LOG_TAG << "Initialized - Write commands routed through DapTransactionRunner";
}
