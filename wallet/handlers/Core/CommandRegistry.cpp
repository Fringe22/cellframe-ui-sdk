/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandRegistry.h"
#include <QDebug>

#define LOG_TAG "[CommandRegistry]"

namespace CommandExecution {

CommandRegistry* CommandRegistry::instance() {
    static CommandRegistry registry;
    return &registry;
}

void CommandRegistry::registerCommand(std::unique_ptr<ICommandDescriptor> descriptor) {
    if (!descriptor) {
        qWarning() << LOG_TAG << "Attempted to register null descriptor";
        return;
    }
    
    QString name = descriptor->commandName();
    
    if (m_commands.find(name) != m_commands.end()) {
        qWarning() << LOG_TAG << "Command already registered:" << name;
        return;
    }
    
    qDebug() << LOG_TAG << "Registering command:" << name 
             << "type:" << (descriptor->type() == CommandType::Write ? "Write" : "Read")
             << "category:" << descriptor->category();
    
    // Register aliases
    for (const QString& alias : descriptor->aliases()) {
        if (!alias.isEmpty()) {
            m_aliases[alias] = name;
            qDebug() << LOG_TAG << "  alias:" << alias;
        }
    }
    
    m_commands[name] = std::move(descriptor);
}

void CommandRegistry::registerReadCommand(const QString& name,
                                          const QString& category,
                                          const QString& description) {
    registerCommand(std::make_unique<CommandDescriptor>(
        name,
        CommandType::Read,
        category,
        ApprovalRequirement::None,
        description
    ));
}

void CommandRegistry::registerWriteCommand(const QString& name,
                                           const QString& category,
                                           const QString& description,
                                           bool useQueue) {
    registerCommand(std::make_unique<CommandDescriptor>(
        name,
        CommandType::Write,
        category,
        ApprovalRequirement::Optional,
        description,
        QStringList{},
        useQueue
    ));
}

const ICommandDescriptor* CommandRegistry::findCommand(const QString& nameOrAlias) const {
    // Try exact match first
    auto it = m_commands.find(nameOrAlias);
    if (it != m_commands.end()) {
        return it->second.get();
    }
    
    // Try alias lookup
    auto aliasIt = m_aliases.find(nameOrAlias);
    if (aliasIt != m_aliases.end()) {
        it = m_commands.find(aliasIt.value());
        if (it != m_commands.end()) {
            return it->second.get();
        }
    }
    
    return nullptr;
}

QStringList CommandRegistry::getAllCommandNames() const {
    QStringList names;
    for (const auto& pair : m_commands) {
        names.append(pair.first);
    }
    return names;
}

QList<const ICommandDescriptor*> CommandRegistry::getCommandsByCategory(const QString& category) const {
    QList<const ICommandDescriptor*> result;
    for (const auto& pair : m_commands) {
        if (pair.second->category() == category) {
            result.append(pair.second.get());
        }
    }
    return result;
}

QList<const ICommandDescriptor*> CommandRegistry::getCommandsByType(CommandType type) const {
    QList<const ICommandDescriptor*> result;
    for (const auto& pair : m_commands) {
        if (pair.second->type() == type) {
            result.append(pair.second.get());
        }
    }
    return result;
}

bool CommandRegistry::isRegistered(const QString& nameOrAlias) const {
    return findCommand(nameOrAlias) != nullptr;
}

QString CommandRegistry::resolveAlias(const QString& alias) const {
    auto it = m_aliases.find(alias);
    return (it != m_aliases.end()) ? it.value() : QString();
}

} // namespace CommandExecution
