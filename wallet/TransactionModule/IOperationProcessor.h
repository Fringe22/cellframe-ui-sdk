/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QVariantMap>
#include <QString>

namespace CommandExecution {
    class IExecutionSession;
}

/**
 * @brief Operation type for UI differentiation
 */
enum class OperationType {
    Read,   ///< Read operation (e.g., reading sensitive data)
    Write   ///< Write operation (transaction)
};

/**
 * @brief Base interface for all operations that may need user approval
 * 
 * This abstraction allows both read and write operations to go through
 * the same UI approval flow via DapOperationUIManager.
 */
class IOperationProcessor {
public:
    virtual ~IOperationProcessor() = default;
    
    /// Command being executed
    virtual QString commandName() const = 0;
    
    /// Original user parameters (immutable)
    virtual QVariantMap userParams() const = 0;
    
    /// Session context
    virtual CommandExecution::IExecutionSession* session() const = 0;
    
    /// Format data for UI popup display
    virtual QVariantMap formatOperationInfo() = 0;
    
    /// Handle user's approval decision
    virtual void handleUserConfirmation(bool approved) = 0;
    
    /// Operation type for UI differentiation
    virtual OperationType operationType() const = 0;
    
    /// Get QObject pointer for signal connections (if available)
    virtual QObject* asQObject() { return nullptr; }
};

