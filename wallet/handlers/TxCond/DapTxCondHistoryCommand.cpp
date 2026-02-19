#include "DapTxCondHistoryCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "Helpers/CommandKeys.h"
#include "RequestValidator/TxCond/DapTxCondHistoryRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCondHistoryCommand"

DapTxCondHistoryCommand::DapTxCondHistoryCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapTxCondHistoryCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject resultObject;
    DapJsonObject mainResult;

    auto requestResult = DapTxCondHistoryRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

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
        DapJsonArray resultArr = request.value("result").toArray();
        if(!resultArr.isEmpty())
        {
            DapJsonObject dataObj = resultArr.at(0).toObject();

            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Conditional transaction history retrieved")));
            mainResult.insert(Dap::JsonKeys::TX_FIRST, dataObj.value(Dap::JsonKeys::TX_FIRST));
            mainResult.insert(Dap::JsonKeys::TOTAL_ENTRIES, dataObj.value(Dap::JsonKeys::TOTAL_ENTRIES));
            mainResult.insert(Dap::JsonKeys::TOTAL_CHAIN_LENGTH, dataObj.value(Dap::JsonKeys::TOTAL_CHAIN_LENGTH));

            DapJsonArray historyArr = dataObj.value(Dap::JsonKeys::HISTORY).toArray();
            DapJsonArray formattedHistory;

            for(int i = 0; i < historyArr.size(); ++i)
            {
                DapJsonObject entryObj = historyArr.at(i).toObject();
                DapJsonObject formattedEntry;

                formattedEntry.insert(Dap::JsonKeys::TX_HASH, entryObj.value(Dap::JsonKeys::TX_HASH));
                formattedEntry.insert(Dap::JsonKeys::ACTION, entryObj.value(Dap::JsonKeys::ACTION));
                formattedEntry.insert(Dap::JsonKeys::CHANGE_DATOSHI, entryObj.value(Dap::JsonKeys::CHANGE_DATOSHI));
                formattedEntry.insert(Dap::JsonKeys::CHANGE_COINS, entryObj.value(Dap::JsonKeys::CHANGE_COINS));
                formattedEntry.insert(Dap::JsonKeys::BALANCE_DATOSHI, entryObj.value(Dap::JsonKeys::BALANCE_DATOSHI));
                formattedEntry.insert(Dap::JsonKeys::BALANCE_COINS, entryObj.value(Dap::JsonKeys::BALANCE_COINS));
                formattedEntry.insert(Dap::JsonKeys::TS_CREATED, entryObj.value(Dap::JsonKeys::TS_CREATED));

                formattedHistory.append(DapJsonValue(formattedEntry));
            }

            mainResult.insert(Dap::JsonKeys::HISTORY, DapJsonValue(formattedHistory));
        }
        else
        {
            mainResult.insert(Dap::JsonKeys::MESSAGE, DapJsonValue(std::string("Conditional transaction history not found")));
        }
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapTxCondHistoryCommand, "conditional")
