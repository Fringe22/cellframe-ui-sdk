#include "DapMempoolProcessCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapMempoolProcessCommand::DapMempoolProcessCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network.
/// @param arg2 Chain.
/// @param arg3...arg10 Parameters.
/// @return Reply to client.
QVariant DapMempoolProcessCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapMempoolProcessCommand::respondToClient";

    QString command = QString("%1 mempool_proc -net %2 -chain %3").arg(m_sCliPath).arg(params[0]).arg(params[1]);
    qInfo() << "command:" << command;
//    process.readAll();
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();
    if(result.isEmpty() || result.isNull() || result.contains("No records in mempool") )
    {
        return false;
    }
    return true;
}
