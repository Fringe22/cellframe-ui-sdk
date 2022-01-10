#include "DapGetNetworksStateCommand.h"
/*
const QString NAME = "name";
const QString STATE = "state";
const QString TARGET_STATE = "targetState";
const QString ACTIVE_LINKS_COUNT = "activeLinksCount";
const QString LINKS_COUNT = "linksCount";
const QString NODE_ADDRESS = "nodeAddress";
*/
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
QVariant DapGetNetworksStateCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{
    Q_UNUSED(arg1)
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QList<DapNetworkStr> networks;
    QProcess process;
    QString command = QString("%1 net list").arg(m_sCliPath);
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());

    QStringList listNetworks;
    result.remove(' ');
    result.remove("\r");
    result.remove("\n");
    result.remove("Networks:");
    if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
    {
        listNetworks = result.split("\t", QString::SkipEmptyParts);
    }

    for(int i = 0 ; i < listNetworks.length(); i++)
    {
        command = QString("%1 net -net %2 get status").arg(m_sCliPath).arg(listNetworks[i]);
        process.start(command);
        process.waitForFinished(-1);
        result = QString::fromLocal8Bit(process.readAll());

        QRegularExpression rx(R"***(^Network "(\S+)" has state (\S+) \(target state (\S*)\), .*cur node address ([A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}))***");
        QRegularExpressionMatch match = rx.match(result);
        if (!match.hasMatch()) {
            return {};
        }
        DapNetworkStr network;
        network.setName(match.captured(1));
        network.setState(DapNetworkStr::fromStateStringToShortStateString(match.captured(2)));
        network.setTargetState(DapNetworkStr::fromStateStringToShortStateString(match.captured(3)));
        network.setNodeAddress(match.captured(4) + QString::number(i));

        QRegularExpression rxLinks(R"(\), active links (\d+) from (\d+),)");
        match = rxLinks.match(result);
        if (match.hasMatch()) {
            network.setLinksCount(match.captured(2));
            network.setActiveLinksCount(match.captured(1));
        } else {
            network.setLinksCount("0");
            network.setActiveLinksCount("0");
        }

        networks.append(network);
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << networks;

    return QJsonValue::fromVariant(datas.toHex());
}

/// Reply from service.
/// @details Performed on the service side.
/// @return Service reply.
QVariant DapGetNetworksStateCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());

    emit serviceResponded(reply->response().toJsonValue().toVariant().toByteArray());

    return reply->response().toJsonValue().toVariant();
}

