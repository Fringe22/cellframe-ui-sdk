#include "DapTxCondInfoCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/TxCond/DapTxCondInfoRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCondInfoCommand"

DapTxCondInfoCommand::DapTxCondInfoCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapTxCondInfoCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject resultObject;
    DapJsonObject mainResult;

    auto requestResult = DapTxCondInfoRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

    auto errorResult = collectNodeErrors(request);
    if(errorResult.hasErrors)
    {
        dapDebug() << "[" LOG_TAG "] ERROR REQUEST: " << errorResult.message;

        mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(errorResult.message));
        if(!errorResult.errors.isEmpty())
        {
            mainResult.insert("errors", DapJsonValue(errorResult.errors));
        }
        resultObject.insert(ERROR_KEY, DapJsonValue(errorResult.message));
    }
    else
    {
        DapJsonArray resultArr = request.value("result").toArray();
        if(!resultArr.isEmpty())
        {
            DapJsonObject dataObj = resultArr.at(0).toObject();

            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Conditional transaction info retrieved")));
            mainResult.insert(Dap::JsonKeys::BALANCE, dataObj.value(Dap::JsonKeys::BALANCE));
            mainResult.insert(Dap::JsonKeys::OWNER_ADDR, dataObj.value(Dap::JsonKeys::OWNER_ADDR));
            mainResult.insert(Dap::JsonKeys::OWNER_PKEY_HASH, dataObj.value(Dap::JsonKeys::OWNER_PKEY_HASH));
            mainResult.insert(Dap::JsonKeys::SRV_UID, dataObj.value(Dap::JsonKeys::SRV_UID));
            mainResult.insert(Dap::JsonKeys::STATUS, dataObj.value(Dap::JsonKeys::STATUS));
            mainResult.insert(Dap::JsonKeys::TOKEN, dataObj.value(Dap::JsonKeys::TOKEN));
            mainResult.insert(Dap::JsonKeys::TX_FIRST, dataObj.value(Dap::JsonKeys::TX_FIRST));
            mainResult.insert(Dap::JsonKeys::TX_LAST, dataObj.value(Dap::JsonKeys::TX_LAST));
            mainResult.insert(Dap::JsonKeys::COND_PKEY_HASH, dataObj.value(Dap::JsonKeys::COND_PKEY_HASH));
            mainResult.insert(Dap::JsonKeys::TS_EXPIRES, dataObj.value(Dap::JsonKeys::TS_EXPIRES));
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Conditional transaction not found")));
        }
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapTxCondInfoCommand, "conditional")
