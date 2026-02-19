#include "DapCreateStakeOrder.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/SrvStake/DapSrvStakeOrderCreateRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapCreateStakeOrder"

DapCreateStakeOrder::DapCreateStakeOrder(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCreateStakeOrder::executeCommand(const DapJsonObject& params)
{
    DapJsonObject stakeOrderObject;

    if(params.contains(Dap::KeysParam::FROM))
    {
        stakeOrderObject.insert(Dap::KeysParam::FROM, params.value(Dap::KeysParam::FROM));
    }

    std::string errorMsg;
    std::string status;
    std::string hash;

    auto requestResult = DapSrvStakeOrderCreateRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

    dapDebug() << "[" LOG_TAG "] result: " << requestDoc.toJson();

    if(!request.value("errors").isNull())
    {
        DapJsonArray errArr = request.value("errors").toArray();
        if(!errArr.isEmpty())
        {
            DapJsonObject errObj = errArr.at(0).toObject().value("error").toObject();
            errorMsg = errObj.value("message").toString();
        }
        dapDebug() << "[" LOG_TAG "] ERROR REQUEST: " << errorMsg;
    }
    else if(!request.contains("result"))
    {
        dapWarning() << "[" LOG_TAG "] The result block was not found.";
        errorMsg = "The result block was not found, the node output may have changed.";
    }
    else
    {
        DapJsonArray result = request.value("result").toArray();

        if(result.isEmpty())
        {
            errorMsg = "It is possible to change the output of the node. there is no result.";
        }
        else
        {
            DapJsonObject firstValue = result.at(0).toObject();
            if(firstValue.contains("errors"))
            {
                errorMsg = firstValue.value("errors").toString();
            }
            status = firstValue.value("status").toString();
            hash = firstValue.value("order_hash").toString();
        }
    }

    if(status == "success")
    {
        stakeOrderObject.insert("success", DapJsonValue(true));
        stakeOrderObject.insert("message", DapJsonValue(std::string("Stake order successfully created")));
        stakeOrderObject.insert("tx_hash", DapJsonValue(hash));
    }
    else
    {
        stakeOrderObject.insert("success", DapJsonValue(false));
        stakeOrderObject.insert("message", DapJsonValue(DapJsonObject(request)));
    }

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(stakeOrderObject));

    if(!errorMsg.empty())
    {
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateStakeOrder, "staking")
