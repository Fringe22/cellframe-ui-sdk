#include "DapCreateTransactionCommand.h"

const QString DapCreateTransactionCommand::SUCCESS = "success";
const QString DapCreateTransactionCommand::TO_QUEUE = "toQueue";
const QString DapCreateTransactionCommand::TX_HASH = "tx_hash";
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
QVariant DapCreateTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    qInfo() << QString("Creat transaction. network: %1 wallet: %2 toAdress: %3 ticker: %4 datosi_value: %5 datoshi_fee: %6")
        .arg(params[0])
        .arg(params[1])
        .arg(params[2])
        .arg(params[3])
        .arg(params[4])
        .arg(params[5]);

    QString wallet_name = params[1];
    QString reciever_address = params[2];
    QString token = params[3];
    QString value = params[4];

    //Result return in QML form
    QJsonObject resultObj;
    QVariant v_res = cmdList->createTransaction(args);


    if(v_res.type() == QMetaType::QJsonDocument) {
        // if json
        qWarning() << "NEED JSON PARSING";
        //TODO
    }
    else
    {
        // if string
        QString resultTx = v_res.toString();

        QRegExp txHash("tx_hash=0x(\\w+)");
        txHash.indexIn(resultTx, 0);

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
                resultObj.insert(ERROR_MESSAGE,resultTx);
        }

        QRegExp hashReg("tx_hash=(0x[a-fA-F0-9]{64})");
        hashReg.indexIn(resultTx, 0);

        QString tx_hash_txt = hashReg.cap(1);
        if(!tx_hash_txt.isEmpty())
        {
            resultObj.insert(TX_HASH, tx_hash_txt);
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

void DapCreateTransactionCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}
