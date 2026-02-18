#include "DapCreateStakeOrder.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/SrvStake/DapSrvStakeOrderCreateRequest.h"

DapCreateStakeOrder::DapCreateStakeOrder(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapCreateStakeOrder::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();;
    QJsonObject stakeOrderObject;

    if(paramsMap.contains(Dap::KeysParam::FROM))
    {
        stakeOrderObject.insert(Dap::KeysParam::FROM, paramsMap.value(Dap::KeysParam::FROM).toString());
    }
    QString errorMsg;

    QString status = "";
    QString hash = "";

    auto requestResult = DapSrvStakeOrderCreateRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();

    qDebug() << "[DapCreateStakeOrder] result: " << request;
    if(!request["errors"].isNull())
    {
        QJsonArray errArr = request.value("errors").toArray();
        QJsonObject errObj = errArr[0].toObject().value("error").toObject();
        errorMsg = errObj.value("message").toString();
        qDebug() << "[DapCreateStakeOrder] ERROR REQUEST: " << errorMsg;
    }
    else if(!request.contains("result"))
    {
        qWarning() << "[DapCreateStakeOrder][respondToClient] The result block was not found, the node output may have changed.";
        errorMsg = "The result block was not found, the node output may have changed.";
    }
    else
    {
        QJsonArray result = request.value("result").toArray();

        if(result.isEmpty())
        {
            errorMsg = "It is possible to change the output of the node. there is no result.";
        }
        else
        {
            QJsonObject firstValue = result[0].toObject();
            if(firstValue.contains(ERRORS_KEY))
            {
                qDebug() << "[DapCreateStakeOrder][respondToClient] error: " << firstValue;
                errorMsg = firstValue.value(ERRORS_KEY).toString();
            }
            status = firstValue.value(STUTUS_KEY).toString();
            hash = firstValue.value(ORDER_HASH_KEY).toString();
        }
    }

    if(status == "success")
    {
        stakeOrderObject.insert("success",QJsonValue(true));
        stakeOrderObject.insert("message",QJsonValue("Stake order successfully created"));
        stakeOrderObject.insert(TX_HASH, hash);
    }
    else
    {
        stakeOrderObject.insert("success",QJsonValue(false));
        stakeOrderObject.insert("message",QJsonValue(request));
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, stakeOrderObject);

    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateStakeOrder, "staking")
