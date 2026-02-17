/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include "IOperationProcessor.h"
#include "handlers/Core/ISessionQuota.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"

class DapDataManager;
class DapOperationUIManager;

/**
 * @brief Simplified command router with single execution path
 * 
 * Responsibilities (only):
 * 1. Create processor via factory
 * 2. Prepare (enrichment) 
 * 3. Route to approval or direct execution
 * 
 * Single path for ALL command types:
 *   create → prepare → [approve] → execute
 * 
 * Usage:
 *   // During application startup:
 *   CommandRouter::instance()->initialize(dataManager);
 */
class CommandRouter : public QObject
{
    Q_OBJECT
    
public:
    static CommandRouter* instance();
    
    /**
     * @brief Initialize router and register with AppCommandDispatcher
     * @param dataManager Data manager for enrichment and node config
     * 
     * Must be called during application startup, before any command execution.
     */
    void initialize(DapDataManager* dataManager);
    
    /**
     * @brief Check if router is initialized
     */
    bool isInitialized() const { return m_initialized; }
    
    /**
     * @brief Get data manager (IManagerProvider)
     * 
     * Used by commands that need access to managers (wallets, networks, etc.)
     * Must be called after initialize().
     */
    DapDataManager* dataManager() const { return m_dataManager; }
    
    /**
     * @brief Route command for execution
     * 
     * Single entry point for all command types (Read, WriteQueued, WriteNoQueue).
     * Creates appropriate processor, prepares it, and routes based on quota decision.
     * 
     * @param request Command request with params and callbacks
     * @param descriptor Command metadata (must not be null)
     * @param quotaDecision Result of quota check (AutoApproved or ApprovalRequired)
     */
    void route(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        CommandExecution::QuotaDecision quotaDecision
    );
    
private:
    explicit CommandRouter(QObject* parent = nullptr);
    ~CommandRouter() override;
    
    void handlePrepareError(IOperationProcessor* processor, 
                           const CommandExecution::CommandRequest& request);
    void routeToApproval(IOperationProcessor* processor);
    void executeDirectly(IOperationProcessor* processor);
    
    /**
     * @brief Check if request has a valid signature that allows skipping user approval
     * 
     * Checks:
     * 1. Session has pKeyHashCert (persistent session with certificate)
     * 2. Command is in the session's allowed methods list
     * 3. Request contains _signature and it is cryptographically valid
     * 
     * @param request Command request containing _signature in params
     * @return true if signature is valid and approval can be skipped
     */
    bool isSignatureValid(const CommandExecution::CommandRequest& request) const;
    
    static CommandRouter* s_instance;
    DapDataManager* m_dataManager = nullptr;
    DapOperationUIManager* m_uiManager = nullptr;
    bool m_initialized = false;
};

