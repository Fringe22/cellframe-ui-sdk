#include "MempoolCheckCommand.h"


/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
MempoolCheckCommand::MempoolCheckCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant MempoolCheckCommand::respondToClient(const QVariant &args)
{
    QJsonObject resultObj;
    QString request = cmdList->getMempoolHashInfo(args).toString();
    resultObj.insert(IS_MEMPOOL_KEY, request.contains(IS_MEMPOLL_TEXT));
    QStringList params = args.toStringList();
    if(params.isEmpty())
    {
        qWarning() << "Not arguments";
        return {};
    }
    resultObj.insert(NETWORK_NAME_TEXT, params[0]);

    return resultObj;
}
