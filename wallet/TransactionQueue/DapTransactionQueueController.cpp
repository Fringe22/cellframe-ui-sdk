#include "DapTransactionQueueController.h"
#include "DapTransactionQueueProcessor.h"
#include <QVariant>
#include <QFile>
#include <QDateTime>
#include <QJsonObject>
#include <QDir>
#include "../DapTypes/DapCoin.h"
#include "../DapTypes/DapExpConvert.h"
#include "CommandKeys.h"
#include "Factory/DapTaskRunner.h"

#define INFO qInfo() << "[Queue] "
#define DEBUG qDebug() << "[Queue] [DapTransactionQueueController] "
#define WARNING qWarning() << "[Queue] [DapTransactionQueueController] "

DapTransactionQueueController* DapTransactionQueueController::s_instance = nullptr;

DapTransactionQueueController::DapTransactionQueueController(QObject *parent)
    : QObject(parent)
    , m_requestTimer(new QTimer())
{

}

DapTransactionQueueController::~DapTransactionQueueController()
{
    delete m_requestTimer;
}

DapTransactionQueueController* DapTransactionQueueController::getTransactionController()
{
    if(!s_instance)
    {
        s_instance = new DapTransactionQueueController();
    }
    return s_instance;
}

void DapTransactionQueueController::deleteTransactionController()
{
    if(s_instance)
    {
        delete s_instance;
        s_instance = nullptr;
    }
}

void DapTransactionQueueController::onInit()
{
    qDebug() << "[Queue] [DapTransactionQueueController] onInit";
    if(!m_queue.isEmpty())
    {
        tryStartTransactions();

        tryUpdateInfo();
    }
    m_requestTimer->start(TIMEOUT_REQUEST);
    connect(m_requestTimer, &QTimer::timeout, this, &DapTransactionQueueController::updateInfoHash);
}

void DapTransactionQueueController::tryStartTransactions()
{
    for(auto& walletAddr: m_queue.keys())
    {
        auto& list = m_queue[walletAddr];
        if(list.isEmpty())
        {
            WARNING << QString("The %1 wallet data block has not been deleted before.").arg(walletAddr);
            m_queue.remove(walletAddr);
            continue;
        }
        DataTransaction& item = list.first();

        if(item.hash.isEmpty())
        {
            clearCurrentTransaction(walletAddr);
            // createTransaction(walletAddr);
        }
    }
}

void DapTransactionQueueController::updateInfoHash()
{
    for(auto& walletAddr: m_queue.keys())
    {
        DataTransaction& item = m_queue[walletAddr].first();
        if(!item.hash.isEmpty())
        {
            QString hash = item.hash;
            if(!hash.contains(REGULAR_HASH))
            {
                qWarning() << QString("[Queue] [DapTransactionQueueController] An invalid hash was "
                                      "detected for a type %1 transaction for wallet %2. "
                                      "The output may have changed at the command of this transaction. \ntx_hash: %3")
                                  .arg(m_queue[walletAddr].first().nameCommand, walletAddr, hash);
                clearCurrentTransaction(walletAddr);
            }
            else
            {
                QString network = item.paramCommand.value(Dap::KeysParam::NETWORK_NAME).toString();
                QString nodeUrl = item.paramCommand.value(Dap::KeysParam::NODE_URL).toString();
                QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, network}
                                       ,{Dap::KeysParam::TX_HASH, hash}
                                       ,{Dap::KeysParam::NODE_URL, nodeUrl}};

                DapTaskRunner::run("MempoolCheckCommand", request, this, &DapTransactionQueueController::transactionDataReceived);
            }
        }
    }
}

QJsonDocument DapTransactionQueueController::getJsonQueue()
{
    if(m_queue.isEmpty())
    {
        return {};
    }

    QJsonArray tmpMainArray;
    for (auto item = m_queue.constBegin(); item != m_queue.constEnd(); ++item)
    {
        QJsonObject itemObject;
        QJsonArray tmpArray;
        for(const DataTransaction& item: item.value())
        {
            QJsonObject tmpObj;
            tmpObj.insert(Dap::KeysParam::HASH_QUEUE_KEY, item.queueHash);
            tmpObj.insert("hash", item.hash);
            tmpObj.insert("nameCommand", item.nameCommand);
            tmpObj.insert("time", item.time);
            QJsonObject object;
            for(const auto& key: item.paramCommand.keys())
            {
                const QVariant value = item.paramCommand.value(key);
                // Preserve original types during serialization
                object.insert(key, QJsonValue::fromVariant(value));
            }
            tmpObj.insert("paramCommand", std::move(object));
            tmpArray.append(std::move(tmpObj));
        }
        itemObject.insert("key", item.key());
        itemObject.insert("value", tmpArray);
        tmpMainArray.append(itemObject);
    }

    return QJsonDocument(std::move(tmpMainArray));
}

