#include "DapTxCondInfoCommand.h"
#include "RequestValidator/TxCond/DapTxCondInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondInfoCommand::DapTxCondInfoCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand(asServiceName, parent)
{
}

QVariant DapTxCondInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObject;
    QJsonObject mainResult;

    auto requestDoc = DapTxCondInfoRequest().requestToNode(paramsMap);
    auto request = requestDoc.toJsonObject();

    if(!request["errors"].isNull())
    {
        QString errorMsg = request.value("errors").toString();
        qDebug() << "[DapTxCondInfoCommand] ERROR REQUEST: " << errorMsg;

        mainResult.insert(Dap::JsonKeys::MESSAGE, errorMsg);
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    else if(!request.contains("result"))
    {
        qWarning() << "[DapTxCondInfoCommand][respondToClient] The result block was not found.";

        mainResult.insert(Dap::JsonKeys::MESSAGE, "The result block was not found.");
        resultObject.insert(ERROR_KEY, "The result block was not found.");
    }
    else
    {
        // Parse result array
        QJsonArray resultArr = request.value("result").toArray();
        if(!resultArr.isEmpty())
        {
            QJsonObject dataObj = resultArr.first().toObject();

            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transaction info retrieved");
            mainResult.insert(Dap::JsonKeys::BALANCE, dataObj.value(Dap::JsonKeys::BALANCE));
            mainResult.insert(Dap::JsonKeys::OWNER_ADDR, dataObj.value(Dap::JsonKeys::OWNER_ADDR));
            mainResult.insert(Dap::JsonKeys::OWNER_PKEY_HASH, dataObj.value(Dap::JsonKeys::OWNER_PKEY_HASH));
            mainResult.insert(Dap::JsonKeys::SRV_UID, dataObj.value(Dap::JsonKeys::SRV_UID));
            mainResult.insert(Dap::JsonKeys::STATUS, dataObj.value(Dap::JsonKeys::STATUS));
            mainResult.insert(Dap::JsonKeys::TOKEN, dataObj.value(Dap::JsonKeys::TOKEN));
            mainResult.insert(Dap::JsonKeys::TX_FIRST, dataObj.value(Dap::JsonKeys::TX_FIRST));
            mainResult.insert(Dap::JsonKeys::TX_LAST, dataObj.value(Dap::JsonKeys::TX_LAST));
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transaction not found");
        }
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}
