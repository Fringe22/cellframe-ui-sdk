/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "IExecutionSession.h"
#include "ISessionQuota.h"
#include <QUuid>
#include <QDebug>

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

bool IExecutionSession::needsApproval(const ICommandDescriptor* descriptor,
                                       const QVariantMap& params) const {
    if (!descriptor) {
        return true; // Unknown command requires approval
    }
    
    // Check descriptor's default requirement
    ApprovalRequirement requirement = descriptor->approvalRequirement();
    
    if (requirement == ApprovalRequirement::None) {
        return false;
    }
    
    if (requirement == ApprovalRequirement::Required) {
        return true; // Cannot be overridden
    }
    
    // Optional approval - check quotas for auto-approve
    for (const auto& quota : quotas()) {
        QuotaCheckResult result = quota->check(descriptor, params);
        if (result.skipApproval) {
            return false; // Quota allows auto-approve
        }
    }
    
    return true; // Default to requiring approval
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
    
    // Check all quotas - all must allow
    for (const auto& quota : m_quotas) {
        QuotaCheckResult result = quota->check(descriptor, QVariantMap{});
        if (!result.allowed) {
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

bool ExecutionSessionBase::needsApproval(const ICommandDescriptor* descriptor,
                                          const QVariantMap& params) const {
    if (!descriptor) {
        return true;
    }
    
    // Check descriptor's requirement
    ApprovalRequirement requirement = descriptor->approvalRequirement();
    
    if (requirement == ApprovalRequirement::None) {
        return false;
    }
    
    if (requirement == ApprovalRequirement::Required) {
        return true;
    }
    
    // Check quotas for auto-approve
    for (const auto& quota : m_quotas) {
        QuotaCheckResult result = quota->check(descriptor, params);
        if (result.skipApproval) {
            qDebug() << LOG_TAG << "Quota" << quota->quotaType() 
                    << "allows auto-approve for" << descriptor->commandName();
            return false;
        }
    }
    
    return true;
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

// ==================== UISession Implementation ====================

UISession::UISession(QObject* parent)
    : ExecutionSessionBase(
        "ui-session",
        SessionSource::UI,
        parent)
{
    setDisplayName("Wallet UI");
    
    // UI session auto-approves only read operations
    // Write operations (transactions) still need user confirmation
    addQuota(std::make_shared<ReadOnlyAutoApproveQuota>());
}

bool UISession::needsApproval(const ICommandDescriptor* descriptor,
                              const QVariantMap& params) const {
    if (!descriptor) {
        return true;
    }
    
    // Read operations don't need confirmation
    if (descriptor->type() == CommandType::Read) {
        return false;
    }
    
    // Write operations ALWAYS need confirmation popup
    // even for UI session - this is transaction confirmation,
    // not session-level approval
    if (descriptor->type() == CommandType::Write) {
        return true;
    }
    
    // Check quotas for other cases
    return ExecutionSessionBase::needsApproval(descriptor, params);
}

} // namespace CommandExecution

