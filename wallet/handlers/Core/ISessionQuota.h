/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef ISESSION_QUOTA_H
#define ISESSION_QUOTA_H

#include "ICommandDescriptor.h"
#include <QString>
#include <QVariantMap>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>

namespace CommandExecution {

/**
 * @brief Decision outcome from quota check
 * 
 * Three possible outcomes with clear priority:
 * - Denied: Operation is forbidden (highest priority)
 * - ApprovalRequired: Operation allowed but needs user confirmation
 * - AutoApproved: Operation can proceed without confirmation (lowest priority)
 */
enum class QuotaDecision {
    Denied,           ///< Operation forbidden by this quota
    ApprovalRequired, ///< Operation allowed, but requires user confirmation
    AutoApproved      ///< Operation allowed without confirmation
};

/**
 * @brief Quota check result with decision and message
 */
struct QuotaCheckResult {
    QuotaDecision decision = QuotaDecision::ApprovalRequired;
    QString message;
    
    /// Create a deny result
    static QuotaCheckResult deny(const QString& reason) {
        return {QuotaDecision::Denied, reason};
    }
    
    /// Create a result requiring approval (default for most operations)
    static QuotaCheckResult requireApproval(const QString& msg = QString()) {
        return {QuotaDecision::ApprovalRequired, msg};
    }
    
    /// Create an auto-approve result (no confirmation needed)
    static QuotaCheckResult autoApprove(const QString& msg = QString()) {
        return {QuotaDecision::AutoApproved, msg};
    }
    
    /**
     * @brief Combine two quota results - stricter decision wins
     * 
     * Priority: Denied > ApprovalRequired > AutoApproved
     * 
     * This means:
     * - If ANY quota denies → Denied
     * - If ANY quota requires approval → ApprovalRequired
     * - Only if ALL quotas auto-approve → AutoApproved
     */
    static QuotaCheckResult combine(const QuotaCheckResult& a, const QuotaCheckResult& b) {
        // Denied has highest priority
        if (a.decision == QuotaDecision::Denied) {
            return a;
        }
        if (b.decision == QuotaDecision::Denied) {
            return b;
        }
        
        // ApprovalRequired has second priority
        if (a.decision == QuotaDecision::ApprovalRequired) {
            return a;
    }
        if (b.decision == QuotaDecision::ApprovalRequired) {
            return b;
        }
        
        // Both are AutoApproved
        return a;
    }
    
    /// Check if operation is allowed (not denied)
    bool isAllowed() const { return decision != QuotaDecision::Denied; }
    
    /// Check if approval can be skipped
    bool canSkipApproval() const { return decision == QuotaDecision::AutoApproved; }
};

/**
 * @brief Interface for session-level quotas
 * 
 * Quotas control what operations a session can perform.
 * They can:
 * - Deny operations entirely (QuotaDecision::Denied)
 * - Require user confirmation (QuotaDecision::ApprovalRequired)  
 * - Allow auto-approve without confirmation (QuotaDecision::AutoApproved)
 * - Track usage and enforce limits
 * 
 * Multiple quotas are combined using QuotaCheckResult::combine():
 * - If ANY quota returns Denied → operation is blocked
 * - If ANY quota returns ApprovalRequired → user must confirm
 * - Only if ALL quotas return AutoApproved → no confirmation needed
 * 
 * Example quota types:
 * - TrustedMethodsQuota: Auto-approve specific methods
 * - AmountLimitQuota: Auto-approve transactions under threshold
 * - TransactionLimitQuota: Deny after daily limit exceeded
 * - CategoryRestrictionQuota: Deny certain command categories
 */
class ISessionQuota {
public:
    virtual ~ISessionQuota() = default;
    
    /**
     * @brief Unique type name for this quota
     * 
     * Used for quota management (add/remove by type).
     */
    virtual QString quotaType() const = 0;
    
    /**
     * @brief Human-readable description
     */
    virtual QString description() const { return QString(); }
    
    /**
     * @brief Check if command is allowed under this quota
     * 
     * @param descriptor Command metadata
     * @param params Command parameters
     * @return Quota check result
     */
    virtual QuotaCheckResult check(const ICommandDescriptor* descriptor,
                                   const QVariantMap& params) const = 0;
    
    /**
     * @brief Record successful command execution
     * 
     * Called after command completes successfully.
     * Used for tracking usage counters.
     */
    virtual void recordExecution(const ICommandDescriptor* descriptor,
                                 const QVariantMap& params) {}
    
    /**
     * @brief Reset quota counters
     * 
     * Called on quota reset (e.g., daily reset).
     */
    virtual void reset() {}
    
    /**
     * @brief Get current usage info for UI display
     */
    virtual QJsonObject usageInfo() const { return QJsonObject(); }
    
