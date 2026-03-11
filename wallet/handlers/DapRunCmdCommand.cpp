#include "DapRunCmdCommand.h"
#include "Requests/RequestValidator/DapRunNodeCmdRequest.h"
#include "Requests/RequestValidator/DapRunToolCmdRequest.h"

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
    DapAbstractCommand::executeCommand(params);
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

            // Check for JSON-RPC errors in the result array
            // Node returns errors as: [{"errors":[{"code":-1,"message":"Command X is restricted"}]}]
            if(resultValue.isArray())
            {
                DapJsonArray resultArray = resultValue.toArray();
                bool hasErrors = false;
                std::string errorMessages;

                for(int i = 0; i < resultArray.size(); ++i)
                {
                    DapJsonValue item = resultArray.at(i);
                    if(item.isObject())
                    {
                        DapJsonObject itemObj = item.toObject();
                        if(itemObj.contains("errors"))
                        {
                            DapJsonValue errorsVal = itemObj.value("errors");
                            if(errorsVal.isArray())
                            {
                                DapJsonArray errorsArray = errorsVal.toArray();
                                for(int j = 0; j < errorsArray.size(); ++j)
                                {
                                    DapJsonValue err = errorsArray.at(j);
                                    if(err.isObject())
                                    {
                                        DapJsonObject errObj = err.toObject();
                                        std::string msg = errObj.value("message").toString();
                                        if(!msg.empty())
                                        {
                                            if(!errorMessages.empty()) errorMessages += "\n";
                                            errorMessages += msg;
                                            hasErrors = true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                if(hasErrors)
                {
                    result = errorMessages;
                }
                else
                {
                    result = DapJsonDocument(resultArray).toJson(true);
                }
            }
            else if(resultValue.isObject())
            {
                result = DapJsonDocument(resultValue.toObject()).toJson(true);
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
