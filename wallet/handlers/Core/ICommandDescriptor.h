/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef ICOMMAND_DESCRIPTOR_H
#define ICOMMAND_DESCRIPTOR_H

#include <string>
#include <vector>

namespace CommandExecution {

/**
 * @brief Command execution type
 * 
 * Defines whether a command modifies blockchain state (Write)
 * or only reads data (Read). This affects:
 * - Whether user confirmation is required (can be overridden by quotas)
 * - Whether transaction queue should be used
 * - Default approval requirements
 */
enum class CommandType {
    Read,   ///< Read-only command, no state modification
    Write   ///< Write command, modifies blockchain state (transactions)
};

/**
 * @brief Approval requirement for command execution
 */
enum class ApprovalRequirement {
    None,       ///< No approval required (typically Read commands)
    Optional,   ///< Approval can be skipped by session quotas
    Required    ///< Always requires user approval
};

/**
 * @brief Interface describing command metadata
 * 
 * Every command that can be executed through the dispatcher
 * must provide this metadata. For DapAbstractCommand subclasses,
 * this can be registered separately. For Web3Method, the method
 * itself implements this interface.
 * 
 * The descriptor defines:
 * - Command identification (name, aliases)
 * - Execution type (read/write)
 * - Approval requirements
 * - Category for grouping
 * - Human-readable description
 */
class ICommandDescriptor {
public:
    virtual ~ICommandDescriptor() = default;
    
    /**
     * @brief Primary command name (unique identifier)
     * 
     * For DapAbstractCommand: class name (e.g., "DapTxCreate")
     * For Web3Method: method name (e.g., "cellframe_sendTransaction")
     */
    virtual std::string commandName() const = 0;
    
    /**
     * @brief Alternative names for the command
     * 
     * Allows backward compatibility and aliasing.
     * E.g., "SendTransaction" -> "cellframe_sendTransaction"
     */
    virtual std::vector<std::string> aliases() const { return {}; }
    
    /**
     * @brief Command execution type (Read/Write)
     * 
     * Write commands may require user confirmation and
     * should use transaction queue.
     */
    virtual CommandType type() const = 0;
    
    /**
     * @brief Default approval requirement
     * 
     * Sessions can override Optional requirements via quotas.
     * Required approvals cannot be bypassed.
     */
    virtual ApprovalRequirement approvalRequirement() const {
        return type() == CommandType::Write 
            ? ApprovalRequirement::Optional 
            : ApprovalRequirement::None;
    }
    
    /**
     * @brief Command category for grouping
     * 
     * Used for UI organization and permission grouping.
     * Examples: "wallet", "transaction", "network", "certificate"
     */
    virtual std::string category() const { return "general"; }
    
    /**
     * @brief Human-readable description
     */
    virtual std::string description() const { return {}; }
    
    /**
     * @brief Check if command should use transaction queue
     * 
     * By default, Write commands use queue to prevent UTxO conflicts.
     * Some write commands may not need queue (e.g., certificate operations).
     */
    virtual bool usesTransactionQueue() const {
        return type() == CommandType::Write;
    }
    
    /**
     * @brief Check if command requires data enrichment
     * 
     * If true, the dispatcher will run enrichment (fee, wallet address, etc.)
     * before presenting to user for approval.
     */
    virtual bool requiresEnrichment() const {
        return type() == CommandType::Write;
    }
    
    /**
     * @brief Get the underlying DapAbstractCommand class name
     * 
     * For Web3Method, this returns commandClass().
     * For native commands, returns the command name itself.
     */
    virtual std::string workerClassName() const { return commandName(); }
};

/**
 * @brief Helper class for creating command descriptors from static data
 * 
 * Used for registering DapAbstractCommand subclasses that don't
 * implement ICommandDescriptor directly.
 */
class CommandDescriptor : public ICommandDescriptor {
public:
    CommandDescriptor(
        const std::string& name,
        CommandType type,
        const std::string& category = "general",
        ApprovalRequirement approval = ApprovalRequirement::Optional,
        const std::string& description = {},
        const std::vector<std::string>& aliases = {},
        bool useQueue = true,
        bool enrichment = true
    ) : m_name(name)
      , m_type(type)
      , m_category(category)
      , m_approval(approval)
      , m_description(description)
      , m_aliases(aliases)
      , m_useQueue(useQueue)
      , m_enrichment(enrichment)
    {}
    
    std::string commandName() const override { return m_name; }
    std::vector<std::string> aliases() const override { return m_aliases; }
    CommandType type() const override { return m_type; }
    ApprovalRequirement approvalRequirement() const override { return m_approval; }
    std::string category() const override { return m_category; }
    std::string description() const override { return m_description; }
    bool usesTransactionQueue() const override { return m_useQueue && m_type == CommandType::Write; }
    bool requiresEnrichment() const override { return m_enrichment && m_type == CommandType::Write; }
    
private:
    std::string m_name;
    CommandType m_type;
    std::string m_category;
    ApprovalRequirement m_approval;
    std::string m_description;
    std::vector<std::string> m_aliases;
    bool m_useQueue;
    bool m_enrichment;
};

} // namespace CommandExecution

#endif // ICOMMAND_DESCRIPTOR_H

