/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IOperationProcessor.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include "DataManager/NodeConfig.h"
#include <memory>

/**
 * @brief Factory for creating appropriate operation processors
 * 
 * Determines the correct processor type based on command descriptor:
 * - CommandType::Read → ReadOperationProcessor
 * - CommandType::Write + usesQueue → QueuedWriteProcessor  
 * - CommandType::Write + !usesQueue → NoQueueWriteProcessor
 * 
 * Single responsibility: create the right processor for the command.
 */
class OperationProcessorFactory {
public:
    /**
     * @brief Create processor for command request
     * 
     * @param request Command request with params and callbacks
     * @param descriptor Command metadata (type, queue usage)
     * @param nodeConfig Node configuration for routing
     * @return Unique pointer to processor (never null)
     */
    static std::unique_ptr<IOperationProcessor> create(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig
    );
    
    /**
     * @brief Determine operation type from descriptor
     */
    static OperationType determineType(const CommandExecution::ICommandDescriptor* descriptor);
    
private:
    static std::unique_ptr<IOperationProcessor> createReadProcessor(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig
    );
    
    static std::unique_ptr<IOperationProcessor> createQueuedWriteProcessor(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig
    );
    
    static std::unique_ptr<IOperationProcessor> createNoQueueWriteProcessor(
        const CommandExecution::CommandRequest& request,
        const CommandExecution::ICommandDescriptor* descriptor,
        const NodeConfig& nodeConfig
    );
};

