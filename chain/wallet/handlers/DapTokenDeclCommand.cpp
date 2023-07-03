#include "DapTokenDeclCommand.h"

const QString DapTokenDeclCommand::SUCCESS = "success";
const QString DapTokenDeclCommand::MESSAGE = "message";

DapTokenDeclCommand::DapTokenDeclCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapTokenDeclCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapTokenDeclCommand::respondToClient";

    QJsonObject resultObj;

    QString supply = params[0];
    QString net = params[1];
    QString name = params[2];
    QString cert = params[3];

    //TX
    QString command = QString("%1 token_decl -net %2 -token %3 -total_supply %4 -certs %5 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20").arg(m_sCliPath);

    command = command.arg(net);
    command = command.arg(name);
    command = command.arg(supply);
    command = command.arg(cert);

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
