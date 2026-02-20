/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandRegistry.h"
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "CommandRegistry"

namespace CommandExecution {

CommandRegistry* CommandRegistry::instance()
{
    static CommandRegistry registry;
    return &registry;
}

void CommandRegistry::registerCommand(std::unique_ptr<ICommandDescriptor> descriptor)
{
    if(!descriptor)
    {
        dapWarning() << "[CommandRegistry] Attempted to register null descriptor";
        return;
    }
    
    std::string name = descriptor->commandName();
    
    if(m_commands.find(name) != m_commands.end())
    {
        dapWarning() << "[CommandRegistry] Command already registered:" << name;
        return;
    }
    
    dapInfo() << "[CommandRegistry] Registering command:" << name
              << "type:" << (descriptor->type() == CommandType::Write ? "Write" : "Read")
              << "category:" << descriptor->category();
    
    for(const std::string& alias : descriptor->aliases())
    {
        if(!alias.empty())
        {
            m_aliases[alias] = name;
        }
    }
    
    m_commands[name] = std::move(descriptor);
}

void CommandRegistry::registerReadCommand(const std::string& name,
                                          const std::string& category,
                                          const std::string& description)
{
    registerCommand(std::make_unique<CommandDescriptor>(
        name, CommandType::Read, category,
        ApprovalRequirement::None, description
    ));
}

void CommandRegistry::registerWriteCommand(const std::string& name,
                                           const std::string& category,
                                           const std::string& description,
                                           bool useQueue)
{
    registerCommand(std::make_unique<CommandDescriptor>(
        name, CommandType::Write, category,
        ApprovalRequirement::Optional, std::string{},
        std::vector<std::string>{}, useQueue
    ));
}

const ICommandDescriptor* CommandRegistry::findCommand(const std::string& nameOrAlias) const
{
    auto it = m_commands.find(nameOrAlias);
    if(it != m_commands.end())
    {
        return it->second.get();
    }
    
    auto aliasIt = m_aliases.find(nameOrAlias);
    if(aliasIt != m_aliases.end())
    {
        it = m_commands.find(aliasIt->second);
        if(it != m_commands.end())
        {
            return it->second.get();
        }
    }
    
    return nullptr;
}

std::vector<std::string> CommandRegistry::getAllCommandNames() const
{
    std::vector<std::string> names;
    names.reserve(m_commands.size());
    for(const auto& pair : m_commands)
    {
        names.push_back(pair.first);
    }
    return names;
}

std::vector<const ICommandDescriptor*> CommandRegistry::getCommandsByCategory(const std::string& category) const
{
    std::vector<const ICommandDescriptor*> result;
    for(const auto& pair : m_commands)
    {
        if(pair.second->category() == category)
        {
            result.push_back(pair.second.get());
        }
    }
    return result;
}

std::vector<const ICommandDescriptor*> CommandRegistry::getCommandsByType(CommandType type) const
{
    std::vector<const ICommandDescriptor*> result;
    for(const auto& pair : m_commands)
    {
        if(pair.second->type() == type)
        {
            result.push_back(pair.second.get());
        }
    }
    return result;
}

bool CommandRegistry::isRegistered(const std::string& nameOrAlias) const
{
    return findCommand(nameOrAlias) != nullptr;
}

std::string CommandRegistry::resolveAlias(const std::string& alias) const
{
    auto it = m_aliases.find(alias);
    return (it != m_aliases.end()) ? it->second : std::string{};
}

} // namespace CommandExecution
