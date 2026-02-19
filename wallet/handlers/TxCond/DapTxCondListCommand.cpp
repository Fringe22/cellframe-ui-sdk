#include "DapTxCondListCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/TxCond/DapTxCondListRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCondListCommand"

DapTxCondListCommand::DapTxCondListCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapTxCondListCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject resultObject;
    DapJsonObject mainResult;

    auto requestResult = DapTxCondListRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

    DapJsonArray resultArr = request.value("result").toArray();
    bool nodeUnavailable = resultArr.isEmpty() && !request.contains("error") && !request.contains("errors");
    if(nodeUnavailable)
    {
        dapWarning() << "[" LOG_TAG "] Empty response - node may not be available";
        resultObject.insert(ERROR_KEY, DapJsonValue(std::string("Node may not be available")));
    }

    auto errorResult = collectNodeErrors(request);
    if(errorResult.hasErrors)
    {
        dapDebug() << "[" LOG_TAG "] ERROR REQUEST: " << errorResult.message;

        mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(errorResult.message));
        if(!errorResult.errors.isEmpty())
        {
            mainResult.insert("errors", DapJsonValue(errorResult.errors));
        }
        resultObject.insert(ERROR_KEY, DapJsonValue(errorResult.message));
    }
    else
    {
        if(!resultArr.isEmpty())
        {
            DapJsonObject dataObj = resultArr.at(0).toObject();

            int totalCount = dataObj.value(Dap::JsonKeys::TOTAL_COUNT).toInt();
            DapJsonArray transactionsArr = dataObj.value("transactions").toArray();

            DapJsonArray parsedTransactions;
            for(int i = 0; i < transactionsArr.size(); ++i)
            {
                DapJsonObject txObj = transactionsArr.at(i).toObject();
                DapJsonObject parsedTx;

                parsedTx.insert(Dap::JsonKeys::SRV_UID, txObj.value(Dap::JsonKeys::SRV_UID));
                parsedTx.insert(Dap::JsonKeys::STATUS, txObj.value(Dap::JsonKeys::STATUS));
                parsedTx.insert(Dap::JsonKeys::TX_FIRST, txObj.value(Dap::JsonKeys::TX_FIRST));
                parsedTx.insert(Dap::JsonKeys::TX_LAST, txObj.value(Dap::JsonKeys::TX_LAST));
                parsedTx.insert(Dap::JsonKeys::TICKER, txObj.value(Dap::JsonKeys::TICKER));
                parsedTx.insert(Dap::JsonKeys::VALUE, txObj.value(Dap::JsonKeys::VALUE));
                parsedTx.insert(Dap::JsonKeys::COINS, txObj.value(Dap::JsonKeys::COINS));
                parsedTx.insert(Dap::JsonKeys::COND_PKEY_HASH, txObj.value(Dap::JsonKeys::COND_PKEY_HASH));
                parsedTx.insert(Dap::JsonKeys::TS_EXPIRES, txObj.value(Dap::JsonKeys::TS_EXPIRES));
                parsedTx.insert("ts_created", txObj.value("ts_created"));

                parsedTransactions.append(DapJsonValue(parsedTx));
            }

            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Conditional transactions list retrieved")));
            mainResult.insert(Dap::JsonKeys::TOTAL_COUNT, DapJsonValue(totalCount));
            mainResult.insert("transactions", DapJsonValue(parsedTransactions));
            mainResult.insert("count", DapJsonValue(static_cast<int>(parsedTransactions.size())));
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("No conditional transactions found")));
            mainResult.insert("transactions", DapJsonValue(DapJsonArray()));
            mainResult.insert("count", DapJsonValue(0));
        }
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapTxCondListCommand, "conditional")
