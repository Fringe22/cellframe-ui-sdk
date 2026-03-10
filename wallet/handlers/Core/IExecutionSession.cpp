/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "IExecutionSession.h"
#include "ISessionQuota.h"
#include "QuotaFactory.h"
#include <DapLogCpp/DapLog.h>
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

#define LOG_TAG "[ExecutionSession]"

namespace {

static std::string generateUuid()
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<uint32_t> dist(0, 0xFFFFFFFF);

    auto hex = [](uint32_t v, int digits) -> std::string
    {
        std::ostringstream ss;
        ss << std::hex << std::setw(digits) << std::setfill('0') << (v & ((1ULL << (digits * 4)) - 1));
        return ss.str();
    };

    uint32_t a = dist(gen);
    uint32_t b = dist(gen);
    uint32_t c = dist(gen);
    uint32_t d = dist(gen);

    return hex(a, 8) + "-" + hex(b, 4) + "-4" + hex(b >> 16, 3) + "-" +
           hex((c & 0x3FFF) | 0x8000, 4) + "-" + hex(d, 8) + hex(c >> 16, 4);
}

static std::string sourceToString(CommandExecution::SessionSource src)
{
    switch(src)
    {
    case CommandExecution::SessionSource::UI:       return "UI";
    case CommandExecution::SessionSource::Web3:     return "Web3";
    case CommandExecution::SessionSource::Internal: return "Internal";
    case CommandExecution::SessionSource::Script:   return "Script";
    }
    return "Unknown";
}

static std::string stateToString(CommandExecution::SessionState st)
{
    switch(st)
    {
    case CommandExecution::SessionState::Active:     return "Active";
    case CommandExecution::SessionState::Suspended:  return "Suspended";
    case CommandExecution::SessionState::Terminated: return "Terminated";
    }
    return "Unknown";
}

static bool containsStr(const std::vector<std::string>& vec, const std::string& val)
{
    return std::find(vec.begin(), vec.end(), val) != vec.end();
}

} // anonymous namespace

