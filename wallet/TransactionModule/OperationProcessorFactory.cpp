/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "OperationProcessorFactory.h"
#include "ReadOperationProcessor.h"
#include "QueuedWriteProcessor.h"
#include "NoQueueWriteProcessor.h"

#include <QDebug>

#define LOG_TAG "[OperationProcessorFactory]"

OperationType OperationProcessorFactory::determineType(
    const CommandExecution::ICommandDescriptor* descriptor)
{
    Q_ASSERT_X(descriptor, "OperationProcessorFactory::determineType", 
               "Descriptor is required for all commands");
    
    if (descriptor->type() == CommandExecution::CommandType::Read) {
        return OperationType::Read;
    }
    
    // Write command - check queue usage
    return descriptor->usesTransactionQueue() 
        ? OperationType::WriteQueued 
        : OperationType::WriteNoQueue;
}

std::unique_ptr<IOperationProcessor> OperationProcessorFactory::create(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig)
{
    OperationType type = determineType(descriptor);
    
    qInfo() << LOG_TAG << "Creating processor for:" << request.commandName
            << "type:" << static_cast<int>(type);
    
    switch (type) {
        case OperationType::Read:
            return createReadProcessor(request, descriptor, nodeConfig);
            
        case OperationType::WriteQueued:
            return createQueuedWriteProcessor(request, descriptor, nodeConfig);
            
        case OperationType::WriteNoQueue:
            return createNoQueueWriteProcessor(request, descriptor, nodeConfig);
    }
    
    Q_UNREACHABLE();
    return nullptr;
}

std::unique_ptr<IOperationProcessor> OperationProcessorFactory::createReadProcessor(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig)
{
    return std::make_unique<ReadOperationProcessor>(request, descriptor, nodeConfig);
}

std::unique_ptr<IOperationProcessor> OperationProcessorFactory::createQueuedWriteProcessor(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig)
{
    return std::make_unique<QueuedWriteProcessor>(request, descriptor, nodeConfig);
}

std::unique_ptr<IOperationProcessor> OperationProcessorFactory::createNoQueueWriteProcessor(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig)
{
    return std::make_unique<NoQueueWriteProcessor>(request, descriptor, nodeConfig);
}
