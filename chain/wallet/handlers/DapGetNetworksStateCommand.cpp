#include "DapGetNetworksStateCommand.h"

const QMap<QString, QString> DapGetNetworksStateCommand::s_stateStrings = {
    { "NET_STATE_OFFLINE", "OFFLINE"},
    { "NET_STATE_ONLINE", "ONLINE"},
    { "NET_STATE_LINKS_PREPARE", "LINKS PREPARE"},
    { "NET_STATE_LINKS_CONNECTING", "LINKS CONNECTING"},
    { "NET_STATE_SYNC_CHAINS", "SYNC CHAINS"},
    { "NET_STATE_SYNC_GDB", "SYNC GDB"},
    { "UNDEFINED", "ERROR"}
};

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetNetworksStateCommand::DapGetNetworksStateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetNetworksStateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray netArr;

    // Get list of networks
    QString error;
    QStringList listNetworks = cmdList->getListNetworks(error);

    // Get state of each network
    for(const QString &net : listNetworks)
    {
        QJsonObject netOjb;

        auto result = cmdList->getNetworkState(net);


        netOjb.insert("name", result.network);
        netOjb.insert("networkState", result.currantState);
        netOjb.insert("targetState", result.targetState);
        netOjb.insert("nodeAddress", result.currentAddress);
        netOjb.insert("errorMessage", "");
        netOjb.insert("linksCount", result.totalLinks.isEmpty() ? "0" : result.totalLinks);
        netOjb.insert("activeLinksCount", result.activeLinks.isEmpty() ? "0" : result.totalLinks);
        netArr.append(netOjb);
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, netArr}}));
    return resultDoc.toJson();
}

void DapGetNetworksStateCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj[RESULT_KEY].isArray())
    {
        QJsonArray resultArr = replyObj[RESULT_KEY].toArray();
        QJsonDocument resultDoc(resultArr);
        emit serviceResponded(resultDoc.toJson());
    }
    else
    {
        emit serviceResponded({});
    }

}
