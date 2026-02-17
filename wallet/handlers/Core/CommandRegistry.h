/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_REGISTRY_H
#define COMMAND_REGISTRY_H

#include "ICommandDescriptor.h"
#include <QObject>
#include <QMap>
#include <map>
#include <memory>

namespace CommandExecution {

/**
 * @brief Central registry for all command descriptors
 * 
 * Maintains a registry of all commands that can be executed through
 * the unified dispatcher. Provides lookup by name and alias.
 * 
 * Commands are registered in two ways:
 * 1. Automatically via REGISTER_COMMAND_DESCRIPTOR macro
 * 2. Manually via registerCommand() during initialization
 * 
 * Usage:
 * @code
 * // Register command with full metadata
 * CommandRegistry::instance()->registerCommand(
 *     std::make_unique<CommandDescriptor>(
 *         "DapTxCreate",
 *         CommandType::Write,
 *         "transaction",
 *         ApprovalRequirement::Optional,
 *         "Create and send a transaction"
 *     )
 * );
 * 
 * // Quick registration for read-only commands
 * CommandRegistry::instance()->registerReadCommand("DapGetWalletInfoCommand", "wallet");
 * 
 * // Lookup
 * auto desc = CommandRegistry::instance()->findCommand("DapTxCreate");
 * if (desc && desc->type() == CommandType::Write) {
 *     // Handle write command
 * }
 * @endcode
 */
class CommandRegistry : public QObject {
    Q_OBJECT

public:
    static CommandRegistry* instance();
    
    /**
     * @brief Register a command descriptor
     * @param descriptor Command descriptor (ownership transferred)
     */
    void registerCommand(std::unique_ptr<ICommandDescriptor> descriptor);
    
    /**
     * @brief Quick registration for read-only commands
     * @param name Command class name
     * @param category Command category
     * @param description Optional description
     */
    void registerReadCommand(const QString& name, 
                             const QString& category = "general",
                             const QString& description = QString());
    
    /**
     * @brief Quick registration for write commands with default approval
     * @param name Command class name
     * @param category Command category
     * @param description Optional description
     * @param useQueue Whether to use transaction queue (default true)
     */
    void registerWriteCommand(const QString& name,
                              const QString& category = "general",
                              const QString& description = QString(),
                              bool useQueue = true);
    
    /**
     * @brief Find command by name or alias
     * @param nameOrAlias Command name or one of its aliases
     * @return Pointer to descriptor or nullptr if not found
     */
    const ICommandDescriptor* findCommand(const QString& nameOrAlias) const;
    
    /**
     * @brief Get all registered command names
     */
    QStringList getAllCommandNames() const;
    
    /**
     * @brief Get commands by category
     */
    QList<const ICommandDescriptor*> getCommandsByCategory(const QString& category) const;
    
    /**
     * @brief Get commands by type
     */
    QList<const ICommandDescriptor*> getCommandsByType(CommandType type) const;
    
    /**
     * @brief Check if command is registered
     */
    bool isRegistered(const QString& nameOrAlias) const;
    
    /**
     * @brief Resolve alias to canonical command name
     * @return Canonical name or empty string if not found
     */
    QString resolveAlias(const QString& alias) const;

private:
    CommandRegistry() = default;
    
    // name -> descriptor (std::map supports move-only types)
    std::map<QString, std::unique_ptr<ICommandDescriptor>> m_commands;
    
    // alias -> canonical name
    QMap<QString, QString> m_aliases;
};

/**
 * @brief Auto-registration helper template
 */
template<typename DescriptorType>
class CommandAutoRegistrar {
public:
    CommandAutoRegistrar() {
        CommandRegistry::instance()->registerCommand(std::make_unique<DescriptorType>());
    }
};

/**
 * @brief Macro for auto-registering command descriptors
 * 
 * Usage:
 * @code
 * // In .cpp file:
 * class MyCommandDescriptor : public ICommandDescriptor {
 *     // ... implementation
 * };
 * REGISTER_COMMAND_DESCRIPTOR(MyCommandDescriptor)
 * @endcode
 */
#define REGISTER_COMMAND_DESCRIPTOR(ClassName) \
    static CommandExecution::CommandAutoRegistrar<ClassName> s_##ClassName##_registrar;

/**
 * @brief Macro for quick read command registration
 * 
 * Usage:
 * @code
 * // In command .cpp file after implementation:
 * REGISTER_READ_COMMAND("DapGetWalletInfoCommand", "wallet", "Get wallet information")
 * @endcode
 */
#define REGISTER_READ_COMMAND(name, category, description) \
    namespace { \
        static struct name##_ReadRegistrar { \
            name##_ReadRegistrar() { \
                CommandExecution::CommandRegistry::instance()->registerReadCommand(name, category, description); \
            } \
        } s_##name##_read_registrar; \
    }

/**
 * @brief Macro for quick write command registration
 */
#define REGISTER_WRITE_COMMAND(name, category, description) \
    namespace { \
        static struct name##_WriteRegistrar { \
            name##_WriteRegistrar() { \
                CommandExecution::CommandRegistry::instance()->registerWriteCommand(name, category, description); \
            } \
        } s_##name##_write_registrar; \
    }

} // namespace CommandExecution

#endif // COMMAND_REGISTRY_H

