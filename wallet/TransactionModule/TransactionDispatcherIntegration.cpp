/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "TransactionDispatcherIntegration.h"
#include "OperationRouter.h"
#include "DapOperationUIManager.h"
#include "Dispatcher/AppCommandDispatcher.h"
#include "Core/ISessionQuota.h"
#include "DataManager/DapDataManager.h"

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
    
    // Setup DapOperationUIManager with data manager
    auto* uiManager = DapOperationUIManager::instance();
    uiManager->setDataManager(dataManager);
    
    // Setup OperationRouter with data manager
    auto* router = OperationRouter::instance();
    router->setDataManager(dataManager);
    
    auto* dispatcher = CommandExecution::AppCommandDispatcher::instance();
    
    // Setup AppCommandDispatcher with data manager as node config provider
    dispatcher->setNodeConfigProvider(dataManager);
    
    // ==================== Write Command Handler ====================
    // All write commands go through OperationRouter which handles:
    // 1. Processor creation
    // 2. Enrichment (SINGLE place!)
    // 3. Routing based on quotaDecision
    dispatcher->setWriteCommandHandler(
        [](const CommandExecution::CommandRequest& request,
           const CommandExecution::ICommandDescriptor* descriptor,
           CommandExecution::QuotaDecision quotaDecision) {
            
            OperationRouter::instance()->routeWriteOperation(
                request, descriptor, quotaDecision);
        }
    );
    
    // ==================== Read Command Handler ====================
    // All read commands go through OperationRouter which handles:
    // 1. Direct execution (AutoApproved)
    // 2. Or routing through UI for approval (ApprovalRequired)
    dispatcher->setReadCommandHandler(
        [](const CommandExecution::CommandRequest& request,
           const CommandExecution::ICommandDescriptor* descriptor,
           CommandExecution::QuotaDecision quotaDecision) {
            
            OperationRouter::instance()->routeReadOperation(
                request, descriptor, quotaDecision);
        }
    );
    
    m_initialized = true;
    qInfo() << LOG_TAG << "Initialized - Operations routed through OperationRouter";
}
