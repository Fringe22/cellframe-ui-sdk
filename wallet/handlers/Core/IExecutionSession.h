/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef IEXECUTION_SESSION_H
#define IEXECUTION_SESSION_H

#include "ICommandDescriptor.h"
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <QJsonObject>
#include <memory>

namespace CommandExecution {

class ISessionQuota;

/**
 * @brief Session source identifier
 * 
 * Identifies the origin of command execution requests.
 */
enum class SessionSource {
    UI,             ///< Direct user interaction via main UI
    Web3Http,       ///< Web3 HTTP protocol (dApp via HTTP)
    Web3WC,         ///< WalletConnect protocol
    Internal,       ///< Internal system commands
    Script          ///< Scripted/automated commands
};

/**
 * @brief Session state
 */
enum class SessionState {
    Active,         ///< Session is active and can execute commands
    Suspended,      ///< Session is temporarily suspended
    Terminated      ///< Session has ended
};

/**
 * @brief Interface for execution session context
 * 
 * Each command execution happens within a session context.
 * The session provides:
 * - Source identification (UI, Web3, etc.)
 * - Connected peer information (for Web3)
 * - Permission/quota management
 * - Auto-approve rules
 * 
 * Sessions can have different trust levels and quotas.
 * UI sessions are typically fully trusted, while Web3 sessions
 * may have restrictions based on connected dApp.
 * 
 * Example session types:
 * - UISession: Full trust, all commands allowed
 * - Web3HttpSession: Medium trust, approval required for writes
 * - Web3WCSession: Trust based on pairing, quotas apply
 */
class IExecutionSession {
public:
    virtual ~IExecutionSession() = default;
    
    // ==================== Identification ====================
    
    /**
     * @brief Unique session identifier
     */
    virtual QString sessionId() const = 0;
    
    /**
     * @brief Session source type
     */
    virtual SessionSource source() const = 0;
    
    /**
     * @brief Human-readable session name for UI display
     */
    virtual QString displayName() const { return sessionId(); }
    
    /**
     * @brief Current session state
     */
    virtual SessionState state() const = 0;
    
    // ==================== Peer Information (for Web3) ====================
    
    /**
     * @brief Connected peer/dApp metadata
     * 
     * For Web3 sessions, contains dApp information:
     * - name: dApp name
     * - url: dApp URL
     * - icon: dApp icon URL
     * - description: dApp description
     * 
     * For UI sessions, typically empty or contains "Wallet UI".
     */
    virtual QJsonObject peerMetadata() const { return QJsonObject(); }
    
    // ==================== Capabilities ====================
    
    /**
     * @brief List of networks this session can access
     * 
     * Empty list means all networks allowed.
     */
    virtual QStringList allowedNetworks() const { return {}; }
    
    /**
     * @brief List of wallets this session can access
     * 
     * Empty list means all wallets allowed.
     */
    virtual QStringList allowedWallets() const { return {}; }
    
    /**
     * @brief List of command categories this session can use
     * 
     * Empty list means all categories allowed.
     */
    virtual QStringList allowedCategories() const { return {}; }
    
    // ==================== Permission Checking ====================
    
    /**
     * @brief Check if session can execute given command
     * 
     * Considers:
     * - Session state (must be Active)
     * - Command category restrictions
     * - Quota limits
     * - Session-specific rules
     * 
     * @param descriptor Command to check
     * @return true if command can be executed (approval may still be needed)
     */
    virtual bool canExecuteCommand(const ICommandDescriptor* descriptor) const;
    
    /**
     * @brief Check if session can access given network
     */
    virtual bool canAccessNetwork(const QString& network) const;
    
    /**
     * @brief Check if session can access given wallet
     */
    virtual bool canAccessWallet(const QString& walletName) const;
    
    // ==================== Approval Management ====================
    
    /**
     * @brief Determine if approval is needed for command
     * 
     * Takes into account:
     * - Command's default approval requirement
     * - Session quotas that may override the default
     * - Auto-approve rules
     * 
     * @param descriptor Command to check
     * @param params Command parameters (for quota checking)
     * @return true if user approval is required
     */
    virtual bool needsApproval(const ICommandDescriptor* descriptor,
                               const QVariantMap& params) const;
    
