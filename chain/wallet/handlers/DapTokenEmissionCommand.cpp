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
    QStringList params = args.toStringList();

    qDebug() << "DapTokenEmissionCommand::respondToClient";

    QJsonObject resultObj;

    QString amount = params[0];
    QString addr = params[1];
    QString net = params[2];
    QString name = params[3];
    QString cert = params[4];

    //TX
    QString command = QString("%1 token_emit -net %2 -addr %3 -token %4 -certs %5 -emission_value %6").arg(m_sCliPath);

    command = command.arg(net);
    command = command.arg(addr);
    command = command.arg(name);
    command = command.arg(cert);
    command = command.arg(amount);


    qInfo() << "txCommand:" << command;
    QString result = requestToNode(command);
//    qDebug()<< result;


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
