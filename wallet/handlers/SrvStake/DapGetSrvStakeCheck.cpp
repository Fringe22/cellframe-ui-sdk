#include "DapGetSrvStakeCheck.h"
#include "RequestValidator/SrvStake/DapSrvStakeCheckRequest.h"
#include "Helpers/CommandKeys.h"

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

    auto requestDoc = DapSrvStakeCheckRequest().requestToNode(paramsMap);
    auto request = requestDoc.toJsonObject();
    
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
                
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_ONLINE, srvStakeData["auto_online"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_PROC, srvStakeData["auto_proc"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_AUTO_UPDATE, srvStakeData["auto_update"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_DATA_SIGNED, srvStakeData["data_signed"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_FOUND_CERT, srvStakeData["found_cert"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_ORDER, srvStakeData["order"].toString());
                data.insert(Dap::JsonKeys::SRV_STAKE_SIGN_CORRECT, srvStakeData["sign_correct"].toString());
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
    
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
} 