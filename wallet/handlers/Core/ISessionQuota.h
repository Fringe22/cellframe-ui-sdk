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
 * @brief Quota check result
 */
struct QuotaCheckResult {
    bool allowed = true;        ///< Whether operation is allowed
    bool skipApproval = false;  ///< Whether approval can be skipped (auto-approve)
    QString message;            ///< Human-readable message (error or info)
    
    static QuotaCheckResult allow(bool autoApprove = false, const QString& msg = QString()) {
        return {true, autoApprove, msg};
    }
    
    static QuotaCheckResult deny(const QString& reason) {
        return {false, false, reason};
    }
};

/**
 * @brief Interface for session-level quotas
 * 
 * Quotas control what operations a session can perform.
 * They can:
 * - Deny operations entirely
 * - Allow operations to skip user approval (auto-approve)
 * - Track usage and enforce limits
 * 
 * Multiple quotas can be combined. For execution to proceed:
 * - ALL quotas must return allowed=true
 * - If ANY quota returns skipApproval=true, approval is skipped
 * 
 * Example quota types:
 * - TrustedMethodsQuota: Auto-approve specific read methods
 * - AmountLimitQuota: Auto-approve transactions under threshold
 * - DailyLimitQuota: Limit number of transactions per day
 * - RateLimitQuota: Limit requests per time window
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
     */
    virtual QJsonObject toJson() const { return QJsonObject{{"type", quotaType()}}; }
    
    /**
     * @brief Create quota from JSON configuration
     */
    static std::shared_ptr<ISessionQuota> fromJson(const QJsonObject& json);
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
        if (descriptor->type() == CommandType::Read) {
            return QuotaCheckResult::allow(true, "Read operation auto-approved");
        }
        return QuotaCheckResult::allow(false); // Write ops need normal flow
    }
};

/**
 * @brief Auto-approve specific trusted methods
 * 
 * Maintains a whitelist of method names that can be auto-approved.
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
        if (m_trustedMethods.contains(descriptor->commandName())) {
            return QuotaCheckResult::allow(true, "Trusted method auto-approved");
        }
        // Also check aliases
        for (const QString& alias : descriptor->aliases()) {
            if (m_trustedMethods.contains(alias)) {
                return QuotaCheckResult::allow(true, "Trusted method (alias) auto-approved");
            }
        }
        return QuotaCheckResult::allow(false);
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
        // Only applies to write commands
        if (descriptor->type() != CommandType::Write) {
            return QuotaCheckResult::allow(false);
        }
        
        // Check if amount is specified and under limit
        QString amount = params.value("amount").toString();
        if (amount.isEmpty()) {
            amount = params.value("value").toString();
        }
        
        if (amount.isEmpty()) {
            return QuotaCheckResult::allow(false); // Can't determine, use normal flow
        }
        
        // Token check if specified
        if (!m_token.isEmpty()) {
            QString txToken = params.value("token").toString();
            if (txToken.isEmpty()) {
                txToken = params.value("ticker").toString();
            }
            if (txToken != m_token) {
                return QuotaCheckResult::allow(false);
            }
        }
        
        // Compare amounts (string comparison works for datoshi as they're integers)
        bool ok1, ok2;
        qulonglong txAmount = amount.toULongLong(&ok1);
        qulonglong maxAmount = m_maxAmount.toULongLong(&ok2);
        
        if (ok1 && ok2 && txAmount <= maxAmount) {
            return QuotaCheckResult::allow(true, 
                QString("Transaction under auto-approve limit (%1 <= %2)")
                    .arg(txAmount).arg(maxAmount));
        }
        
        return QuotaCheckResult::allow(false);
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
        
        // Only count write commands
        if (descriptor->type() != CommandType::Write) {
            return QuotaCheckResult::allow(false);
        }
        
        // Check period reset
        const_cast<TransactionLimitQuota*>(this)->checkPeriodReset();
        
        if (m_transactionCount >= m_maxTransactions) {
            return QuotaCheckResult::deny(
                QString("Transaction limit exceeded (%1/%2 in last %3 hours)")
                    .arg(m_transactionCount).arg(m_maxTransactions).arg(m_periodHours));
        }
        
        return QuotaCheckResult::allow(false);
    }
    
    void recordExecution(const ICommandDescriptor* descriptor,
                         const QVariantMap& params) override {
        Q_UNUSED(params)
        if (descriptor->type() == CommandType::Write) {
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
            {"periodHours", m_periodHours}
        };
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
        if (m_deniedCategories.contains(descriptor->category())) {
            return QuotaCheckResult::deny(
                QString("Category '%1' is not allowed").arg(descriptor->category()));
        }
        return QuotaCheckResult::allow(false);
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

