/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef I_NODE_CONFIG_PROVIDER_H
#define I_NODE_CONFIG_PROVIDER_H

#include <QString>

// Forward declaration to avoid including full NodeConfig.h
struct NodeConfig;

namespace CommandExecution {

/**
 * @brief Interface for providing node configuration
 * 
 * Abstracts the source of node configuration to avoid
 * circular dependencies between modules.
 * 
 * Implementations should return ::NodeConfig from DataManager/NodeConfig.h
 */
class INodeConfigProvider {
public:
    virtual ~INodeConfigProvider() = default;
    
    /**
     * @brief Get current node configuration
     * @return Current NodeConfig with URL and mode
     */
    virtual const NodeConfig& nodeConfig() const = 0;
};

} // namespace CommandExecution

#endif // I_NODE_CONFIG_PROVIDER_H

