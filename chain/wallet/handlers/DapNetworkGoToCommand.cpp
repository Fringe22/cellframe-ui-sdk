#include "DapNetworkGoToCommand.h"

#include <QRegularExpression>

const QString DapNetworkGoToCommand::NETWORK_NAME = "name";
const QString DapNetworkGoToCommand::STATE = "state";
const QString DapNetworkGoToCommand::TARGET_STATE = "targetState";

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapNetworkGoToCommand::DapNetworkGoToCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNetworkGoToCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapNetworkGoToCommand::respondToClient";

    QString command(QString("%1 net -net %2 go %3").arg(m_sCliPath).arg(params[0]));

    QString target = params[1] == "true" ? "online" : "offline";
    command = command.arg(target);

    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    QRegularExpression rx(R"***(Network "(\S+)" go from state (\S+) to (\S+))***");
    QRegularExpressionMatch match = rx.match(result);
    if (!match.hasMatch()) {
        return {};
    }

    return QJsonObject{
        {NETWORK_NAME, match.captured(1)},
        {STATE       , match.captured(2)},
        {TARGET_STATE, match.captured(3)}
    };
}
