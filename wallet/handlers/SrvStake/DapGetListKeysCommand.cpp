#include "DapGetListKeysCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/SrvStake/DapSrvStakeListKeysRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetListKeysCommand"

DapGetListKeysCommand::DapGetListKeysCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetListKeysCommand::executeCommand(const DapJsonObject& params)
{
    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    std::string errorMsg;
    DapJsonObject data;

    auto requestResult = DapSrvStakeListKeysRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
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
    else if(!request.contains("result"))
    {
        dapWarning() << "[" LOG_TAG "] The result block was not found.";
        errorMsg = "The result block was not found, the node output may have changed.";
    }
    else
    {
        DapJsonArray resultArr = request.value("result").toArray();

        if(resultArr.isEmpty())
        {
            dapWarning() << "[" LOG_TAG "] The structure of the command output may have been changed.";
            errorMsg = "The structure of the command output may have been changed.";
        }
        else
        {
            DapJsonValue resultObj = resultArr.at(0);
            DapJsonArray keyArray;

            if(resultObj.isObject())
            {
                DapJsonArray errArr = resultObj.toObject().value("errors").toArray();
                if(!errArr.isEmpty())
                {
                    errorMsg = errArr.at(0).toObject().value("message").toString();
                }
                else
                {
                    errorMsg = "not found";
                }
            }
            else
            {
                DapJsonArray resultArray = resultObj.toArray();
                for(int i = 0; i < static_cast<int>(resultArray.size()); ++i)
            {
                DapJsonObject itemObject = resultArray.at(i).toObject();

                if(itemObject.contains("total_keys"))
                {
                    data.insert(Dap::JsonKeys::TOTAL_KEYS, itemObject.value("total_keys"));
                    data.insert(Dap::JsonKeys::TOTAL_WEIGHT_COINS, itemObject.value("total_weight_coins"));
                    data.insert(Dap::JsonKeys::TOTAL_WEIGHT_STR, itemObject.value("total_weight_str"));
                    data.insert(Dap::JsonKeys::TOTAL_EFFECTIVE_WEIGHT_COINS, itemObject.value("total_effective_weight_coins"));
                    data.insert(Dap::JsonKeys::TOTAL_EFFECTIVE_WEIGHT, itemObject.value("total_effective_weight"));
                    data.insert(Dap::JsonKeys::KEY_DELEGATING_MIN_VALUE, itemObject.value("key_delegating_min_value"));
                    data.insert(Dap::JsonKeys::KEY_DELEGATING_MIN_VALUE_TICKER, itemObject.value("key_delegating_min_value_ticker"));
                    data.insert(Dap::JsonKeys::EACH_VALIDATOR_MAX_RELATED_WEIGHT, itemObject.value("each_validator_max_related_weight"));
                }
                else
                {
                    DapJsonObject object;
                    object.insert(Dap::JsonKeys::PKEY_HASH, itemObject.value("pkey_hash"));
                    object.insert(Dap::JsonKeys::STAKE_VALUE, itemObject.value("stake_value"));
                    object.insert(Dap::JsonKeys::EFFECTIVE_VALUE, itemObject.value("effective_value"));
                    object.insert(Dap::JsonKeys::RELATED_WEIGHT, itemObject.value("related_weight"));
                    object.insert(Dap::JsonKeys::TX_HASH, itemObject.value("tx_hash"));
                    object.insert(Dap::JsonKeys::NODE_ADDR, itemObject.value("node_addr"));
                    object.insert(Dap::JsonKeys::SOVEREIGN_ADDR, itemObject.value("sovereign_addr"));
                    object.insert(Dap::JsonKeys::SOVEREIGN_TAX, itemObject.value("sovereign_tax"));
                    object.insert(Dap::JsonKeys::ACTIVE, itemObject.value("active"));
                    keyArray.append(DapJsonValue(object));
                }
            }
            data.insert("keys", DapJsonValue(keyArray));
            }
        }
    }

    data.insert("networkName", DapJsonValue(net));

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(data));
    if(!errorMsg.empty())
    {
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetListKeysCommand, "staking")
