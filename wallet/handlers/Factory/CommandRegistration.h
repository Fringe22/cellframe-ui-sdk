/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_REGISTRATION_H
#define COMMAND_REGISTRATION_H

#include "Core/ICommandDescriptor.h"
#include "Core/CommandRegistry.h"
#include "DapWorkerFactory.h"

/**
 * @brief Unified command registration system
 * 
 * This header provides macros that register commands in BOTH:
 * 1. DapWorkerFactory (for command creation)
 * 2. CommandRegistry (for metadata)
 * 
 * This ensures consistency between the two registries.
 * 
 * Usage:
 * @code
 * // In command .cpp file:
 * 
 * // Read command - no approval needed
 * REGISTER_COMMAND_READ(DapGetWalletInfoCommand, "wallet")
 * 
 * // Write command - uses transaction queue, optional approval
 * REGISTER_COMMAND_WRITE(DapTxCreate, "transaction")
 * 
 * // Write command without queue (e.g., certificate operations)
 * REGISTER_COMMAND_WRITE_NO_QUEUE(DapCertCreate, "certificate")
 * 
 * // Full control - custom descriptor
 * REGISTER_COMMAND_FULL(MyCommand, MyCommandDescriptor)
 * @endcode
 */

namespace CommandExecution {

/**
 * @brief Helper for unified registration
 */
template<typename CommandClass>
class UnifiedCommandRegistrar {
public:
    UnifiedCommandRegistrar(const QString& name, 
                            CommandType type,
                            const QString& category,
                            ApprovalRequirement approval = ApprovalRequirement::Optional,
                            const QString& description = QString(),
                            bool useQueue = true) {
        // Register in DapWorkerFactory
        DapWorkerFactory::instance()->registerWorker(name, 
            [](const QString& serviceName, QObject* helper) -> DapAbstractCommand* {
                return new CommandClass(serviceName, helper);
            });
        
        // Register metadata in CommandRegistry
        CommandRegistry::instance()->registerCommand(
            std::make_unique<CommandDescriptor>(
                name, type, category, approval, description, QStringList{}, useQueue
            )
        );
    }
};

} // namespace CommandExecution

/**
 * @brief Register a read-only command (no approval, no queue)
 * @param ClassName The DapAbstractCommand subclass
 * @param category Command category string
 */
#define REGISTER_COMMAND_READ(ClassName, category) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Read, \
                category, \
                CommandExecution::ApprovalRequirement::None \
            ); \
    }

/**
 * @brief Register a read-only command with description
 */
#define REGISTER_COMMAND_READ_DESC(ClassName, category, description) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Read, \
                category, \
                CommandExecution::ApprovalRequirement::None, \
                description \
            ); \
    }

/**
 * @brief Register a write command (optional approval, uses queue)
 * @param ClassName The DapAbstractCommand subclass  
 * @param category Command category string
 */
#define REGISTER_COMMAND_WRITE(ClassName, category) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Optional \
            ); \
    }

/**
 * @brief Register a write command with description
 */
#define REGISTER_COMMAND_WRITE_DESC(ClassName, category, description) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Optional, \
                description \
            ); \
    }

/**
 * @brief Register a write command that doesn't use transaction queue
 * @param ClassName The DapAbstractCommand subclass
 * @param category Command category string
 */
#define REGISTER_COMMAND_WRITE_NO_QUEUE(ClassName, category) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Optional, \
                QString(), \
                false \
            ); \
    }

/**
 * @brief Register a write command that doesn't use transaction queue, with description
 */
#define REGISTER_COMMAND_WRITE_NO_QUEUE_DESC(ClassName, category, description) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Optional, \
                description, \
                false \
            ); \
    }

/**
 * @brief Register a write command that ALWAYS requires approval (cannot be auto-approved)
 */
#define REGISTER_COMMAND_WRITE_REQUIRED_APPROVAL(ClassName, category) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Required \
            ); \
    }

/**
 * @brief Register command with custom descriptor
 * @param ClassName The DapAbstractCommand subclass
 * @param DescriptorClass Custom ICommandDescriptor implementation
 */
#define REGISTER_COMMAND_CUSTOM(ClassName, DescriptorClass) \
    namespace { \
        static struct ClassName##_CustomRegistrar { \
            ClassName##_CustomRegistrar() { \
                DapWorkerFactory::instance()->registerWorker(#ClassName, \
                    [](const QString& serviceName, QObject* helper) -> DapAbstractCommand* { \
                        return new ClassName(serviceName, helper); \
                    }); \
                CommandExecution::CommandRegistry::instance()->registerCommand( \
                    std::make_unique<DescriptorClass>()); \
            } \
        } _custom_##ClassName##_registrar; \
    }

/**
 * @brief Legacy macro - registers ONLY in DapWorkerFactory (no metadata)
 * 
 * @deprecated Use REGISTER_COMMAND_READ/WRITE instead for full dispatcher support
 */
#define REGISTER_DAP_COMMAND_LEGACY(ClassName) \
    namespace { \
        static WorkerAutoRegistrar<ClassName> _auto_registrar_##ClassName(#ClassName); \
    }

#endif // COMMAND_REGISTRATION_H
