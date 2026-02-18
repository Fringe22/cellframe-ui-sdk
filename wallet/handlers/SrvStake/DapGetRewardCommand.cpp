#include "DapGetRewardCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/SrvStake/DapSrvStakeRewardRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

DapGetRewardCommand::DapGetRewardCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetRewardCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto nodeAddr = paramsMap.value(Dap::KeysParam::ADDR).toString();

    QString errorMsg;
    QJsonObject resultObject;
    QJsonObject data;

    auto requestResult = DapSrvStakeRewardRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();
    
    if (!request["errors"].isNull())
    {
        QJsonArray errArr = request.value("errors").toArray();
        QJsonObject errObj = errArr.first().toObject().value("error").toObject();
        errorMsg = errObj["message"].toString();
        qDebug() << "[DapGetRewardCommand] ERROR REQUEST: " << errorMsg;
    }
    else if (!request.contains("result"))
    {
        qWarning() << "[DapGetRewardCommand][respondToClient] The result block was not found, the node output may have changed.";
        errorMsg = "The result block was not found, the node output may have changed.";
    }
    else
    {
        auto result = request.value("result");
        if (result.isArray())
        {
            QJsonArray resultArray = result.toArray();
            if (!resultArray.isEmpty())
            {
                QJsonArray rewardData = resultArray[0].toArray();
                
                QString validatorAddr;
                QString rewardsCoinsTotal;
                QString rewardsValueTotal;
                QJsonArray rewardList;
                
                for (int i = 0; i < rewardData.size(); ++i)
                {
                    QJsonObject item = rewardData[i].toObject();
                    
                    if (item.contains("limit"))
                    {
                        continue;
                    }
                    
                    if (item.contains(Dap::JsonKeys::VALIDATOR_ADDR))
                    {
                        validatorAddr = item.value(Dap::JsonKeys::VALIDATOR_ADDR).toString();
                    }
                    
                    else if (item.contains("reward_coins_total") &&
                             item.contains("reward_value_total"))
                    {
                        rewardsCoinsTotal = item.value("reward_coins_total").toString();
                        rewardsValueTotal = item.value("reward_value_total").toString();
                    }
                    
                    else if (item.contains(Dap::JsonKeys::TX_HASH))
                    {
                        QJsonObject rewardEntry;
                        rewardEntry.insert(Dap::JsonKeys::TX_HASH, item.value(Dap::JsonKeys::TX_HASH).toString());
                        
                        if (i + 1 < rewardData.size())
                        {
                            QJsonObject nextItem = rewardData[i + 1].toObject();
                            if (nextItem.contains("reward_coins_tx_out") &&
                                nextItem.contains("reward_value_tx_out"))
                            {
                                rewardEntry.insert(Dap::JsonKeys::REWARD_COINS_TX_OUT,
                                                 nextItem.value("reward_coins_tx_out").toString());
                                rewardEntry.insert(Dap::JsonKeys::REWARD_VALUE_TX_OUT,
                                                 nextItem.value("reward_value_tx_out").toString());
                                i++;
                            }
                        }
                        rewardList.append(rewardEntry);
                    }
                }
                
                data.insert(Dap::JsonKeys::VALIDATOR_ADDR, validatorAddr);
                data.insert(Dap::JsonKeys::REWARD_COINS_TOTAL, rewardsCoinsTotal);
                data.insert(Dap::JsonKeys::REWARD_VALUE_TOTAL, rewardsValueTotal);
                data.insert(Dap::JsonKeys::REWARD_LIST, rewardList);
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

    data.insert("networkName", net);
    data.insert("nodeAddr", nodeAddr);
    
    resultObject.insert(RESULT_KEY, data);
    if (!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
} 

REGISTER_COMMAND_READ(DapGetRewardCommand, "staking")
