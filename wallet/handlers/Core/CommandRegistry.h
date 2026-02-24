/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_REGISTRY_H
#define COMMAND_REGISTRY_H

#include "ICommandDescriptor.h"
#include <map>
#include <memory>

namespace CommandExecution {

/**
 * @brief Central registry for all command descriptors
 * 
 * Maintains a registry of all commands that can be executed through
 * the unified dispatcher. Provides lookup by name and alias.
 * 
 * Usage:
 * @code
 * CommandRegistry::instance()->registerCommand(
 *     std::make_unique<CommandDescriptor>(
 *         "DapTxCreate", CommandType::Write, "transaction",
 *         ApprovalRequirement::Optional, "Create and send a transaction"
 *     )
 * );
 * 
 * auto desc = CommandRegistry::instance()->findCommand("DapTxCreate");
 * if(desc && desc->type() == CommandType::Write) { ... }
 * @endcode
 */
class CommandRegistry
{
public:
    static CommandRegistry* instance();
    
    void registerCommand(std::unique_ptr<ICommandDescriptor> descriptor);
    
    void registerReadCommand(const std::string& name,
                             const std::string& category = "general",
                             const std::string& description = {});
    
    void registerWriteCommand(const std::string& name,
                              const std::string& category = "general",
                              const std::string& description = {},
                              bool useQueue = true);
    
    const ICommandDescriptor* findCommand(const std::string& nameOrAlias) const;
    
    std::vector<std::string> getAllCommandNames() const;
    
    std::vector<const ICommandDescriptor*> getCommandsByCategory(const std::string& category) const;
    
    std::vector<const ICommandDescriptor*> getCommandsByType(CommandType type) const;
    
    bool isRegistered(const std::string& nameOrAlias) const;
    
    std::string resolveAlias(const std::string& alias) const;

private:
    CommandRegistry() = default;
    
    std::map<std::string, std::unique_ptr<ICommandDescriptor>> m_commands;
    std::map<std::string, std::string> m_aliases;
};

/**
 * @brief Auto-registration helper template
 */
template<typename DescriptorType>
class CommandAutoRegistrar
{
public:
    CommandAutoRegistrar()
    {
        CommandRegistry::instance()->registerCommand(std::make_unique<DescriptorType>());
    }
};

#define REGISTER_COMMAND_DESCRIPTOR(ClassName) \
    static CommandExecution::CommandAutoRegistrar<ClassName> s_##ClassName##_registrar;

} // namespace CommandExecution

#endif // COMMAND_REGISTRY_H

