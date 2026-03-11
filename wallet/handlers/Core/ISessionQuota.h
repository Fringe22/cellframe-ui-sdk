/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef ISESSION_QUOTA_H
#define ISESSION_QUOTA_H

#include "ICommandDescriptor.h"
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>
#include <algorithm>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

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
    Denied,
    ApprovalRequired,
    AutoApproved
};

/**
 * @brief Quota check result with decision and message
 */
struct QuotaCheckResult
{
    QuotaDecision decision = QuotaDecision::ApprovalRequired;
    std::string message;

    static QuotaCheckResult deny(const std::string& reason)
    {
        return {QuotaDecision::Denied, reason};
    }

    static QuotaCheckResult requireApproval(const std::string& msg = {})
    {
        return {QuotaDecision::ApprovalRequired, msg};
    }

    static QuotaCheckResult autoApprove(const std::string& msg = {})
    {
        return {QuotaDecision::AutoApproved, msg};
    }

    /**
     * @brief Combine two quota results - stricter decision wins
     *
     * Priority: Denied > ApprovalRequired > AutoApproved
     */
    static QuotaCheckResult combine(const QuotaCheckResult& a, const QuotaCheckResult& b)
    {
        if(a.decision == QuotaDecision::Denied)
            return a;
        if(b.decision == QuotaDecision::Denied)
            return b;
        if(a.decision == QuotaDecision::ApprovalRequired)
            return a;
        if(b.decision == QuotaDecision::ApprovalRequired)
            return b;
        return a;
    }

    bool isAllowed() const { return decision != QuotaDecision::Denied; }
    bool canSkipApproval() const { return decision == QuotaDecision::AutoApproved; }
};

/**
 * @brief Interface for session-level quotas
 *
 * Quotas control what operations a session can perform.
 */
class ISessionQuota
{
public:
    virtual ~ISessionQuota() = default;

    virtual std::string quotaType() const = 0;
    virtual std::string description() const { return {}; }

    virtual QuotaCheckResult check(const ICommandDescriptor* descriptor,
                                   const DapJsonObject& params) const = 0;

    virtual void recordExecution(const ICommandDescriptor* descriptor,
                                 const DapJsonObject& params) {}

    virtual void reset() {}

    virtual DapJsonObject usageInfo() const { return DapJsonObject(); }

    virtual DapJsonObject toJson() const
    {
        DapJsonObject obj;
        obj.insert("type", quotaType());
        return obj;
    }
};

// ==================== Common Quota Implementations ====================

/**
 * @brief Auto-approve all read operations
 */
class ReadOnlyAutoApproveQuota : public ISessionQuota
{
public:
    std::string quotaType() const override { return "ReadOnlyAutoApprove"; }
    std::string description() const override { return "Auto-approve read-only operations"; }

    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const DapJsonObject& params) const override
    {
        (void)params;
        if(descriptor && descriptor->type() == CommandType::Read)
        {
            return QuotaCheckResult::autoApprove("Read operation auto-approved");
        }
        return QuotaCheckResult::requireApproval();
    }
};

/**
 * @brief Auto-approve specific trusted methods
 */
class TrustedMethodsQuota : public ISessionQuota
{
public:
    explicit TrustedMethodsQuota(const std::vector<std::string>& trustedMethods = {})
        : m_trustedMethods(trustedMethods) {}

    std::string quotaType() const override { return "TrustedMethods"; }
    std::string description() const override { return "Auto-approve trusted methods"; }

    void addTrustedMethod(const std::string& method) { m_trustedMethods.push_back(method); }
    void removeTrustedMethod(const std::string& method)
    {
        m_trustedMethods.erase(
            std::remove(m_trustedMethods.begin(), m_trustedMethods.end(), method),
            m_trustedMethods.end());
    }
    const std::vector<std::string>& trustedMethods() const { return m_trustedMethods; }

    QuotaCheckResult check(const ICommandDescriptor* descriptor,
                           const DapJsonObject& params) const override
    {
        (void)params;
        if(!descriptor)
        {
            return QuotaCheckResult::requireApproval();
        }

        auto findMethod = [this](const std::string& name) -> bool
        {
            return std::find(m_trustedMethods.begin(), m_trustedMethods.end(), name) != m_trustedMethods.end();
        };

        if(findMethod(descriptor->commandName()))
        {
            return QuotaCheckResult::autoApprove("Trusted method auto-approved");
        }
        for(const std::string& alias : descriptor->aliases())
        {
            if(findMethod(alias))
            {
                return QuotaCheckResult::autoApprove("Trusted method (alias) auto-approved");
            }
        }
        return QuotaCheckResult::requireApproval();
    }

    DapJsonObject toJson() const override
    {
        DapJsonObject obj;
        obj.insert("type", quotaType());
        DapJsonArray methodsArr;
        for(const auto& m : m_trustedMethods)
        {
            methodsArr.append(DapJsonValue(m));
        }
        obj.insert("methods", DapJsonValue(methodsArr));
        return obj;
    }

private:
    std::vector<std::string> m_trustedMethods;
};

} // namespace CommandExecution

#endif // ISESSION_QUOTA_H
