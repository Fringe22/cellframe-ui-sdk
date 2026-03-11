/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef OPERATION_CONTEXT_H
#define OPERATION_CONTEXT_H

#include <string>
#include <map>
#include <cstdint>
#include "DapRequestTypes.h"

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
struct OperationContext
{
    // === Command identity ===
    std::string commandName;            ///< Class name for factory (e.g., "DapTxCreate")
    Dap::ParamMap bootstrapParams;      ///< Original params from user/dApp (immutable)
    Dap::ParamMap effectiveParams;      ///< Bootstrap + defaults - for execution & UI display

    // === Queue management ===
    std::string queueHash;              ///< Unique operation ID
    int64_t createdAt = 0;              ///< Unix timestamp when queued

    // === Session tracking ===
    std::string sessionId;              ///< Session ID for lookup on restore

    // === Execution result ===
    std::string txHash;                 ///< Transaction hash from node (after execution)
    bool isExecuting = false;           ///< Currently being executed

    // === Service flags (affect execution logic, not tx params) ===
    bool needsSign = true;              ///< Whether wallet needs signing
    std::string walletPath;             ///< Path to wallet file for signing
    std::string walletAddress;          ///< Wallet address (key for queue, used by composer)
    std::string nativeTicker;           ///< Native token ticker (for fee display in UI)

    // === Network fee data (runtime, cannot be changed by user) ===
    std::string feeNet;                 ///< Network fee in datoshi (set by network)
    std::string feeNetAddr;             ///< Network fee address (set by network)

    // === Routing context (how to send, not what to send) ===
    std::string nodeUrl;                ///< Node URL for command routing
    std::string nodeMode;               ///< Node connection mode
    std::string dataPath;               ///< Data path for transaction files (debug/temp)

    // === Request tracking ===
    std::string requestId;
    int64_t startTime = 0;
    
    // === External flag (in-memory only, not persisted) ===
    bool isExternal = false;            ///< True if detected from mempool (another device)

    /// Serialize to JSON string for disk storage
    std::string toJsonString() const;

    /// Restore from JSON string
    static OperationContext fromJsonString(const std::string& jsonStr);

    /// Check if context has any data
    bool isEmpty() const
    {
        return commandName.empty() && queueHash.empty();
    }

    /// Check if ready to execute (has all required data)
    bool isValid() const
    {
        return !commandName.empty() && !queueHash.empty() && !sessionId.empty();
    }
};

#endif // OPERATION_CONTEXT_H
