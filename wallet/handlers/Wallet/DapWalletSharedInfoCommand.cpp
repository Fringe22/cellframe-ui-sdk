#include "DapWalletSharedInfoCommand.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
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
    auto resultJson = request.requestToNode(Dap::toParamMap(paramsMap));

    // Parse JSON response properly (like in other Command classes)
    QJsonDocument replyDoc = Dap::toQJsonDocument(resultJson);
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj["result"].toArray().first().toObject();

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

    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapWalletSharedInfoCommand, "wallet")
