#include "DapTxCondListCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/TxCond/DapTxCondListRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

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

    auto requestResult = DapTxCondListRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();

    // Check for empty response (node may not be available)
    QJsonArray resultArr = request.value("result").toArray();
    bool nodeUnavailable = resultArr.isEmpty() && !request.contains("error") && !request.contains("errors");
    if(nodeUnavailable)
    {
        qWarning() << "[DapTxCondListCommand] Empty response - node may not be available";
        resultObject.insert(ERROR_KEY, QStringLiteral("Node may not be available"));
    }

    auto errorResult = collectNodeErrors(request);
    if(errorResult.hasErrors)
    {
        qDebug() << "[DapTxCondListCommand] ERROR REQUEST: " << errorResult.message;

        mainResult.insert(Dap::JsonKeys::MESSAGE, errorResult.message);
        if(!errorResult.errors.isEmpty())
        {
            mainResult.insert("errors", errorResult.errors);
        }
        resultObject.insert(ERROR_KEY, errorResult.message);
    }
    else
    {
        // Parse result array (already extracted above)
        if(!resultArr.isEmpty())
        {
            QJsonObject dataObj = resultArr.first().toObject();

            // Extract total count
            int totalCount = dataObj.value(Dap::JsonKeys::TOTAL_COUNT).toInt();

            // Extract transactions list
            QJsonArray transactionsArr = dataObj.value("transactions").toArray();

            // Build parsed transactions array
            QJsonArray parsedTransactions;
            for(const QJsonValue &txVal : std::as_const(transactionsArr))
            {
                QJsonObject txObj = txVal.toObject();
                QJsonObject parsedTx;

                parsedTx.insert(Dap::JsonKeys::SRV_UID, txObj.value(Dap::JsonKeys::SRV_UID));
                parsedTx.insert(Dap::JsonKeys::STATUS, txObj.value(Dap::JsonKeys::STATUS));
                parsedTx.insert(Dap::JsonKeys::TX_FIRST, txObj.value(Dap::JsonKeys::TX_FIRST));
                parsedTx.insert(Dap::JsonKeys::TX_LAST, txObj.value(Dap::JsonKeys::TX_LAST));
                // Extended fields
                parsedTx.insert(Dap::JsonKeys::TICKER, txObj.value(Dap::JsonKeys::TICKER));
                parsedTx.insert(Dap::JsonKeys::VALUE, txObj.value(Dap::JsonKeys::VALUE));
                parsedTx.insert(Dap::JsonKeys::COINS, txObj.value(Dap::JsonKeys::COINS));
                parsedTx.insert(Dap::JsonKeys::COND_PKEY_HASH, txObj.value(Dap::JsonKeys::COND_PKEY_HASH));
                parsedTx.insert(Dap::JsonKeys::TS_EXPIRES, txObj.value(Dap::JsonKeys::TS_EXPIRES));
                parsedTx.insert("ts_created", txObj.value("ts_created"));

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

    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}



REGISTER_COMMAND_READ(DapTxCondListCommand, "conditional")