    /**
     * @brief Serialize quota configuration
     * 
     * Each quota implementation should serialize its configuration
     * including runtime state that needs to persist across restarts.
     */
    virtual QJsonObject toJson() const { return QJsonObject{{"type", quotaType()}}; }
};

// ==================== Common Quota Implementations ====================

/**
 * @brief Auto-approve all read operations
 * 
 * Allows read-only commands to execute without user approval.
 */
class ReadOnlyAutoApproveQuota : public ISessionQuota {
public:
    QString quotaType() const override { return "ReadOnlyAutoApprove"; }
    QString description() const override { return "Auto-approve read-only operations"; }
    
    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const QVariantMap& params) const override {
        Q_UNUSED(params)
        if (descriptor && descriptor->type() == CommandType::Read) {
            return QuotaCheckResult::autoApprove("Read operation auto-approved");
        }
        // Write ops - this quota doesn't change the default (ApprovalRequired)
        return QuotaCheckResult::requireApproval();
    }
};

/**
 * @brief Auto-approve specific trusted methods
 * 
 * Maintains a whitelist of method names that can be auto-approved.
 * This is useful for the "don't ask again" feature in UI.
 */
class TrustedMethodsQuota : public ISessionQuota {
public:
    explicit TrustedMethodsQuota(const QStringList& trustedMethods = {})
        : m_trustedMethods(trustedMethods) {}
    
    QString quotaType() const override { return "TrustedMethods"; }
    QString description() const override { return "Auto-approve trusted methods"; }
    
    void addTrustedMethod(const QString& method) { m_trustedMethods.append(method); }
    void removeTrustedMethod(const QString& method) { m_trustedMethods.removeAll(method); }
    QStringList trustedMethods() const { return m_trustedMethods; }
    
    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const QVariantMap& params) const override {
        Q_UNUSED(params)
        if (!descriptor) {
            return QuotaCheckResult::requireApproval();
        }
        
        if (m_trustedMethods.contains(descriptor->commandName())) {
            return QuotaCheckResult::autoApprove("Trusted method auto-approved");
        }
        // Also check aliases
        for (const QString& alias : descriptor->aliases()) {
            if (m_trustedMethods.contains(alias)) {
                return QuotaCheckResult::autoApprove("Trusted method (alias) auto-approved");
            }
        }
        // Not in trusted list - doesn't change the default
        return QuotaCheckResult::requireApproval();
    }
    
    QJsonObject toJson() const override {
        return QJsonObject{
            {"type", quotaType()},
            {"methods", QJsonArray::fromStringList(m_trustedMethods)}
        };
    }
    
private:
    QStringList m_trustedMethods;
};

/**
 * @brief Auto-approve transactions under amount threshold
 * 
 * Allows small transactions to proceed without explicit approval.
 */
class AmountLimitQuota : public ISessionQuota {
public:
    explicit AmountLimitQuota(const QString& maxAmountDatoshi = "0",
                              const QString& token = QString())
        : m_maxAmount(maxAmountDatoshi), m_token(token) {}
    
    QString quotaType() const override { return "AmountLimit"; }
    QString description() const override { 
        return QString("Auto-approve transactions under %1 datoshi").arg(m_maxAmount);
    }
    
    void setMaxAmount(const QString& datoshi) { m_maxAmount = datoshi; }
    void setToken(const QString& token) { m_token = token; }
    
    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const QVariantMap& params) const override {
        if (!descriptor) {
            return QuotaCheckResult::requireApproval();
        }
        
        // Only applies to write commands
        if (descriptor->type() != CommandType::Write) {
            return QuotaCheckResult::requireApproval();
        }
        
        // Check if amount is specified and under limit
        QString amount = params.value("amount").toString();
        if (amount.isEmpty()) {
            amount = params.value("value").toString();
        }
        
        if (amount.isEmpty()) {
            // Can't determine amount, require approval
            return QuotaCheckResult::requireApproval();
        }
        
        // Token check if specified
        if (!m_token.isEmpty()) {
            QString txToken = params.value("token").toString();
            if (txToken.isEmpty()) {
                txToken = params.value("ticker").toString();
            }
            if (txToken != m_token) {
                return QuotaCheckResult::requireApproval();
            }
        }
        
        // Compare amounts
        bool ok1, ok2;
        qulonglong txAmount = amount.toULongLong(&ok1);
        qulonglong maxAmount = m_maxAmount.toULongLong(&ok2);
        
        if (ok1 && ok2 && txAmount <= maxAmount) {
            return QuotaCheckResult::autoApprove(
                QString("Transaction under auto-approve limit (%1 <= %2)")
                    .arg(txAmount).arg(maxAmount));
        }
        
        // Amount exceeds limit - require approval
        return QuotaCheckResult::requireApproval();
    }
    
    QJsonObject toJson() const override {
        return QJsonObject{
            {"type", quotaType()},
            {"maxAmount", m_maxAmount},
            {"token", m_token}
        };
    }
    
