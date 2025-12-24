/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QString>
#include "Helpers/CommandKeys.h"

/**
 * @brief Node configuration for command routing
 * 
 * This struct holds all information needed to route commands to the appropriate node:
 * - LOCAL mode: commands executed via CLI (nodeUrl is empty or "local")
 * - REMOTE mode: commands sent to remote node via HTTP (nodeUrl contains address)
 * - LIGHT mode: commands sent to light node via HTTP (nodeUrl contains address)
 * 
 * NodeConfig is the single source of truth for node routing in cellframe-ui-sdk.
 * It should be provided by the application layer (CellframeWallet) and propagated
 * to all managers and commands via DapDataManager.
 */
struct NodeConfig {
    QString nodeUrl;   ///< Node URL for remote/light modes, empty for local
    QString nodeMode;  ///< Mode string: "local", "remote", "light" (see Dap::NodeMode)
    
    /**
     * @brief Check if config is valid for command execution
     */
    bool isValid() const {
        // For local mode, nodeUrl can be empty
        if (nodeMode == Dap::NodeMode::LOCAL_MODE) {
            return true;
        }
        // For remote/light modes, nodeUrl is required
        return !nodeUrl.isEmpty() && !nodeMode.isEmpty();
    }
    
    /**
     * @brief Check if this is local node mode
     */
    bool isLocal() const {
        return nodeMode == Dap::NodeMode::LOCAL_MODE;
    }
    
    /**
     * @brief Check if this is remote node mode
     */
    bool isRemote() const {
        return nodeMode == Dap::NodeMode::REMOTE_MODE;
    }
    
    /**
     * @brief Check if this is light node mode
     */
    bool isLight() const {
        return nodeMode == Dap::NodeMode::LIGHT_MODE;
    }
    
    /**
     * @brief Create config for local node
     */
    static NodeConfig local() {
        return {Dap::NodeMode::LOCAL_MODE, Dap::NodeMode::LOCAL_MODE};
    }
    
    /**
     * @brief Create config for remote node
     */
    static NodeConfig remote(const QString& url) {
        return {url, Dap::NodeMode::REMOTE_MODE};
    }
    
    /**
     * @brief Create config for light node
     */
    static NodeConfig light(const QString& url) {
        return {url, Dap::NodeMode::LIGHT_MODE};
    }
    
    bool operator==(const NodeConfig& other) const {
        return nodeUrl == other.nodeUrl && nodeMode == other.nodeMode;
    }
    
    bool operator!=(const NodeConfig& other) const {
        return !(*this == other);
    }
};

