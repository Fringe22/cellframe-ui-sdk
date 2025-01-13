#include "DapGetListNetworksCommand.h"

#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QString nodeMode = DapCommandList::getNodeMode(args.toStringList());
    QVariant respondVar;
    if(nodeMode.isEmpty())
    {
        respondVar = cmdList->getListNetworks();
    }
    else
    {
        respondVar = cmdList->getListNetworks(nodeMode);
    }

    auto respond = cmdList->getJsonResult(respondVar,"net list");
    QString errorMsg = cmdList->getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get net list. Error:" << errorMsg;
    }

    auto networksObject = respond.result.toArray()[0].toObject();
    QJsonArray resultArr = networksObject["networks"].toArray();

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultArr);
    addWeb3Result(resultObject, args);
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
