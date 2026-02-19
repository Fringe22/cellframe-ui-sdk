#include "DapRunCmdCommand.h"
#include "Requests/RequestValidator/DapRunNodeCmdRequest.h"
#include "Requests/RequestValidator/DapRunToolCmdRequest.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapRunCmdCommand"

#include <algorithm>

DapRunCmdCommand::DapRunCmdCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

void DapRunCmdCommand::forceStopAllOperations()
{
    dapDebug() << "[DapRunCmdCommand] Force stopping all operations due to shutdown";
    DapAbstractCommand::forceStopAllOperations();
}

DapJsonValue DapRunCmdCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap paramsMap = Dap::jsonObjectToParamMap(params);
    paramsMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    Dap::DapJsonResult resultJson;
    int consoleMode = params.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt(0);

    if(consoleMode > 0)
    {
        resultJson = DapRunNodeCmdRequest(operationContext()).requestToNode(paramsMap);
    }
    else
    {
        resultJson = DapRunToolCmdRequest(operationContext()).requestToNode(paramsMap);
    }

    std::string result;

    if(consoleMode > 0)
    {
        DapJsonDocument respondDoc = DapJsonDocument::fromJson(resultJson.rawString());
        DapJsonObject respondObject = respondDoc.object();

        if(respondObject.contains(Dap::JsonKeys::RESULT_KEY))
        {
            DapJsonValue resultValue = respondObject.value(Dap::JsonKeys::RESULT_KEY);
            if(resultValue.isObject())
            {
                result = DapJsonDocument(resultValue.toObject()).toJson(true);
            }
            else if(resultValue.isArray())
            {
                result = DapJsonDocument(resultValue.toArray()).toJson(true);
            }
            else if(resultValue.isString())
            {
                result = resultValue.toString();
            }
            else
            {
                dapWarning() << "Unknown result type";
            }
        }
        else
        {
            result = DapJsonDocument(respondObject).toJson(true);
        }

        result.erase(std::remove(result.begin(), result.end(), '['), result.end());
        result.erase(std::remove(result.begin(), result.end(), ']'), result.end());
        result.erase(std::remove(result.begin(), result.end(), '('), result.end());
        result.erase(std::remove(result.begin(), result.end(), ')'), result.end());
        result.erase(std::remove(result.begin(), result.end(), '{'), result.end());
        result.erase(std::remove(result.begin(), result.end(), '}'), result.end());

        size_t start = result.find_first_not_of(" \t\n\r");
        size_t end = result.find_last_not_of(" \t\n\r");
        if(start != std::string::npos && end != std::string::npos)
        {
            result = result.substr(start, end - start + 1);
        }

        if(params.contains(Dap::KeysParam::IS_CONSOLE_KEY) && result.size() > 14000)
        {
            result = result.substr(result.size() - 14000);
        }
    }
    else
    {
        result = resultJson.rawString();
    }

    std::string command = params.value(Dap::KeysParam::COMMAND_KEY).toString();

    DapJsonArray response;
    response.append(DapJsonValue(command));
    response.append(DapJsonValue(result));

    return DapJsonValue(response);
}

REGISTER_COMMAND_READ(DapRunCmdCommand, "general")
