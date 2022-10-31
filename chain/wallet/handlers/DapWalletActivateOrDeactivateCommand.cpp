#include "DapWalletActivateOrDeactivateCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapWalletActivateOrDeactivateCommand::DapWalletActivateOrDeactivateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapWalletActivateOrDeactivateCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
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

    qDebug() << "DapWalletActivateOrDeactivateCommand::respondToClient";

    QJsonObject resultObj;
    QProcess process;

    QString nameWallet = arg1.toString();
    QString cmdWallet = arg2.toString();
    QString password = arg3.toString();
    QString ttl = arg4.toString();

    QString command;

    if(cmdWallet == "activate")
        command = QString("%1 wallet activate -w %2 -password %3 -ttl %4").arg(CLI_PATH)
                .arg(nameWallet).arg(password).arg(ttl);
    else
        command = QString("%1 wallet deactivate -w %2 -password %3").arg(CLI_PATH)
                .arg(nameWallet).arg(password);


    qInfo() << "command:" << command;

    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "result:" << result;

    if(result.contains("deactivated")){
        resultObj.insert("success",QJsonValue(true));
        resultObj.insert("message",QJsonValue("Wallet deactivated"));
        resultObj.insert("cmd",QJsonValue(cmdWallet));
    }
    else if(result.contains("activated")){
        resultObj.insert("success",QJsonValue(true));
        resultObj.insert("message",QJsonValue("Wallet activated"));
        resultObj.insert("cmd",QJsonValue(cmdWallet));
    }
    else if(result.contains("Invalid"))
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue("Invalid password"));
        resultObj.insert("cmd",QJsonValue(cmdWallet));
    }
    else if(result.contains("not found"))
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue("Wallet not found"));
        resultObj.insert("cmd",QJsonValue(cmdWallet));
    }
    else
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue(result));
        resultObj.insert("cmd",QJsonValue(cmdWallet));
    }
    return resultObj;
}
