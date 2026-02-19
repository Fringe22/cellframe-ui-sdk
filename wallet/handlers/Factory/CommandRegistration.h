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
 * Registers commands in BOTH:
 * 1. DapWorkerFactory (for command creation)
 * 2. CommandRegistry (for metadata)
 */

namespace CommandExecution {

template<typename CommandClass>
class UnifiedCommandRegistrar {
public:
    UnifiedCommandRegistrar(const QString& name,
                            CommandType type,
                            const QString& category,
                            ApprovalRequirement approval = ApprovalRequirement::Optional,
                            const QString& description = QString(),
                            bool useQueue = true)
    {
        std::string stdName = name.toStdString();
        DapWorkerFactory::instance()->registerWorker(stdName,
            [](const std::string& serviceName) -> DapAbstractCommand* {
                return new CommandClass(serviceName);
            });

        CommandRegistry::instance()->registerCommand(
            std::make_unique<CommandDescriptor>(
                name, type, category, approval, description, QStringList{}, useQueue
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

#define REGISTER_DAP_COMMAND_LEGACY(ClassName) \
    namespace { \
        static DapWorkerAutoRegistrar<ClassName> _auto_registrar_##ClassName(#ClassName); \
    }

#endif // COMMAND_REGISTRATION_H
