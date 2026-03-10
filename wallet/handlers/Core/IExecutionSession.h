/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef IEXECUTION_SESSION_H
#define IEXECUTION_SESSION_H

#include "ICommandDescriptor.h"
#include "ISessionQuota.h"
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace CommandExecution {

class ISessionQuota;
struct QuotaCheckResult;
enum class QuotaDecision;

enum class SessionSource {
    UI,
    Web3,
    Internal,
    Script
};

enum class SessionState {
    Active,
    Suspended,
    Terminated
};

/**
 * @brief Interface for execution session context
 *
 * Each command execution happens within a session context.
 */
class IExecutionSession
{
public:
    virtual ~IExecutionSession() = default;

    // ==================== Identification ====================

    virtual std::string sessionId() const = 0;
    virtual SessionSource source() const = 0;
    virtual std::string protocolId() const = 0;
    virtual std::string displayName() const { return sessionId(); }
    virtual SessionState state() const = 0;

    // ==================== Peer Information (for Web3) ====================

    virtual DapJsonObject peerMetadata() const { return DapJsonObject(); }

    // ==================== Capabilities ====================

    virtual std::vector<std::string> allowedNetworks() const { return {}; }
    virtual std::vector<std::string> allowedWallets() const { return {}; }
    virtual std::vector<std::string> allowedCategories() const { return {}; }

    // ==================== Permission Checking ====================

    virtual bool canExecuteCommand(const ICommandDescriptor* descriptor) const;
    virtual bool canAccessNetwork(const std::string& network) const;
    virtual bool canAccessWallet(const std::string& walletName) const;

    // ==================== Quota Checking ====================

    virtual QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
                                         const DapJsonObject& params) const;

    virtual void recordExecution(const ICommandDescriptor* descriptor,
                                 const DapJsonObject& params) {}

    // ==================== Quota Management ====================

    virtual std::vector<std::shared_ptr<ISessionQuota>> quotas() const { return {}; }
    virtual void addQuota(std::shared_ptr<ISessionQuota> quota) {}
    virtual void removeQuota(const std::string& quotaType) {}
    virtual void clearQuotas() {}

    // ==================== Context for Commands ====================

    virtual DapJsonObject executionContext() const { return DapJsonObject(); }

    // ==================== Serialization ====================

    virtual DapJsonObject toSessionInfoJson() const;
    virtual DapJsonObject toJson() const;
    virtual bool supportsPersistence() const { return false; }
};

/**
 * @brief Base implementation of IExecutionSession
 */
class ExecutionSessionBase : public IExecutionSession
{
public:
    explicit ExecutionSessionBase(const std::string& sessionId);

    std::string sessionId() const override { return m_sessionId; }
    SessionState state() const override { return m_state; }

    std::vector<std::string> allowedNetworks() const override { return m_allowedNetworks; }
    std::vector<std::string> allowedWallets() const override { return m_allowedWallets; }
    std::vector<std::string> allowedCategories() const override { return m_allowedCategories; }

    bool canExecuteCommand(const ICommandDescriptor* descriptor) const override;
    bool canAccessNetwork(const std::string& network) const override;
    bool canAccessWallet(const std::string& walletName) const override;
    QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
                                 const DapJsonObject& params) const override;

    void recordExecution(const ICommandDescriptor* descriptor,
                         const DapJsonObject& params) override;

    std::vector<std::shared_ptr<ISessionQuota>> quotas() const override { return m_quotas; }
    void addQuota(std::shared_ptr<ISessionQuota> quota) override;
    void removeQuota(const std::string& quotaType) override;
    void clearQuotas() override { m_quotas.clear(); }

    DapJsonObject executionContext() const override;

    DapJsonObject toJson() const override;
    bool supportsPersistence() const override { return true; }

    bool restoreFromJson(const DapJsonObject& json);

    // Setters
    void setState(SessionState state) { m_state = state; }
    void setAllowedNetworks(const std::vector<std::string>& networks) { m_allowedNetworks = networks; }
    void setAllowedWallets(const std::vector<std::string>& wallets) { m_allowedWallets = wallets; }
    void setAllowedCategories(const std::vector<std::string>& categories) { m_allowedCategories = categories; }
    void setDisplayName(const std::string& name) { m_displayName = name; }
    void setPeerMetadata(const DapJsonObject& metadata) { m_peerMetadata = metadata; }
    std::string displayName() const override;
    DapJsonObject peerMetadata() const override { return m_peerMetadata; }

    // Callbacks for state change notifications (replaces Qt signals)
    using StateChangedCb = std::function<void(SessionState)>;
    using QuotaExceededCb = std::function<void(const std::string& quotaType, const std::string& message)>;
    void setOnStateChanged(StateChangedCb cb) { m_onStateChanged = std::move(cb); }
    void setOnQuotaExceeded(QuotaExceededCb cb) { m_onQuotaExceeded = std::move(cb); }

protected:
    std::string m_sessionId;
    SessionState m_state = SessionState::Active;
    std::string m_displayName;
    DapJsonObject m_peerMetadata;

    std::vector<std::string> m_allowedNetworks;
    std::vector<std::string> m_allowedWallets;
    std::vector<std::string> m_allowedCategories;

    std::vector<std::shared_ptr<ISessionQuota>> m_quotas;

    StateChangedCb m_onStateChanged;
    QuotaExceededCb m_onQuotaExceeded;
};

/**
 * @brief UI Session - direct user interaction
 */
class UISession : public ExecutionSessionBase
{
public:
    UISession();

    SessionSource source() const override { return SessionSource::UI; }
    std::string protocolId() const override { return "ui"; }
};

/**
 * @brief System Session - for internal wallet operations
 */
class SystemSession : public ExecutionSessionBase
{
public:
    SystemSession();

    SessionSource source() const override { return SessionSource::Internal; }
    std::string protocolId() const override { return "system"; }

    QuotaCheckResult checkQuotas(const ICommandDescriptor* descriptor,
                                 const DapJsonObject& params) const override;

    bool supportsPersistence() const override { return false; }
};

} // namespace CommandExecution

#endif // IEXECUTION_SESSION_H
