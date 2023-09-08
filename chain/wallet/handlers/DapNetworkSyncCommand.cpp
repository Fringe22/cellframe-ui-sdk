#include "DapNetworkSyncCommand.h"

#include <QRegularExpression>

const QString DapNetworkSyncCommand::NETWORK_NAME = "networkName";
const QString DapNetworkSyncCommand::SUCCESS = "success";
const QString DapNetworkSyncCommand::STATE = "state";

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapNetworkSyncCommand::DapNetworkSyncCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNetworkSyncCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapNetworkSyncCommand::respondToClient";

    QString network = params[0];

    QString command(QString("%1 net -net %2 sync all").arg(m_sCliPath).arg(network));

    QString target = params[1] == "true" ? "online" : "offline";
    command = command.arg(target);

    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    QRegularExpression rx(R"(^SYNC_ALL state requested to state machine\. Current state: (\S+))");
    QRegularExpressionMatch match = rx.match(result);

    if (!match.hasMatch()) {
        return QJsonObject{
            {NETWORK_NAME, network},
            {SUCCESS     , false}
        };
    }

    return QJsonObject{
                       {NETWORK_NAME, network},
                       {SUCCESS     , true},
                       {STATE       , match.captured(1)},
                       };
}
