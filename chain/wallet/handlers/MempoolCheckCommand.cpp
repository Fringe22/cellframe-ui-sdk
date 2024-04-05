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
    auto value = cmdList->getJsonResult(cmdList->getMempoolHashInfo(args), "mempool_check");
    auto mempoolObject = value.toArray()[0].toObject();
    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, mempoolObject}});
    return resultDoc.toJson();
}
