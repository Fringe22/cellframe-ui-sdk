/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "IExecutionSession.h"
#include "ISessionQuota.h"
#include "QuotaFactory.h"
#include <QUuid>
#include <QDebug>
#include <QJsonArray>

#define LOG_TAG "[ExecutionSession]"

namespace CommandExecution {

// ==================== IExecutionSession Default Implementations ====================

bool IExecutionSession::canExecuteCommand(const ICommandDescriptor* descriptor) const {
    if (!descriptor) {
        return false;
    }
    
    // Check session state
    if (state() != SessionState::Active) {
        return false;
    }
    
    // Check category restrictions
    QStringList categories = allowedCategories();
    if (!categories.isEmpty() && !categories.contains(descriptor->category())) {
        return false;
    }
    
    return true;
}

bool IExecutionSession::canAccessNetwork(const QString& network) const {
    QStringList networks = allowedNetworks();
    return networks.isEmpty() || networks.contains(network);
}

bool IExecutionSession::canAccessWallet(const QString& walletName) const {
    QStringList wallets = allowedWallets();
    return wallets.isEmpty() || wallets.contains(walletName);
}

QuotaCheckResult IExecutionSession::checkQuotas(const ICommandDescriptor* descriptor,
                                       const QVariantMap& params) const {
    if (!descriptor) {
        return QuotaCheckResult::requireApproval("Unknown command");
    }
    
    // Start with descriptor's default requirement
    QuotaCheckResult result;
    ApprovalRequirement requirement = descriptor->approvalRequirement();
    
    switch (requirement) {
        case ApprovalRequirement::None:
            result = QuotaCheckResult::autoApprove("No approval required by descriptor");
            break;
        case ApprovalRequirement::Required:
            // Required cannot be overridden - return immediately
            return QuotaCheckResult::requireApproval("Always requires approval");
        case ApprovalRequirement::Optional:
        default:
            result = QuotaCheckResult::requireApproval("Default: approval required");
            break;
    }
    
    // Apply all quotas - stricter wins
    for (const auto& quota : quotas()) {
        QuotaCheckResult quotaResult = quota->check(descriptor, params);
        result = QuotaCheckResult::combine(result, quotaResult);
        
        // Early exit if denied
        if (result.decision == QuotaDecision::Denied) {
            return result;
        }
    }
    
    return result;
}

QVariantMap IExecutionSession::toVariantMap() const {
    QVariantMap result;
    
    // Basic info
    result["sessionId"] = sessionId();
    result["displayName"] = displayName();
    
    // Source type as string
    QString sourceStr;
    switch (source()) {
        case SessionSource::UI: sourceStr = "UI"; break;
        case SessionSource::Web3Http: sourceStr = "Web3Http"; break;
        case SessionSource::Web3WC: sourceStr = "WalletConnect"; break;
        case SessionSource::Internal: sourceStr = "Internal"; break;
        case SessionSource::Script: sourceStr = "Script"; break;
    }
    result["source"] = sourceStr;
    
    // State as string
    QString stateStr;
    switch (state()) {
        case SessionState::Active: stateStr = "Active"; break;
        case SessionState::Suspended: stateStr = "Suspended"; break;
        case SessionState::Terminated: stateStr = "Terminated"; break;
    }
    result["state"] = stateStr;
    
    // Peer metadata (for Web3 sessions)
    QJsonObject peer = peerMetadata();
    if (!peer.isEmpty()) {
        result["peer"] = peer.toVariantMap();
    }
    
    // Capabilities
    QStringList networks = allowedNetworks();
    if (!networks.isEmpty()) {
        result["allowedNetworks"] = networks;
    }
    
    QStringList wallets = allowedWallets();
    if (!wallets.isEmpty()) {
        result["allowedWallets"] = wallets;
    }
    
    QStringList categories = allowedCategories();
    if (!categories.isEmpty()) {
        result["allowedCategories"] = categories;
    }
    
    return result;
}

QJsonObject IExecutionSession::toJson() const {
    QJsonObject json;
    
    // Identification
    json["sessionId"] = sessionId();
    json["displayName"] = displayName();
    
    // Source
    QString sourceStr;
    switch (source()) {
        case SessionSource::UI: sourceStr = "UI"; break;
        case SessionSource::Web3Http: sourceStr = "Web3Http"; break;
        case SessionSource::Web3WC: sourceStr = "WalletConnect"; break;
        case SessionSource::Internal: sourceStr = "Internal"; break;
        case SessionSource::Script: sourceStr = "Script"; break;
    }
    json["source"] = sourceStr;
    
    // State
    QString stateStr;
    switch (state()) {
        case SessionState::Active: stateStr = "Active"; break;
        case SessionState::Suspended: stateStr = "Suspended"; break;
        case SessionState::Terminated: stateStr = "Terminated"; break;
    }
    json["state"] = stateStr;
    
    // Peer metadata
    QJsonObject peer = peerMetadata();
    if (!peer.isEmpty()) {
        json["peerMetadata"] = peer;
    }
    
    // Capabilities
    QStringList networks = allowedNetworks();
    if (!networks.isEmpty()) {
        json["allowedNetworks"] = QJsonArray::fromStringList(networks);
    }
    
    QStringList wallets = allowedWallets();
    if (!wallets.isEmpty()) {
        json["allowedWallets"] = QJsonArray::fromStringList(wallets);
    }
    
    QStringList categories = allowedCategories();
    if (!categories.isEmpty()) {
        json["allowedCategories"] = QJsonArray::fromStringList(categories);
    }
    
    // Quotas - serialize each quota's state
    QJsonArray quotasArray;
    for (const auto& quota : quotas()) {
        quotasArray.append(quota->toJson());
    }
    if (!quotasArray.isEmpty()) {
        json["quotas"] = quotasArray;
    }
    
    return json;
}

// ==================== ExecutionSessionBase Implementation ====================

ExecutionSessionBase::ExecutionSessionBase(const QString& sessionId,
                                           SessionSource source,
                                           QObject* parent)
    : QObject(parent)
    , m_sessionId(sessionId.isEmpty() ? QUuid::createUuid().toString(QUuid::WithoutBraces) : sessionId)
    , m_source(source)
{
    qDebug() << LOG_TAG << "Created session:" << m_sessionId 
             << "source:" << static_cast<int>(source);
}

bool ExecutionSessionBase::canExecuteCommand(const ICommandDescriptor* descriptor) const {
    // First check base restrictions
    if (!IExecutionSession::canExecuteCommand(descriptor)) {
        return false;
    }
    
    // Check all quotas - all must allow (not deny)
    for (const auto& quota : m_quotas) {
        QuotaCheckResult result = quota->check(descriptor, QVariantMap{});
        if (result.decision == QuotaDecision::Denied) {
            qWarning() << LOG_TAG << "Quota" << quota->quotaType() 
                      << "denied command" << descriptor->commandName()
                      << ":" << result.message;
            return false;
        }
    }
    
    return true;
}

bool ExecutionSessionBase::canAccessNetwork(const QString& network) const {
    return IExecutionSession::canAccessNetwork(network);
}

bool ExecutionSessionBase::canAccessWallet(const QString& walletName) const {
    return IExecutionSession::canAccessWallet(walletName);
}

QuotaCheckResult ExecutionSessionBase::checkQuotas(const ICommandDescriptor* descriptor,
                                          const QVariantMap& params) const {
    if (!descriptor) {
        return QuotaCheckResult::requireApproval("Unknown command");
    }
    
    // Start with descriptor's default requirement
    QuotaCheckResult result;
    ApprovalRequirement requirement = descriptor->approvalRequirement();
    
    switch (requirement) {
        case ApprovalRequirement::None:
            result = QuotaCheckResult::autoApprove("No approval required by descriptor");
            break;
        case ApprovalRequirement::Required:
            // Required cannot be overridden - return immediately
            return QuotaCheckResult::requireApproval("Always requires approval");
        case ApprovalRequirement::Optional:
        default:
            result = QuotaCheckResult::requireApproval("Default: approval required");
            break;
    }
    
    // Apply all quotas - stricter wins
    for (const auto& quota : m_quotas) {
        QuotaCheckResult quotaResult = quota->check(descriptor, params);
        result = QuotaCheckResult::combine(result, quotaResult);
        
        // Early exit if denied
        if (result.decision == QuotaDecision::Denied) {
            qWarning() << LOG_TAG << "Quota" << quota->quotaType() 
                      << "denied" << descriptor->commandName()
                      << ":" << result.message;
            return result;
        }
        
        // Log auto-approve
        if (quotaResult.decision == QuotaDecision::AutoApproved) {
            qDebug() << LOG_TAG << "Quota" << quota->quotaType() 
                    << "allows auto-approve for" << descriptor->commandName();
        }
    }
    
    return result;
}

void ExecutionSessionBase::recordExecution(const ICommandDescriptor* descriptor,
                                            const QVariantMap& params) {
    for (auto& quota : m_quotas) {
        quota->recordExecution(descriptor, params);
    }
}

void ExecutionSessionBase::addQuota(std::shared_ptr<ISessionQuota> quota) {
    if (quota) {
        // Remove existing quota of same type
        removeQuota(quota->quotaType());
        m_quotas.append(quota);
        qDebug() << LOG_TAG << "Added quota:" << quota->quotaType() 
                << "to session:" << m_sessionId;
    }
}

void ExecutionSessionBase::removeQuota(const QString& quotaType) {
    for (int i = m_quotas.size() - 1; i >= 0; --i) {
        if (m_quotas[i]->quotaType() == quotaType) {
            m_quotas.removeAt(i);
            qDebug() << LOG_TAG << "Removed quota:" << quotaType 
                    << "from session:" << m_sessionId;
        }
    }
}

QVariantMap ExecutionSessionBase::executionContext() const {
    QVariantMap ctx;
    ctx["sessionId"] = m_sessionId;
    ctx["sessionSource"] = static_cast<int>(m_source);
    ctx["sessionName"] = displayName();
    return ctx;
}

QString ExecutionSessionBase::displayName() const {
    if (!m_displayName.isEmpty()) {
        return m_displayName;
    }
    
    switch (m_source) {
        case SessionSource::UI: return "Wallet UI";
        case SessionSource::Web3Http: return "Web3 HTTP";
        case SessionSource::Web3WC: return "WalletConnect";
        case SessionSource::Internal: return "Internal";
        case SessionSource::Script: return "Script";
    }
    return m_sessionId;
}

QJsonObject ExecutionSessionBase::toJson() const {
    QJsonObject json;
    
    // Identification
    json["sessionId"] = m_sessionId;
    json["displayName"] = displayName();
    
    // Source
    QString sourceStr;
    switch (m_source) {
        case SessionSource::UI: sourceStr = "UI"; break;
        case SessionSource::Web3Http: sourceStr = "Web3Http"; break;
        case SessionSource::Web3WC: sourceStr = "WalletConnect"; break;
        case SessionSource::Internal: sourceStr = "Internal"; break;
        case SessionSource::Script: sourceStr = "Script"; break;
    }
    json["source"] = sourceStr;
    
    // State
    QString stateStr;
    switch (m_state) {
        case SessionState::Active: stateStr = "Active"; break;
        case SessionState::Suspended: stateStr = "Suspended"; break;
        case SessionState::Terminated: stateStr = "Terminated"; break;
    }
    json["state"] = stateStr;
    
    // Peer metadata
    if (!m_peerMetadata.isEmpty()) {
        json["peerMetadata"] = m_peerMetadata;
    }
    
    // Capabilities
    if (!m_allowedNetworks.isEmpty()) {
        json["allowedNetworks"] = QJsonArray::fromStringList(m_allowedNetworks);
    }
    
    if (!m_allowedWallets.isEmpty()) {
        json["allowedWallets"] = QJsonArray::fromStringList(m_allowedWallets);
    }
    
    if (!m_allowedCategories.isEmpty()) {
        json["allowedCategories"] = QJsonArray::fromStringList(m_allowedCategories);
    }
    
    // Quotas - serialize each quota's state
    QJsonArray quotasArray;
    for (const auto& quota : m_quotas) {
        quotasArray.append(quota->toJson());
    }
    if (!quotasArray.isEmpty()) {
        json["quotas"] = quotasArray;
    }
    
    return json;
}

bool ExecutionSessionBase::restoreFromJson(const QJsonObject& json) {
    qDebug() << LOG_TAG << "Restoring session from JSON:" << m_sessionId;
    
    // Restore display name
    if (json.contains("displayName")) {
        m_displayName = json["displayName"].toString();
    }
    
    // Restore state
    QString stateStr = json["state"].toString();
    if (stateStr == "Active") {
        m_state = SessionState::Active;
    } else if (stateStr == "Suspended") {
        m_state = SessionState::Suspended;
    } else if (stateStr == "Terminated") {
        m_state = SessionState::Terminated;
    }
    
    // Restore peer metadata
    if (json.contains("peerMetadata")) {
        m_peerMetadata = json["peerMetadata"].toObject();
    }
    
    // Restore capabilities
    if (json.contains("allowedNetworks")) {
        m_allowedNetworks.clear();
        for (const auto& v : json["allowedNetworks"].toArray()) {
            m_allowedNetworks.append(v.toString());
        }
    }
    
    if (json.contains("allowedWallets")) {
        m_allowedWallets.clear();
        for (const auto& v : json["allowedWallets"].toArray()) {
            m_allowedWallets.append(v.toString());
        }
    }
    
    if (json.contains("allowedCategories")) {
        m_allowedCategories.clear();
        for (const auto& v : json["allowedCategories"].toArray()) {
            m_allowedCategories.append(v.toString());
        }
    }
    
    // Restore quotas using factory
    if (json.contains("quotas")) {
        clearQuotas();
        QJsonArray quotasArray = json["quotas"].toArray();
        auto restoredQuotas = QuotaFactory::instance()->createFromJsonArray(quotasArray);
        for (auto& quota : restoredQuotas) {
            addQuota(quota);
        }
        qDebug() << LOG_TAG << "Restored" << restoredQuotas.size() << "quotas for session:" << m_sessionId;
    }
    
    return true;
}

// ==================== UISession Implementation ====================

UISession::UISession(QObject* parent)
    : ExecutionSessionBase(
        "ui-session",
        SessionSource::UI,
        parent)
{
    setDisplayName("Wallet UI");
    
    // UI session auto-approves read operations by default
    // Write operations require approval unless user adds TrustedMethodsQuota
    // for "don't ask again" feature
    addQuota(std::make_shared<ReadOnlyAutoApproveQuota>());
}

// UISession uses base checkQuotas() - approval is determined by quotas
// User can add TrustedMethodsQuota for specific write commands to skip approval

// ==================== SystemSession Implementation ====================

SystemSession::SystemSession(QObject* parent)
    : ExecutionSessionBase(
        "system-session",
        SessionSource::Internal,
        parent)
{
    setDisplayName("System");
    
    // System session auto-approves everything - internal operations
    // don't need user confirmation
}

QuotaCheckResult SystemSession::checkQuotas(const ICommandDescriptor* descriptor,
                                   const QVariantMap& params) const {
    Q_UNUSED(descriptor)
    Q_UNUSED(params)
    // System operations always auto-approved - no user confirmation needed
    return QuotaCheckResult::autoApprove("System session: auto-approved");
}

} // namespace CommandExecution

