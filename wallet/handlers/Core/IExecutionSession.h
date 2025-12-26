/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef IEXECUTION_SESSION_H
#define IEXECUTION_SESSION_H

#include "ICommandDescriptor.h"
#include "ISessionQuota.h"
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <QJsonObject>
#include <memory>

namespace CommandExecution {

class ISessionQuota;
struct QuotaCheckResult;
enum class QuotaDecision;

/**
 * @brief Session source identifier
 * 
 * Identifies the origin of command execution requests.
 * Use protocolId() for more specific protocol information.
 */
enum class SessionSource {
    UI,             ///< Direct user interaction via main UI
    Web3,           ///< Web3 dApp connection (any protocol)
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
 * - Web3Session: Trust based on dApp, quotas apply
 * - SystemSession: Internal system operations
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
     * @brief Protocol identifier for the session
     * 
     * Provides more specific protocol information than source():
     * - "ui" for UI sessions
     * - "system" for System/Internal sessions  
     * - "walletconnect" for WalletConnect Web3 sessions
     * - "http" for HTTP Web3 sessions
     */
    virtual QString protocolId() const = 0;
    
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
    
    // ==================== Quota Checking ====================
    
    /**
     * @brief Check all quotas and return combined result
     * 
     * This is the SINGLE method for determining execution permission.
     * It combines:
     * - Command's default approval requirement (from descriptor)
     * - All session quotas
     * 
     * Aggregation logic (stricter wins):
     * - If ANY quota returns Denied → Denied
     * - If ANY quota returns ApprovalRequired → ApprovalRequired
     * - Only if ALL quotas return AutoApproved → AutoApproved
     * 
     * @param descriptor Command metadata
     * @param params Command parameters (for quota checking)
     * @return Combined quota check result
     */
    virtual QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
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
    
    // ==================== Serialization ====================
    
    /**
     * @brief Serialize session info to QVariantMap for technical view
     * 
     * Returns session details including:
     * - sessionId, source, state
     * - peerMetadata (for Web3)
     * - allowedNetworks, allowedWallets
     */
    virtual QVariantMap toVariantMap() const;
    
    /**
     * @brief Serialize session to JSON for persistence
     * 
     * Includes full session state for restoration:
     * - All identification data
     * - Capabilities (networks, wallets, categories)
     * - Quotas with their runtime state
     */
    virtual QJsonObject toJson() const;
    
    /**
     * @brief Check if this session type supports persistence
     * 
     * UISession returns false (singleton, always available).
     * Web3 sessions return true.
     */
    virtual bool supportsPersistence() const { return false; }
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
                                   QObject* parent = nullptr);
    
    // IExecutionSession implementation
    QString sessionId() const override { return m_sessionId; }
    // source() and protocolId() must be implemented by derived classes
    SessionState state() const override { return m_state; }
    
    QStringList allowedNetworks() const override { return m_allowedNetworks; }
    QStringList allowedWallets() const override { return m_allowedWallets; }
    QStringList allowedCategories() const override { return m_allowedCategories; }
    
    bool canExecuteCommand(const ICommandDescriptor* descriptor) const override;
    bool canAccessNetwork(const QString& network) const override;
    bool canAccessWallet(const QString& walletName) const override;
    QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
                       const QVariantMap& params) const override;
    
    void recordExecution(const ICommandDescriptor* descriptor,
                         const QVariantMap& params) override;
    
    QList<std::shared_ptr<ISessionQuota>> quotas() const override { return m_quotas; }
    void addQuota(std::shared_ptr<ISessionQuota> quota) override;
    void removeQuota(const QString& quotaType) override;
    void clearQuotas() override { m_quotas.clear(); }
    
    QVariantMap executionContext() const override;
    
    // Serialization
    QJsonObject toJson() const override;
    bool supportsPersistence() const override { return true; }
    
    /**
     * @brief Restore session configuration from JSON
     * 
     * Does NOT create new session - call on existing session to
     * restore its state.
     * 
     * @param json Session configuration from toJson()
     * @return true if restoration successful
     */
    bool restoreFromJson(const QJsonObject& json);
    
    // Setters for configuration
    void setState(SessionState state) { m_state = state; }
    void setAllowedNetworks(const QStringList& networks) { m_allowedNetworks = networks; }
    void setAllowedWallets(const QStringList& wallets) { m_allowedWallets = wallets; }
    void setAllowedCategories(const QStringList& categories) { m_allowedCategories = categories; }
    void setDisplayName(const QString& name) { m_displayName = name; }
    void setPeerMetadata(const QJsonObject& metadata) { m_peerMetadata = metadata; }
    QString displayName() const override;
    QJsonObject peerMetadata() const override { return m_peerMetadata; }
    
signals:
    void stateChanged(SessionState newState);
    void quotaExceeded(const QString& quotaType, const QString& message);
    
protected:
    QString m_sessionId;
    SessionState m_state = SessionState::Active;
    QString m_displayName;
    QJsonObject m_peerMetadata;
    
    QStringList m_allowedNetworks;
    QStringList m_allowedWallets;
    QStringList m_allowedCategories;
    
    QList<std::shared_ptr<ISessionQuota>> m_quotas;
};

/**
 * @brief UI Session - direct user interaction
 * 
 * UI session uses quotas to determine approval:
 * - Read operations: auto-approved (via ReadOnlyAutoApproveQuota)
 * - Write operations: require approval by default
 * - User can add TrustedMethodsQuota for "don't ask again" feature
 */
class UISession : public ExecutionSessionBase {
    Q_OBJECT
    
public:
    explicit UISession(QObject* parent = nullptr);
    
    SessionSource source() const override { return SessionSource::UI; }
    QString protocolId() const override { return QStringLiteral("ui"); }
    
    // UI session uses base checkQuotas() - no override needed
    // Approval logic is handled by quotas added in constructor
};

/**
 * @brief System Session - for internal wallet operations
 * 
 * Used for commands initiated by the wallet system itself:
 * - Timer-based polling (history updates, network status)
 * - Startup initialization commands
 * - Background maintenance tasks
 * - Version checking
 * 
 * Fully trusted - all operations auto-approved without user confirmation.
 */
class SystemSession : public ExecutionSessionBase {
    Q_OBJECT
    
public:
    explicit SystemSession(QObject* parent = nullptr);
    
    SessionSource source() const override { return SessionSource::Internal; }
    QString protocolId() const override { return QStringLiteral("system"); }
    
    // System sessions always auto-approve everything
    QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
                       const QVariantMap& params) const override;
    
    // System session is a singleton, not persisted
    bool supportsPersistence() const override { return false; }
};

} // namespace CommandExecution

#endif // IEXECUTION_SESSION_H

