#include "DapVoitingListCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Poll/DapPollListRequest.h"

DapVoitingListCommand::DapVoitingListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapVoitingListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto resultJson = DapPollListRequest().requestToNode(args.toMap());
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
            addWeb3Result(resultObject, args);

            QJsonDocument resultDoc;
            resultDoc.setObject(resultObject);
            return resultDoc.toJson();
        }
    }
    if(result.isNull())
    {
        resultObject.insert(ERROR_KEY, "Error. Node gave an empty answer.");
        addWeb3Result(resultObject, args);

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    }
    if(!result.isArray() || !result.toArray().first().isArray())
    {
        resultObject.insert(ERROR_KEY, "Error. Answer is does't array.");
        addWeb3Result(resultObject, args);

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    }

    QJsonArray level1Array = result.toArray();
    if(!level1Array.isEmpty())
    {
        QJsonArray resultArray;
        QJsonArray voteArray = level1Array[0].toArray();
        for(auto item: voteArray)
        {
            QJsonObject vote = item.toObject();

            QJsonObject object;
            object.insert("hash",     vote["poll_tx"].toString());
            object.insert("question", vote["question"].toString());
            resultArray.append(std::move(object));
        }

        resultObject.insert(RESULT_KEY, std::move(resultArray));
    }
    else
    {
        QVariantMap paramsMap = args.toMap();
        auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        resultObject.insert(RESULT_KEY, QString("No votes were found on the %1 network.").arg(net));
    }

    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapVoitingListCommand> reg("DapVoitingListCommand");
