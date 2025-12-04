#include "DapWalletSharedListCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "Requests/DapWalletSharedListRequest.h"
#include "CommandKeys.h"

DapWalletSharedListCommand::DapWalletSharedListCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapWalletSharedListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    qDebug() << "[DapWalletSharedListCommand] respondToClient called with params:" << paramsMap;

    QJsonObject resultObject;
    QJsonObject mainResult;

    // Use Request class to execute command
    DapWalletSharedListRequest request;
    QVariant result = request.requestToNode(paramsMap);

    // Parse JSON response properly - handle both array and object formats
    QJsonDocument replyDoc = result.toJsonDocument();
    QJsonObject replyObj = replyDoc.object();
    
    qDebug() << "[DapWalletSharedListCommand] Raw node response:" << replyDoc.toJson(QJsonDocument::Compact);
    
    // Get requested pkey_hash to find the right object in array
    QString requestedPkeyHash = paramsMap.value(Dap::KeysParam::PKEY_HASH).toString();
    
    // Support both formats: {"result": [...]} and {"result": {...}}
    QJsonObject resultObj;
    QJsonValue resultValue = replyObj["result"];
    if (resultValue.isArray())
    {
        QJsonArray resultArray = resultValue.toArray();
        if (!resultArray.isEmpty())
        {
            // If pkey_hash was requested, find matching object in array
            if (!requestedPkeyHash.isEmpty())
            {
                for (const QJsonValue &item : resultArray)
                {
                    QJsonObject itemObj = item.toObject();
                    QString itemPkeyHash = itemObj.value("pkey_hash").toString();
                    if (itemPkeyHash.compare(requestedPkeyHash, Qt::CaseInsensitive) == 0)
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
        mainResult.insert("message", QJsonValue(errorMessage.isEmpty() ? "Shared funds list request failed" : errorMessage));
        resultObject.insert(ERROR_KEY, QJsonValue(errorMessage));
    }
    else
    {
        mainResult.insert("success", QJsonValue(true));
        mainResult.insert("message", QJsonValue("Shared funds list retrieved successfully"));
        mainResult.insert("data", QJsonValue::fromVariant(resultObj));
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
