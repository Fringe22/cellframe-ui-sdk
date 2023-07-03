#include "DapAddWalletCommand.h"

const QString DapAddWalletCommand::SUCCESS = "success";
const QString DapAddWalletCommand::MESSAGE = "message";
const QString DapAddWalletCommand::WALLET_NAME = "walletName";

const QString DapAddWalletCommand::SIGNATURE_TYPE = "signatureType";
const QString DapAddWalletCommand::USE_EXISTING = "useExisting";



/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapAddWalletCommand::DapAddWalletCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapAddWalletCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapAddWalletCommand::respondToClient";

    QJsonObject resultObj;

    auto command = QString("%1 wallet new -w %2 -sign %3").arg(CLI_PATH).arg(params[0]).arg(params[1]);

    if (!params[2].isEmpty())
        command += " -restore "+params[2];

    if(!params[3].isEmpty())
        command += " -password "+params[3];

    qInfo() << "command:" << command;

    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    if(result.contains("successfully created"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME,QJsonValue(params[0]));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