void DapTransactionQueueController::queueFromJson(const QJsonDocument &document)
{
    if(document.isEmpty())
    {
        return;
    }
    m_queue.clear();
    QJsonArray mainArray = document.array();  

    for(const QJsonValue& walletsValue: std::as_const(mainArray))
    {
        QJsonObject walletObject = walletsValue.toObject();
        if(!walletObject.contains("key") || !walletObject.contains("value"))
        {
            qWarning() << "[Queue] [DapTransactionQueueController] Has problem in  file struct";
            return;
        }
        QVector<DataTransaction> tmpValue;
        QJsonArray conteinerTransaction = walletObject["value"].toArray();
        for(const QJsonValue& transactionValue: conteinerTransaction)
        {
            QJsonObject transactionObject = transactionValue.toObject();
            if(!transactionObject.contains("hash") || !transactionObject.contains("nameCommand")
                || !transactionObject.contains("time") || !transactionObject.contains("paramCommand"))
            {
                qWarning() << "[Queue] [DapTransactionQueueController] Has a problrm in struct file";
                return;
            }
            DataTransaction tmpTransaction;
            tmpTransaction.queueHash = transactionObject[Dap::KeysParam::HASH_QUEUE_KEY].toString();
            tmpTransaction.hash = transactionObject["hash"].toString();
            tmpTransaction.nameCommand = transactionObject["nameCommand"].toString();
            tmpTransaction.time = transactionObject["time"].toInt();
            auto paramObject = transactionObject["paramCommand"].toObject();
            for(const auto& key: paramObject.keys())
            {
                const QJsonValue val = paramObject.value(key);
                // Restore types exactly: object/array/bool/number/string
                if(val.isObject())
                {
                    tmpTransaction.paramCommand.insert(key, val.toObject());
                }
                else if(val.isArray())
                {
                    tmpTransaction.paramCommand.insert(key, val.toArray());
                }
                else if(val.isBool())
                {
                    tmpTransaction.paramCommand.insert(key, val.toBool());
                }
                else if(val.isDouble())
                {
                    tmpTransaction.paramCommand.insert(key, val.toDouble());
                }
                else if(val.isString())
                {
                    // Backward compatibility: previously objects/arrays were saved as compact JSON strings
                    const QString stringValue = val.toString();
                    QJsonParseError parseError;
                    const QJsonDocument document = QJsonDocument::fromJson(stringValue.toUtf8(), &parseError);
                    if(parseError.error == QJsonParseError::NoError)
                    {
                        if(document.isObject())
                        {
                            tmpTransaction.paramCommand.insert(key, document.object());
                        }
                        else if(document.isArray())
                        {
                            tmpTransaction.paramCommand.insert(key, document.array());
                        }
                        else
                        {
                            tmpTransaction.paramCommand.insert(key, stringValue);
                        }
                    }
                    else
                    {
                        tmpTransaction.paramCommand.insert(key, stringValue);
                    }
                }
                else
                {
                    // Fallback: preserve as best-effort variant
                    tmpTransaction.paramCommand.insert(key, val.toVariant());
                }
            }
            tmpValue.append(std::move(tmpTransaction));
        }
        m_queue.insert(walletObject["key"].toString(), std::move(tmpValue));
    }
}

void DapTransactionQueueController::saveToFile()
{
    if(m_pathToSave.isEmpty())
    {
        qDebug() << "File path ton found";
        return;
    }

    auto jsonDoc = getJsonQueue();

    QFile file;
    QDir::setCurrent(m_pathToSave);
    file.setFileName(FILE_NAME);

    if (!file.open(QIODevice::WriteOnly))
    {
        qDebug() << "[Queue] [DapTransactionQueueController] File is not created";
        return;
    }
    file.write(jsonDoc.toJson());
    file.close();
}

