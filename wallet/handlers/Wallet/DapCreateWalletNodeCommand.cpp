#include "DapCreateWalletNodeCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Wallet/DapAddWalletRequest.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapCreateWalletNodeCommand"

DapCreateWalletNodeCommand::DapCreateWalletNodeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCreateWalletNodeCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    dapDebug() << "[" << name() << "] [executeCommand]";

    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    auto result = DapAddWalletRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(result.rawString());
    DapJsonObject txObject = requestDoc.object();

    auto getError = [this, &walletName](const std::string& message) -> DapJsonValue
    {
        dapWarning() << "[" LOG_TAG "] " << message;
        DapJsonObject resultObj;
        resultObj.insert(SUCCESS, DapJsonValue(false));
        resultObj.insert(MESSAGE, DapJsonValue(message));
        DapJsonObject outputObj;
        outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
        return DapJsonValue(outputObj);
    };

    if(!txObject.contains("result"))
    {
        return getError("The result item was not found.");
    }

    DapJsonValue resultValue = txObject.value("result");
    if(!resultValue.isArray())
    {
        return getError("The result array is empty or missing.");
    }

    DapJsonArray resultArray = resultValue.toArray();
    if(resultArray.isEmpty())
    {
        return getError("The result array is empty.");
    }

    // Node may return warnings/errors and status in separate elements of the result array.
    // Iterate all elements to find the status object and log any warnings.
    DapJsonObject statusObject;
    bool statusFound = false;

    for(int i = 0; i < resultArray.size(); ++i)
    {
        DapJsonValue element = resultArray.at(i);
        if(element.isArray())
        {
            DapJsonArray innerArray = element.toArray();
            for(int j = 0; j < innerArray.size(); ++j)
            {
                DapJsonValue inner = innerArray.at(j);
                if(inner.isObject())
                {
                    DapJsonObject innerObj = inner.toObject();
                    if(innerObj.contains("status"))
                    {
                        statusObject = innerObj;
                        statusFound = true;
                        break;
                    }
                }
            }
        }
        else if(element.isObject())
        {
            DapJsonObject obj = element.toObject();
            if(obj.contains("errors"))
            {
                DapJsonValue errorsVal = obj.value("errors");
                if(errorsVal.isArray())
                {
                    DapJsonArray errorsArray = errorsVal.toArray();
                    for(int j = 0; j < errorsArray.size(); ++j)
                    {
                        DapJsonValue err = errorsArray.at(j);
                        if(err.isObject())
                        {
                            DapJsonObject errObj = err.toObject();
                            dapWarning() << "[DapCreateWalletNodeCommand] Node warning: code"
                                         << errObj.value("code").toInt()
                                         << errObj.value("message").toString();
                        }
                    }
                }
            }
            if(obj.contains("status"))
            {
                statusObject = obj;
                statusFound = true;
            }
        }
    }

    if(!statusFound)
    {
        return getError("Status not found in node response.");
    }

    std::string status = statusObject.value("status").toString();
    DapJsonObject resultObj;
    if(status.find("successfully created") != std::string::npos || status.find("success") != std::string::npos)
    {
        resultObj.insert(SUCCESS, DapJsonValue(true));
        resultObj.insert(MESSAGE, DapJsonValue(std::string("Wallet successfully created")));
        resultObj.insert(WALLET_NAME, DapJsonValue(walletName));
        dapDebug() << "[" LOG_TAG "] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        std::string message = statusObject.value("message").toString();
        if(message.empty())
        {
            message = "Something went wrong.";
        }
        resultObj.insert(SUCCESS, DapJsonValue(false));
        resultObj.insert(MESSAGE, DapJsonValue(message));
        dapDebug() << "[" LOG_TAG "] The wallet was not created. wallet: " << walletName << " message: " << message;
    }

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}