    /**
     * @brief Record command execution for quota tracking
     * 
     * Called after successful command execution to update
     * quota counters (e.g., daily transaction count).
     */
    virtual void recordExecution(const ICommandDescriptor* descriptor,
                                 const QVariantMap& params) {}
    
    // ==================== Quota Management ====================
    
    /**
     * @brief Get all quotas associated with this session
     */
    virtual QList<std::shared_ptr<ISessionQuota>> quotas() const { return {}; }
    
    /**
     * @brief Add a quota to this session
     */
    virtual void addQuota(std::shared_ptr<ISessionQuota> quota) {}
    
    /**
     * @brief Remove quota by type name
     */
    virtual void removeQuota(const QString& quotaType) {}
    
    /**
     * @brief Clear all quotas
     */
    virtual void clearQuotas() {}
    
    // ==================== Context for Commands ====================
    
    /**
     * @brief Get additional context to pass to command execution
     * 
     * This context is merged with command parameters.
     * Useful for:
     * - Adding session ID for logging
     * - Adding source information
     * - Pre-setting default values
     */
    virtual QVariantMap executionContext() const { return {}; }
};

/**
 * @brief Base implementation of IExecutionSession
 * 
 * Provides default implementations for common functionality.
 * Subclass for specific session types (UI, Web3HTTP, WC).
 */
class ExecutionSessionBase : public QObject, public IExecutionSession {
    Q_OBJECT
    
public:
    explicit ExecutionSessionBase(const QString& sessionId, 
                                   SessionSource source,
                                   QObject* parent = nullptr);
    
    // IExecutionSession implementation
    QString sessionId() const override { return m_sessionId; }
    SessionSource source() const override { return m_source; }
    SessionState state() const override { return m_state; }
    
    QStringList allowedNetworks() const override { return m_allowedNetworks; }
    QStringList allowedWallets() const override { return m_allowedWallets; }
    QStringList allowedCategories() const override { return m_allowedCategories; }
    
    bool canExecuteCommand(const ICommandDescriptor* descriptor) const override;
    bool canAccessNetwork(const QString& network) const override;
    bool canAccessWallet(const QString& walletName) const override;
    bool needsApproval(const ICommandDescriptor* descriptor,
                       const QVariantMap& params) const override;
    
    void recordExecution(const ICommandDescriptor* descriptor,
                         const QVariantMap& params) override;
    
    QList<std::shared_ptr<ISessionQuota>> quotas() const override { return m_quotas; }
    void addQuota(std::shared_ptr<ISessionQuota> quota) override;
    void removeQuota(const QString& quotaType) override;
    void clearQuotas() override { m_quotas.clear(); }
    
    QVariantMap executionContext() const override;
    
    // Setters for configuration
    void setState(SessionState state) { m_state = state; }
    void setAllowedNetworks(const QStringList& networks) { m_allowedNetworks = networks; }
    void setAllowedWallets(const QStringList& wallets) { m_allowedWallets = wallets; }
    void setAllowedCategories(const QStringList& categories) { m_allowedCategories = categories; }
    void setDisplayName(const QString& name) { m_displayName = name; }
    QString displayName() const override;
    
signals:
    void stateChanged(SessionState newState);
    void quotaExceeded(const QString& quotaType, const QString& message);
    
protected:
    QString m_sessionId;
    SessionSource m_source;
    SessionState m_state = SessionState::Active;
    QString m_displayName;
    
    QStringList m_allowedNetworks;
    QStringList m_allowedWallets;
    QStringList m_allowedCategories;
    
    QList<std::shared_ptr<ISessionQuota>> m_quotas;
};

/**
 * @brief UI Session - fully trusted, direct user interaction
 */
class UISession : public ExecutionSessionBase {
    Q_OBJECT
    
public:
    explicit UISession(QObject* parent = nullptr);
    
    // UI sessions never need approval - user is directly interacting
    bool needsApproval(const ICommandDescriptor* descriptor,
                       const QVariantMap& params) const override;
};

} // namespace CommandExecution

#endif // IEXECUTION_SESSION_H

