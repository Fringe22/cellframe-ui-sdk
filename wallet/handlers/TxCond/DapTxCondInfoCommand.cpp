#include "DapTxCondInfoCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/TxCond/DapTxCondInfoRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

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

    auto requestResult = DapTxCondInfoRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();

    auto errorResult = collectNodeErrors(request);
    if(errorResult.hasErrors)
    {
        qDebug() << "[DapTxCondInfoCommand] ERROR REQUEST: " << errorResult.message;

        mainResult.insert(Dap::JsonKeys::MESSAGE, errorResult.message);
        if(!errorResult.errors.isEmpty())
        {
            mainResult.insert("errors", errorResult.errors);
        }
        resultObject.insert(ERROR_KEY, errorResult.message);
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
            // Extended fields
            mainResult.insert(Dap::JsonKeys::COND_PKEY_HASH, dataObj.value(Dap::JsonKeys::COND_PKEY_HASH));
            mainResult.insert(Dap::JsonKeys::TS_EXPIRES, dataObj.value(Dap::JsonKeys::TS_EXPIRES));
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transaction not found");
        }
    }

    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}



REGISTER_COMMAND_READ(DapTxCondInfoCommand, "conditional")
