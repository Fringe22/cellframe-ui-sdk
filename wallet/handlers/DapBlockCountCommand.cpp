#include "DapBlockCountCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/DapBlockCountInfoRequest.h"
#include "Factory/CommandRegistration.h"

DapBlockCountCommand::DapBlockCountCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapBlockCountCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString errorMsg;

    auto respond = DapBlockCountInfoRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    auto respondStruct = DapRequestBase::getJsonResult(respond.get(), "block count");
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
        if(resultArray.isEmpty())
        {
            errorMsg = "Error: result array is empty";
        }
        else if(!resultArray.first().isObject())
        {
            errorMsg = "Error: first element is not an object";
        }
        else
        {
            QJsonObject result = resultArray.first().toObject();
            
            QString networkName = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
            int blockCount = 0;
            bool foundBlockCount = false;
            
            for (auto it = result.begin(); it != result.end(); ++it)
            {
                if (it.key().contains("has blocks"))
                {
                    blockCount = it.value().toInt();
                    foundBlockCount = true;
                    break;
                }
            }
            
            if (foundBlockCount)
            {
                processedResult.insert(Dap::JsonKeys::NETWORK_NAME, networkName);
                processedResult.insert(Dap::JsonKeys::BLOCKS_COUNT, blockCount);
            }
            else
            {
                processedResult = result;
                processedResult.insert(Dap::JsonKeys::NETWORK_NAME, networkName);
            }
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

REGISTER_COMMAND_READ(DapBlockCountCommand, "general")
