#include "DapGetRewardCommand.h"
#include "RequestValidator/SrvStake/DapSrvStakeRewardRequest.h"
#include "Helpers/CommandKeys.h"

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

    auto requestDoc = DapSrvStakeRewardRequest().requestToNode(paramsMap);
    auto request = requestDoc.toJsonObject();
    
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
                    
                    else if (item.contains(Dap::JsonKeys::REWARDS_COINS_TOTAL) && 
                             item.contains(Dap::JsonKeys::REWARDS_VALUE_TOTAL))
                    {
                        rewardsCoinsTotal = item.value(Dap::JsonKeys::REWARDS_COINS_TOTAL).toString();
                        rewardsValueTotal = item.value(Dap::JsonKeys::REWARDS_VALUE_TOTAL).toString();
                    }
                    
                    else if (item.contains(Dap::JsonKeys::TX_HASH))
                    {
                        QJsonObject rewardEntry;
                        rewardEntry.insert(Dap::JsonKeys::TX_HASH, item.value(Dap::JsonKeys::TX_HASH).toString());
                        
                        if (i + 1 < rewardData.size())
                        {
                            QJsonObject nextItem = rewardData[i + 1].toObject();
                            if (nextItem.contains(Dap::JsonKeys::REWARDS_COINS_TX_OUT) && 
                                nextItem.contains(Dap::JsonKeys::REWARDS_VALUE_TX_OUT))
                            {
                                rewardEntry.insert(Dap::JsonKeys::REWARDS_COINS_TX_OUT, 
                                                 nextItem.value(Dap::JsonKeys::REWARDS_COINS_TX_OUT).toString());
                                rewardEntry.insert(Dap::JsonKeys::REWARDS_VALUE_TX_OUT, 
                                                 nextItem.value(Dap::JsonKeys::REWARDS_VALUE_TX_OUT).toString());
                                i++;
                            }
                        }
                        rewardList.append(rewardEntry);
                    }
                }
                
                data.insert(Dap::JsonKeys::VALIDATOR_ADDR, validatorAddr);
                data.insert(Dap::JsonKeys::REWARDS_COINS_TOTAL, rewardsCoinsTotal);
                data.insert(Dap::JsonKeys::REWARDS_VALUE_TOTAL, rewardsValueTotal);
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
    
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
} 