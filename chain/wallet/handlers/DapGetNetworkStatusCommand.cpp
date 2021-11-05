#include "DapGetNetworkStatusCommand.h"

#include <QRegularExpression>

const QString DapGetNetworkStatusCommand::NAME = "name";
const QString DapGetNetworkStatusCommand::STATE = "state";
const QString DapGetNetworkStatusCommand::TARGET_STATE = "targetState";
const QString DapGetNetworkStatusCommand::ACTIVE_LINKS_COUNT = "activeLinksCount";
const QString DapGetNetworkStatusCommand::LINKS_COUNT = "linksCount";
const QString DapGetNetworkStatusCommand::NODE_ADDRESS = "nodeAddress";


/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetNetworkStatusCommand::DapGetNetworkStatusCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetNetworkStatusCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QString network(arg1.toString());

    qDebug() << "DapGetNetworkStatusCommand::respondToClient";

    QProcess process;
    QString command(QString("%1 net -net %2 get status").arg(m_sCliPath).arg(arg1.toString()));

    qInfo() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "result:" << result;


    // ---------- State & TargetState ----------------

    QRegularExpression rx(R"***(^Network "(\S+)" has state (\S+) \(target state (\S*)\), .*cur node address ([A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}::[A-F0-9]{4}))***");
    QRegularExpressionMatch match = rx.match(result);
    if (!match.hasMatch()) {
        return {};
    }

    QJsonObject resultObj({
                                {NAME               , match.captured(1)},
                                {STATE              , match.captured(2)},
                                {TARGET_STATE       , match.captured(3)},
                                {NODE_ADDRESS       , match.captured(4)}
                            });

    // ---------- Links count ----------------
    QRegularExpression rxLinks(R"(\), active links (\d+) from (\d+),)");
    match = rxLinks.match(result);
    if (!match.hasMatch()) {
        return resultObj;
    }

    resultObj.insert(ACTIVE_LINKS_COUNT, match.captured(1));
    resultObj.insert(LINKS_COUNT, match.captured(2));

    return resultObj;
}