namespace CommandExecution {

// ==================== IExecutionSession Default Implementations ====================

bool IExecutionSession::canExecuteCommand(const ICommandDescriptor* descriptor) const
{
    if(!descriptor)
        return false;
    if(state() != SessionState::Active)
        return false;

    auto categories = allowedCategories();
    if(!categories.empty() && !containsStr(categories, descriptor->category()))
        return false;

    return true;
}

bool IExecutionSession::canAccessNetwork(const std::string& network) const
{
    auto networks = allowedNetworks();
    return networks.empty() || containsStr(networks, network);
}

bool IExecutionSession::canAccessWallet(const std::string& walletName) const
{
    auto wallets = allowedWallets();
    return wallets.empty() || containsStr(wallets, walletName);
}

QuotaCheckResult IExecutionSession::checkQuotas(const ICommandDescriptor* descriptor,
                                                 const DapJsonObject& params) const
{
    if(!descriptor)
        return QuotaCheckResult::requireApproval("Unknown command");

    QuotaCheckResult result;
    ApprovalRequirement requirement = descriptor->approvalRequirement();

    switch(requirement)
    {
    case ApprovalRequirement::None:
        result = QuotaCheckResult::autoApprove("No approval required by descriptor");
        break;
    case ApprovalRequirement::Required:
        return QuotaCheckResult::requireApproval("Always requires approval");
    case ApprovalRequirement::Optional:
    default:
        result = QuotaCheckResult::requireApproval("Default: approval required");
        break;
    }

    for(const auto& quota : quotas())
    {
        QuotaCheckResult quotaResult = quota->check(descriptor, params);
        result = QuotaCheckResult::combine(result, quotaResult);

        if(result.decision == QuotaDecision::Denied)
            return result;
    }

    return result;
}

DapJsonObject IExecutionSession::toSessionInfoJson() const
{
    DapJsonObject json;
    json.insert("sessionId", sessionId());
    json.insert("displayName", displayName());
    json.insert("source", sourceToString(source()));
    json.insert("state", stateToString(state()));

    DapJsonObject peer = peerMetadata();
    if(!peer.isEmpty())
        json.insert("peerMetadata", DapJsonValue(peer));

    auto networks = allowedNetworks();
    if(!networks.empty())
    {
        DapJsonArray arr;
        for(const auto& n : networks) arr.append(DapJsonValue(n));
        json.insert("allowedNetworks", DapJsonValue(arr));
    }

    auto wallets = allowedWallets();
    if(!wallets.empty())
    {
        DapJsonArray arr;
        for(const auto& w : wallets) arr.append(DapJsonValue(w));
        json.insert("allowedWallets", DapJsonValue(arr));
    }

    auto categories = allowedCategories();
    if(!categories.empty())
    {
        DapJsonArray arr;
        for(const auto& c : categories) arr.append(DapJsonValue(c));
        json.insert("allowedCategories", DapJsonValue(arr));
    }

    return json;
}

DapJsonObject IExecutionSession::toJson() const
{
    DapJsonObject json = toSessionInfoJson();

    DapJsonArray quotasArray;
    for(const auto& quota : quotas())
    {
        quotasArray.append(DapJsonValue(quota->toJson()));
    }
    if(!quotasArray.isEmpty())
        json.insert("quotas", DapJsonValue(quotasArray));

    return json;
}

// ==================== ExecutionSessionBase Implementation ====================

ExecutionSessionBase::ExecutionSessionBase(const std::string& sessionId)
    : m_sessionId(sessionId.empty() ? generateUuid() : sessionId)
{
    dapDebug() << LOG_TAG << "Created session:" << m_sessionId;
}

bool ExecutionSessionBase::canExecuteCommand(const ICommandDescriptor* descriptor) const
{
    if(!IExecutionSession::canExecuteCommand(descriptor))
        return false;

    for(const auto& quota : m_quotas)
    {
        QuotaCheckResult result = quota->check(descriptor, DapJsonObject{});
        if(result.decision == QuotaDecision::Denied)
        {
            dapWarning() << LOG_TAG << "Quota" << quota->quotaType()
                         << "denied command" << descriptor->commandName()
                         << ":" << result.message;
            return false;
        }
    }

    return true;
}

bool ExecutionSessionBase::canAccessNetwork(const std::string& network) const
{
    return IExecutionSession::canAccessNetwork(network);
}

bool ExecutionSessionBase::canAccessWallet(const std::string& walletName) const
{
    return IExecutionSession::canAccessWallet(walletName);
}

QuotaCheckResult ExecutionSessionBase::checkQuotas(const ICommandDescriptor* descriptor,
                                                    const DapJsonObject& params) const
{
    if(!descriptor)
        return QuotaCheckResult::requireApproval("Unknown command");

    QuotaCheckResult result;
    ApprovalRequirement requirement = descriptor->approvalRequirement();

    switch(requirement)
    {
    case ApprovalRequirement::None:
        result = QuotaCheckResult::autoApprove("No approval required by descriptor");
        break;
    case ApprovalRequirement::Required:
        return QuotaCheckResult::requireApproval("Always requires approval");
    case ApprovalRequirement::Optional:
    default:
        result = QuotaCheckResult::requireApproval("Default: approval required");
        break;
    }

    for(const auto& quota : m_quotas)
    {
        QuotaCheckResult quotaResult = quota->check(descriptor, params);
        result = QuotaCheckResult::combine(result, quotaResult);

        if(result.decision == QuotaDecision::Denied)
        {
            dapWarning() << LOG_TAG << "Quota" << quota->quotaType()
                         << "denied" << descriptor->commandName()
                         << ":" << result.message;
            return result;
        }

        if(quotaResult.decision == QuotaDecision::AutoApproved)
        {
            dapDebug() << LOG_TAG << "Quota" << quota->quotaType()
                       << "allows auto-approve for" << descriptor->commandName();
        }
    }

    return result;
}

void ExecutionSessionBase::recordExecution(const ICommandDescriptor* descriptor,
                                            const DapJsonObject& params)
{
    for(auto& quota : m_quotas)
    {
        quota->recordExecution(descriptor, params);
    }
}

void ExecutionSessionBase::addQuota(std::shared_ptr<ISessionQuota> quota)
{
    if(quota)
    {
        removeQuota(quota->quotaType());
        m_quotas.push_back(quota);
        dapDebug() << LOG_TAG << "Added quota:" << quota->quotaType()
                   << "to session:" << m_sessionId;
    }
}

void ExecutionSessionBase::removeQuota(const std::string& quotaType)
{
    auto it = std::remove_if(m_quotas.begin(), m_quotas.end(),
        [&quotaType](const std::shared_ptr<ISessionQuota>& q)
        {
            return q->quotaType() == quotaType;
        });
    if(it != m_quotas.end())
    {
        m_quotas.erase(it, m_quotas.end());
        dapDebug() << LOG_TAG << "Removed quota:" << quotaType
                   << "from session:" << m_sessionId;
    }
}

DapJsonObject ExecutionSessionBase::executionContext() const
{
    DapJsonObject ctx;
    ctx.insert("sessionId", m_sessionId);
    ctx.insert("sessionSource", static_cast<int64_t>(source()));
    ctx.insert("sessionName", displayName());
    return ctx;
}

std::string ExecutionSessionBase::displayName() const
{
    if(!m_displayName.empty())
        return m_displayName;

    switch(source())
    {
    case SessionSource::UI:       return "Wallet UI";
    case SessionSource::Web3:     return "Web3";
    case SessionSource::Internal: return "Internal";
    case SessionSource::Script:   return "Script";
    }
    return m_sessionId;
}

DapJsonObject ExecutionSessionBase::toJson() const
{
    DapJsonObject json;

    json.insert("sessionId", m_sessionId);
    json.insert("displayName", displayName());
    json.insert("source", sourceToString(source()));
    json.insert("protocolId", protocolId());
    json.insert("state", stateToString(m_state));

    if(!m_peerMetadata.isEmpty())
        json.insert("peerMetadata", DapJsonValue(m_peerMetadata));

    auto insertStringArray = [&json](const std::string& key, const std::vector<std::string>& vec)
    {
        if(!vec.empty())
        {
            DapJsonArray arr;
            for(const auto& s : vec) arr.append(DapJsonValue(s));
            json.insert(key, DapJsonValue(arr));
        }
    };

    insertStringArray("allowedNetworks", m_allowedNetworks);
    insertStringArray("allowedWallets", m_allowedWallets);
    insertStringArray("allowedCategories", m_allowedCategories);

    DapJsonArray quotasArray;
    for(const auto& quota : m_quotas)
    {
        quotasArray.append(DapJsonValue(quota->toJson()));
    }
    if(!quotasArray.isEmpty())
        json.insert("quotas", DapJsonValue(quotasArray));

    return json;
}

bool ExecutionSessionBase::restoreFromJson(const DapJsonObject& json)
{
    dapDebug() << LOG_TAG << "Restoring session from JSON:" << m_sessionId;

    if(json.contains("displayName"))
        m_displayName = json.value("displayName").toString();

    std::string stateStr = json.value("state").toString();
    if(stateStr == "Active")          m_state = SessionState::Active;
    else if(stateStr == "Suspended")  m_state = SessionState::Suspended;
    else if(stateStr == "Terminated") m_state = SessionState::Terminated;

    if(json.contains("peerMetadata"))
        m_peerMetadata = json.value("peerMetadata").toObject();

    auto readStringArray = [&json](const std::string& key) -> std::vector<std::string>
    {
        std::vector<std::string> result;
        if(json.contains(key))
        {
            DapJsonArray arr = json.value(key).toArray();
            for(int i = 0; i < arr.size(); ++i)
                result.push_back(arr.at(i).toString());
        }
        return result;
    };

    m_allowedNetworks = readStringArray("allowedNetworks");
    m_allowedWallets = readStringArray("allowedWallets");
    m_allowedCategories = readStringArray("allowedCategories");

    if(json.contains("quotas"))
    {
        clearQuotas();
        DapJsonArray quotasArr = json.value("quotas").toArray();
        auto restoredQuotas = QuotaFactory::instance()->createFromJsonArray(quotasArr);
        for(auto& quota : restoredQuotas)
        {
            addQuota(quota);
        }
        dapDebug() << LOG_TAG << "Restored" << restoredQuotas.size() << "quotas for session:" << m_sessionId;
    }

    return true;
}

// ==================== UISession Implementation ====================

UISession::UISession()
    : ExecutionSessionBase("ui-session")
{
    setDisplayName("Wallet UI");
    addQuota(std::make_shared<ReadOnlyAutoApproveQuota>());
}

// ==================== SystemSession Implementation ====================

SystemSession::SystemSession()
    : ExecutionSessionBase("system-session")
{
    setDisplayName("System");
}

QuotaCheckResult SystemSession::checkQuotas(const ICommandDescriptor* descriptor,
                                             const DapJsonObject& params) const
{
    (void)descriptor;
    (void)params;
    return QuotaCheckResult::autoApprove("System session: auto-approved");
}

} // namespace CommandExecution
