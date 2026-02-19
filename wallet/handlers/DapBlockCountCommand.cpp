#include "DapBlockCountCommand.h"
#include "Requests/RequestValidator/DapBlockCountInfoRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapBlockCountCommand::DapBlockCountCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapBlockCountCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto respond = DapBlockCountInfoRequest(operationContext()).requestToNode(requestMap);
    auto respondStruct = DapRequestBase::getJsonResultDoc(respond, "block count");

    DapJsonObject resultObj;
    std::string errorMsg;

    DapJsonValue resultValue = respondStruct.result;
    if(resultValue.isNull() || !resultValue.isArray())
    {
        errorMsg = resultValue.isNull() ? "Error: result is null" : "Error: result is not an array";
    }
    else
    {
        DapJsonArray resultArray = resultValue.toArray();
        if(resultArray.isEmpty())
        {
            errorMsg = "Error: result array is empty";
        }
        else if(!resultArray.at(0).isObject())
        {
            errorMsg = "Error: first element is not an object";
        }
        else
        {
            DapJsonObject result = resultArray.at(0).toObject();
            std::string networkName = params.value(Dap::KeysParam::NETWORK_NAME).toString();

            int blockCount = 0;
            bool foundBlockCount = false;

            for(const auto& key : result.keys())
            {
                if(key.find("has blocks") != std::string::npos)
                {
                    blockCount = result.value(key).toInt();
                    foundBlockCount = true;
                    break;
                }
            }

            DapJsonObject processedResult;
            if(foundBlockCount)
            {
                processedResult.insert(Dap::JsonKeys::NETWORK_NAME, DapJsonValue(networkName));
                processedResult.insert(Dap::JsonKeys::BLOCKS_COUNT, DapJsonValue(blockCount));
            }
            else
            {
                processedResult = result;
                processedResult.insert(Dap::JsonKeys::NETWORK_NAME, DapJsonValue(networkName));
            }

            resultObj.insert(RESULT_KEY, DapJsonValue(processedResult));
            return DapJsonValue(resultObj);
        }
    }

    if(!errorMsg.empty())
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(errorMsg));
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapBlockCountCommand, "general")
