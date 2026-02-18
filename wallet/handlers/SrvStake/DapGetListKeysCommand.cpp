#include "DapGetListKeysCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/SrvStake/DapSrvStakeListKeysRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

DapGetListKeysCommand::DapGetListKeysCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListKeysCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    QString errorMsg;
    QJsonObject resultObject;

    QJsonObject data;

    auto requestResult = DapSrvStakeListKeysRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();
    if(!request["errors"].isNull())
    {
        QJsonArray errArr = request.value("errors").toArray();
        QJsonObject errObj = errArr.first().toObject().value("error").toObject();
        errorMsg = errObj["message"].toString();
        qDebug() << "[DapGetListKeysCommand] ERROR REQUEST: " << errorMsg;
    }
    else if(!request.contains("result"))
    {
        qWarning() << "[DapGetListKeysCommand][respondToClient] The result block was not found, the node output may have changed.";
        errorMsg = "The result block was not found, the node output may have changed.";
    }
    else
    {
        QJsonArray resultArray;
        if(request.value("result").toArray().isEmpty())
        {
            qWarning() << "[DapGetListKeysCommand][respondToClient] The structure of the command output may have been changed.";
            errorMsg = "The structure of the command output may have been changed.";
        }
        else
        {
            auto resultObj = request.value("result").toArray()[0];
            if (resultObj.isObject())
            {
                auto errArr = resultObj.toObject().value("errors").toArray();
                if (!errArr.isEmpty())
                {
                    errorMsg = errArr[0].toObject().value("message").toString();
                }
                else
                {
                    errorMsg = "not found";
                }
            }
            else
                resultArray = resultObj.toArray();
        }
        QJsonArray keyArray;
        for(const auto& itemValue: resultArray)
        {
            QJsonObject itemObject = itemValue.toObject();

            if(itemObject.contains("total_keys"))
            {
                data.insert(Dap::JsonKeys::TOTAL_KEYS,                        itemObject.value("total_keys").toInt());
                data.insert(Dap::JsonKeys::TOTAL_WEIGHT_COINS,                itemObject.value("total_weight_coins").toString());
                data.insert(Dap::JsonKeys::TOTAL_WEIGHT_STR,                  itemObject.value("total_weight_str").toString());
                data.insert(Dap::JsonKeys::TOTAL_EFFECTIVE_WEIGHT_COINS,      itemObject.value("total_effective_weight_coins").toString());
                data.insert(Dap::JsonKeys::TOTAL_EFFECTIVE_WEIGHT,            itemObject.value("total_effective_weight").toString());
                data.insert(Dap::JsonKeys::KEY_DELEGATING_MIN_VALUE,          itemObject.value("key_delegating_min_value").toString());
                data.insert(Dap::JsonKeys::KEY_DELEGATING_MIN_VALUE_TICKER,   itemObject.value("key_delegating_min_value_ticker").toString());
                data.insert(Dap::JsonKeys::EACH_VALIDATOR_MAX_RELATED_WEIGHT, itemObject.value("each_validator_max_related_weight").toString());
            }
            else
            {
                QJsonObject object;
                object.insert(Dap::JsonKeys::PKEY_HASH,       itemObject.value("pkey_hash").toString());
                object.insert(Dap::JsonKeys::STAKE_VALUE,     itemObject.value("stake_value").toString());
                object.insert(Dap::JsonKeys::EFFECTIVE_VALUE, itemObject.value("effective_value").toString());
                object.insert(Dap::JsonKeys::RELATED_WEIGHT,  itemObject.value("related_weight").toString());
                object.insert(Dap::JsonKeys::TX_HASH,         itemObject.value("tx_hash").toString());
                object.insert(Dap::JsonKeys::NODE_ADDR,       itemObject.value("node_addr").toString());
                object.insert(Dap::JsonKeys::SOVEREIGN_ADDR,  itemObject.value("sovereign_addr").toString());
                object.insert(Dap::JsonKeys::SOVEREIGN_TAX,   itemObject.value("sovereign_tax").toString());
                object.insert(Dap::JsonKeys::ACTIVE,          itemObject.value("active").toString());
                keyArray.append(object);
            }
        }
        data.insert("keys", keyArray);
    }
    data.insert("networkName", net);
    resultObject.insert(RESULT_KEY, data);
    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListKeysCommand, "staking")
