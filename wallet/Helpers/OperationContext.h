/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef OPERATION_CONTEXT_H
#define OPERATION_CONTEXT_H

#include <QString>
#include <QVariantMap>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"

/**
 * @brief Complete operation context - everything needed to restore/execute a command
 * 
 * This is the single source of truth for queued operations:
 * - Serialized to disk for persistence
 * - Restored on app restart
 * - Session looked up by sessionId on restore
 * 
 * IMPORTANT: Separation of concerns:
 * 
 * 1. bootstrapParams: Original immutable parameters from the user/dApp
 *    - What the user/dApp explicitly requested
 *    - Never modified after creation
 * 
 * 2. effectiveParams: bootstrapParams + default values (fee, walletAddress, etc.)
 *    - These are the actual parameters used for transaction execution
 *    - Shown to user in approval UI
 *    - Persisted for queue recovery
 * 
 * 3. Routing context: nodeUrl, nodeMode
 *    - Affects how command is sent to node
 *    - Not part of transaction params themselves
 * 
 * 4. Service/management data: queueHash, sessionId, timestamps, etc.
 *    - For queue management and tracking
 */
struct OperationContext {
    // === Command identity ===
    QString commandName;            ///< Class name for factory (e.g., "DapTxCreate")
    QVariantMap bootstrapParams;    ///< Original params from user/dApp (immutable)
    QVariantMap effectiveParams;    ///< Bootstrap + defaults - for execution & UI display
    
    // === Queue management ===
    QString queueHash;          ///< Unique operation ID
    qint64 createdAt = 0;       ///< Unix timestamp when queued
    
    // === Session tracking ===
    QString sessionId;          ///< Session ID for lookup on restore
    
    // === Execution result ===
    QString txHash;             ///< Transaction hash from node (after execution)
    bool isExecuting = false;   ///< Currently being executed
    
    // === Service flags (affect execution logic, not tx params) ===
    bool needsSign = true;      ///< Whether wallet needs signing
    QString walletPath;         ///< Path to wallet file for signing
    QString walletAddress;      ///< Wallet address (key for queue, used by composer)
    QString nativeTicker;       ///< Native token ticker (for fee display in UI)
    
    // === Network fee data (runtime, cannot be changed by user) ===
    QString feeNet;             ///< Network fee in datoshi (set by network)
    QString feeNetAddr;         ///< Network fee address (set by network)
    
    // === Routing context (how to send, not what to send) ===
    QString nodeUrl;            ///< Node URL for command routing
    QString nodeMode;           ///< Node connection mode
    QString dataPath;           ///< Data path for transaction files (debug/temp)
    
    // === Request tracking ===
    QString requestId;
    qint64 startTime = 0;
    
    /// Serialize to JSON for disk storage
    QJsonObject toJson() const;
    
    /// Restore from JSON
    static OperationContext fromJson(const QJsonObject& json);
    
    /// Serialize to QVariantMap for technical view (UI display)
    /// Note: commandName is intentionally excluded - it's shown at top level
    QVariantMap toVariantMap() const {
        QVariantMap result;
        // commandName excluded - already in parent "command" field
        if (!bootstrapParams.isEmpty()) result["bootstrapParams"] = bootstrapParams;
        if (!effectiveParams.isEmpty()) result["effectiveParams"] = effectiveParams;
        if (!queueHash.isEmpty()) result["queueHash"] = queueHash;
        if (createdAt > 0) result["createdAt"] = createdAt;
        if (!sessionId.isEmpty()) result["sessionId"] = sessionId;
        if (!txHash.isEmpty()) result["txHash"] = txHash;
        result["needsSign"] = needsSign;
        if (!walletPath.isEmpty()) result["walletPath"] = walletPath;
        if (!walletAddress.isEmpty()) result["walletAddress"] = walletAddress;
        if (!nativeTicker.isEmpty()) result["nativeTicker"] = nativeTicker;
        if (!feeNet.isEmpty()) result["feeNet"] = feeNet;
        if (!feeNetAddr.isEmpty()) result["feeNetAddr"] = feeNetAddr;
        if (!nodeUrl.isEmpty()) result["nodeUrl"] = nodeUrl;
        if (!nodeMode.isEmpty()) result["nodeMode"] = nodeMode;
        if (!dataPath.isEmpty()) result["dataPath"] = dataPath;
        if (!requestId.isEmpty()) result["requestId"] = requestId;
        if (startTime > 0) result["startTime"] = startTime;
        return result;
    }
    
    /// Check if context has any data
    bool isEmpty() const {
        return commandName.isEmpty() && queueHash.isEmpty();
    }
    
    /// Check if ready to execute (has all required data)
    bool isValid() const {
        return !commandName.isEmpty() && !queueHash.isEmpty() && !sessionId.isEmpty();
    }
};

#endif // OPERATION_CONTEXT_H

