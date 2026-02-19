#include "DapTxSrvDexPurchaseMulti.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSrvDexPurchaseMulti"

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

DapTxSrvDexPurchaseMulti::DapTxSrvDexPurchaseMulti(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSrvDexPurchaseMulti::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string orders = data.value(Dap::KeysParam::ORDERS).toString();
    std::string value = data.value(Dap::KeysParam::VALUE).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string currentNodeUrl = operationContext().nodeUrl;

    std::string unit = data.value(Dap::KeysParam::UNIT).toString();
    bool createLeftover = data.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool(false);
    std::string leftoverRate = data.value(Dap::KeysParam::LEFTOVER_RATE).toString();

    if(currentNodeUrl.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -nodeUrl (from OperationContext)");
    if(network.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -wallet address");
    if(orders.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -orders");
    if(value.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -value");
    if(fee.empty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -fee");

    std::string command = "srv_dex purchase_multi -net " + network + " -orders " + orders +
                          " -unsigned -addr " + walletAddr + " -value " + value + " -fee " + fee;
    if(!unit.empty())
        command += " -unit " + unit;
    if(createLeftover)
        command += " -create_leftover_order";
    if(!leftoverRate.empty())
        command += " -leftover_rate " + leftoverRate;

    dapDebug() << "[" LOG_TAG "] Sending CLI command:" << command;

    std::string response = cellframe_node::getCellframeNodeInterface(currentNodeUrl)->nodeCommand(command, true);
    std::string txJson = extractTxFromResponse(response, errorMessage);
    if(!errorMessage.empty())
        return getError(errorMessage);
    return txJson;
}

REGISTER_COMMAND_WRITE(DapTxSrvDexPurchaseMulti, "exchange")
