#include "DapNetworkSingleSyncCommand.h"

#include <QRegularExpression>

const QString DapNetworkSingleSyncCommand::NETWORK_NAME = "networkName";
const QString DapNetworkSingleSyncCommand::SUCCESS = "success";
const QString DapNetworkSingleSyncCommand::STATE = "state";

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapNetworkSingleSyncCommand::DapNetworkSingleSyncCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNetworkSingleSyncCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapNetworkSingleSyncCommand::respondToClient";

    QString network = arg1.toString();

    QProcess process;
    QString command(QString("%1 net -net %2 go sync").arg(m_sCliPath).arg(network));

    qInfo() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "result:" << result;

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
