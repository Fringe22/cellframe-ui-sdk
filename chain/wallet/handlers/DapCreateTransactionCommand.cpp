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

    bool newTransaction =  true;

    if (newTransaction)
    {
    //    QVariantMap dataMap = arg1.toMap();
        QString net = arg1.toString();
        QString chain = arg2.toString();
        QString wallet_name = arg3.toString();
        QString reciever_address = arg4.toString();
        QString token = arg5.toString();
        long long value = arg6.toLongLong();
        QString cert = arg7.toString();
        QString nodeAddress = arg8.toString();
        QString commission = arg9.toString();


        qDebug() << "arg1" << net
                 << "arg2" << chain
                 << "arg3" << wallet_name
                 << "arg4" << reciever_address
                 << "arg5" << token
                 << "arg6" << value
                 << "arg7" << cert
                 << "arg8" << nodeAddress
                 << "arg9" << commission;

        //COND
        QString commandCondCreate = QString("%1 tx_cond_create -net %2 -token %3 -wallet %4 "
                                  "-cert %5 -value %6 -unit mb -srv_uid 5").arg(m_sCliPath);

        commandCondCreate = commandCondCreate.arg(net);
        commandCondCreate = commandCondCreate.arg(token);
        commandCondCreate = commandCondCreate.arg(wallet_name);
        commandCondCreate = commandCondCreate.arg(cert.split(".")[0]);
        commandCondCreate = commandCondCreate.arg(commission);

        qInfo() << "commandCondCreate:" << commandCondCreate;

        QProcess precess;
        precess.start(commandCondCreate);
        precess.waitForFinished(-1);
        QString result = QString::fromLatin1(precess.readAll());
        qDebug()<< result;

        QRegExp condHash("hash=0x(\\w+)");
        condHash.indexIn(result, 0);
        QString condHashString = condHash.cap(1);

        //TX
        QString txCommand = QString("%1 tx_create -net %2 -chain %3 -from_wallet %4 "
                                  "-to_addr %5 -token %6 -value %7").arg(m_sCliPath);
        txCommand = txCommand.arg(net);
        txCommand = txCommand.arg(chain);
        txCommand = txCommand.arg(wallet_name);
        txCommand = txCommand.arg(reciever_address);
        txCommand = txCommand.arg(token);
        txCommand = txCommand.arg(value);

        qInfo() << "txCommand:" << txCommand;

        precess.start(txCommand);
        precess.waitForFinished(-1);
        QString resultTx = QString::fromLatin1(precess.readAll());
        qDebug()<< resultTx;

        QRegExp txHash("tx_hash=0x(\\w+)");
        txHash.indexIn(resultTx, 0);
        QString txHashString = txHash.cap(1);

        //ORDER
        QString orderCreateCommand = QString("%1 net_srv -net %2 order create -direction buy -srv_uid 5 -price %3 -price_unit 0x00000001  -price_token %4"
                                             "-node_addr %5 -tx_cond %6 -cert %7 -ext %8").arg(m_sCliPath);
        orderCreateCommand = orderCreateCommand.arg(net);
        orderCreateCommand = orderCreateCommand.arg(commission);
        orderCreateCommand = orderCreateCommand.arg(token);
        orderCreateCommand = orderCreateCommand.arg(nodeAddress);
        orderCreateCommand = orderCreateCommand.arg(condHashString);
        orderCreateCommand = orderCreateCommand.arg(cert.split(".")[0]);
        orderCreateCommand = orderCreateCommand.arg(txHashString);

        qInfo() << "orderCreateCommand:" << orderCreateCommand;

        precess.start(orderCreateCommand);
        precess.waitForFinished(-1);
        result = QString::fromLatin1(precess.readAll());
        qDebug()<< result;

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
                    settings.setValue(DapGetTransactionsHistoryCommand::AMOUNT,     "-" + QString::number(value));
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
    else
    {
        //    QVariantMap dataMap = arg1.toMap();
            QString net = arg1.toString();
            QString chain = arg2.toString();
            QString wallet_name = arg3.toString();
            QString reciever_address = arg4.toString();
            QString token = arg5.toString();
            long long value = arg6.toLongLong();


            qDebug() << "arg1" << net
                     << "arg2" << chain
                     << "arg3" << wallet_name
                     << "arg4" << reciever_address
                     << "arg5" << token
                     << "arg6" << value;

            QString command = QString("%1 tx_create -net %2 -chain %3 -from_wallet %4 "
                                      "-to_addr %5 -token %6 -value %7").arg(m_sCliPath);
            command = command.arg(net);
            command = command.arg(chain);
            command = command.arg(wallet_name);
            command = command.arg(reciever_address);
            command = command.arg(token);
            command = command.arg(value);
        //    command = command.arg(dataMap.value(NETWORK).toString());
        //    command = command.arg(dataMap.value(WALLET_NAME).toString());
        //    command = command.arg(dataMap.value(RECIEVER_ADDRESS).toString());
        //    command = command.arg(dataMap.value(TOKEN).toString());
        //    command = command.arg(dataMap.value(AMOUNT).toLongLong());

            qInfo() << "command:" << command;

            QProcess processCreate;
            processCreate.start(command);
            processCreate.waitForFinished(-1);

            QJsonObject resultObj;
            QString result = QString::fromLatin1(processCreate.readAll());
            qInfo() << "result:" << result;
            QRegExp rx("transfer=(\\w+)");
            rx.indexIn(result, 0);

            if(rx.cap(1) == "Ok")
            {
                QRegExp rxHash("tx_hash=0x(\\w+)");
                rxHash.indexIn(result, 0);

                QSettings settings(DAP_BRAND + QString(".ini"), QSettings::IniFormat);
                settings.beginGroup(wallet_name);
                    settings.beginGroup(rxHash.cap(1));
                        settings.setValue(DapGetTransactionsHistoryCommand::TIME,       "");
                        settings.setValue(DapGetTransactionsHistoryCommand::AMOUNT,     "-" + QString::number(value));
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
                rxError.indexIn(result, 0);
                if(!rxError.cap(0).isEmpty())
                    resultObj.insert(ERROR_MESSAGE,DapErrors::Error::NOT_ENOUGH_FUNDS_FOR_TRANSFER);
                else
                     resultObj.insert(ERROR_MESSAGE,DapErrors::Error::UNKNOWN_ERROR);
            }
            return resultObj;
    }

}
