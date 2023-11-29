#include "DapTransactionQueueController.h"
#include <QVariant>
#include <QFile>
#include <QDateTime>
#include <QJsonObject>
#include <QStringList>
#include <dap_chain_common.h>

DapTransactionQueueController* DapTransactionQueueController::s_instance = nullptr;

DapTransactionQueueController::DapTransactionQueueController(QObject *parent)
    : QObject(parent)
    , m_requestTimer(new QTimer())
{
    loadFromFaile();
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
    qDebug() << "[DapTransactionQueueController] onInit";
    if(!m_queue.isEmpty())
    {
        tryStartTransactions();
        m_requestTimer->start(TIMEOUT_REQUEST);
    }

    connect(m_requestTimer, &QTimer::timeout, this, &DapTransactionQueueController::updateInfoHash);
}

void DapTransactionQueueController::tryStartTransactions()
{
    for(auto& itemContainer: m_queue)
    {
        DataTransaction& item = itemContainer.first();
        if(item.hash.isEmpty())
        {
            createTransaction(item.paramCommand[0]);
        }
    }
}

void DapTransactionQueueController::updateInfoHash()
{
    for(auto& itemContainer: m_queue)
    {
        DataTransaction& item = itemContainer.first();
        if(!item.hash.isEmpty())
        {
            emit toGetTransactionData(QStringList()<< item.paramCommand[0] << item.hash);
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
    for (auto it = m_queue.constBegin(); it != m_queue.constEnd(); ++it)
    {
        QJsonObject itemObject;
        QJsonArray tmpArray;
        for(const DataTransaction& item: it.value())
        {
            QJsonObject tmpObj;
            tmpObj.insert("hash", item.hash);
            tmpObj.insert("nameCommand", item.nameCommand);
            tmpObj.insert("time", item.time);
            QJsonArray paramList;
            for(const QString& param: item.paramCommand)
            {
                paramList.append(param);
            }
            tmpObj.insert("paramCommand", std::move(paramList));
            tmpArray.append(std::move(tmpObj));
        }
        itemObject.insert("key", it.key());
        itemObject.insert("value", tmpArray);
        tmpMainArray.append(itemObject);
    }

    return QJsonDocument(std::move(tmpMainArray));
}

void DapTransactionQueueController::queueFromJason(const QJsonDocument &document)
{
    if(document.isEmpty())
    {
        return;
    }
    m_queue.clear();
    QJsonArray mainArray = document.array();
    for(const QJsonValue& itemValue: qAsConst(mainArray))
    {
        QJsonObject itemObject = itemValue.toObject();
        if(!itemObject.contains("key") || !itemObject.contains("value"))
        {
            qWarning() << "[DapTransactionQueueController] Has problem in  file struct";
            return;
        }
        QVector<DataTransaction> tmpValue;
        QJsonArray conteinerTransaction = itemObject["value"].toArray();
        for(const QJsonValue& transactionValue: conteinerTransaction)
        {
            QJsonObject transactionObject = transactionValue.toObject();
            if(!transactionObject.contains("hash") || !transactionObject.contains("nameCommand")
                || !transactionObject.contains("time") || !transactionObject.contains("paramCommand"))
            {
                qWarning() << "[DapTransactionQueueController] Has a problrm in struct file";
                return;
            }
            DataTransaction tmpTransaction;
            tmpTransaction.hash = transactionObject["hash"].toString();
            tmpTransaction.nameCommand = transactionObject["nameCommand"].toString();
            tmpTransaction.time = transactionObject["time"].toInt();
            for(const QJsonValue& paramValue: transactionObject["paramCommand"].toArray())
            {
                tmpTransaction.paramCommand.append(paramValue.toString());
            }
            tmpValue.append(std::move(tmpTransaction));
        }
        m_queue.insert(itemObject["key"].toString(), std::move(tmpValue));
    }
}

void DapTransactionQueueController::saveToFile()
{
    auto jsonDoc = getJsonQueue();

    QFile file(FILE_NAME);
    if (!file.open(QIODevice::WriteOnly))
    {
        qDebug() << "[DapTransactionQueueController] File is not created";
        return;
    }
    file.write(jsonDoc.toBinaryData());
    file.close();
}

void DapTransactionQueueController::loadFromFaile()
{
    QFile file(FILE_NAME);
    if (!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "File not opened";
        return ;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument jsonDocument = QJsonDocument::fromBinaryData(jsonData);
    if (jsonDocument.isNull())
    {
        qDebug() << "[DapTransactionQueueController] Error when reading a JSON document from a file";
        return ;
    }
    else if (!jsonDocument.isArray())
    {
        qDebug() << "[DapTransactionQueueController] A JSON document is not an array";
        return ;
    }
    queueFromJason(jsonDocument);
}

void DapTransactionQueueController::addTransactionHash(const QString& networkName, const QString& hash)
{
    m_mutex.lock();
    if(!m_queue.contains(networkName))
    {
        return;
    }
    m_queue[networkName][0].time = QDateTime::currentSecsSinceEpoch();
    m_queue[networkName][0].hash = hash;
    saveToFile();
    m_mutex.unlock();
}

bool DapTransactionQueueController::isReady(const QString& networkName)
{
    if(!m_queue.contains(networkName))
    {
        return true;
    }
    return m_queue[networkName].first().hash.isEmpty();
}

void DapTransactionQueueController::addNewTransaction(const QString& nameCommand, const QStringList& paramCommand, const QString& hash)
{
    m_mutex.lock();
    QString networkName = paramCommand[0];
    DataTransaction tmpData;
    tmpData.nameCommand = nameCommand;
    tmpData.paramCommand = paramCommand;
    tmpData.time = QDateTime::currentSecsSinceEpoch();
    tmpData.hash = hash;
    if(m_queue.contains(networkName))
    {
        m_queue[networkName].append(std::move(tmpData));
    }
    else
    {
        QVector<DataTransaction> tmpVector = {std::move(tmpData)};
        m_queue.insert(networkName, std::move(tmpVector));
    }
    if(!m_requestTimer->isActive())
    {
        m_requestTimer->start(TIMEOUT_REQUEST);
    }
    saveToFile();
    m_mutex.unlock();
}

void DapTransactionQueueController::createTransaction(const QString& networkName)
{
    if(m_queue.isEmpty())
    {
        return;
    }
    if(m_queue.contains(networkName))
    {
        DataTransaction& tmpData = m_queue[networkName].first();
        if(tmpData.hash.isEmpty() && !tmpData.isRequest)
        {
            tmpData.isRequest = true;
            emit toGetWalletInfo(QStringList() << tmpData.paramCommand[1] << tmpData.paramCommand[0]);
        }
    }
}

void DapTransactionQueueController::clearCurrentTransaction(const QString &networkName)
{
    qInfo() << QString("[DapTransactionQueueController] Transaction number %1 the waiting time has passed or ended").arg(networkName);
    if(m_queue.contains(networkName))
    {
        m_queue[networkName].removeFirst();
        if(m_queue[networkName].isEmpty())
        {
            m_queue.remove(networkName);
            saveToFile();
        }
        else
        {
            createTransaction(networkName);
        }
        if(m_queue.isEmpty())
        {
            m_requestTimer->stop();
        }
    }
    else
    {
        qWarning() << "[DapTransactionQueueController] For some reason, no transactions were detected on this network";
    }
}

QJsonArray DapTransactionQueueController::getQueueTransactions(const QString &currentWalletName) const
{
    if(m_queue.isEmpty())
    {
        return {};
    }
    QJsonArray result;
    for(const QVector<DataTransaction>& itemConteiner: m_queue)
    {
        for(const DataTransaction& item: itemConteiner)
        {
            if(!item.hash.isEmpty())
            {
                continue;
            }

            if(item.paramCommand[1] != currentWalletName)
            {
                continue;
            }
            QString networkName = item.paramCommand[0];
            auto infoCommision = getCommisionInfo(networkName);
            ///this rule is made for DapCreateTransactionCommand
            QJsonObject itemObject;
            itemObject.insert("fee_net", infoCommision.value.isEmpty() ? "0.0" : infoCommision.value);
            itemObject.insert("network", networkName);
            itemObject.insert("wallet_name", item.paramCommand[1]);
            itemObject.insert("address", item.paramCommand[2]);
            itemObject.insert("token", item.paramCommand[3]);
            uint256_t value = dap_cvt_str_to_uint256(item.paramCommand[4].toStdString().data());
            itemObject.insert("value", QString(dap_chain_balance_to_coins(value)));
            uint256_t value_fee = dap_cvt_str_to_uint256(item.paramCommand[5].toStdString().data());
            itemObject.insert("fee", QString(dap_chain_balance_to_coins(value_fee)));
            itemObject.insert("fee_token", item.paramCommand[3]);
            itemObject.insert("date_to_secs", QString::number(item.time));
            itemObject.insert("direction", "to");
            itemObject.insert("tx_status", "PROCESSING");
            QDateTime dateTime;
            dateTime.setSecsSinceEpoch(item.time);
            itemObject.insert("date", dateTime.toString("yyyy-MM-dd"));
            itemObject.insert("tx_hash", "UNKNOWN");
            itemObject.insert("status", "Queued");
            result.append(std::move(itemObject));
        }
    }
    return result;
}

void DapTransactionQueueController::transactionDataReceived(const QVariant& requestData)
{
    QJsonObject object = requestData.toJsonObject();
    if(!object.contains("in_mempool") || !object.contains("networkName"))
    {
        qWarning() << "[DapTransactionQueueController]Incorrect data.";
        return;
    }

    QString networkName = object["networkName"].toString();
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    if(m_queue.contains(networkName))
    {
        auto& item = m_queue[networkName].first();

        if(!object["in_mempool"].toBool() || currentTime - item.time <= TIMEOUT_TRANSACTION)
        {
            clearCurrentTransaction(networkName);
        }
    }
}

void DapTransactionQueueController::walletInfoReceived(const QVariant& requestData)
{
    QJsonDocument document = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject object = document.object();

    if(m_queue.isEmpty())
    {
        qDebug() << "[DapTransactionQueueController] For some unknown reason, the queue is empty.";
        return;
    }

    if(!object.contains("name") || !object.contains("tokens") || !object.contains("networkName"))
    {
        qWarning() << "[DapTransactionQueueController] Input data error.";
        return;
    }
    QString networkName = object["networkName"].toString();
    if(!m_queue.contains(networkName))
    {
        qDebug() << "[DapTransactionQueueController] There is no queue for the network: " << networkName;
        return;
    }
    auto& firstItem = m_queue[networkName].first();
    firstItem.isRequest = false;
    QString datoshi = "";

    QJsonArray tokensArray = object["tokens"].toArray();
    for(const auto& itemValue: tokensArray)
    {
        QJsonObject item = itemValue.toObject();
        if(!item.contains("name"))
        {
            qWarning() << "Input data error.";
            clearCurrentTransaction(networkName);
            return;
        }

        if(item["name"].toString() != firstItem.paramCommand[3])
        {
            continue;
        }

        if(!item.contains("datoshi"))
        {
            qWarning() << "[DapTransactionQueueController] Input data error.";
            clearCurrentTransaction(networkName);
            return;
        }
        datoshi = item["datoshi"].toString();
        break;
    }

    if(datoshi.isEmpty())
    {
        qWarning() << "[DapTransactionQueueController] Input data error.";
        clearCurrentTransaction(networkName);
        return;
    }
    uint256_t res;
    uint256_t value = dap_cvt_str_to_uint256(firstItem.paramCommand[4].toStdString().data());
    uint256_t valueInWallet = dap_cvt_str_to_uint256(datoshi.toStdString().data());
    int flag = SUBTRACT_256_256(valueInWallet, value, &res);
    if(flag > 0)
    {
        qInfo() << "[DapTransactionQueueController] Insufficient funds in the account";
        clearCurrentTransaction(networkName);
    }
    else
    {
        qInfo() << "[DapTransactionQueueController] There are enough funds in the account to create a transaction allowed.";
        emit toCreateTransaction(firstItem.nameCommand, firstItem.paramCommand);
    }
}

bool DapTransactionQueueController::getAvailableBalance(const QString& walletName, const QString& datoshi, const QString& networkName, const QString& ticker,
                                                        QString& availableDatoshi, QString& availableCoins)
{
    if(!m_queue.contains(networkName))
    {
        return false;
    }
    auto& conteiner = m_queue[networkName];
    uint256_t res = dap_cvt_str_to_uint256(datoshi.toStdString().data());
    bool isHasDatoshi = false;
    for(auto& item: conteiner)
    {
        auto& params = item.paramCommand;
        if(params[1] != walletName)
        {
            continue;
        }
        if(params[3] != ticker)
        {
            continue;
        }
        if(!item.hash.isEmpty())
        {
            continue;
        }
        auto infoCommision = getCommisionInfo(networkName);
        uint256_t value = dap_cvt_str_to_uint256(params[4].toStdString().data());
        uint256_t fee = dap_cvt_str_to_uint256(params[5].toStdString().data());
        SUBTRACT_256_256(res, value, &res);
        SUBTRACT_256_256(res, fee, &res);
        if(!infoCommision.datoshi.isEmpty())
        {
            uint256_t fee_net = dap_cvt_str_to_uint256(infoCommision.datoshi.toStdString().data());
            SUBTRACT_256_256(res, fee_net, &res);
        }
        availableDatoshi = dap_chain_balance_print(res);
        availableCoins = dap_chain_balance_to_coins(res);
        isHasDatoshi = true;
    }
    return isHasDatoshi;
}

Command::NetCommissionInfo DapTransactionQueueController::getCommisionInfo(const QString &net) const
{
    if(m_commisionInfoCallback)
    {
        return m_commisionInfoCallback(net);
    }
    return Command::NetCommissionInfo();
}
