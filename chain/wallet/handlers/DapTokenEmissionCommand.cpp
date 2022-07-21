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
QVariant DapTokenEmissionCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                                  const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                                  const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                                  const QVariant &arg10)
{
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapTokenEmissionCommand::respondToClient";

    QJsonObject resultObj;

    QString amount = arg1.toString();
    QString addr = arg2.toString();
    QString net = arg3.toString();
    QString name = arg4.toString();
    QString cert = arg5.toString();

    //TX
    QString command = QString("%1 token_emit -net %2 -addr %3 -token %4 -certs %5 -emission_value %6").arg(m_sCliPath);

    command = command.arg(net);
    command = command.arg(addr);
    command = command.arg(name);
    command = command.arg(cert);
    command = command.arg(amount);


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
