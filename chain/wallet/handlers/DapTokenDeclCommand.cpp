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
QVariant DapTokenDeclCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                                  const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                                  const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                                  const QVariant &arg10)
{
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapTokenDeclCommand::respondToClient";

    QJsonObject resultObj;

    QString supply = arg1.toString();
    QString net = arg2.toString();
    QString name = arg3.toString();
    QString cert = arg4.toString();

    //TX
    QString command = QString("%1 token_decl -net %2 -token %3 -total_supply %4 -certs %5 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20").arg(m_sCliPath);

    command = command.arg(net);
    command = command.arg(name);
    command = command.arg(supply);
    command = command.arg(cert);

    qInfo() << "txCommand:" << command;

    QProcess precess;
    precess.start(command);
    precess.waitForFinished(-1);
    QString result = QString::fromLatin1(precess.readAll());
    qDebug()<< result;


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
