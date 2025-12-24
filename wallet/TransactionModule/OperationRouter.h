/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QVariantMap>
#include <QPointer>
#include <functional>

#include "IOperationProcessor.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Core/ISessionQuota.h"

class DapDataManager;

/**
 * @brief Unified operation routing - single point of entry for all command execution
 * 
 * Responsibilities:
 * 1. Create appropriate IOperationProcessor (Write or Read)
 * 2. Perform enrichment in ONE place (before UI or auto-execute)
 * 3. Route based on QuotaDecision:
 *    - AutoApproved: execute directly
 *    - ApprovalRequired: show UI confirmation
 *    - Denied: handled by dispatcher (should not reach router)
 * 
 * All operations (UI, Web3, System) go through the same path via
 * AppCommandDispatcher → OperationRouter.
 */
class OperationRouter : public QObject
{
    Q_OBJECT
    
public:
    static OperationRouter* instance();
    
    /**
     * @brief Initialize with data manager for enrichment
     */
    void setDataManager(DapDataManager* dataManager);
    
    /**
     * @brief Route a write operation
     * 
     * @param request Command request from dispatcher
     * @param descriptor Command metadata (may be null)
     * @param quotaDecision Result of quota check (AutoApproved or ApprovalRequired)
     */
    void routeWriteOperation(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        CommandExecution::QuotaDecision quotaDecision
    );
    
    /**
     * @brief Route a read operation
     * 
     * @param request Command request from dispatcher
     * @param descriptor Command metadata (may be null)
     * @param quotaDecision Result of quota check (AutoApproved or ApprovalRequired)
     */
    void routeReadOperation(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        CommandExecution::QuotaDecision quotaDecision
    );
    
private:
    explicit OperationRouter(QObject* parent = nullptr);
    ~OperationRouter() override;
    
    /**
     * @brief Common routing logic for both Read and Write
     */
    void routeOperation(
        IOperationProcessor* processor,
        const CommandExecution::ICommandDescriptor* descriptor,
        CommandExecution::QuotaDecision quotaDecision,
        const CommandExecution::CommandRequest& request
    );
    
    /**
     * @brief Perform enrichment on processor if required
     * @return true if enrichment succeeded or not needed, false on error
     */
    bool enrichIfNeeded(
        IOperationProcessor* processor,
        const CommandExecution::ICommandDescriptor* descriptor
    );
    
    /**
     * @brief Send processor through UI approval flow
     */
    void routeToApproval(IOperationProcessor* processor);
    
    /**
     * @brief Execute processor directly (auto-approved)
     */
    void executeDirectly(IOperationProcessor* processor);
    
private:
    static OperationRouter* s_instance;
    DapDataManager* m_dataManager = nullptr;
};

