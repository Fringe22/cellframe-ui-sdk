#include "DapTxSrvDexOrderUpdate.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSrvDexOrderUpdate"

static std::string extractTxFromResponse(const std::string& response, std::string& errorMessage)
{
    DapJsonDocument responseDoc = DapJsonDocument::fromJson(response);
    if(responseDoc.hasError() || !responseDoc.isObject())
    {
        errorMessage = "Failed to parse node response: " + responseDoc.errorString();
        return std::string();
    }
    DapJsonObject responseObj = responseDoc.object();
    if(responseObj.contains("errors"))
    {
        DapJsonArray errorsArray = responseObj.value("errors").toArray();
        if(!errorsArray.isEmpty())
        {
            errorMessage = errorsArray.at(0).toObject().value("message").toString();
            if(errorMessage.empty()) errorMessage = "Unknown node error";
            return std::string();
        }
    }
    DapJsonArray resultArray = responseObj.value("result").toArray();
    if(resultArray.isEmpty())
    {
        errorMessage = "Empty result from node";
        return std::string();
    }
    DapJsonObject resultObj = resultArray.at(0).toObject();
    if(resultObj.contains("errors"))
    {
        DapJsonArray errorsArray = resultObj.value("errors").toArray();
        if(!errorsArray.isEmpty())
        {
            errorMessage = errorsArray.at(0).toObject().value("message").toString();
            if(errorMessage.empty()) errorMessage = "Unknown node error";
            return std::string();
        }
    }
    if(!resultObj.contains("tx"))
    {
        errorMessage = "No 'tx' field in node response";
        return std::string();
    }
    DapJsonValue txValue = resultObj.value("tx");
    if(txValue.isObject())
        return DapJsonDocument(txValue.toObject()).toJson(false);
    if(txValue.isString())
        return txValue.toString();
    errorMessage = "Unexpected 'tx' field format";
    return std::string();
}

DapTxSrvDexOrderUpdate::DapTxSrvDexOrderUpdate(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSrvDexOrderUpdate::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string orderHash = data.value(Dap::KeysParam::ORDER_HASH).toString();
    std::string value = data.value(Dap::KeysParam::VALUE).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string currentNodeUrl = operationContext().nodeUrl;

    if(currentNodeUrl.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -nodeUrl (from OperationContext)");
    if(network.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -wallet address");
    if(orderHash.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -order hash");
    if(value.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -value");
    if(fee.empty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -fee");

    std::string command = "srv_dex order update -net " + network + " -order " + orderHash +
                          " -unsigned -addr " + walletAddr + " -value " + value + " -fee " + fee;

    dapDebug() << "[" LOG_TAG "] Sending CLI command:" << command;

    std::string response = cellframe_node::getCellframeNodeInterface(currentNodeUrl)->nodeCommand(command, true);
    std::string txJson = extractTxFromResponse(response, errorMessage);
    if(!errorMessage.empty())
        return getError(errorMessage);
    return txJson;
}

REGISTER_COMMAND_WRITE(DapTxSrvDexOrderUpdate, "exchange")
