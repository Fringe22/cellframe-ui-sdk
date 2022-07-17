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
//QVariant DapAddWalletCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
//                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
//                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
//                                              const QVariant &arg10)
template <typename... Args>
QVariant DapAddWalletCommand::respondToClient(Args ...args)
{
//    Q_UNUSED(arg2)
//    Q_UNUSED(arg3)
//    Q_UNUSED(arg4)
//    Q_UNUSED(arg5)
//    Q_UNUSED(arg6)
//    Q_UNUSED(arg7)
//    Q_UNUSED(arg8)
//    Q_UNUSED(arg9)
//    Q_UNUSED(arg10)

//    auto xobj = {args...};
//    constexpr auto numargs{ sizeof...(args) };
//    QVariant argArr[numargs];
//    int itr = 0;
//    for (auto c : xobj)
//        argArr[itr] = c;

//    qDebug() << "DapAddWalletCommand::respondToClient";
    QVariantList argList = {(QVariant)args...};

    QJsonObject resultObj;
    QProcess process;

//    auto requestData = arg1.toMap();

    auto command = QString("%1 wallet new -w %2 -sign %3").arg(CLI_PATH).arg(argList[0].toString()).arg(argList[1].toString());

    if (!argList[2].toString().isEmpty())
    {
        command += " -restore "+argList[2].toString();
    }

    qInfo() << "command:" << command;

//    command = command.arg(requestData.value(WALLET_NAME).toString());
//    command = command.arg(requestData.value(SIGNATURE_TYPE).toString());

    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "result:" << result;

    if(result.contains("successfully created"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME,QJsonValue(argList[0].toString()));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
