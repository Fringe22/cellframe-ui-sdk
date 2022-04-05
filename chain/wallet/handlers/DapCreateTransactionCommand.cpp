#include "DapCreateTransactionCommand.h"

const QString DapCreateTransactionCommand::SUCCESS = "success";
const QString DapCreateTransactionCommand::ERROR_MESSAGE = "errorMessage";

const QString DapCreateTransactionCommand::WALLET_NAME = "walletName";
const QString DapCreateTransactionCommand::NETWORK = "network";
const QString DapCreateTransactionCommand::RECIEVER_ADDRESS = "recieverAddress";
const QString DapCreateTransactionCommand::AMOUNT = "amount";
const QString DapCreateTransactionCommand::TOKEN = "token";



/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapCreateTransactionCommand::DapCreateTransactionCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network.
/// @param arg2 Chain.
/// @param arg3 Wallet sender.
/// @param arg4 Recipient's wallet address.
/// @param arg5 Token.
/// @param arg6 Transfer amount.
/// @return Reply to client.
QVariant DapCreateTransactionCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapCreateTransactionCommand::respondToClient";


    //    QVariantMap dataMap = arg1.toMap();
    QString net = arg1.toString();
    QString chain = arg2.toString();
    QString wallet_name = arg3.toString();
    QString reciever_address = arg4.toString();
    QString token = arg5.toString();
    QString value = arg6.toString();
//    QString cert = arg7.toString();
//    QString nodeAddress = arg8.toString();
    QString commission = arg7.toString();


    qDebug() << "arg1" << net
             << "arg2" << chain
             << "arg3" << wallet_name
             << "arg4" << reciever_address
             << "arg5" << token
             << "arg6" << value
             << "arg7" << commission;

    //TX
    QString txCommand = QString("%1 tx_create -net %2 -chain %3 -from_wallet %4 "
                              "-to_addr %5 -token %6 -value %7 -fee %8 ").arg(m_sCliPath);
    txCommand = txCommand.arg(net);
    txCommand = txCommand.arg(chain);
    txCommand = txCommand.arg(wallet_name);
    txCommand = txCommand.arg(reciever_address);
    txCommand = txCommand.arg(token);
    txCommand = txCommand.arg(value);
    txCommand = txCommand.arg(commission);

    qInfo() << "txCommand:" << txCommand;

    QProcess precess;
    precess.start(txCommand);
    precess.waitForFinished(-1);
    QString resultTx = QString::fromLatin1(precess.readAll());
    qDebug()<< resultTx;

    QRegExp txHash("tx_hash=0x(\\w+)");
    txHash.indexIn(resultTx, 0);

    //Result return in QML form
    QJsonObject resultObj;
    QRegExp rx("transfer=(\\w+)");
    rx.indexIn(resultTx, 0);

    if(rx.cap(1) == "Ok")
    {
        QRegExp rxHash("tx_hash=0x(\\w+)");
        rxHash.indexIn(resultTx, 0);

        QSettings settings(DAP_BRAND + QString(".ini"), QSettings::IniFormat);
        settings.beginGroup(wallet_name);
            settings.beginGroup(rxHash.cap(1));
                settings.setValue(DapGetTransactionsHistoryCommand::TIME,       "");
                settings.setValue(DapGetTransactionsHistoryCommand::AMOUNT,     "-" + value);
                settings.setValue(DapGetTransactionsHistoryCommand::TOKEN,      token);
                settings.setValue(DapGetTransactionsHistoryCommand::ADDRESS,    reciever_address);
            settings.endGroup();
        settings.endGroup();

        resultObj.insert(SUCCESS,true);
    }
    else
    {
        resultObj.insert(SUCCESS,false);

        QRegExp rxError("not enough funds for transfer");
        rxError.indexIn(resultTx, 0);
        if(!rxError.cap(0).isEmpty())
            resultObj.insert(ERROR_MESSAGE,DapErrors::Error::NOT_ENOUGH_FUNDS_FOR_TRANSFER);
        else
             resultObj.insert(ERROR_MESSAGE,DapErrors::Error::UNKNOWN_ERROR);
    }

    return resultObj;
}
