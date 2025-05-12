#include "DapCreateTransactionCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/DapTxCreateRequest.h"

const QString DapCreateTransactionCommand::SUCCESS = "success";
const QString DapCreateTransactionCommand::TO_QUEUE = "toQueue";
const QString DapCreateTransactionCommand::TX_HASH = "tx_hash";
const QString DapCreateTransactionCommand::ERROR_MESSAGE = "errorMessage";

const QString DapCreateTransactionCommand::WALLET_NAME = "walletName";
const QString DapCreateTransactionCommand::NETWORK = "network";
const QString DapCreateTransactionCommand::RECIEVER_ADDRESS = "recieverAddress";
const QString DapCreateTransactionCommand::AMOUNT = "amount";
const QString DapCreateTransactionCommand::TOKEN = "tokenName";

const QString DapCreateTransactionCommand::TIME = "time";
const QString DapCreateTransactionCommand::ADDRESS = "address";
const QString DapCreateTransactionCommand::HASH = "hash";
const QString DapCreateTransactionCommand::STATE = "state";
const QString DapCreateTransactionCommand::INCOME_TYPE = "income";

DapCreateTransactionCommand::DapCreateTransactionCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapTransactionBaseCommand(asServicename, parent, asCliPath)
{
}

QVariant DapCreateTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString wallet_name = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString reciever_address = paramsMap.value(Dap::KeysParam::ADDR).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    qInfo() << QString("Creat transaction. network: %1 wallet: %2 toAdress: %3 ticker: %4 datosi_value: %5 datoshi_fee: %6")
        .arg(net)
        .arg(wallet_name)
        .arg(reciever_address)
        .arg(token)
        .arg(value)
        .arg(fee);

    QJsonObject resultObject, infoObject;

    auto request = DapRequestBase::getJsonResult(DapTxCreateRequest().requestToNode(paramsMap), "createTransaction");
    QString error = request.error.toString();

    if(!error.isEmpty())
    {
        error = request.error.toString();
    }
    QString hash, transfer;

    if(DapRequestBase::testJsonBlock(request.result.isNull(), "the result block was not found", "DapCreateTransactionCommand"))
    {
        auto tmpArray = request.result.toArray();
        if(!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapCreateTransactionCommand"))
        {
            error = "result is not an array";
        }
        else
        {
            auto tmpFObject = tmpArray[0].toObject();
            if(tmpFObject.contains("errors"))
            {
                if(tmpFObject.value("errors").isArray() && !tmpFObject.value("errors").toArray().isEmpty())
                {
                    QJsonObject errorObj = tmpFObject.value("errors").toArray().first().toObject();
                    int code = errorObj.value("code").toInt();
                    QString message = errorObj.value("message").toString();
                    error = QString("Code: %1 Message: %2").arg(QString::number(code), message);
                }
            }
            else
            {
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("hash"), "the error hash block is missing", "DapCreateTransactionCommand"))
                {
                    error = "The output of the node has changed.";
                }
                else
                {
                    hash = tmpFObject["hash"].toString();
                }
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("transfer"), "the error transfer block is missing", "DapCreateTransactionCommand"))
                {
                    error = "The output of the node has changed.";
                }
                else
                {
                    transfer = tmpFObject["transfer"].toString();
                }
            }
        }
    }

    if(transfer == "Ok")
    {
        infoObject.insert(SUCCESS,true);
        infoObject.insert("message", "Transaction created.");
    }
    else
    {
        infoObject.insert(SUCCESS,false);
        infoObject.insert("message", "Some kind of error occurred when creating the transaction.");
    }

    if(!hash.isEmpty())
    {
        infoObject.insert(TX_HASH, hash);
    }

    if(!error.isEmpty())
    {
        resultObject.insert(ERROR_KEY, error);
        infoObject.insert(ERROR_MESSAGE, error);
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, infoObject);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCreateTransactionCommand> reg("DapCreateTransactionCommand");
