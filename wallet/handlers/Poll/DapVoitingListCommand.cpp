#include "DapVoitingListCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Poll/DapPollListRequest.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapVoitingListCommand"

DapVoitingListCommand::DapVoitingListCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapVoitingListCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    auto resultJson = DapPollListRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapVoitingListCommand");

    auto result = resultStruct.result;
    auto error = resultStruct.error;

    DapJsonObject resultObject;

    if(!error.empty())
    {
        resultObject.insert(ERROR_KEY, error);
        return DapJsonValue(resultObject);
    }
    QJsonDocument resultDoc_ = Dap::toQJsonDocument(result);
    if(!result)
    {
        resultObject.insert(ERROR_KEY, "Error. Node gave an empty answer.");
        return DapJsonValue(resultObject);
    }
    if(!resultDoc_.isArray())
    {
        resultObject.insert(ERROR_KEY, "Error. Answer is not an array.");
        return DapJsonValue(resultObject);
    }

    DapJsonArray level1Array;
    DapJsonArray resultArr = result.toArray();
    for(int i = 0; i < resultArr.size(); ++i)
    {
        DapJsonValue item = resultArr.at(i);
        if(item.isObject())
        {
            DapJsonObject object = item.toObject();
            if(object.contains("polls"))
            {
                level1Array = object.value("polls").toArray();
                break;
            }
        }
    }

    DapJsonArray resultArray;
    if(!level1Array.isEmpty())
    {
        for(int i = 0; i < level1Array.size(); ++i)
        {
            DapJsonObject vote = level1Array.at(i).toObject();
            DapJsonObject object;
            object.insert("hash", vote.value("poll_tx").toString());
            object.insert("question", vote.value("question").toString());
            resultArray.append(DapJsonValue(object));
        }
    }
    resultObject.insert(RESULT_KEY, resultArray);
    return DapJsonValue(resultObject);
}