void DapTransactionQueueController::loadFromFile()
{
    if(m_pathToSave.isEmpty())
    {
        qDebug() << "File path ton found";
        return;
    }
    QFile file;
    QDir::setCurrent(m_pathToSave);
    file.setFileName(FILE_NAME);

    if (!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "File not opened";
        return ;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonData);
    if (jsonDocument.isNull())
    {
        qDebug() << "[Queue] [DapTransactionQueueController] Error when reading a JSON document from a file";
        return ;
    }
    else if (!jsonDocument.isArray())
    {
        qDebug() << "[Queue] [DapTransactionQueueController] A JSON document is not an array";
        return ;
    }
    queueFromJson(jsonDocument);
}

void DapTransactionQueueController::addTransactionHash(const QString& walletAddr, const QString& hash)
{
    if(!m_queue.contains(walletAddr))
    {
        return;
    }
    if(!hash.contains(REGULAR_HASH))
    {
        qWarning() << QString("[Queue] [DapTransactionQueueController] An invalid hash was "
                                                "detected for a type %1 transaction for wallet %2. "
                                                "The output may have changed at the command of this transaction.")
                                            .arg(m_queue[walletAddr].first().nameCommand, walletAddr);
        clearCurrentTransaction(walletAddr);
    }
    else
    {
        m_queue[walletAddr][0].time = QDateTime::currentSecsSinceEpoch();
        m_queue[walletAddr][0].hash = hash;
        tryUpdateInfo();
        saveToFile();
    }
}

bool DapTransactionQueueController::isReady(const QString& walletAddr)
{
    if(!m_queue.contains(walletAddr) || m_queue.value(walletAddr).isEmpty())
    {
        return true;
    }
    return m_queue.value(walletAddr).first().hash.isEmpty();
}

void DapTransactionQueueController::addNewTransaction(const QString& nameCommand, const QVariantMap& paramCommand,
                                                      const QString &walletAddr, const QString& hash
                                                      ,const QString& queueHash, bool signalUpdate)
{
    m_mutex.lock();

    if(!hash.isEmpty() && !hash.contains(REGULAR_HASH))
    {
        qWarning() << QString("[Queue] [DapTransactionQueueController] An invalid hash was "
                              "detected for a type %1 transaction for wallet %2. "
                              "The output may have changed at the command of this transaction.")
                          .arg(nameCommand).arg(walletAddr);
    }
    else
    {
        DataTransaction tmpData;
        tmpData.nameCommand = nameCommand;
        tmpData.paramCommand = paramCommand;
        tmpData.time = QDateTime::currentSecsSinceEpoch();
        tmpData.hash = hash;
        tmpData.queueHash = queueHash;

        if(m_queue.contains(walletAddr))
        {
            m_queue[walletAddr].append(std::move(tmpData));
        }
        else
        {
            QVector<DataTransaction> tmpVector = {std::move(tmpData)};
            m_queue.insert(walletAddr, std::move(tmpVector));
        }

        saveToFile();
        if(signalUpdate)
        {
            tryUpdateInfo(walletAddr);
        }
    }

    m_mutex.unlock();
}

void DapTransactionQueueController::createTransaction(const QString& walletAddr)
{
    if(m_queue.isEmpty())
    {
        return;
    }
    if(m_queue.contains(walletAddr))
    {
        DataTransaction& tmpData = m_queue[walletAddr].first();
        if(tmpData.hash.isEmpty() && !tmpData.isRequest)
        {
            tmpData.isRequest = true;
            QString nodeUrl = tmpData.paramCommand.value(Dap::KeysParam::NODE_URL).toString();
            qInfo() << QString("[Queue] [DapTransactionQueueController] Updating the wallet information. Wallet: %1").arg(walletAddr);
            QVariantMap request = {
                                  {Dap::KeysParam::WALLET_ADDRESS, walletAddr}
                                  ,{Dap::KeysParam::NODE_URL, nodeUrl}
                                  };
            DapTaskRunner::run("DapGetWalletInfoCommand", request, this, &DapTransactionQueueController::walletInfoReceived);
        }
    }
}

