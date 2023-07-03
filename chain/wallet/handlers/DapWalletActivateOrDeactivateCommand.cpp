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
QVariant DapWalletActivateOrDeactivateCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapWalletActivateOrDeactivateCommand::respondToClient";

    QJsonObject resultObj;

    QString nameWallet = params[0];
    QString cmdWallet = params[1];
    QString password = params[2];
    QString ttl = params[3];

    QString command;

    if(cmdWallet == "activate")
        command = QString("%1 wallet activate -w %2 -password %3 -ttl %4").arg(CLI_PATH)
                .arg(nameWallet).arg(password).arg(ttl);
    else
        command = QString("%1 wallet deactivate -w %2 -password %3").arg(CLI_PATH)
                .arg(nameWallet).arg(password);


    qInfo() << "command:" << command;

    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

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
