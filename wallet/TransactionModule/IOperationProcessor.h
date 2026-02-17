/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QVariantMap>
#include <QString>
#include <functional>
#include "handlers/Core/OperationContext.h"

namespace CommandExecution {
    class IExecutionSession;
}

class DapDataManager;

/**
 * @brief Operation type for routing and UI differentiation
 */
enum class OperationType {
    Read,           ///< Read operation - no blockchain state change
    WriteQueued,    ///< Write operation that uses transaction queue
    WriteNoQueue    ///< Write operation without queue (certs, wallet ops)
};

/**
 * @brief Execution result with error handling
 */
struct ExecutionResult {
    bool success = false;
    QVariant data;
    int errorCode = 0;
    QString errorMessage;
    
    static ExecutionResult ok(const QVariant& resultData) {
        return {true, resultData, 0, QString()};
    }
    
    static ExecutionResult error(int code, const QString& msg) {
        return {false, QVariant(), code, msg};
    }
};

/**
 * @brief Unified operation processor interface with full lifecycle
 * 
 * Lifecycle:
 *   1. create(request, descriptor) - factory creates appropriate type
 *   2. prepare(dataManager) - enrichment (fee, wallet address, etc.)
 *   3. execute(callback) - runs the operation
 * 
 * All operation types (Read, WriteQueued, WriteNoQueue) implement
 * this interface with type-specific behavior.
 * 
 * Routing:
 * - Read operations: no enrichment, direct execution
 * - WriteQueued: enrichment required, uses transaction queue
 * - WriteNoQueue: no enrichment, direct execution (certs, wallet ops)
 */
class IOperationProcessor {
public:
    using ResultCallback = std::function<void(const ExecutionResult&)>;
    
    virtual ~IOperationProcessor() = default;
    
    // ==================== Identity ====================
    
    /// Command being executed (e.g., "DapTxCreate", "DapGetWalletInfo")
    virtual QString commandName() const = 0;
    
    /// Operation type for routing decisions
    virtual OperationType operationType() const = 0;
    
    /// Human-readable operation description for logs
    virtual QString displayName() const { return commandName(); }
    
    // ==================== Parameters ====================
    
    /// Original user parameters (immutable)
    virtual QVariantMap userParams() const = 0;
    
    /// Effective parameters after enrichment (fee, wallet address, etc.)
    virtual QVariantMap effectiveParams() const = 0;
    
    /// Full operation context (routing, session, timestamps)
    virtual const OperationContext& operationContext() const = 0;
    
    /// Session context (for permission checks, quota tracking)
    virtual CommandExecution::IExecutionSession* session() const = 0;
    
    // ==================== Lifecycle ====================
    
    /**
     * @brief Prepare operation - enrichment phase
     * 
     * Called before approval or execution.
     * For WriteQueued: enriches with fee, wallet address, path
     * For Read/WriteNoQueue: typically no-op
     * 
     * @param dataManager Data manager for enrichment
     * @return true if preparation succeeded
     */
    virtual bool prepare(DapDataManager* dataManager) { 
        Q_UNUSED(dataManager); 
        return true; 
    }
    
    /**
     * @brief Check if operation is ready for execution
     * 
     * After prepare(), this should return true.
     */
    virtual bool isReady() const { return true; }
    
    /**
     * @brief Get last error if prepare() or execute() failed
     */
    virtual QString lastError() const { return QString(); }
    
    /**
     * @brief Execute the operation
     * 
     * Called after user approval or directly if auto-approved.
     * 
     * @param callback Result callback (success or error)
     */
    virtual void execute(ResultCallback callback) = 0;
    
    /**
     * @brief Cancel the operation
     * 
     * Called when user rejects or timeout occurs.
     */
    virtual void cancel(const QString& reason = QString()) = 0;
    
    // ==================== UI Integration ====================
    
    /**
     * @brief Handle user's approval decision (legacy interface)
     * 
     * Default implementation calls execute() on approval, cancel() on rejection.
     * 
     * @param approved true if user approved, false if rejected
     */
    virtual void handleUserConfirmation(bool approved) {
        if (approved) {
            execute([](const ExecutionResult&) {});
        } else {
            cancel("User rejected");
        }
    }
    
    /**
     * @brief Get data for approval UI
     * 
     * Returns formatted data for QML approval popup.
     * Default implementation uses UIFormatter system.
     */
    virtual QVariantMap uiDisplayData() const { return QVariantMap(); }
    
    // ==================== QObject Bridge ====================
    
    /// Get QObject pointer for signal connections (if available)
    virtual QObject* asQObject() { return nullptr; }
};
