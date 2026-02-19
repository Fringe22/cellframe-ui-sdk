#include "DapGetRewardCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/SrvStake/DapSrvStakeRewardRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetRewardCommand"

DapGetRewardCommand::DapGetRewardCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetRewardCommand::executeCommand(const DapJsonObject& params)
{
    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string nodeAddr = params.value(Dap::KeysParam::ADDR).toString();

    std::string errorMsg;
    DapJsonObject data;

    auto requestResult = DapSrvStakeRewardRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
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
        DapJsonValue result = request.value("result");
        if(result.isArray())
        {
            DapJsonArray resultArray = result.toArray();
            if(!resultArray.isEmpty())
            {
                DapJsonArray rewardData = resultArray.at(0).toArray();

                std::string validatorAddr;
                std::string rewardsCoinsTotal;
                std::string rewardsValueTotal;
                DapJsonArray rewardList;

                for(int i = 0; i < rewardData.size(); ++i)
                {
                    DapJsonObject item = rewardData.at(i).toObject();

                    if(item.contains("limit"))
                    {
                        continue;
                    }

                    if(item.contains(Dap::JsonKeys::VALIDATOR_ADDR))
                    {
                        validatorAddr = item.value(Dap::JsonKeys::VALIDATOR_ADDR).toString();
                    }
                    else if(item.contains("reward_coins_total") && item.contains("reward_value_total"))
                    {
                        rewardsCoinsTotal = item.value("reward_coins_total").toString();
                        rewardsValueTotal = item.value("reward_value_total").toString();
                    }
                    else if(item.contains(Dap::JsonKeys::TX_HASH))
                    {
                        DapJsonObject rewardEntry;
                        rewardEntry.insert(Dap::JsonKeys::TX_HASH, item.value(Dap::JsonKeys::TX_HASH));

                        if(i + 1 < static_cast<int>(rewardData.size()))
                        {
                            DapJsonObject nextItem = rewardData.at(i + 1).toObject();
                            if(nextItem.contains("reward_coins_tx_out") && nextItem.contains("reward_value_tx_out"))
                            {
                                rewardEntry.insert(Dap::JsonKeys::REWARD_COINS_TX_OUT, nextItem.value("reward_coins_tx_out"));
                                rewardEntry.insert(Dap::JsonKeys::REWARD_VALUE_TX_OUT, nextItem.value("reward_value_tx_out"));
                                ++i;
                            }
                        }
                        rewardList.append(DapJsonValue(rewardEntry));
                    }
                }

                data.insert(Dap::JsonKeys::VALIDATOR_ADDR, DapJsonValue(validatorAddr));
                data.insert(Dap::JsonKeys::REWARD_COINS_TOTAL, DapJsonValue(rewardsCoinsTotal));
                data.insert(Dap::JsonKeys::REWARD_VALUE_TOTAL, DapJsonValue(rewardsValueTotal));
                data.insert(Dap::JsonKeys::REWARD_LIST, DapJsonValue(rewardList));
            }
            else
            {
                errorMsg = "Empty result array received";
            }
        }
        else
        {
            errorMsg = "Expected result to be an array";
        }
    }

    data.insert("networkName", DapJsonValue(net));
    data.insert("nodeAddr", DapJsonValue(nodeAddr));

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(data));
    if(!errorMsg.empty())
    {
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetRewardCommand, "staking")
