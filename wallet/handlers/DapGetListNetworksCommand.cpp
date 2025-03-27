#include "DapGetListNetworksCommand.h"

#include "dapconfigreader.h"

DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QString nodeMode = DapCommandList::getNodeMode(args);
    QVariant respondVar;
    respondVar = cmdList->getListNetworksRequest(nodeMode);

    auto respond = cmdList->getJsonResult(respondVar,"net list");
    QString errorMsg = cmdList->getError(respond.error);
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
