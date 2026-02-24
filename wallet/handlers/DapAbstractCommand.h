#pragma once

#include <string>
#include <vector>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#include "Helpers/CommandKeys.h"
#include "Helpers/OperationContext.h"

namespace CommandExecution {
    class IExecutionSession;
}

class DapAbstractCommand
{
public:
    virtual ~DapAbstractCommand() = default;

    const std::string& name() const { return m_name; }

    void setSession(CommandExecution::IExecutionSession* session) { m_session = session; }
    CommandExecution::IExecutionSession* session() const { return m_session; }

    void setOperationContext(const OperationContext& ctx) { m_opContext = ctx; }
    OperationContext& operationContext() { return m_opContext; }
    const OperationContext& operationContext() const { return m_opContext; }

    std::string nodeUrl() const { return m_opContext.nodeUrl; }
    std::string nodeMode() const { return m_opContext.nodeMode; }

    struct NodeErrorResult
    {
        bool hasErrors = false;
        std::string message;
        DapJsonArray errors;
    };

    static NodeErrorResult collectNodeErrors(const DapJsonObject& request);

    virtual DapJsonValue executeCommand(const DapJsonObject& params);

    virtual void forceStopAllOperations() { m_shuttingDown = true; }
    bool isShuttingDown() const { return m_shuttingDown; }

protected:
    explicit DapAbstractCommand(const std::string& name);

    virtual void initRegularRequestController() {}
    std::string getParamsByKey(const std::string& key, const std::vector<std::string>& params);
    static std::string checkFeeInfo(DapJsonObject& data);

    static constexpr const char* RESULT_KEY = "result";
    static constexpr const char* ERROR_KEY = "error";
    static constexpr const char* WALLET_NON_ACTIVE_KEY = "non-Active";

    std::string m_name;
    bool m_shuttingDown = false;
    CommandExecution::IExecutionSession* m_session = nullptr;
    OperationContext m_opContext;
};
