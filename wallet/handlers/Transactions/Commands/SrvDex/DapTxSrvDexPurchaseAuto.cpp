#include "DapTxSrvDexPurchaseAuto.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSrvDexPurchaseAuto"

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
    {
        DapJsonDocument txDoc = DapJsonDocument::fromJson(txValue.toString());
        return txDoc.hasError() ? std::string() : txDoc.toJson(false);
    }
    errorMessage = "Unexpected 'tx' field format";
    return std::string();
}

DapTxSrvDexPurchaseAuto::DapTxSrvDexPurchaseAuto(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSrvDexPurchaseAuto::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string tokenSell = data.value(Dap::KeysParam::TOKEN_SELL).toString();
    std::string tokenBuy = data.value(Dap::KeysParam::TOKEN_BUY).toString();
    std::string value = data.value(Dap::KeysParam::VALUE).toString();
    std::string currentNodeUrl = operationContext().nodeUrl;

    std::string unit = data.value(Dap::KeysParam::UNIT).toString();
    std::string minRate = data.value(Dap::KeysParam::MIN_RATE).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    bool createLeftover = data.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool(false);
    std::string leftoverRate = data.value(Dap::KeysParam::LEFTOVER_RATE).toString();

    if(currentNodeUrl.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -nodeUrl (from OperationContext)");
    if(network.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -wallet address");
    if(tokenSell.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_sell");
    if(tokenBuy.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_buy");
    if(value.empty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -value");

    std::string command = "srv_dex purchase_auto -net " + network + " -token_sell " + tokenSell +
                          " -token_buy " + tokenBuy + " -unsigned -addr " + walletAddr + " -value " + value;
    if(!fee.empty())
        command += " -fee " + fee;
    if(!unit.empty())
        command += " -unit " + unit;
    if(!minRate.empty())
        command += " -min_rate " + minRate;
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

REGISTER_COMMAND_WRITE(DapTxSrvDexPurchaseAuto, "exchange")
