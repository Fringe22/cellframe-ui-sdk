/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "OperationRouter.h"
#include "DapTransactionProcessor.h"
#include "DapTransactionProcessorFactory.h"
#include "DapReadOperationProcessor.h"
#include "DapOperationUIManager.h"
#include "Factory/DapTaskRunner.h"
#include "Factory/OperationContextBuilder.h"
#include "handlers/Core/SessionRegistry.h"
#include "handlers/Core/ISessionQuota.h"
#include "DataManager/DapDataManager.h"

#include <QDebug>
#include <QPointer>

using CommandExecution::QuotaDecision;

#define LOG_TAG "[OperationRouter]"

OperationRouter* OperationRouter::s_instance = nullptr;

OperationRouter* OperationRouter::instance()
{
    if (!s_instance) {
        s_instance = new OperationRouter();
    }
    return s_instance;
}

OperationRouter::OperationRouter(QObject* parent)
    : QObject(parent)
{
    qInfo() << LOG_TAG << "Created";
}

OperationRouter::~OperationRouter() = default;

void OperationRouter::setDataManager(DapDataManager* dataManager)
{
    m_dataManager = dataManager;
}

void OperationRouter::routeWriteOperation(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    QuotaDecision quotaDecision)
{
    QString commandClass = descriptor ? descriptor->workerClassName() : request.commandName;
    bool useQueue = descriptor ? descriptor->usesTransactionQueue() : true;
    
    qInfo() << LOG_TAG << "Routing write operation:" << commandClass
            << "session:" << (request.session ? request.session->displayName() : "null")
            << "quotaDecision:" << (quotaDecision == QuotaDecision::AutoApproved ? "AutoApproved" : "ApprovalRequired")
            << "useQueue:" << useQueue;
    
    // Create processor via factory
    auto* factory = DapTransactionProcessorFactory::instance();
    auto* processor = factory->createProcessor(
        commandClass, 
        request.params, 
        request.onSuccess, 
        !useQueue  // isNoQueue parameter
    );
    
    if (!processor) {
        qWarning() << LOG_TAG << "Failed to create processor for:" << commandClass;
        if (request.onError) {
            request.onError(-32603, "Failed to create transaction processor");
        }
        return;
    }
    
    // Set session on processor
    processor->setSession(request.session);
    
    // Connect cleanup
    QObject::connect(processor, &DapTransactionProcessor::finished,
                     processor, &QObject::deleteLater);
    
    // Common routing logic
    routeOperation(processor, descriptor, quotaDecision, request);
}

void OperationRouter::routeReadOperation(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    QuotaDecision quotaDecision)
{
    QString commandClass = descriptor ? descriptor->workerClassName() : request.commandName;
    
    qInfo() << LOG_TAG << "Routing read operation:" << commandClass
            << "session:" << (request.session ? request.session->displayName() : "null")
            << "quotaDecision:" << (quotaDecision == QuotaDecision::AutoApproved ? "AutoApproved" : "ApprovalRequired");
    
    Q_ASSERT_X(m_dataManager != nullptr, 
               "OperationRouter::routeReadOperation", 
               "DataManager not set. Call setDataManager() before routing.");
    
    const auto& config = m_dataManager->nodeConfig();
    
    if (quotaDecision == QuotaDecision::AutoApproved) {
        // Direct execution without approval - no processor needed
        qInfo() << LOG_TAG << "Executing read command directly:" << commandClass;
        
        // Build operation context with session
        auto [opContext, session] = CommandExecution::OperationContextBuilder::create(commandClass)
            .withSession(request.session)
            .withParams(request.params)
            .withNodeUrl(config.nodeUrl)
            .withNodeMode(config.nodeMode)
            .build();
        
        DapTaskRunner::runWithContext(
            commandClass, 
            request.params, 
            opContext,
            session,
            [request](const QVariant& result) {
                if (request.onSuccess) {
                    request.onSuccess(result);
                }
            },
            m_dataManager);  // Pass dataManager for commands that need it
        return;
    }
    
    // Create read processor for approval flow
    auto* processor = new DapReadOperationProcessor(
        request.commandName,
        request.params,
        request.session,
        descriptor,
        config,  // Pass nodeConfig
        request.onSuccess,
        request.onError
    );
    
    // Common routing logic (read operations don't need enrichment)
    routeOperation(processor, descriptor, quotaDecision, request);
}

void OperationRouter::routeOperation(
    IOperationProcessor* processor,
    const CommandExecution::ICommandDescriptor* descriptor,
    QuotaDecision quotaDecision,
    const CommandExecution::CommandRequest& request)
{
    Q_UNUSED(request)
    
    // ==================== UNIFIED ENRICHMENT ====================
    // Single place for all enrichment - before UI or auto-execute
    if (!enrichIfNeeded(processor, descriptor)) {
        // Enrichment failed - processor already handled error callback
        qWarning() << LOG_TAG << "Enrichment failed for:" << processor->commandName();
        return;
    }
    
    // ==================== ROUTING BASED ON QUOTA DECISION ====================
    if (quotaDecision == QuotaDecision::ApprovalRequired) {
        routeToApproval(processor);
    } else {
        // AutoApproved - execute directly
        executeDirectly(processor);
    }
}

bool OperationRouter::enrichIfNeeded(
    IOperationProcessor* processor,
    const CommandExecution::ICommandDescriptor* descriptor)
{
    // Check if enrichment is required
    bool needsEnrichment = descriptor ? descriptor->requiresEnrichment() : 
                           (processor->operationType() == OperationType::Write);
    
    if (!needsEnrichment) {
        qDebug() << LOG_TAG << "Enrichment not required for:" << processor->commandName();
        return true;
    }
    
    if (!m_dataManager) {
        qWarning() << LOG_TAG << "DataManager not set, cannot enrich";
        return true;  // Continue without enrichment
    }
    
    // Only transaction processors need enrichment
    auto* txProcessor = dynamic_cast<DapTransactionProcessor*>(processor);
    if (!txProcessor) {
        return true;  // Not a transaction processor, skip enrichment
    }
    
    // Set wallet info first
    QString walletName = txProcessor->getWalletName();
    if (!walletName.isEmpty()) {
        auto walletInfo = m_dataManager->getWalletManager()->getWalletInfo(walletName);
        txProcessor->setWalletInfo(walletInfo);
    }
    
    // Perform enrichment
    qInfo() << LOG_TAG << "Enriching operation:" << processor->commandName();
    return txProcessor->updateTransactionData(m_dataManager);
}

void OperationRouter::routeToApproval(IOperationProcessor* processor)
{
    qInfo() << LOG_TAG << "Routing to UI approval:" << processor->commandName();
    
    auto* uiManager = DapOperationUIManager::instance();
    if (!uiManager->setOperation(processor)) {
        // Another operation is pending
        qWarning() << LOG_TAG << "Another operation pending, rejecting:" << processor->commandName();
        
        // For transaction processors, the error handling is different
        if (auto* txProcessor = dynamic_cast<DapTransactionProcessor*>(processor)) {
            QVariant result = DapTransactionProcessor::getErrorTransaction(
                processor->userParams(), 
                QString("Confirmation of another operation is pending.")
            );
            txProcessor->finishProcess(result);
        } else {
            // For read processors, they handle their own cleanup
            delete processor;
        }
    }
}

void OperationRouter::executeDirectly(IOperationProcessor* processor)
{
    qInfo() << LOG_TAG << "Auto-approving operation:" << processor->commandName();
    processor->handleUserConfirmation(true);
}

