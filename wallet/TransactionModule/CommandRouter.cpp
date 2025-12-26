/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandRouter.h"
#include "OperationProcessorFactory.h"
#include "DapOperationUIManager.h"
#include "DataManager/DapDataManager.h"
#include "handlers/Core/CommandRegistry.h"

#include <QDebug>

using CommandExecution::QuotaDecision;
using CommandExecution::AppCommandDispatcher;
using CommandExecution::CommandRequest;
using CommandExecution::ICommandDescriptor;

#define LOG_TAG "[CommandRouter]"

CommandRouter* CommandRouter::s_instance = nullptr;

CommandRouter* CommandRouter::instance()
{
    if (!s_instance) {
        s_instance = new CommandRouter();
    }
    return s_instance;
}

CommandRouter::CommandRouter(QObject* parent)
    : QObject(parent)
    , m_uiManager(DapOperationUIManager::instance())
{
    qInfo() << LOG_TAG << "Created";
}

CommandRouter::~CommandRouter() = default;

void CommandRouter::initialize(DapDataManager* dataManager)
{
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
    
    // Setup UI manager with data manager
    m_uiManager->setDataManager(dataManager);
    
    auto* dispatcher = AppCommandDispatcher::instance();
    
    // Setup dispatcher with data manager as node config provider
    dispatcher->setNodeConfigProvider(dataManager);
    
    // ==================== SINGLE HANDLER FOR ALL COMMANDS ====================
    // Both read and write commands go through the same unified path
    auto handler = [this](const CommandRequest& request,
                          const ICommandDescriptor* descriptor,
                          QuotaDecision quotaDecision) {
        route(request, descriptor, quotaDecision);
    };
    
    dispatcher->setWriteCommandHandler(handler);
    dispatcher->setReadCommandHandler(handler);
    
    m_initialized = true;
    qInfo() << LOG_TAG << "Initialized - registered with AppCommandDispatcher";
}

void CommandRouter::route(
    const CommandRequest& request,
    const ICommandDescriptor* descriptor,
    QuotaDecision quotaDecision)
{
    // All commands MUST have descriptor
    Q_ASSERT_X(descriptor != nullptr,
               "CommandRouter::route",
               qPrintable(QString("Command '%1' has no descriptor").arg(request.commandName)));
    
    Q_ASSERT_X(m_dataManager != nullptr,
               "CommandRouter::route",
               "DataManager not set. Call initialize() before routing.");
    
    // Find the actual worker descriptor (Web3 methods reference underlying commands)
    QString workerClass = descriptor->workerClassName();
    const auto* realDescriptor = CommandExecution::CommandRegistry::instance()->findCommand(workerClass);
    if (!realDescriptor) {
        realDescriptor = descriptor;
    }
    
    const auto& nodeConfig = m_dataManager->nodeConfig();
    
    // ========== Step 1: Create processor ==========
    // Note: Commands that need IManagerProvider access it via CommandRouter::instance()->dataManager()
    auto processor = OperationProcessorFactory::create(request, realDescriptor, nodeConfig);
    
    qInfo() << LOG_TAG << "Routing:" << processor->commandName()
            << "type:" << static_cast<int>(processor->operationType())
            << "session:" << (request.session ? request.session->displayName() : "null")
            << "quota:" << (quotaDecision == QuotaDecision::AutoApproved 
                           ? "AutoApproved" : "ApprovalRequired");
    
    // ========== Step 2: Prepare (enrichment for WriteQueued) ==========
    if (!processor->prepare(m_dataManager)) {
        handlePrepareError(processor.get(), request);
        return;  // processor already handled error callback in finishWithError
    }
    
    // ========== Step 3: Route based on quota decision ==========
    // Transfer ownership: UIManager takes raw pointer for approval flow
    IOperationProcessor* rawProcessor = processor.release();
    
    if (quotaDecision == QuotaDecision::ApprovalRequired) {
        routeToApproval(rawProcessor);
    } else {
        executeDirectly(rawProcessor);
    }
}

void CommandRouter::handlePrepareError(
    IOperationProcessor* processor, 
    const CommandRequest& request)
{
    Q_UNUSED(request)
    
    // QueuedWriteProcessor::prepare() calls finishWithError() on failure,
    // which invokes callbacks and deletes the processor.
    // Nothing more to do here.
    qWarning() << LOG_TAG << "Prepare failed for:" << processor->commandName()
               << "error:" << processor->lastError();
}

void CommandRouter::routeToApproval(IOperationProcessor* processor)
{
    qInfo() << LOG_TAG << "Routing to UI approval:" << processor->commandName();
    
    if (!m_uiManager->setOperation(processor)) {
        // Another operation is pending
        qWarning() << LOG_TAG << "Another operation pending, rejecting:" << processor->commandName();
        processor->cancel("Another operation is pending");
    }
    // UIManager now owns the processor
}

void CommandRouter::executeDirectly(IOperationProcessor* processor)
{
    qInfo() << LOG_TAG << "Auto-approving operation:" << processor->commandName();
    
    // For auto-approved operations, execute directly
    // The processor will delete itself after completion
    processor->execute([](const ExecutionResult&) {
        // Result already handled via original callbacks in processor
    });
}