void DapTransactionQueueController::clearCurrentTransaction(const QString &walletAddr)
{
    qInfo() << QString("[Queue] [DapTransactionQueueController] The transaction on the %1 wallet will be deleted").arg(walletAddr);

    if(m_queue.contains(walletAddr))
    {

            m_queue[walletAddr].removeFirst();

            if(m_queue[walletAddr].isEmpty())
            {
                m_queue.remove(walletAddr);
            }
            else
            {
                createTransaction(walletAddr);
            }
            saveToFile();

//            if(m_queue.isEmpty())
//            {
//                m_requestTimer->stop();
//            }
            tryUpdateInfo(walletAddr);

    }
    else
    {
        qWarning() << "[Queue] [DapTransactionQueueController] For some reason, no transactions were detected on this network";
    }
}

void DapTransactionQueueController::createTransactionRespond(const QVariant &rcvData)
{
    QJsonDocument replyDoc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj.contains("error"))
    {
        if(replyObj.value("error").isString())
        {
            DEBUG << " [createTransactionRespond] " << replyObj.value("error").toString();
        }
        else
        {
            DEBUG << " [createTransactionRespond] " << replyObj.value("error").toObject();
        }
    }

    QJsonObject object = replyObj["result"].toObject();
    QString walletAddress = object.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    if(walletAddress.isEmpty())
    {
        WARNING << "!!! walletAddress not found, params: " << object;
        return;
    }
    QString queueHash = object.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    QString hash = object.value(Dap::KeysParam::TX_HASH).toString();

    if(hash.isEmpty())
    {
        if(m_queue.contains(walletAddress))
        {
            clearCurrentTransaction(walletAddress);
        }
    }
    else
    {
        addTransactionHash(walletAddress, hash);
    }
}

void DapTransactionQueueController::tryUpdateInfo(const QString &addr)
{
    emit queueUpdated(addr);
}

QJsonArray DapTransactionQueueController::getHistoryInfo(const QString &addr)
{
    QJsonArray result;

    for(const DataTransaction& item: m_queue.value(addr))
    {
        if(!item.hash.isEmpty())
        {
            continue;
        }

        auto& paramCommand = item.paramCommand;
        QString walletName = paramCommand.value(Dap::KeysParam::WALLET_NAME).toString();
        QString address = paramCommand.value(Dap::KeysParam::ADDR).toString();
        QString token = paramCommand.value(Dap::KeysParam::TOKEN_NAME).toString();
        QString network = paramCommand.value(Dap::KeysParam::NETWORK_NAME).toString();
        QString valueTransaction = paramCommand.value(Dap::KeysParam::AMOUNT).toString();
        if(DapExpConvert::isExp(valueTransaction))
        {
            valueTransaction = DapExpConvert::expToFixed(valueTransaction);
        }
        QString value;
        if(valueTransaction.contains('.'))
        {
            value = valueTransaction;
        }
        else
        {
            uint256_t value256 = dap_uint256_scan_uninteger(valueTransaction.toStdString().data());
            value = QString(dap_chain_balance_to_coins(value256));
        }
        uint256_t value_fee = dap_uint256_scan_uninteger(paramCommand.value(Dap::KeysParam::FEE).toString().toStdString().data());
        QString valueFee = QString(dap_chain_balance_to_coins(value_fee));
        QString direction = "to";
        const QVariantMap& itemParams = item.paramCommand;

        QJsonObject itemObject;
        itemObject.insert("network", network);
        itemObject.insert("wallet_name", walletName);
        itemObject.insert("address", address);
        itemObject.insert("token", token);
        itemObject.insert("value", value);
        itemObject.insert("fee", valueFee);
        itemObject.insert("date_to_secs", QString::number(item.time));
        itemObject.insert("direction", direction);
        itemObject.insert("tx_status", "PROCESSING");
        QDateTime dateTime;
        dateTime.setSecsSinceEpoch(item.time);
        itemObject.insert("date", dateTime.toString("yyyy-MM-dd"));
        itemObject.insert("tx_hash", "UNKNOWN");
        itemObject.insert("status", "Queued");
        itemObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, item.queueHash);
        itemObject.insert(Dap::JsonKeys::WALLET_ADDRESS, addr);
        if(itemParams.contains(Dap::KeysParam::FEE_NET))
        {
            itemObject.insert(Dap::KeysParam::FEE_NET, Dap::Coin(itemParams.value(Dap::KeysParam::FEE_NET).toString()).toCoinsString());
        }
        if(itemParams.contains(Dap::KeysParam::TOKEN_NATIVE))
        {
            itemObject.insert("fee_token", itemParams.value(Dap::KeysParam::TOKEN_NATIVE).toString());
        }
        
        DapTransactionQueueProcessor::process(itemObject, item.paramCommand, item.nameCommand);
        
        result.append(std::move(itemObject));
    }

    return result;
}

