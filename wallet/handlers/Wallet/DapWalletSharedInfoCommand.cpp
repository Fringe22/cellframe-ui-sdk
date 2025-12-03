#include "DapWalletSharedInfoCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "Requests/DapWalletSharedInfoRequest.h"
#include "CommandKeys.h"

DapWalletSharedInfoCommand::DapWalletSharedInfoCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapWalletSharedInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObject;
    QJsonObject mainResult;

    // Use Request class to execute command
    DapWalletSharedInfoRequest request;
    QVariant result = request.requestToNode(paramsMap);

    // Parse JSON response properly - handle both array and object formats
    QJsonDocument replyDoc = result.toJsonDocument();
    QJsonObject replyObj = replyDoc.object();
    
    qDebug() << "[DapWalletSharedInfoCommand] Raw node response:" << replyDoc.toJson(QJsonDocument::Compact);
    
    // Get requested tx_hash to find the right object in array
    QString requestedTxHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    
    // Support both formats: {"result": [...]} and {"result": {...}}
    QJsonObject resultObj;
    QJsonValue resultValue = replyObj["result"];
    if (resultValue.isArray())
    {
        QJsonArray resultArray = resultValue.toArray();
        if (!resultArray.isEmpty())
        {
            // If tx_hash was requested, find matching object in array
            if (!requestedTxHash.isEmpty())
            {
                for (const QJsonValue &item : resultArray)
                {
                    QJsonObject itemObj = item.toObject();
                    QString itemTxHash = itemObj.value("tx_hash").toString();
                    if (itemTxHash.compare(requestedTxHash, Qt::CaseInsensitive) == 0)
                    {
                        resultObj = itemObj;
                        break;
                    }
                }
            }
            // Fallback to first element if not found or no filter
            if (resultObj.isEmpty())
            {
                resultObj = resultArray.first().toObject();
            }
        }
    }
    else if (resultValue.isObject())
    {
        resultObj = resultValue.toObject();
    }

    // Check for CLI errors using standard framework method
    if (resultObj.contains(Dap::JsonKeys::NUMBER_ERROR))
    {
        int errorNumber = resultObj.value(Dap::JsonKeys::NUMBER_ERROR).toInt();
        QString errorMessage = resultObj.value(Dap::JsonKeys::MESSAGE).toString();

        mainResult.insert("success", QJsonValue(false));
        mainResult.insert("message", QJsonValue(errorMessage.isEmpty() ? "Shared funds info request failed" : errorMessage));
        resultObject.insert(ERROR_KEY, QJsonValue(errorMessage));
    }
    else
    {
        mainResult.insert("success", QJsonValue(true));
        mainResult.insert("message", QJsonValue("Shared funds info retrieved successfully"));
        mainResult.insert("data", QJsonValue::fromVariant(resultObj));
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
