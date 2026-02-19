#include "DapTxSrvDexOrderCreate.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSrvDexOrderCreate"

DapTxSrvDexOrderCreate::DapTxSrvDexOrderCreate(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSrvDexOrderCreate::preparationJson(const DapJsonObject& data, std::string& errorMessage)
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
    std::string rate = data.value(Dap::KeysParam::RATE).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string currentNodeUrl = operationContext().nodeUrl;

    if(currentNodeUrl.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -nodeUrl (from OperationContext)");
    if(network.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -wallet address");
    if(tokenSell.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_sell");
    if(tokenBuy.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_buy");
    if(value.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -value");
    if(fee.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -fee");
    if(rate.empty())
        return getError("DapTxSrvDexOrderCreate requires parameter -rate");

    std::string command = "srv_dex order create -net " + network + " -token_sell " + tokenSell +
                          " -token_buy " + tokenBuy + " -unsigned -addr " + walletAddr +
                          " -value " + value + " -rate " + rate + " -fee " + fee;

    std::string fillPolicy = data.value(Dap::KeysParam::FILL_POLICY).toString();
    std::string minFillValue = data.value(Dap::KeysParam::MIN_FILL_VALUE).toString();

    if(!fillPolicy.empty() && fillPolicy != "any")
    {
        if(fillPolicy == "aon")
        {
            command += " -fill_policy AON";
        }
        else if(fillPolicy == "min")
        {
            command += " -fill_policy min";
            if(!minFillValue.empty())
            {
                command += " -min_fill_value " + minFillValue;
            }
        }
        else if(fillPolicy == "min_percent")
        {
            command += " -fill_policy min";
            if(!minFillValue.empty())
            {
                command += " -min_fill_pct " + minFillValue;
            }
        }
        else if(fillPolicy == "min_from_origin")
        {
            command += " -fill_policy min_from_origin";
            if(!minFillValue.empty())
            {
                command += " -min_fill_pct " + minFillValue;
            }
        }
    }

    dapDebug() << "[" LOG_TAG "] Sending CLI command:" << command;

    std::string response = cellframe_node::getCellframeNodeInterface(currentNodeUrl)->nodeCommand(command, true);

    DapJsonDocument responseDoc = DapJsonDocument::fromJson(response);
    if(responseDoc.hasError() || !responseDoc.isObject())
    {
        return getError("Failed to parse node response: " + responseDoc.errorString());
    }

    DapJsonObject responseObj = responseDoc.object();

    if(responseObj.contains("errors"))
    {
        DapJsonArray errorsArray = responseObj.value("errors").toArray();
        if(!errorsArray.isEmpty())
        {
            DapJsonObject errorObj = errorsArray.at(0).toObject();
            std::string errorMsg = errorObj.value("message").toString();
            return getError(errorMsg.empty() ? "Unknown node error" : errorMsg);
        }
    }

    DapJsonArray resultArray = responseObj.value("result").toArray();
    if(resultArray.isEmpty())
    {
        return getError("Empty result from node");
    }

    DapJsonObject resultObj = resultArray.at(0).toObject();

    if(resultObj.contains("errors"))
    {
        DapJsonArray errorsArray = resultObj.value("errors").toArray();
        if(!errorsArray.isEmpty())
        {
            DapJsonObject errorObj = errorsArray.at(0).toObject();
            std::string errorMsg = errorObj.value("message").toString();
            return getError(errorMsg.empty() ? "Unknown node error" : errorMsg);
        }
    }

    if(!resultObj.contains("tx"))
    {
        return getError("No 'tx' field in node response");
    }

    DapJsonValue txValue = resultObj.value("tx");
    std::string txJson;
    if(txValue.isObject())
    {
        txJson = DapJsonDocument(txValue.toObject()).toJson(false);
    }
    else if(txValue.isString())
    {
        txJson = txValue.toString();
    }
    else
    {
        return getError("Unexpected 'tx' field format in node response");
    }

    if(txJson.empty())
    {
        return getError("Failed to parse 'tx' field from node response");
    }

    return txJson;
}

REGISTER_COMMAND_WRITE(DapTxSrvDexOrderCreate, "exchange")
