#include "DapGetSrvStakeCheck.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/SrvStake/DapSrvStakeCheckRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

DapGetSrvStakeCheck::DapGetSrvStakeCheck(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvStakeCheck::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    QString errorMsg;
    QJsonObject resultObject;

    auto requestResult = DapSrvStakeCheckRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();
    
    if(!request["errors"].isNull())
    {
        QJsonArray errArr = request.value("errors").toArray();
        QJsonObject errObj = errArr.first().toObject().value("error").toObject();
        errorMsg = errObj["message"].toString();
        qDebug() << "[DapGetSrvStakeCheck] ERROR REQUEST: " << errorMsg;
    }

    QJsonObject data;

    if(!request["result"].isNull())
    {
        QJsonValue resultValue = request["result"];
        
        if(resultValue.isArray())
        {
            QJsonArray resultArray = resultValue.toArray();
            if(!resultArray.isEmpty())
            {
                QJsonObject srvStakeData = resultArray[0].toObject();
                
                auto toBool = [](const QJsonValue& value) -> bool
                {
                    if(value.isBool())
                    {
                        return value.toBool();
                    }
                    else if(value.isString())
                    {
                        QString string = value.toString();
                        if(string == "true" || string == "True")
                        {
                            return true;
                        }
                        return false;
                    }
                    qWarning() << "[DapGetSrvStakeCheck] Unaccounted-for value type";
                    return false;
                };

                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_ONLINE, toBool(srvStakeData["auto_online"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_PROC, toBool(srvStakeData["auto_proc"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_UPDATE, toBool(srvStakeData["auto_update"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_DATA_SIGNED, toBool(srvStakeData["data_signed"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_FOUND_CERT, toBool(srvStakeData["found_cert"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_ORDER, toBool(srvStakeData["order"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_SIGN_CORRECT, toBool(srvStakeData["sign_correct"]));
                data.insert(Dap::JsonKeys::SRV_STAKE_SUMMARY, srvStakeData["summary"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_VERSION, srvStakeData["version"].toString());
                
                qInfo() << QString("[DapGetSrvStakeCheck] Successfully parsed srv_stake check data");
            }
            else
            {
                qWarning() << "[DapGetSrvStakeCheck] Empty result array in response";
                errorMsg = "Empty result array in srv_stake check response";
            }
        }
        else
        {
            qWarning() << "[DapGetSrvStakeCheck] Result is not an array";
            errorMsg = "Invalid result format in srv_stake check response";
        }
    }
    
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    
    data.insert("networkName", net);
    data.insert("txHash", txHash);
    
    resultObject.insert(RESULT_KEY, data);
    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
} 

REGISTER_COMMAND_READ(DapGetSrvStakeCheck, "staking")
