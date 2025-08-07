#include "DapWalletSharedInfoCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "Requests/DapWalletSharedInfoRequest.h"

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

    if (result.typeId() == QMetaType::QVariantMap)
    {
        QVariantMap resultMap = result.toMap();
        if (resultMap.contains("error"))
        {
            mainResult.insert("success", QJsonValue(false));
            mainResult.insert("message", QJsonValue(resultMap["error"].toString()));
            resultObject.insert(ERROR_KEY, QJsonValue(resultMap["error"].toString()));
        }
        else
        {
            mainResult.insert("success", QJsonValue(true));
            mainResult.insert("message", QJsonValue("Shared funds info retrieved successfully"));
            mainResult.insert("data", QJsonValue::fromVariant(result));
        }
    }
    else
    {
        mainResult.insert("success", QJsonValue(false));
        mainResult.insert("message", QJsonValue("Failed to get shared funds info"));
        resultObject.insert(ERROR_KEY, QJsonValue("Invalid response format"));
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}