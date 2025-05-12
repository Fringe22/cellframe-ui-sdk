#include "DapGetListNetworksCommand.h"

#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Net/DapListNetworksRequest.h"

DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QVariant respondVar;

    respondVar = DapListNetworksRequest().requestToNode(paramsMap);

    auto respond = DapRequestBase::getJsonResult(respondVar,"net list");
    QString errorMsg = DapRequestBase::getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get net list. Error:" << errorMsg;
    }

    if(respond.result.isArray() && respond.result.toArray().first().isObject())
    {
        auto networksObject = respond.result.toArray()[0].toObject();
        QJsonArray resultArr = networksObject["networks"].toArray();

        QJsonDocument resultDoc;
        QJsonObject resultObject;
        resultObject.insert(RESULT_KEY, resultArr);
        addWeb3Result(resultObject, args);
        resultDoc.setObject(resultObject);

        return resultDoc.toJson();
    }

    return QByteArray();
}

static DapWorkerAutoRegistrar<DapGetListNetworksCommand> reg("DapGetListNetworksCommand");
