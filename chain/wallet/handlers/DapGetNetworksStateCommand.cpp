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
    QStringList listNetworks = cmdList->getListNetworks();

    // Get state of each network
    for(const QString &net : listNetworks)
    {
        QJsonObject netOjb;

        QVariant v_result = cmdList->getNetworkState(net);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            break;
        }

        // if string :
        QString result = v_result.toString();
        QRegularExpression rx(R"***(^Network "(\S+)" has state (\S+) \(target state (\S*)\), .*cur node address ([A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}))***");
        QRegularExpressionMatch match = rx.match(result);
        if (!match.hasMatch()) {
            QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
            return resultDoc.toJson();
        }

        netOjb.insert("name", match.captured(1));
        netOjb.insert("networkState",s_stateStrings[match.captured(2)]);
        netOjb.insert("targetState",s_stateStrings[match.captured(3)]);
        netOjb.insert("nodeAddress",match.captured(4));
        netOjb.insert("errorMessage", "");


        QRegularExpression rxLinks(R"(\), active links (\d+) from (\d+),)");
        match = rxLinks.match(result);
        if (match.hasMatch()) {
            netOjb.insert("linksCount",match.captured(2));
            netOjb.insert("activeLinksCount",match.captured(1));

        } else {
            netOjb.insert("linksCount","0");
            netOjb.insert("activeLinksCount","0");
        }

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
