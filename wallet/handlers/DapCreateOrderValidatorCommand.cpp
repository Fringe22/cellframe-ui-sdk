#include "DapCreateOrderValidatorCommand.h"
#include "Requests/RequestValidator/SrvStake/DapSrvStakeOrderCreateValidatorRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapCreateOrderValidatorCommand::DapCreateOrderValidatorCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapCreateOrderValidatorCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvStakeOrderCreateValidatorRequest(operationContext()).requestToNode(requestMap);
    DapJsonDocument resultDoc = DapJsonDocument::fromJson(resultJson.rawString());
    DapJsonObject reply = resultDoc.object();

    auto returnError = [this](const DapJsonObject& object) -> DapJsonValue
    {
        DapJsonObject errorObject;
        errorObject.insert(ERROR_KEY, DapJsonValue(object));
        return DapJsonValue(errorObject);
    };

    auto makeErrorMsg = [](const std::string& msg) -> DapJsonObject
    {
        DapJsonObject obj;
        obj.insert("message", DapJsonValue(msg));
        return obj;
    };

    if(reply.isEmpty())
    {
        return returnError(makeErrorMsg("Error. Node gave an empty answer."));
    }
    if(reply.contains("errors"))
    {
        return returnError(makeErrorMsg(reply.value("errors").toString()));
    }
    if(!reply.value("result").isArray())
    {
        return returnError(makeErrorMsg("Error. Answer is does't array."));
    }

    DapJsonArray replyResult = reply.value("result").toArray();
    if(replyResult.isEmpty() || !replyResult.at(0).isObject())
    {
        return returnError(makeErrorMsg("Error. Answer is does't array."));
    }

    DapJsonObject replyObject = replyResult.at(0).toObject();
    DapJsonObject respondObject;

    if(replyObject.contains("order_hash") && replyObject.contains("status"))
    {
        respondObject.insert("hash", DapJsonValue(replyObject.value("order_hash").toString()));
        respondObject.insert("status", DapJsonValue(replyObject.value("status").toString()));

        DapJsonObject resultObject;
        resultObject.insert(RESULT_KEY, DapJsonValue(respondObject));
        return DapJsonValue(resultObject);
    }
    if(replyObject.contains("errors"))
    {
        DapJsonArray errorArray = replyObject.value("errors").toArray();
        if(errorArray.isEmpty())
        {
            return returnError(makeErrorMsg("Error. The structure of the json output for displaying the error has changed."));
        }
        DapJsonObject errorObject = errorArray.at(0).toObject();
        if(!errorObject.contains("message") && !errorObject.contains("code"))
        {
            return returnError(makeErrorMsg("Error. The message or/and error code items were not found."));
        }

        DapJsonObject errObj;
        errObj.insert("message", errorObject.value("message"));
        errObj.insert("code", errorObject.value("code"));
        return returnError(errObj);
    }

    return returnError(makeErrorMsg("Error. Unknown error."));
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateOrderValidatorCommand, "general")
