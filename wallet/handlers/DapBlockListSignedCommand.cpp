#include "DapBlockListSignedCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/DapBlockListSignedInfoRequest.h"
#include "Helpers/CommandKeys.h"
#include "Factory/CommandRegistration.h"

DapBlockListSignedCommand::DapBlockListSignedCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapBlockListSignedCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString errorMsg;

    auto respond = DapBlockListSignedInfoRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    auto respondStruct = DapRequestBase::getJsonResult(respond.get(), "block list signed");
    QJsonDocument respondDoc = Dap::toQJsonDocument(respondStruct.result);

    QJsonObject processedResult;

    if(!respondStruct.result)
    {
        errorMsg = "Error: result is null";
    }
    else if(!respondDoc.isArray())
    {
        errorMsg = "Error: result is not an array";
    }
    else
    {
        QJsonArray resultArray = respondDoc.array();
        
        if(resultArray.size() < 2)
        {
            errorMsg = "Error: result array must have at least 2 elements";
        }
        else
        {
            QJsonArray blockArray = resultArray[0].toArray();
            
            QJsonArray blockList;
            for(const QJsonValue &blockValue : blockArray)
            {
                if(blockValue.isObject())
                {
                    QJsonObject blockObj = blockValue.toObject();
                    
                    if(blockObj.contains("limit"))
                    {
                        continue;
                    }
                    
                    QJsonObject processedBlock;
                    
                    if(blockObj.contains(Dap::JsonKeys::BLOCK_NUMBER))
                    {
                        processedBlock.insert(Dap::JsonKeys::BLOCK_NUMBER, blockObj.value(Dap::JsonKeys::BLOCK_NUMBER).toInt());
                    }
                    
                    if(blockObj.contains(Dap::KeysParam::HASH))
                    {
                        processedBlock.insert(Dap::KeysParam::HASH, blockObj.value(Dap::KeysParam::HASH).toString());
                    }
                    
                    if(blockObj.contains(Dap::JsonKeys::TS_CREATE))
                    {
                        processedBlock.insert(Dap::JsonKeys::TS_CREATE, blockObj.value(Dap::JsonKeys::TS_CREATE).toString());
                    }
                    
                    blockList.append(processedBlock);
                }
            }
            
            int totalBlocks = 0;
            if(resultArray[1].isObject())
            {
                QJsonObject totalObj = resultArray[1].toObject();
                
                for(auto it = totalObj.begin(); it != totalObj.end(); ++it)
                {
                    if(it.key().contains("have blocks"))
                    {
                        totalBlocks = it.value().toInt();
                        break;
                    }
                }
            }
            
            processedResult.insert(Dap::JsonKeys::BLOCK_LIST, blockList);
            processedResult.insert(Dap::JsonKeys::TOTAL_BLOCKS, totalBlocks);
            
            QString networkName = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
            QString pKeyHash = paramsMap.value(Dap::KeysParam::PKEY_HASH).toString();
            
            processedResult.insert(Dap::JsonKeys::NETWORK_NAME, networkName);
            processedResult.insert(Dap::JsonKeys::PKEY_HASH, pKeyHash);
        }
    }

    QJsonObject resultObj;
    QJsonDocument resultDoc;

    if(errorMsg.isEmpty())
    {
        resultObj.insert(RESULT_KEY, processedResult);
    }
    else
    {
        resultObj.insert(ERROR_KEY, errorMsg);
    }

    resultDoc.setObject(resultObj);
    return resultDoc.toJson();
} 
REGISTER_COMMAND_READ(DapBlockListSignedCommand, "general")