private:
    QString m_maxAmount;
    QString m_token;
};

/**
 * @brief Limit total transactions per time period
 * 
 * Denies operations after limit is exceeded.
 */
class TransactionLimitQuota : public ISessionQuota {
public:
    explicit TransactionLimitQuota(int maxTransactions = 10, 
                                    int periodHours = 24)
        : m_maxTransactions(maxTransactions)
        , m_periodHours(periodHours)
        , m_transactionCount(0) {}
    
    QString quotaType() const override { return "TransactionLimit"; }
    QString description() const override {
        return QString("Limit %1 transactions per %2 hours")
            .arg(m_maxTransactions).arg(m_periodHours);
    }
    
    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const QVariantMap& params) const override {
        Q_UNUSED(params)
        
        if (!descriptor) {
            return QuotaCheckResult::requireApproval();
        }
        
        // Only count write commands
        if (descriptor->type() != CommandType::Write) {
            return QuotaCheckResult::requireApproval();
        }
        
        // Check period reset
        const_cast<TransactionLimitQuota*>(this)->checkPeriodReset();
        
        if (m_transactionCount >= m_maxTransactions) {
            return QuotaCheckResult::deny(
                QString("Transaction limit exceeded (%1/%2 in last %3 hours)")
                    .arg(m_transactionCount).arg(m_maxTransactions).arg(m_periodHours));
        }
        
        // Within limit - doesn't change approval requirement
        return QuotaCheckResult::requireApproval();
    }
    
    void recordExecution(const ICommandDescriptor* descriptor,
                         const QVariantMap& params) override {
        Q_UNUSED(params)
        if (descriptor && descriptor->type() == CommandType::Write) {
            checkPeriodReset();
            m_transactionCount++;
        }
    }
    
    void reset() override {
        m_transactionCount = 0;
        m_periodStart = QDateTime::currentDateTime();
    }
    
    QJsonObject usageInfo() const override {
        return QJsonObject{
            {"count", m_transactionCount},
            {"limit", m_maxTransactions},
            {"periodHours", m_periodHours},
            {"periodStart", m_periodStart.toString(Qt::ISODate)}
        };
    }
    
    QJsonObject toJson() const override {
        return QJsonObject{
            {"type", quotaType()},
            {"maxTransactions", m_maxTransactions},
            {"periodHours", m_periodHours},
            // Include runtime state for persistence
            {"currentCount", m_transactionCount},
            {"periodStart", m_periodStart.isValid() ? m_periodStart.toString(Qt::ISODate) : QString()}
        };
    }
    
    /**
     * @brief Restore runtime state from JSON
     */
    void restoreState(int count, const QDateTime& periodStart) {
        m_transactionCount = count;
        m_periodStart = periodStart;
        checkPeriodReset(); // Validate period hasn't expired
    }
    
private:
    void checkPeriodReset() {
        QDateTime now = QDateTime::currentDateTime();
        if (m_periodStart.isNull() || 
            m_periodStart.secsTo(now) > m_periodHours * 3600) {
            m_periodStart = now;
            m_transactionCount = 0;
        }
    }
    
    int m_maxTransactions;
    int m_periodHours;
    int m_transactionCount;
    QDateTime m_periodStart;
};

/**
 * @brief Category-based restriction quota
 * 
 * Denies commands from specified categories.
 */
class CategoryRestrictionQuota : public ISessionQuota {
public:
    explicit CategoryRestrictionQuota(const QStringList& deniedCategories = {})
        : m_deniedCategories(deniedCategories) {}
    
    QString quotaType() const override { return "CategoryRestriction"; }
    QString description() const override { 
        return QString("Deny categories: %1").arg(m_deniedCategories.join(", "));
    }
    
    void denyCategory(const QString& category) { 
        if (!m_deniedCategories.contains(category)) {
            m_deniedCategories.append(category);
        }
    }
    
    void allowCategory(const QString& category) { 
        m_deniedCategories.removeAll(category);
    }
    
    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const QVariantMap& params) const override {
        Q_UNUSED(params)
        if (!descriptor) {
            return QuotaCheckResult::requireApproval();
        }
        
        if (m_deniedCategories.contains(descriptor->category())) {
            return QuotaCheckResult::deny(
                QString("Category '%1' is not allowed").arg(descriptor->category()));
        }
        // Category allowed - doesn't change approval requirement
        return QuotaCheckResult::requireApproval();
    }
    
    QJsonObject toJson() const override {
        return QJsonObject{
            {"type", quotaType()},
            {"deniedCategories", QJsonArray::fromStringList(m_deniedCategories)}
        };
    }
    
private:
    QStringList m_deniedCategories;
};

} // namespace CommandExecution

#endif // ISESSION_QUOTA_H

