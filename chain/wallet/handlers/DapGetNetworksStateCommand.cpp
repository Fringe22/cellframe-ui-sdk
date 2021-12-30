#include "DapGetNetworksStateCommand.h"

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

    QList<DapNetwork> networks;
    QProcess process;
    QString command = QString("%1 net list").arg(m_sCliPath);
    qInfo() << "DapGetNetworksStateCommand command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "DapGetNetworksStateCommand result:" << result;

    qDebug() << "DapGetNetworksStateCommand::respondToClient" << result << result.isEmpty();

    QStringList listNetworks;

    result.remove(' ');
    result.remove("\r");
    result.remove("Networks:");
    if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
    {
        listNetworks = result.split("\n", QString::SkipEmptyParts);
    }
    qDebug() << "list" << listNetworks;

    for(int itr_network = 0 ; itr_network < listNetworks.length(); itr_network++)
    {
        QProcess process;
        /*!!!*/QString command = QString("%1 net -net %2 get status").arg(m_sCliPath).arg(listNetworks[itr_network]);
        qInfo() << "DapGetNetworksStateCommand command:" << command;
        process.start(command);
        process.waitForFinished(-1);
        QString res = QString::fromLocal8Bit(process.readAll());
        qInfo() << "DapGetNetworksStateCommand result:" << res;
        res.remove("\r");

        DapNetwork network;

        //TODO: parse result for network

        network.setLinksCount(2);
        network.setActiveLinksCount(1);
        network.setNodeAddress("1234::0000::0001::0002");
        network.setName("Testnet" + QString::number(itr_network));
        network.setState(DapNetwork::ONLINE);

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

