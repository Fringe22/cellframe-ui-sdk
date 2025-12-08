#include "DapTxCondListCommand.h"
#include "RequestValidator/TxCond/DapTxCondListRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondListCommand::DapTxCondListCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand(asServiceName, parent)
{
}

QVariant DapTxCondListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObject;
    QJsonObject mainResult;

    auto requestDoc = DapTxCondListRequest().requestToNode(paramsMap);
    auto request = requestDoc.toJsonObject();

    if(!request["errors"].isNull())
    {
        QString errorMsg = request.value("errors").toString();
        qDebug() << "[DapTxCondListCommand] ERROR REQUEST: " << errorMsg;

        mainResult.insert(Dap::JsonKeys::MESSAGE, errorMsg);
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    else if(!request.contains("result"))
    {
        qWarning() << "[DapTxCondListCommand][respondToClient] The result block was not found.";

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

            // Extract total count
            int totalCount = dataObj.value(Dap::JsonKeys::TOTAL_COUNT).toInt();

            // Extract transactions list
            QJsonArray transactionsArr = dataObj.value("transactions").toArray();

            // Build parsed transactions array
            QJsonArray parsedTransactions;
            for(const QJsonValue &txVal : transactionsArr)
            {
                QJsonObject txObj = txVal.toObject();
                QJsonObject parsedTx;

                parsedTx.insert(Dap::JsonKeys::SRV_UID, txObj.value(Dap::JsonKeys::SRV_UID));
                parsedTx.insert(Dap::JsonKeys::STATUS, txObj.value(Dap::JsonKeys::STATUS));
                parsedTx.insert(Dap::JsonKeys::TX_FIRST, txObj.value(Dap::JsonKeys::TX_FIRST));
                parsedTx.insert(Dap::JsonKeys::TX_LAST, txObj.value(Dap::JsonKeys::TX_LAST));

                parsedTransactions.append(parsedTx);
            }

            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transactions list retrieved");
            mainResult.insert(Dap::JsonKeys::TOTAL_COUNT, totalCount);
            mainResult.insert("transactions", parsedTransactions);
            mainResult.insert("count", parsedTransactions.count());
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, "No conditional transactions found");
            mainResult.insert("transactions", QJsonArray());
            mainResult.insert("count", 0);
        }
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}
