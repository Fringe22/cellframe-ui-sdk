#include "DapVoitingListCommand.h"
#include "RequestValidator/Poll/DapPollListRequest.h"
#include "Factory/CommandRegistration.h"

DapVoitingListCommand::DapVoitingListCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{}

QVariant DapVoitingListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto resultJson = DapPollListRequest(operationContext()).requestToNode(args.toMap());
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapVoitingListCommand");

    auto result = resultStruct.result;
    auto error = resultStruct.error;
    // auto result = resultStruct.result;
    // QJsonObject reply = result.toJsonObject();

    QJsonObject resultObject;

    if(!error.isNull())
    {
        if(error.isString() && !error.toString().isEmpty())
        {
            resultObject.insert(ERROR_KEY, error);

            QJsonDocument resultDoc;
            resultDoc.setObject(resultObject);
            return resultDoc.toJson();
        }
    }
    if(result.isNull())
    {
        resultObject.insert(ERROR_KEY, "Error. Node gave an empty answer.");

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    }
    if(!result.isArray())
    {
        resultObject.insert(ERROR_KEY, "Error. Answer is does't array.");

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    }
    QJsonArray level1Array;

    for(const auto& item: result.toArray())
    {
        if(item.isObject())
        {
            QJsonObject object = item.toObject();
            if(!object.contains("polls"))
            {
                continue;
            }
            level1Array = object.value("polls").toArray();
            break;
        }
    }

    QJsonArray resultArray;
    if(!level1Array.isEmpty())
    {
        for(auto item: std::as_const(level1Array))
        {
            QJsonObject vote = item.toObject();

            QJsonObject object;
            object.insert("hash",     vote["poll_tx"].toString());
            object.insert("question", vote["question"].toString());
            resultArray.append(std::move(object));
        }
    }
    // Always return array (empty if no votes found) for consistent API response
    resultObject.insert(RESULT_KEY, std::move(resultArray));


    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapVoitingListCommand, "voting")
