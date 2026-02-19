#include "DapLedgerTxHashCommand.h"
#include "Requests/RequestValidator/DapLedgerInfoRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapLedgerTxHashCommand::DapLedgerTxHashCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapLedgerTxHashCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto respond = DapLedgerInfoRequest(operationContext()).requestToNode(requestMap);
    auto respondStruct = DapRequestBase::getJsonResultDoc(respond, "ledger info");

    DapJsonObject resultObj;
    std::string errorMsg;

    DapJsonValue resultValue = respondStruct.result;
    DapJsonObject result;

    if(resultValue.isNull())
    {
        errorMsg = "Error";
    }
    else if(resultValue.isArray() && !resultValue.toArray().isEmpty())
    {
        result = resultValue.toArray().at(0).toObject();
    }

    auto getErrorMessageFromData = [](const DapJsonObject& resultToCheck) -> std::string
    {
        if(resultToCheck.contains("errors") && resultToCheck.value("errors").isArray())
        {
            DapJsonArray arr = resultToCheck.value("errors").toArray();
            if(!arr.isEmpty() && arr.at(0).isObject())
            {
                DapJsonObject msgsObj = arr.at(0).toObject();
                if(msgsObj.contains("message") && msgsObj.value("message").isString())
                {
                    return msgsObj.value("message").toString();
                }
            }
        }
        return std::string();
    };

    if(errorMsg.empty())
    {
        std::string dataErrMsg = getErrorMessageFromData(result);
        if(!dataErrMsg.empty())
        {
            resultObj.insert(ERROR_KEY, DapJsonValue(dataErrMsg));
        }
        else
        {
            resultObj.insert(RESULT_KEY, DapJsonValue(result));
        }
    }
    else
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapLedgerTxHashCommand, "general")
