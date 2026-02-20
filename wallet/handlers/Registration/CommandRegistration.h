/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_REGISTRATION_H
#define COMMAND_REGISTRATION_H

#include <string>
#include "Core/ICommandDescriptor.h"
#include "Core/CommandRegistry.h"
#include "DapWorkerFactory.h"

/**
 * @brief Unified command registration system
 *
 * Registers commands in BOTH:
 * 1. DapWorkerFactory (for command creation)
 * 2. CommandRegistry (for metadata)
 */

namespace CommandExecution {

template<typename CommandClass>
class UnifiedCommandRegistrar
{
public:
    UnifiedCommandRegistrar(const std::string& name,
                            CommandType type,
                            const std::string& category,
                            ApprovalRequirement approval = ApprovalRequirement::Optional,
                            const std::string& description = {},
                            bool useQueue = true)
    {
        DapWorkerFactory::instance()->registerWorker(name,
            [](const std::string& serviceName) -> DapAbstractCommand*
            {
                return new CommandClass(serviceName);
            });

        CommandRegistry::instance()->registerCommand(
            std::make_unique<CommandDescriptor>(
                name, type, category, approval, description,
                std::vector<std::string>{}, useQueue
            )
        );
    }
};

} // namespace CommandExecution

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

#define REGISTER_COMMAND_WRITE_NO_QUEUE(ClassName, category) \
    namespace { \
        static CommandExecution::UnifiedCommandRegistrar<ClassName> \
            _unified_##ClassName##_registrar( \
                #ClassName, \
                CommandExecution::CommandType::Write, \
                category, \
                CommandExecution::ApprovalRequirement::Optional, \
                std::string(), \
                false \
            ); \
    }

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

#define REGISTER_COMMAND_CUSTOM(ClassName, DescriptorClass) \
    namespace { \
        static struct ClassName##_CustomRegistrar { \
            ClassName##_CustomRegistrar() { \
                DapWorkerFactory::instance()->registerWorker(#ClassName, \
                    [](const std::string& serviceName) -> DapAbstractCommand* { \
                        return new ClassName(serviceName); \
                    }); \
                CommandExecution::CommandRegistry::instance()->registerCommand( \
                    std::make_unique<DescriptorClass>()); \
            } \
        } _custom_##ClassName##_registrar; \
    }

#endif // COMMAND_REGISTRATION_H