void DapTransactionQueueController::transactionDataReceived(const QVariant& requestData)
{
    QJsonDocument replyDoc = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject result = replyObj["result"].toObject();

    if(!(result.contains("datum_hash") || result.contains("hash")) ||!result.contains("net"))
    {
        qWarning() << "[Queue] [DapTransactionQueueController]Incorrect data.";
        return;
    }
    QString networkName = result["net"].toString();
    QString hash = result.contains("datum_hash") ? result.value("datum_hash").toString() : result.value("hash").toString();
    QString source;
    if(result.contains("source"))
    {
        source = result["source"].toString();
    }

    bool inMempool = source == "mempool";
    if(!inMempool)
    {
        qInfo() << QString("[Queue] The transaction with hash %1 from the %2 network is no longer in the mempool").arg(hash).arg(networkName);
    }
    else
    {
        qInfo() << QString("[Queue] Transaction with hash %1 from network %2 is still in mempool").arg(hash).arg(networkName);
    }  
    
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    for(const auto& key: m_queue.keys())
    {
        const auto& transList = m_queue[key];
        if(transList.isEmpty())
        {
            WARNING << QString("The %1 wallet data block has not been deleted before.").arg(key);
            m_queue.remove(key);
            continue;
        }
        const auto& transaction = transList.first();
        if(hash != transaction.hash)
        {
            continue;
        }
        if(!inMempool || currentTime - transaction.time <= TIMEOUT_TRANSACTION)
        {
            if(isCurrentTransaction(key, hash))
            {
                clearCurrentTransaction(key);
            }
        }
    }
}

