#include "DapWalletSharedListCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapWalletSharedListRequest.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapWalletSharedListCommand::DapWalletSharedListCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapWalletSharedListCommand::executeCommand(const DapJsonObject& params)
{
    DapWalletSharedListRequest request;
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
        mainResult.insert("message", DapJsonValue(errorMessage.empty() ? std::string("Shared funds list request failed") : errorMessage));
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMessage));
    }
    else
    {
        mainResult.insert("success", DapJsonValue(true));
        mainResult.insert("message", DapJsonValue(std::string("Shared funds list retrieved successfully")));
        mainResult.insert("data", DapJsonValue(resultObj));
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(mainResult));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapWalletSharedListCommand, "wallet")
