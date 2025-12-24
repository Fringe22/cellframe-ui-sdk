/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include "DapOperationUIManager.h"

class DapDataManager;

/**
 * @brief Integrates operation module with AppCommandDispatcher
 * 
 * This class bridges the unified command dispatcher with the operation
 * processing infrastructure. It registers handlers that route commands
 * based on QuotaDecision:
 * 
 * Write Flow:
 * 1. AppCommandDispatcher receives write command, calls session.checkQuotas()
 * 2. WriteHandler routes to OperationRouter with QuotaDecision
 * 3. OperationRouter creates processor via factory
 * 4. Based on QuotaDecision:
 *    - ApprovalRequired: DapOperationUIManager shows confirmation popup
 *    - AutoApproved: execute directly
 * 5. Command is executed after confirmation (or immediately)
 * 
 * Read Flow:
 * 1. AppCommandDispatcher receives read command, calls session.checkQuotas()
 * 2. ReadHandler routes to OperationRouter with QuotaDecision
 * 3. Based on QuotaDecision:
 *    - ApprovalRequired: DapReadOperationProcessor + UI confirmation
 *    - AutoApproved: DapTaskRunner executes directly
 */
class TransactionDispatcherIntegration : public QObject
{
    Q_OBJECT
    
public:
    static TransactionDispatcherIntegration* instance();
    
    /**
     * @brief Initialize the integration
     * @param dataManager Data manager for enrichment (fee, wallet info, etc.)
     * 
     * Must be called during application startup, before any Web3 requests.
     */
    void initialize(DapDataManager* dataManager);
    
    bool isInitialized() const { return m_initialized; }
    
private:
    explicit TransactionDispatcherIntegration(QObject* parent = nullptr);
    
    static TransactionDispatcherIntegration* s_instance;
    DapDataManager* m_dataManager = nullptr;
    bool m_initialized = false;
};
