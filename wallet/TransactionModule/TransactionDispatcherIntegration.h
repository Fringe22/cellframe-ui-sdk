/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include "DapTransactionUIManager.h"

class DapDataManager;

/**
 * @brief Integrates the transaction module with AppCommandDispatcher
 * 
 * This class bridges the unified command dispatcher with the existing
 * transaction processing infrastructure. It ensures that all write commands
 * (both from UI and Web3) go through the same enrichment and confirmation flow.
 * 
 * Flow:
 * 1. AppCommandDispatcher receives a write command
 * 2. WriteHandler (set by this class) routes to DapTransactionRunner
 * 3. DapTransactionRunner creates processor and calls updateTransactionData()
 * 4. DapTransactionUIManager shows confirmation popup
 * 5. After user confirmation, command is executed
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
