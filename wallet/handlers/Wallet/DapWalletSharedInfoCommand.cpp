#include "DapWalletSharedInfoCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapWalletSharedInfoRequest.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapWalletSharedInfoCommand::DapWalletSharedInfoCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapWalletSharedInfoCommand::executeCommand(const DapJsonObject& params)
{
    DapWalletSharedInfoRequest request;
    auto resultJson = request.requestToNode(Dap::jsonObjectToParamMap(params));

    DapJsonDocument replyDoc = DapJsonDocument::fromJson(resultJson.rawString());
    DapJsonObject replyObj = replyDoc.object();
    DapJsonArray resultArr = replyObj.value("result").toArray();
    DapJsonObject resultObj = resultArr.isEmpty() ? DapJsonObject() : resultArr.at(0).toObject();

    DapJsonObject mainResult;
    DapJsonObject resultObject;

    if(resultObj.contains(Dap::JsonKeys::NUMBER_ERROR))
    {
        std::string errorMessage = resultObj.value(Dap::JsonKeys::MESSAGE).toString();
        mainResult.insert("success", DapJsonValue(false));
        mainResult.insert("message", DapJsonValue(errorMessage.empty() ? std::string("Shared funds info request failed") : errorMessage));
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMessage));
    }
    else
    {
        mainResult.insert("success", DapJsonValue(true));
        mainResult.insert("message", DapJsonValue(std::string("Shared funds info retrieved successfully")));
        mainResult.insert("data", DapJsonValue(resultObj));
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapWalletSharedInfoCommand, "wallet")
