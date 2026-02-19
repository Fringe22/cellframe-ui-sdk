#include "DapNodeDel.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Node/DapNodeDelRequest.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapNodeDel"

DapNodeDel::DapNodeDel(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNodeDel::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto jsonResult = DapNodeDelRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
    std::string result;
    if(!jsonResult.rawString().empty())
    {
        DapJsonDocument doc = DapJsonDocument::fromJson(jsonResult.rawString());
        if(!doc.isNull() && doc.isObject())
        {
            DapJsonValue resultVal = doc.object().value("result");
            result = resultVal.toString();
        }
    }

    DapJsonObject resultObj;
    if(!result.empty())
    {
        if(result.find("deleted") != std::string::npos)
        {
            resultObj.insert(RESULT_KEY, std::string("successfully"));
        }
        else
        {
            resultObj.insert(ERROR_KEY, result);
        }
    }
    else
    {
        resultObj.insert(ERROR_KEY, std::string("Node is offline"));
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapNodeDel, "node")
