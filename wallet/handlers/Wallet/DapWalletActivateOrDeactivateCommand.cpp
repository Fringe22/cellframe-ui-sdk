#include "DapWalletActivateOrDeactivateCommand.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Wallet/DapWalletAcitiveDeactiveRequest.h"
#include "DapWalletInterface.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapWalletActivateOrDeactivateCommand"

DapWalletActivateOrDeactivateCommand::DapWalletActivateOrDeactivateCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapWalletActivateOrDeactivateCommand::executeCommand(const DapJsonObject& params)
{
    std::string target = params.value(Dap::CommandParamKeys::COMMAND_KEY).toString();
    bool isNodeWalletFlag = params.value(Dap::KeysParam::IS_NODE_WALLET).toBool();

    DapJsonObject resultObj;

    if(!isNodeWalletFlag)
    {
        std::string path = params.value(Dap::KeysParam::WALLET_PATH).toString();
        std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
        std::string pass = params.value(Dap::JsonKeys::PASSWORD).toString();
        std::string ttl = params.value(Dap::JsonKeys::TTL).toString();

        std::string result = DapWalletInterface::activateOrDeactivateWallet(
            walletName, path, target, ttl, pass);

        if((target == "activate" && result == "activated") ||
           (target == "deactivate" && result == "deactivated"))
        {
            resultObj.insert("success", DapJsonValue(true));
            resultObj.insert("message", DapJsonValue(std::string("Wallet " + result)));
            resultObj.insert("cmd", DapJsonValue(target));
        }
        else
        {
            resultObj.insert("success", DapJsonValue(false));
            resultObj.insert("message", DapJsonValue(result));
            resultObj.insert("cmd", DapJsonValue(target));
        }
    }
    else
    {
        Dap::ParamMap paramMap = Dap::jsonObjectToParamMap(params);
        auto resultJson = DapWalletAcitiveDeactiveRequest(operationContext()).requestToNode(paramMap);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapWalletActivateOrDeactivateCommand");

        auto defaultError = [&]() -> DapJsonValue
        {
            resultObj.insert("success", DapJsonValue(false));
            resultObj.insert("message", DapJsonValue(resultStruct.result.toString()));
            resultObj.insert("cmd", DapJsonValue(target));
            DapJsonObject wrapper;
            wrapper.insert(RESULT_KEY, DapJsonValue(resultObj));
            return DapJsonValue(wrapper);
        };

        if(resultStruct.result.isNull())
        {
            dapWarning() << "The result block is empty, possibly an error.";
            return defaultError();
        }

        if(!resultStruct.result.isArray())
        {
            dapWarning() << "The data attachment level has probably been changed.";
            return defaultError();
        }

        DapJsonArray level1 = resultStruct.result.toArray();
        if(level1.isEmpty())
        {
            dapWarning() << "The data attachment level has probably been changed.";
            return defaultError();
        }

        DapJsonValue firstElem = level1.at(0);
        if(!firstElem.isArray())
        {
            dapWarning() << "The data attachment level has probably been changed.";
            return defaultError();
        }

        DapJsonArray level2 = firstElem.toArray();
        if(level2.isEmpty())
        {
            dapWarning() << "The data attachment level has probably been changed.";
            return defaultError();
        }

        DapJsonObject objectData = level2.at(0).toObject();

        if(objectData.contains("errors"))
        {
            resultObj.insert("success", DapJsonValue(false));
            resultObj.insert("message", DapJsonValue(std::string("Invalid password")));
            resultObj.insert("cmd", DapJsonValue(target));
        }
        else if(!objectData.contains("protection"))
        {
            return defaultError();
        }
        else
        {
            std::string protection = objectData.value("protection").toString();
            if(protection == "is deactivated")
            {
                resultObj.insert("success", DapJsonValue(true));
                resultObj.insert("message", DapJsonValue(std::string("Wallet deactivated")));
                resultObj.insert("cmd", DapJsonValue(target));
            }
            else
            {
                resultObj.insert("success", DapJsonValue(true));
                resultObj.insert("message", DapJsonValue(std::string("Wallet activated")));
                resultObj.insert("cmd", DapJsonValue(target));
            }
        }
    }

    DapJsonObject wrapper;
    wrapper.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(wrapper);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapWalletActivateOrDeactivateCommand, "wallet")
