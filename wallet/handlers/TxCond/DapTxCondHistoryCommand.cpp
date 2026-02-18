#include "DapTxCondHistoryCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/TxCond/DapTxCondHistoryRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

DapTxCondHistoryCommand::DapTxCondHistoryCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand(asServiceName, parent)
{
}

QVariant DapTxCondHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObject;
    QJsonObject mainResult;

    auto requestResult = DapTxCondHistoryRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();

    auto errorResult = collectNodeErrors(request);
    if(errorResult.hasErrors)
    {
        qDebug() << "[DapTxCondHistoryCommand] ERROR REQUEST: " << errorResult.message;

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

            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transaction history retrieved");
            mainResult.insert(Dap::JsonKeys::TX_FIRST, dataObj.value(Dap::JsonKeys::TX_FIRST));
            mainResult.insert(Dap::JsonKeys::TOTAL_ENTRIES, dataObj.value(Dap::JsonKeys::TOTAL_ENTRIES));
            mainResult.insert(Dap::JsonKeys::TOTAL_CHAIN_LENGTH, dataObj.value(Dap::JsonKeys::TOTAL_CHAIN_LENGTH));

            // Parse history array
            QJsonArray historyArr = dataObj.value(Dap::JsonKeys::HISTORY).toArray();
            QJsonArray formattedHistory;
            
            for(const QJsonValue& entry : std::as_const(historyArr))
            {
                QJsonObject entryObj = entry.toObject();
                QJsonObject formattedEntry;
                
                formattedEntry.insert(Dap::JsonKeys::TX_HASH, entryObj.value(Dap::JsonKeys::TX_HASH));
                formattedEntry.insert(Dap::JsonKeys::ACTION, entryObj.value(Dap::JsonKeys::ACTION));
                formattedEntry.insert(Dap::JsonKeys::CHANGE_DATOSHI, entryObj.value(Dap::JsonKeys::CHANGE_DATOSHI));
                formattedEntry.insert(Dap::JsonKeys::CHANGE_COINS, entryObj.value(Dap::JsonKeys::CHANGE_COINS));
                formattedEntry.insert(Dap::JsonKeys::BALANCE_DATOSHI, entryObj.value(Dap::JsonKeys::BALANCE_DATOSHI));
                formattedEntry.insert(Dap::JsonKeys::BALANCE_COINS, entryObj.value(Dap::JsonKeys::BALANCE_COINS));
                formattedEntry.insert(Dap::JsonKeys::TS_CREATED, entryObj.value(Dap::JsonKeys::TS_CREATED));
                
                formattedHistory.append(formattedEntry);
            }
            
            mainResult.insert(Dap::JsonKeys::HISTORY, formattedHistory);
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, "Conditional transaction history not found");
        }
    }

    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}



REGISTER_COMMAND_READ(DapTxCondHistoryCommand, "conditional")
