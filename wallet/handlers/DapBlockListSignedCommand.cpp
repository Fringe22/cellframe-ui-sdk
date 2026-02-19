#include "DapBlockListSignedCommand.h"
#include "Requests/RequestValidator/DapBlockListSignedInfoRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapBlockListSignedCommand::DapBlockListSignedCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapBlockListSignedCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto respond = DapBlockListSignedInfoRequest(operationContext()).requestToNode(requestMap);
    auto respondStruct = DapRequestBase::getJsonResultDoc(respond, "block list signed");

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
        if(resultArray.size() < 2)
        {
            errorMsg = "Error: result array must have at least 2 elements";
        }
        else
        {
            DapJsonArray blockArray = resultArray.at(0).toArray();
            DapJsonArray blockList;

            for(int i = 0; i < blockArray.size(); ++i)
            {
                DapJsonValue blockValue = blockArray.at(i);
                if(!blockValue.isObject())
                {
                    continue;
                }

                DapJsonObject blockObj = blockValue.toObject();
                if(blockObj.contains("limit"))
                {
                    continue;
                }

                DapJsonObject processedBlock;
                if(blockObj.contains(Dap::JsonKeys::BLOCK_NUMBER))
                {
                    processedBlock.insert(Dap::JsonKeys::BLOCK_NUMBER,
                        DapJsonValue(blockObj.value(Dap::JsonKeys::BLOCK_NUMBER).toInt()));
                }
                if(blockObj.contains(Dap::KeysParam::HASH))
                {
                    processedBlock.insert(Dap::KeysParam::HASH,
                        DapJsonValue(blockObj.value(Dap::KeysParam::HASH).toString()));
                }
                if(blockObj.contains(Dap::JsonKeys::TS_CREATE))
                {
                    processedBlock.insert(Dap::JsonKeys::TS_CREATE,
                        DapJsonValue(blockObj.value(Dap::JsonKeys::TS_CREATE).toString()));
                }
                blockList.append(DapJsonValue(processedBlock));
            }

            int totalBlocks = 0;
            if(resultArray.at(1).isObject())
            {
                DapJsonObject totalObj = resultArray.at(1).toObject();
                for(const auto& key : totalObj.keys())
                {
                    if(key.find("have blocks") != std::string::npos)
                    {
                        totalBlocks = totalObj.value(key).toInt();
                        break;
                    }
                }
            }

            DapJsonObject processedResult;
            processedResult.insert(Dap::JsonKeys::BLOCK_LIST, DapJsonValue(blockList));
            processedResult.insert(Dap::JsonKeys::TOTAL_BLOCKS, DapJsonValue(totalBlocks));
            processedResult.insert(Dap::JsonKeys::NETWORK_NAME,
                DapJsonValue(params.value(Dap::KeysParam::NETWORK_NAME).toString()));
            processedResult.insert(Dap::JsonKeys::PKEY_HASH,
                DapJsonValue(params.value(Dap::KeysParam::PKEY_HASH).toString()));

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

REGISTER_COMMAND_READ(DapBlockListSignedCommand, "general")
