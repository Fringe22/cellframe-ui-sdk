#include "DapTxSrvDexCancelAll.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSrvDexCancelAll"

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

DapTxSrvDexCancelAll::DapTxSrvDexCancelAll(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSrvDexCancelAll::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string seller = data.value(Dap::KeysParam::SELLER).toString();
    std::string pair = data.value(Dap::KeysParam::PAIR).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string side = data.value(Dap::KeysParam::SIDE).toString();
    std::string currentNodeUrl = operationContext().nodeUrl;

    std::string limit = data.value(Dap::KeysParam::LIMIT).toString();

    if(currentNodeUrl.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -nodeUrl (from OperationContext)");
    if(network.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -wallet address");
    if(seller.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -seller");
    if(pair.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -pair");
    if(fee.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -fee");
    if(side.empty())
        return getError("DapTxSrvDexCancelAll requires parameter -side");

    std::string command = "srv_dex cancel_all_by_seller -net " + network + " -pair " + pair +
                          " -seller " + seller + " -unsigned -addr " + walletAddr + " -fee " + fee + " -side " + side;
    if(!limit.empty())
        command += " -limit " + limit;

    dapDebug() << "[" LOG_TAG "] Sending CLI command:" << command;

    std::string response = cellframe_node::getCellframeNodeInterface(currentNodeUrl)->nodeCommand(command, true);
    std::string txJson = extractTxFromResponse(response, errorMessage);
    if(!errorMessage.empty())
        return getError(errorMessage);
    return txJson;
}

REGISTER_COMMAND_WRITE(DapTxSrvDexCancelAll, "exchange")