void DapTransactionQueueController::walletInfoReceived(const QVariant& requestData)
{
    QJsonDocument document = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject object = document.object();
    if(!object.contains("result"))
    {
        WARNING << "Error there is no --result-- block in the data. " << object;
        return;
    }

    QJsonObject resultObject = object["result"].toObject();

    if(m_queue.isEmpty())
    {
        DEBUG << "For some unknown reason, the queue is empty.";
        return;
    }

    if(!resultObject.contains(Dap::JsonKeys::WALLET_ADDRESS))
    {
        WARNING << "Error there is no -- walletName -- block in the data.";
        return;
    }

    if(!resultObject.contains(Dap::JsonKeys::NETWORK))
    {
        WARNING << "Error there is no -- networks -- block in the data.";
        return;
    }

    QJsonObject networks = resultObject.value(Dap::JsonKeys::NETWORK).toObject();
    if(!networks.contains(Dap::JsonKeys::TOKENS))
    {
        WARNING << "Error there is no -- tokens -- block in the data.";
        return;
    }

    QJsonArray tokensArray = networks.value(Dap::JsonKeys::TOKENS).toArray();

    QString walletAddr = resultObject.value(Dap::JsonKeys::WALLET_ADDRESS).toString();
    if(!m_queue.contains(walletAddr))
    {
        return;
    }

    auto& firstItem = m_queue[walletAddr].first();
    firstItem.isRequest = false;
    QString coins = "";

    QString tokenNameTransaction = firstItem.paramCommand.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString valueTransaction = firstItem.paramCommand.value(Dap::KeysParam::AMOUNT).toString();
    if(DapExpConvert::isExp(valueTransaction))
    {
        valueTransaction = DapExpConvert::expToFixed(valueTransaction);
    }
    if(DapExpConvert::isDatoshi(valueTransaction))
    {
        valueTransaction = DapExpConvert::datoshiToCoins(valueTransaction);
    }

    bool isTestExpenses = firstItem.paramCommand.value(Dap::KeysParam::TEST_EXPENSES).toBool();
    QString valFee = firstItem.paramCommand.value(Dap::KeysParam::FEE).toString();
    if(DapExpConvert::isExp(valFee))
    {
        valFee = DapExpConvert::expToFixed(valFee);
    }
    if(DapExpConvert::isDatoshi(valFee))
    {
        valFee = DapExpConvert::datoshiToCoins(valFee);
    }

    //   tiker    coin
    QMap<QString, QPair<QString, Dap::Coin>> tokenConteiner;

    for(const auto& itemValue: tokensArray)
    {
        QJsonObject item = itemValue.toObject();
        if(!item.contains("tokenName"))
        {
            qWarning() << "[Queue] [DapTransactionQueueController] the token name was not found in the input block." << item;
            continue;
        }
        if(!item.contains("balance"))
        {
            qWarning() << "[Queue] [DapTransactionQueueController] the coins block was not found. " << item;
            return;
        }
        QString coin = item["balance"].toString();
        tokenConteiner.insert(item["tokenName"].toString(), {coin, Dap::Coin(coin)});
    }

    Dap::Coin test = QString("0.0");

    auto checkBalance = [&tokenConteiner](const QString& tiker, const QString& valueCoin) ->bool
    {
        if(tokenConteiner.contains(tiker))
        {
            auto& coin = tokenConteiner[tiker].second;
            Dap::Coin value = valueCoin;
            if(coin > value)
            {
                coin = coin - value;
                return true;
            }
            else
            {
                qDebug() << "[Queue] [DapTransactionQueueController] wallet: " << tokenConteiner[tiker].first
                         << " Transaction value: " << valueCoin;
                qInfo() << "[Queue] [DapTransactionQueueController] Insufficient funds in the account.";
            }
        }
        else
        {
            qInfo() << "[Queue] [DapTransactionQueueController] Token 1 was not found in the wallet, the transaction will be deleted.";
        }
        return false;
    };

    if(isTestExpenses)
    {
        qDebug() << "[Queue] [DapTransactionQueueController] Check main value transaction.";
        if(!checkBalance(tokenNameTransaction, valueTransaction))
        {
            clearCurrentTransaction(walletAddr);
            return;
        }
    }
    QString netTicker, netCoin, valTicker, valCoin;

    netTicker = firstItem.paramCommand.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    netCoin = firstItem.paramCommand.value(Dap::KeysParam::FEE_NET).toString();//feeInfo.netCoins;
    if(!netTicker.isEmpty() && !netCoin.isEmpty())
    {

        qDebug() << "[Queue] [DapTransactionQueueController] Check net fee.";
        if(!checkBalance(netTicker, netCoin))
        {
            clearCurrentTransaction(walletAddr);
            return;
        }
    }

    valTicker = firstItem.paramCommand.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    valCoin = firstItem.paramCommand.value(Dap::KeysParam::FEE).toString();

    if(!valTicker.isEmpty() && !valFee.isEmpty())
    {
        qDebug() << "[Queue] [DapTransactionQueueController] Check val fee.";
        if(!checkBalance(valTicker, valFee))
        {
            clearCurrentTransaction(walletAddr);
            return;
        }
    }

    qInfo() << QString("[Queue] [DapTransactionQueueController] %1 %2 will be charged.").arg(valueTransaction).arg(tokenNameTransaction);
    qInfo() << QString("[Queue] [DapTransactionQueueController] The validator's commission is recommended %1 %2 and is specified in the parameters %3 %2.")
                   .arg(valCoin).arg(valTicker).arg(valFee);
    qInfo() << QString("[Queue] [DapTransactionQueueController] The network commission is %1 %2.").arg(netCoin).arg(netTicker);

    qInfo() << "[Queue] [DapTransactionQueueController] There are enough funds in the account to create a transaction allowed.";

    DapTaskRunner::run(firstItem.nameCommand, firstItem.paramCommand, this, &DapTransactionQueueController::createTransactionRespond);
}

void DapTransactionQueueController::updateInfoTransaction(const QString &walletAddr, const QString &hash, const QString &ladgerTs)
{
    if(m_queue.contains(walletAddr))
    {
        QString firstHash = m_queue.value(walletAddr).first().hash;
        if(firstHash == hash)
        {
            if(ladgerTs.isEmpty() || ladgerTs == "DAP_LEDGER_TX_ALREADY_CACHED")
            {
                qInfo() << QString("[Queue] [DapTransactionQueueController] There is a request to delete a transaction from the queue from the history side.");

                if(isCurrentTransaction(walletAddr, hash))
                {
                    clearCurrentTransaction(walletAddr);
                }
            }
        }
    }
}

