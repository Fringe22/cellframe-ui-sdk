#include "DapTokenEmissionCommand.h"

const QString DapTokenEmissionCommand::SUCCESS = "success";
const QString DapTokenEmissionCommand::MESSAGE = "message";

DapTokenEmissionCommand::DapTokenEmissionCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapTokenEmissionCommand::respondToClient(const QVariant &args)
{
    qDebug() << "DapTokenEmissionCommand::respondToClient";

    QJsonObject resultObj;

    QString result = cmdList->tokenEmission(args);
    if(result.contains("is placed in datum pool"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Placed to mempool"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }

    return resultObj;
}
