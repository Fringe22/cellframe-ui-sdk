#include "DapGetSrvStakeCheck.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/SrvStake/DapSrvStakeCheckRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvStakeCheck"

static bool toBool(const DapJsonValue& value)
{
    if(value.isBool())
    {
        return value.toBool();
    }
    else if(value.isString())
    {
        std::string s = value.toString();
        return (s == "true" || s == "True");
    }
    dapWarning() << "[" LOG_TAG "] Unaccounted-for value type";
    return false;
}

DapGetSrvStakeCheck::DapGetSrvStakeCheck(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvStakeCheck::executeCommand(const DapJsonObject& params)
{
    std::string errorMsg;
    DapJsonObject data;

    auto requestResult = DapSrvStakeCheckRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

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

    if(!request.value("result").isNull())
    {
        DapJsonValue resultValue = request.value("result");

        if(resultValue.isArray())
        {
            DapJsonArray resultArray = resultValue.toArray();
            if(!resultArray.isEmpty())
            {
                DapJsonObject srvStakeData = resultArray.at(0).toObject();

                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_ONLINE, DapJsonValue(toBool(srvStakeData.value("auto_online"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_PROC, DapJsonValue(toBool(srvStakeData.value("auto_proc"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_UPDATE, DapJsonValue(toBool(srvStakeData.value("auto_update"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_DATA_SIGNED, DapJsonValue(toBool(srvStakeData.value("data_signed"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_FOUND_CERT, DapJsonValue(toBool(srvStakeData.value("found_cert"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_ORDER, DapJsonValue(toBool(srvStakeData.value("order"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_SIGN_CORRECT, DapJsonValue(toBool(srvStakeData.value("sign_correct"))));
                data.insert(Dap::JsonKeys::SRV_STAKE_SUMMARY, srvStakeData.value("summary"));
                data.insert(Dap::JsonKeys::SRV_STAKE_VERSION, srvStakeData.value("version"));

                dapDebug() << "[" LOG_TAG "] Successfully parsed srv_stake check data";
            }
            else
            {
                dapWarning() << "[" LOG_TAG "] Empty result array in response";
                errorMsg = "Empty result array in srv_stake check response";
            }
        }
        else
        {
            dapWarning() << "[" LOG_TAG "] Result is not an array";
            errorMsg = "Invalid result format in srv_stake check response";
        }
    }

    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string txHash = params.value(Dap::KeysParam::TX_HASH).toString();

    data.insert("networkName", DapJsonValue(net));
    data.insert("txHash", DapJsonValue(txHash));

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(data));
    if(!errorMsg.empty())
    {
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvStakeCheck, "staking")