bool DapTransactionQueueController::isCurrentTransaction(const QString& walletAddr, const QString &hash) const
{
    if(m_queue.value(walletAddr).first().hash == hash && !m_queue.value(walletAddr).first().hash.isEmpty())
    {
        return true;
    }
    return false;
}

QVector<Command::QueueInfoConteiner> DapTransactionQueueController::getTransactionsInfo(const QString &addr)
{
    QVector<Command::QueueInfoConteiner> result;

    for(auto& item: m_queue.value(addr))
    {
        if(!item.hash.isEmpty())
        {
            continue;
        }

        Command::QueueInfoConteiner value;
        QVariantMap params = item.paramCommand;

        QString valueTransaction = params.value(Dap::KeysParam::AMOUNT).toString();
        if(DapExpConvert::isExp(valueTransaction))
        {
            valueTransaction = DapExpConvert::expToFixed(valueTransaction);
        }
        value.value = valueTransaction;
        value.ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
        value.fee = params.value(Dap::KeysParam::FEE).toString();
        value.netFee = params.value(Dap::KeysParam::FEE_NET_DATOSHI).toString();
        value.nativeTiker = params.value(Dap::KeysParam::TOKEN_NATIVE).toString();
        value.walletAddr = addr;

        result.append(std::move(value));
    }

    return result;
    // emit updateInfoForWallets(QVariant::fromValue(result));
}

void DapTransactionQueueController::setPathToSaves(const QString &path)
{
    m_pathToSave = path;
    loadFromFile();
}

void DapTransactionQueueController::addCommandWithoutInfoWallet(const QString& commandName)
{
    m_notChangeWalletInfoList.append(commandName);
}

QJsonObject DapTransactionQueueController::tryRemoveTransactions(const QVariant &transactions)
{
    QVariantMap paramsMap = transactions.toMap();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();

    auto getError = [](const QString& message) ->QJsonObject
    {
        QJsonObject errorObject;
        DEBUG << message;
        errorObject.insert(Dap::JsonKeys::ERROR_KEY, message);
        errorObject.insert(Dap::JsonKeys::RESULT_KEY,"Nothing has been deleted.");
        return errorObject;
    };

    if(walletAddr.isEmpty()) return getError("Wallet address not specified");

    if(!m_queue.contains(walletAddr)) return getError("The specified wallet was not found in the queue.");

    QString addParam = paramsMap.value(Dap::KeysParam::ADD_PARAM).toString();
    bool isHard = addParam == "hard";

    QString typeRemove = paramsMap.value(Dap::KeysParam::TYPE).toString();
    QJsonObject resultObject;
    auto& walletQueue = m_queue[walletAddr];
    if(typeRemove != "all")
    {
        if(queueHash.isEmpty()) return getError("Hash not specified");
        int size = walletQueue.size();
        for(int i = 0; i < size; i++)
        {
            if(walletQueue[i].queueHash != queueHash)
            {
                if(i == size - 1)
                {
                    return getError("The transaction with id " + queueHash + " was not found.");
                }
                continue;
            }

            if(i == 0 && !isHard)
            {
                return getError("The transaction has entered the mpo, you delete the information about it and the queue will go further, but there will probably be problems with subsequent transactions.");
            }
            INFO << QString("Transactions with queue hash %1 have been deleted.").arg(queueHash);
            walletQueue.remove(i);
            resultObject.insert("message", "All references to the transaction have been deleted.");
            if(walletQueue.isEmpty())
            {
                m_queue.remove(walletAddr);
            }
            saveToFile();
            tryUpdateInfo(walletAddr);
            if(i == 0 && !walletQueue.isEmpty())
            {
                createTransaction(walletAddr);
            }
            break;
        }
    }
    else
    {
        if(isHard)
        {
            walletQueue.clear();
            m_queue.remove(walletAddr);
            QString message = "The queue has been completely cleared, all transactions that remained in the mempool are now untraceable.";
            DEBUG << message;
            resultObject.insert("message", message);
        }
        else
        {
            int size = walletQueue.size();
            if(size > 1)
            {
                walletQueue.remove(1, size - 1);
            }
            QString message = "All queues are cleared except for the first transactions that track transactions in the mempool.";
            DEBUG << message;
            resultObject.insert("message", message);
        }
        saveToFile();
        tryUpdateInfo(walletAddr);
    }

    resultObject.insert(Dap::JsonKeys::RESULT_KEY,"The transaction has been deleted.");

    return resultObject;
}
