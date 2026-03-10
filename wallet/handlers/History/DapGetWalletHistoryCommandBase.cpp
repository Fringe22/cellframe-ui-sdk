#include "DapGetWalletHistoryCommandBase.h"
#include "DapCoin.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Mempool/DapMempoolListRequest.h"
#include "RequestValidator/DapTxHistoryRequest.h"
#include <QElapsedTimer>

DapGetWalletHistoryCommandBase::DapGetWalletHistoryCommandBase(const std::string& name)
    : DapAbstractCommand(name)
{}

QString DapGetWalletHistoryCommandBase::getHistory(const QString& net, const QString& walletName, QString& walletAddr,
                                                      const DapGetWalletHistoryCommandBase::NetCommissionInfo& netInfo,
                                                      QSet<QString>& hashSet,
                                                   QJsonArray& txHistory, const QVariantMap& params)
{
    ///TODO: history request time test
    QElapsedTimer timer;
    timer.start();

    auto resultJson_ = DapTxHistoryRequest(operationContext()).requestToNode(Dap::toParamMap(params));

    auto historyJson = DapRequestBase::getJsonResult(resultJson_.get(), "DapGetWalletHistoryCommandBase get history");

    if(!historyJson.error.empty())
        return QString::fromStdString(historyJson.error);

    // 0 - tx data
    // 1 - statistics tx data
    QJsonDocument historyDoc = Dap::toQJsonDocument(historyJson.result);
    QJsonArray dataRes = historyDoc.array();

    // 0     - address
    // 1     - limit
    // 2...N - tx
    QJsonArray transactions = dataRes.first().toArray();

    ///TODO: history request time test
    qint64 elapsedTime = timer.elapsed();
    qDebug() << QString("[getHistory] The history request for the  %1 network took %2 milliseconds").arg(net).arg(elapsedTime);

    if(transactions.count() > 2)
    {
        for (const auto &tx : std::as_const(transactions))
        {
            QJsonObject txObj = tx.toObject();

            if(txObj.contains("address"))
            {
                // walletAddr = txObj["address"].toString();
            }
            else if(txObj.contains("limit"))
                continue;
            else if(txObj.contains("status") && txObj["status"].toString() == "empty")
                continue;
            else
            {
                if(hashSet.contains(txObj["hash"].toString()))
                {
                    continue;
                }
                else
                {
                    hashSet.insert(txObj["hash"].toString());
                }

                QJsonObject txHeader;               
                QMap<typeHistoryData, HistoryData> dataTransaction;

                auto getStatus = [](const QString& tx_status) -> QString
                {
                    return tx_status == "send" ? "Sent" : "Received";
                };

                auto setData = [&txHeader, &dataTransaction, &txHistory, getStatus, this](){

                    // Using these keys, we set options for filling in the history
                    bool isStateLock = dataTransaction.contains(typeHistoryData::STATE_LOCK);
                    bool isValidator = dataTransaction.contains(typeHistoryData::VALIDATOR);
                    bool isNet = dataTransaction.contains(typeHistoryData::NET);
                    bool isEmission = dataTransaction.contains(typeHistoryData::EMISSION);
                    bool isNullAddr = dataTransaction.contains(typeHistoryData::NULL_ADDR);
                    bool isBase = dataTransaction.contains(typeHistoryData::BASE);
                    bool isServicePay = dataTransaction.contains(typeHistoryData::SOME_SERVICE_PAY);
                    bool isReward = dataTransaction.contains(typeHistoryData::REWARD);
                    bool isRewardFee = dataTransaction.contains(typeHistoryData::FEE_REWARD);
                    bool isXChange = dataTransaction.contains(typeHistoryData::XCHANGE);
                    bool isVote = dataTransaction.contains(typeHistoryData::VOTE);
                    bool isShared = dataTransaction.contains(typeHistoryData::SHARED);

                    QString service = txHeader.value(SERVICE_KEY).toString();
                    QString action = txHeader.value(ACTION_KEY).toString();

                    if(isReward)
                    {
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::REWARD].value);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::REWARD].token);
                        txHeader.insert(ADDRESS_KEY, "Reward");
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::REWARD].status));
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::REWARD].direction);
                    }

                    if(isRewardFee)
                    {
                        txHeader.insert(FEE_KEY, dataTransaction[typeHistoryData::FEE_REWARD].value);
                        txHeader.insert(FEE_TOKEN_KEY, dataTransaction[typeHistoryData::REWARD].token);
                    }

                    if(isStateLock)
                    {
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::STATE_LOCK].value);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::STATE_LOCK].token);
                        txHeader.insert(ADDRESS_KEY, "Stake lock");
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::STATE_LOCK].status));
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::STATE_LOCK].direction);
                    }

                    if(isNet)
                    {
                        txHeader.insert(FEE_NET_KEY, dataTransaction[typeHistoryData::NET].value);
                    }

                    if(isValidator)
                    {
                        txHeader.insert(FEE_TOKEN_KEY, dataTransaction[typeHistoryData::VALIDATOR].token);
                        txHeader.insert(FEE_KEY, dataTransaction[typeHistoryData::VALIDATOR].value);
                    }

                    if(isVote)
                    {
                        txHeader.insert(STATUS_KEY, "Vote");
                    }

                    if(isValidator && !isStateLock && !isEmission && !isNullAddr && !isBase && !isServicePay && !isReward && !isVote)
                    {
                        txHeader.insert(STATUS_KEY, "Unknown");
                    }
                    else if(isEmission && isStateLock)
                    {
                        txHeader.insert(M_VALUE_KEY, dataTransaction[typeHistoryData::EMISSION].value);
                        txHeader.insert(M_DIRECTION_KEY, dataTransaction[typeHistoryData::EMISSION].direction);
                        txHeader.insert(M_TOKEN, dataTransaction[typeHistoryData::EMISSION].token);
                    }
                    else if (!isBase && isEmission)
                    {
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::EMISSION].value);
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::EMISSION].direction);
                        txHeader.insert(ADDRESS_KEY, "emission");
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::EMISSION].token);
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::EMISSION].status));
                    }

                    if(isServicePay)
                    {
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::SOME_SERVICE_PAY].value);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::SOME_SERVICE_PAY].token);
                        txHeader.insert(ADDRESS_KEY, TYPES_SERVICE_TRANSACTION[dataTransaction[typeHistoryData::SOME_SERVICE_PAY].address]);
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::SOME_SERVICE_PAY].status));
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::SOME_SERVICE_PAY].direction);
                    }

                    if(!isBase && !isEmission && !isStateLock && isNullAddr)
                    {
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::NULL_ADDR].value);
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::NULL_ADDR].direction);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::NULL_ADDR].token);
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::NULL_ADDR].status));
                        txHeader.insert(ADDRESS_KEY, "null");
                    }
                    if(!isBase && !isEmission && isStateLock && isNullAddr)
                    {
                        txHeader.insert(M_VALUE_KEY, dataTransaction[typeHistoryData::NULL_ADDR].value);
                        txHeader.insert(M_DIRECTION_KEY, dataTransaction[typeHistoryData::NULL_ADDR].direction);
                        txHeader.insert(M_TOKEN, dataTransaction[typeHistoryData::NULL_ADDR].token);
                        txHeader.insert(ADDRESS_KEY, "null");
                    }

                    if(isBase)
                    {
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::BASE].status));
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::BASE].value);
                        txHeader.insert(ADDRESS_KEY, dataTransaction[typeHistoryData::BASE].address);
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::BASE].direction);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::BASE].token);
                    }

                    if(!isBase && isXChange)
                    {
                        txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::XCHANGE].status));
                        txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::XCHANGE].value);
                        txHeader.insert(ADDRESS_KEY, "SRV_XCHANGE");
                        txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::XCHANGE].direction);
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::XCHANGE].token);
                    }

                    if(isBase && isXChange)
                    {
                        txHeader.insert(XCHANGE_VALUE_KEY, dataTransaction[typeHistoryData::XCHANGE].value);
                        txHeader.insert(XCHANGE_TOKEN_KEY, dataTransaction[typeHistoryData::XCHANGE].token);
                        txHeader.insert(XCHANGE_DIRECTION_KEY, dataTransaction[typeHistoryData::XCHANGE].direction);
                        txHeader.insert(STATUS_KEY, "Exchange");
                    }

                    if(isShared)
                    {
                        if(dataTransaction[typeHistoryData::SHARED].address == TX_OUT_COND_SUBTYPE_WALLET_SHARED_KEY
                                && action == "take")
                        {
                            txHeader.insert(DIRECTION_KEY, "to");
                            txHeader.insert(VALUE_KEY, "0.0");
                            txHeader.insert(STATUS_KEY, getStatus("send"));
                        }
                        else
                        {
                            txHeader.insert(DIRECTION_KEY, dataTransaction[typeHistoryData::SHARED].direction);
                            txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::SHARED].value);
                            txHeader.insert(STATUS_KEY, getStatus(dataTransaction[typeHistoryData::SHARED].status));
                        }
                        txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::SHARED].token);

                        txHeader.insert(ADDRESS_KEY, "account");
                    }

                    if(service == "xchange")
                    {
                        if(isValidator)
                        {
                            QString validatorTiker = dataTransaction[typeHistoryData::VALIDATOR].token;
                            QString currentTiker = txHeader.value(TOKEN_KEY).toString();

                            QString status = txHeader.value(STATUS_KEY).toString();
                            QString valueKey = VALUE_KEY;
                            if(status == "Exchange")
                            {
                                currentTiker = txHeader.value(XCHANGE_TOKEN_KEY).toString();
                                valueKey = XCHANGE_VALUE_KEY;
                            }
                            if(action == "open")
                            {

                            }
                            else if(validatorTiker == currentTiker && action == "close")
                            {
                                QString validatorCoin = dataTransaction[typeHistoryData::VALIDATOR].value;
                                QString valueCoin = txHeader.value(valueKey).toString();
                                Dap::Coin value(valueCoin.toStdString());
                                Dap::Coin validator(validatorCoin.toStdString());
                                value = value - validator;
                                if(isNet)
                                {
                                    QString netCoin = dataTransaction[typeHistoryData::NET].value;
                                    Dap::Coin netValue(netCoin.toStdString());
                                    value = value - netValue;
                                }
                                txHeader.insert(valueKey, QString::fromStdString(value.toCoinsString()));
                            }
                        }
                    }
                    else if(service == "poll" || service == "voting")
                    {
                        if(action == "voting" || action == "create" || action == "open")
                        {
                            txHeader.insert(STATUS_KEY, Dap::HistoryKeys::POLL_VOTING);
                        }
                        else if(action == "vote" || action == "use")
                        {
                            txHeader.insert(STATUS_KEY, Dap::HistoryKeys::POLL_VOTE);
                        }
                        else
                        {
                            qWarning() << "[getHistory] There is a new conclusion, probably the information is incomplete.";
                        }
                    }
                    else if(service == "dex")
                    {
                        bool isDex = dataTransaction.contains(typeHistoryData::DEX);
                        bool isDexSend = dataTransaction.contains(typeHistoryData::XCHANGE);
                        bool hasValidator = dataTransaction.contains(typeHistoryData::VALIDATOR);
                        bool hasNet = dataTransaction.contains(typeHistoryData::NET);
                        bool hasServiceFee = dataTransaction.contains(typeHistoryData::SERVICE_FEE);

                        // Set network fee (DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE)
                        if(hasValidator)
                        {
                            txHeader.insert(FEE_KEY, dataTransaction[typeHistoryData::VALIDATOR].value);
                            txHeader.insert(FEE_TOKEN_KEY, dataTransaction[typeHistoryData::VALIDATOR].token);
                        }

                        // Set network commission fee (goes to net commission address)
                        if(hasNet)
                        {
                            txHeader.insert(FEE_NET_KEY, dataTransaction[typeHistoryData::NET].value);
                        }

                        // Set DEX service fee (goes to DEX validator address)
                        if(hasServiceFee)
                        {
                            txHeader.insert(SERVICE_FEE_KEY, dataTransaction[typeHistoryData::SERVICE_FEE].value);
                            txHeader.insert(SERVICE_FEE_TOKEN_KEY, dataTransaction[typeHistoryData::SERVICE_FEE].token);
                        }

                        if(action == "open")
                        {
                            // DEX Open: show locked amount (send to DEX contract)
                            if(isDexSend)
                            {
                                txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::XCHANGE].value);
                                txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::XCHANGE].token);
                                txHeader.insert(DIRECTION_KEY, "to");
                            }
                            txHeader.insert(STATUS_KEY, "Order create");
                            txHeader.insert(ADDRESS_KEY, "DEX");
                        }
                        else if(action == "close")
                        {
                            // DEX Close: show returned amount (sum of all canceled orders)
                            if(isDex)
                            {
                                txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::DEX].value);
                                txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::DEX].token);
                                txHeader.insert(DIRECTION_KEY, "from");
                            }
                            else
                            {
                                // No return - just fee paid
                                txHeader.insert(VALUE_KEY, "0.0");
                                txHeader.insert(DIRECTION_KEY, "to");
                            }
                            txHeader.insert(STATUS_KEY, "Order cancel");
                            txHeader.insert(ADDRESS_KEY, "DEX");
                        }
                        else if(action == "use")
                        {
                            // DEX Use: Exchange - show both received and sent tokens (accumulated)
                            // DEX recv (what we GET) → value/token/direction
                            // DEX send (what we GIVE) → x_value/x_token/x_direction
                            if(isDex)
                            {
                                // What we receive from DEX (sum of all partial fills)
                                txHeader.insert(VALUE_KEY, dataTransaction[typeHistoryData::DEX].value);
                                txHeader.insert(TOKEN_KEY, dataTransaction[typeHistoryData::DEX].token);
                                txHeader.insert(DIRECTION_KEY, "from");
                            }
                            if(isDexSend)
                            {
                                // What we send to DEX (sum of all partial fills)
                                txHeader.insert(XCHANGE_VALUE_KEY, dataTransaction[typeHistoryData::XCHANGE].value);
                                txHeader.insert(XCHANGE_TOKEN_KEY, dataTransaction[typeHistoryData::XCHANGE].token);
                                txHeader.insert(XCHANGE_DIRECTION_KEY, "to");
                            }
                            txHeader.insert(STATUS_KEY, "Exchange");
                            txHeader.insert(ADDRESS_KEY, "DEX");
                        }
                    }

                    dataTransaction.clear();

                    if(txHeader.contains(TX_HASH_KEY) && !txHeader[TX_HASH_KEY].toString().isEmpty())
                    {
                        txHistory.append(txHeader);
                    }
                };

                enum MainTypeHistoryData
                {
                    HASH = 0,
                    ATOM_HASH,
                    TX_CREATED,
                    NULL_MAIN_DATA
                };

                enum TypeHistoryData
                {
                    TX_TYPE = 0,
                    COINS,
                    TOKEN,
                    ADDRESS,
                    NULL_DATA
                };

                auto getHistoryData = [&](const QJsonObject& itemTx) -> HistoryData
                {
                    HistoryData result;
                    QString direction = itemTx["tx_type"].toString();
                    result.status     = direction;
                    result.direction  = direction == "send" ? "to" : "from";

                    if(direction == "send")
                    {
                        result.value         = itemTx["send_coins"].toString();
                        result.value_datoshi = itemTx["send_datoshi"].toString();
                        result.token         = itemTx["token"].toString();
                        result.address       = itemTx["destination_address"].toString();
                    }
                    else
                    {
                        result.value         = itemTx["recv_coins"].toString();
                        result.value_datoshi = itemTx["recv_datoshi"].toString();
                        result.token         = itemTx["token"].toString();
                        result.address       = itemTx["source_address"].toString();
                    }

                    return result;
                };

                QDateTime date = QDateTime::fromString(txObj["tx_created"].toString(), Qt::RFC2822Date).toLocalTime();
                date.setTimeSpec(Qt::LocalTime);
                qint64 dateToSecs = date.toSecsSinceEpoch();

                QString service = txObj.value(SERVICE_KEY).toString();

                txHeader.insert(DATA_KEY,         date.toString("yyyy-MM-dd"));
                txHeader.insert(DATE_TO_SECS_KEY, QString::number(dateToSecs));
                txHeader.insert(TX_STATUS_KEY,    txObj["status"].toString());
                txHeader.insert(TX_HASH_KEY,      txObj["hash"].toString());
                txHeader.insert(ATOM_KEY,         txObj["atom_hash"].toString());
                txHeader.insert(NETWORK_KEY,      net);
                txHeader.insert(WALLET_NAME_KEY, walletName);
                txHeader.insert(VALUE_KEY, "0.0");
                txHeader.insert(TOKEN_KEY, netInfo.tokenName);
                txHeader.insert(FEE_TOKEN_KEY, netInfo.tokenName);
                txHeader.insert(FEE_KEY, "0.0");
                txHeader.insert(FEE_NET_KEY, "0.0");
                txHeader.insert(SERVICE_FEE_KEY, "0.0");
                txHeader.insert(SERVICE_FEE_TOKEN_KEY, netInfo.tokenName);
                txHeader.insert(M_VALUE_KEY, "0.0");
                txHeader.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);
                txHeader.insert(SERVICE_KEY, service);

                QString action = txObj["action"].toString();
                txHeader.insert(ACTION_KEY , action);

                QJsonArray txItemsArray = txObj["data"].toArray();
                for(const auto &arrVal: txItemsArray)
                {
                    QJsonObject singeItemTx = arrVal.toObject();
                    HistoryData data = getHistoryData(singeItemTx);
                    if(data.address == REWARD_HISTORY)
                    {
                        if(!dataTransaction.contains(typeHistoryData::REWARD))
                        {
                            dataTransaction.insert(typeHistoryData::REWARD, data);
                        }
                    }
                    else if(data.address == TYPE_COMMISSION)
                    {
                        if(!dataTransaction.contains(typeHistoryData::VALIDATOR))
                        {
                            dataTransaction.insert(typeHistoryData::VALIDATOR, data);
                        }
                        else
                        {
                            // Sum multiple validator fees
                            Dap::Coin existingFee(dataTransaction[typeHistoryData::VALIDATOR].value.toStdString());
                            Dap::Coin newFee(data.value.toStdString());
                            dataTransaction[typeHistoryData::VALIDATOR].value = QString::fromStdString((existingFee + newFee).toCoinsString());
                        }

                        if(action == "use")// vote //todo optimize
                        {
                            if(!dataTransaction.contains(typeHistoryData::VOTE))
                            {
                                dataTransaction.insert(typeHistoryData::VOTE, HistoryData({}));
                            }
                        }
                    }
                    else if(data.address == SRV_XCHANGE)
                    {
                        if(!dataTransaction.contains(typeHistoryData::XCHANGE))
                        {
                            dataTransaction.insert(typeHistoryData::XCHANGE, data);
                        }
                    }
                    else if(data.address == SRV_DEX 
                            || data.address == DEX_ORDER_CREATE 
                            || data.address == DEX_ORDER_CANCEL
                            || data.address.endsWith(DEX_ADDRESS_SUFFIX))
                    {
                        // DEX service patterns:
                        // - "DEX order (create)" for open action
                        // - "DEX order (cancel)" for close action  
                        // - "address... (DEX)" suffix for use action (exchange)
                        if(data.status == "recv")
                        {
                            // Accumulate recv values (can have multiple orders canceled or filled)
                            if(!dataTransaction.contains(typeHistoryData::DEX))
                            {
                                dataTransaction.insert(typeHistoryData::DEX, data);
                            }
                            else
                            {
                                // Sum multiple recv of same token
                                Dap::Coin existingValue(dataTransaction[typeHistoryData::DEX].value.toStdString());
                                Dap::Coin newValue(data.value.toStdString());
                                dataTransaction[typeHistoryData::DEX].value = QString::fromStdString((existingValue + newValue).toCoinsString());
                            }
                        }
                        else
                        {
                            // DEX send - store in XCHANGE for exchange display (x_value/x_token)
                            // Accumulate send values (can have multiple partial fills)
                            if(!dataTransaction.contains(typeHistoryData::XCHANGE))
                            {
                                dataTransaction.insert(typeHistoryData::XCHANGE, data);
                            }
                            else
                            {
                                // Sum multiple send of same token
                                Dap::Coin existingValue(dataTransaction[typeHistoryData::XCHANGE].value.toStdString());
                                Dap::Coin newValue(data.value.toStdString());
                                dataTransaction[typeHistoryData::XCHANGE].value = QString::fromStdString((existingValue + newValue).toCoinsString());
                            }
                        }
                    }
                    else if (data.address == TYPE_M_TRANSACTION)
                    {
                        if(!dataTransaction.contains(typeHistoryData::STATE_LOCK))
                        {

                            dataTransaction.insert(typeHistoryData::STATE_LOCK, data);
                        }
                    }
                    else if (data.address == TYPE_WALLET_SHARED)
                    {
                        if(!dataTransaction.contains(typeHistoryData::SHARED))
                        {

                            dataTransaction.insert(typeHistoryData::SHARED, data);
                        }
                    }
                    else if (data.address.contains(REGULAR_WALLET_ADDRESS))
                    {
                        // Network commission
                        if(data.address == netInfo.address)
                        {
                            if(!dataTransaction.contains(typeHistoryData::NET))
                            {
                                dataTransaction.insert(typeHistoryData::NET, data);
                            }
                        }
                        else if(service == "dex" && data.status == "send" && data.address != walletAddr)
                        {
                            // DEX service fee - send to validator address (not our wallet)
                            if(!dataTransaction.contains(typeHistoryData::SERVICE_FEE))
                            {
                                dataTransaction.insert(typeHistoryData::SERVICE_FEE, data);
                            }
                            else
                            {
                                // Sum multiple service fees of same token
                                if(dataTransaction[typeHistoryData::SERVICE_FEE].token == data.token)
                                {
                                    Dap::Coin existingFee(dataTransaction[typeHistoryData::SERVICE_FEE].value.toStdString());
                                    Dap::Coin newFee(data.value.toStdString());
                                    dataTransaction[typeHistoryData::SERVICE_FEE].value = QString::fromStdString((existingFee + newFee).toCoinsString());
                                }
                                // If different token - keep first one (or could add secondary fee field)
                            }
                        }
                        else
                        {
                            if(!dataTransaction.contains(typeHistoryData::BASE))
                            {
                                dataTransaction.insert(typeHistoryData::BASE, data);
                            }
                        }
                    }
                    else if (data.address == "null")
                    {
                        if(!dataTransaction.contains(typeHistoryData::NULL_ADDR))
                        {
                            dataTransaction.insert(typeHistoryData::NULL_ADDR, data);
                        }
                    }
                    else if (data.address ==  "emission")
                    {
                        if(!dataTransaction.contains(typeHistoryData::EMISSION))
                        {
                            dataTransaction.insert(typeHistoryData::EMISSION, data);
                        }
                    }
                    else
                    {
                        for(const QString& key: TYPES_SERVICE_TRANSACTION.keys())
                        {
                            if(data.address == key)
                            {
                                if(!dataTransaction.contains(typeHistoryData::SOME_SERVICE_PAY))
                                {
                                    dataTransaction.insert(typeHistoryData::SOME_SERVICE_PAY, data);
                                }
                            }
                        }
                    }
                }
                setData();
            }
        }
    }
    return QString();
}

QString DapGetWalletHistoryCommandBase::getMempool(const QString& net, const QString &walletName, QString &walletAddr, const QString &chain,
                                                   const NetCommissionInfo &netInfo,
                                                   QSet<QString> &hashSet,
                                                   QJsonArray &txHistory, const QVariantMap &params)
{

    auto mempoolResult = DapMempoolListRequest(operationContext()).requestToNode(Dap::toParamMap(params));

    auto mempoolJson = DapRequestBase::getJsonResult(mempoolResult.get(), "DapGetWalletHistoryCommandBase get mempool");

    QJsonDocument mempoolDoc = Dap::toQJsonDocument(mempoolJson.result);
    if(!mempoolDoc.isArray())
    {
        return QString("The result is not a list.");
    }
    QJsonArray resultArray = mempoolDoc.array();
    if(resultArray.isEmpty())
    {
        return QString("The result is empty..");
    }
    QJsonObject resultObject = resultArray[0].toObject();
    if(!resultObject.contains("chains"))
    {
        return QString("There are no chains in the object.");
    }
    QJsonArray chainsArray = resultObject["chains"].toArray();
    if(chainsArray.isEmpty())
    {
        return QString("No chains found.");
    }
    QJsonObject chainObject;
    for(const auto& itemValue: chainsArray)
    {
        QJsonObject item = itemValue.toObject();
        if(item.contains("name"))
        {
            QString chaineName = item["name"].toString();
            if((chain.isEmpty() && chaineName == "main") || (!chain.isEmpty() && chaineName == chain) )
            {
                chainObject = item;
            }
        }
    }
    if(chainObject.isEmpty())
    {
        return "";
    }
    if(!chainObject.contains("datums"))
    {
        return QString("No datums found.");
    }
    if(chainObject["datums"].isNull())
    {
        return QString();
    }
    QJsonArray datumsArray = chainObject["datums"].toArray();
    if(datumsArray.isEmpty())
    {
        return QString();
    }

   // QStringList stringsMempool = mempoolStr.split("\n");

    bool hasAddressSelf = false;
    bool isAnstake = false;

    QString addressWalletFrom, tx_hash, timeStamp, time, service, action,  mainTiker;
    QMap<MemoolTypes, QList<MempoolItem>> typesInfo;

    auto getTicker = [](const QString& tiker) -> QString
    {
        return tiker.contains("null") ? "UNKNOWN" : tiker;
    };

    auto setMempoolData = [&]()
    {
        QJsonObject txHeader;

        txHeader.insert(DATA_KEY, time);
        txHeader.insert(DATE_TO_SECS_KEY, timeStamp);
        txHeader.insert(TX_HASH_KEY, tx_hash);
        txHeader.insert(TX_STATUS_KEY, "PROCESSING");
        txHeader.insert(STATUS_KEY, "Pending");
        txHeader.insert(NETWORK_KEY, net);
        txHeader.insert(WALLET_NAME_KEY, walletName);
        txHeader.insert(ATOM_KEY, "");
        txHeader.insert(FEE_KEY, "0.0");
        txHeader.insert(FEE_NET_KEY, "0.0");
        txHeader.insert(SERVICE_FEE_KEY, "0.0");
        txHeader.insert(TOKEN_KEY, getTicker(netInfo.tokenName));
        txHeader.insert(FEE_TOKEN_KEY, getTicker(netInfo.tokenName));
        txHeader.insert(SERVICE_FEE_TOKEN_KEY, getTicker(netInfo.tokenName));
        txHeader.insert(M_VALUE_KEY, "0.0");
        txHeader.insert(VALUE_KEY, "0.0");
        txHeader.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);

        bool direction = walletAddr == addressWalletFrom;
        txHeader.insert(DIRECTION_KEY, (walletAddr.isEmpty() && walletName.isEmpty()) ? "" :
                                           !direction ? "from" : "to");

        if(typesInfo[MemoolTypes::SECTION_TO].size() == 1 && typesInfo[MemoolTypes::SECTION_TO][0].coins.isEmpty())
        {
            typesInfo[MemoolTypes::SECTION_TO].clear();
        }

        for(const auto& item: typesInfo[MemoolTypes::SECTION_TO])
        {
            if(netInfo.address == item.addr)
            {
                if(direction)
                {
                    txHeader.insert(FEE_NET_KEY, item.coins);
                }
                if(typesInfo[MemoolTypes::SECTION_TO].size() == 1)
                {
                    typesInfo[MemoolTypes::SECTION_TO].clear();
                }

            }
            else
            {
                txHeader.insert(VALUE_KEY, item.coins);
                txHeader.insert(TOKEN_KEY, item.token);

                txHeader.insert(WALLET_NAME_KEY, !direction ? walletName : item.addr);
                txHeader.insert(ADDRESS_KEY, !direction ? item.addr : walletName);
            }
        }

        if(typesInfo[MemoolTypes::SECTION_TO].isEmpty() && typesInfo[MemoolTypes::SECTION_CHANGE].size() > 1)
        {
            QMap<QString, int> testMap;
            for(const auto& item: typesInfo[MemoolTypes::SECTION_CHANGE])
            {
                if(testMap.contains(item.token))
                {
                    testMap[item.token]++;
                }
                else
                {
                    testMap.insert(item.token, 1);
                }
            }
            QString maxKeyStr = "";
            int max = 0;
            for(const QString& key: testMap.keys())
            {
                if(testMap[key] > max)
                {
                    max = testMap[key];
                    maxKeyStr = key;
                }
            }
            txHeader.insert(TOKEN_KEY, maxKeyStr.isEmpty() ? getTicker(netInfo.tokenName) : maxKeyStr);
            txHeader.insert(DIRECTION_KEY, "from");
            txHeader.insert(ADDRESS_KEY, walletName);
        }

        if(!typesInfo[MemoolTypes::SECTION_FEE].isEmpty())
        {
            if(direction)
            {
                const auto& item = typesInfo[MemoolTypes::SECTION_FEE][0];
                txHeader.insert(FEE_KEY, item.coins);
                txHeader.insert(FEE_TOKEN_KEY, item.token);
            }
        }

        if(!typesInfo[MemoolTypes::SECTION_SRV_XCHANGE].isEmpty())
        {
            if(typesInfo[MemoolTypes::SECTION_TO].isEmpty())
            {
                auto& item = typesInfo[MemoolTypes::SECTION_SRV_XCHANGE][0];
                txHeader.insert(VALUE_KEY, item.coins);
                txHeader.insert(TOKEN_KEY, item.token);
                txHeader.insert(DIRECTION_KEY, !direction ? "from" : "to");
            }
        }

        if(!typesInfo[MemoolTypes::SECTION_SRV].isEmpty())
        {
            const auto& item = typesInfo[MemoolTypes::SECTION_SRV][0];
            txHeader.insert(DIRECTION_KEY, "to");
            txHeader.insert(VALUE_KEY, item.coins);
            txHeader.insert(TOKEN_KEY, item.token);
        }

        if(!typesInfo[MemoolTypes::SECTION_SRV_STAKE_LOCK].isEmpty())
        {
            const auto& item = typesInfo[MemoolTypes::SECTION_SRV_STAKE_LOCK][0];
            txHeader.insert(DIRECTION_KEY, "to");
            txHeader.insert(VALUE_KEY, item.coins);
            txHeader.insert(TOKEN_KEY, item.token);
        }

        if(!typesInfo[MemoolTypes::SECTION_SRV_STAKE_POS_DELEGATE].isEmpty())
        {
            const auto& item = typesInfo[MemoolTypes::SECTION_SRV_STAKE_POS_DELEGATE][0];
            txHeader.insert(DIRECTION_KEY, "to");
            txHeader.insert(VALUE_KEY, item.coins);
            txHeader.insert(TOKEN_KEY, item.token);
        }        

        if(!typesInfo[MemoolTypes::SECTION_FROM_EMMISSION].isEmpty())
        {
            auto& item = typesInfo[MemoolTypes::SECTION_FROM_EMMISSION][0];
            if(item.token[0] == 'm')
            {
                txHeader.insert(M_VALUE_KEY, item.coins);
                txHeader.insert(M_TOKEN, item.token);
                txHeader.insert(M_DIRECTION_KEY, "from");
            }
        }

        if(action == "hold")
        {
            if(!typesInfo[MemoolTypes::SECTION_SRV_EMIT_DELEGATE].isEmpty())
            {
                const auto& item = typesInfo[MemoolTypes::SECTION_SRV_EMIT_DELEGATE][0];
                txHeader.insert(DIRECTION_KEY, "to");
                txHeader.insert(ADDRESS_KEY, walletName);
                txHeader.insert(WALLET_NAME_KEY, "account");
                txHeader.insert(VALUE_KEY, item.coins);
                txHeader.insert(TOKEN_KEY, item.token);
            }
        }
        else if(action == "take")
        {
            if(!typesInfo[MemoolTypes::SECTION_TO].isEmpty())
            {
                const auto& item = typesInfo[MemoolTypes::SECTION_TO][0];
                txHeader.insert(ADDRESS_KEY, "account");
                txHeader.insert(WALLET_NAME_KEY, item.addr);
                if(txHeader.value(DIRECTION_KEY).toString() == "from")
                {
                    txHeader.insert(VALUE_KEY, item.coins);
                }
                else
                {
                    txHeader.insert(VALUE_KEY, "0.0");
                }
                txHeader.insert(TOKEN_KEY, item.token);
            }
        }

        if(!typesInfo[MemoolTypes::SECTION_OPERATION].isEmpty())
        {
            const auto& item = typesInfo[MemoolTypes::SECTION_OPERATION][0];
            if(action == "refill")
            {
                txHeader.insert(VALUE_KEY, item.coins);
                txHeader.insert(TOKEN_KEY, item.token);
            }
        }

        if(service == "xchange" && action == "close")
        {
            if(!typesInfo[MemoolTypes::SECTION_FEE].isEmpty() && direction)
            {
                const auto& item = typesInfo[MemoolTypes::SECTION_FEE][0];
                QString validatorTiker = item.token;
                QString currentTiker = txHeader.value(TOKEN_KEY).toString();

                if(validatorTiker == currentTiker)
                {
                    QString valueCoin = txHeader.value(VALUE_KEY).toString();
                    if(valueCoin == "0.0")
                    {
                        if(!typesInfo[MemoolTypes::SECTION_CHANGE].isEmpty())
                        {
                            auto item = typesInfo[MemoolTypes::SECTION_CHANGE].first();
                            valueCoin = item.coins;
                        }
                    }
                    txHeader.insert(VALUE_KEY, valueCoin);
                    txHeader.insert(DIRECTION_KEY, "from");
                }
            }
        }
        else if(service == "pos_delegate" && typesInfo[MemoolTypes::SECTION_SRV_STAKE_POS_DELEGATE].isEmpty())
        {
            if(!typesInfo[MemoolTypes::SECTION_CHANGE].isEmpty())
            {
                for(const auto& item: typesInfo[MemoolTypes::SECTION_CHANGE])
                {
                    if(item.token == mainTiker)
                    {
                        txHeader.insert(VALUE_KEY, item.coins);
                        txHeader.insert(TOKEN_KEY, item.token);
                        txHeader.insert(DIRECTION_KEY, "from");
                    }
                }
            }
        }
        else if(service == "dex")
        {
            // DEX pending transactions handling
            if(!typesInfo[MemoolTypes::SECTION_SRV_DEX].isEmpty())
            {
                // Sum all DEX items (can have multiple orders)
                Dap::Coin totalCoins("0.0");
                QString token;
                for(const auto& item : typesInfo[MemoolTypes::SECTION_SRV_DEX])
                {
                    Dap::Coin itemCoins(item.coins.toStdString());
                    totalCoins = totalCoins + itemCoins;
                    if(token.isEmpty())
                    {
                        token = item.token;
                    }
                }
                txHeader.insert(VALUE_KEY, QString::fromStdString(totalCoins.toCoinsString()));
                txHeader.insert(TOKEN_KEY, token);
                txHeader.insert(DIRECTION_KEY, action == "close" ? "from" : "to");
                // FIXME: Node now provides srv_dex for this action — remove queue fallback below
                if(action == "open" || action == "close")
                    qWarning() << "[DEX Mempool] srv_dex section appeared for action" << action
                               << "— queue fallback in else-branch can be removed";
            }
            else if(!typesInfo[MemoolTypes::SECTION_TO].isEmpty())
            {
                // Mempool for DEX "use" may not contain srv_dex section;
                // derive the exchange value from TO items (skip net commission addr)
                Dap::Coin totalCoins("0.0");
                QString token;
                for(const auto& item : typesInfo[MemoolTypes::SECTION_TO])
                {
                    if(netInfo.address == item.addr)
                        continue;
                    Dap::Coin itemCoins(item.coins);
                    totalCoins = totalCoins + itemCoins;
                    if(token.isEmpty())
                    {
                        token = item.token;
                    }
                }
                txHeader.insert(VALUE_KEY, totalCoins.toCoinsString());
                txHeader.insert(TOKEN_KEY, token);
                txHeader.insert(DIRECTION_KEY, action == "close" ? "from" : "to");
                // FIXME: Node now provides to-section for this action — remove queue fallback below
                if(action == "open" || action == "close")
                    qWarning() << "[DEX Mempool] to-section appeared for action" << action
                               << "— queue fallback in else-branch can be removed";
            }
            else
            {
                // Node mempool does not export conditional output amount for DEX open/close.
                // Fallback: look up the transaction queue which still holds the original VALUE.
                // FIXME: Remove this fallback once the node provides srv_dex/to sections for open/close.
                DapTransactionQueueController *controller = DapTransactionQueueController::getTransactionController();
                if(controller)
                {
                    const auto& queue = controller->getQueue();
                    if(queue.contains(walletAddr))
                    {
                        for(const auto& qItem : queue.value(walletAddr))
                        {
                            if(qItem.hash == tx_hash)
                            {
                                QString qValue = qItem.paramCommand.value(Dap::KeysParam::VALUE).toString();
                                if(!qValue.isEmpty())
                                {
                                    txHeader.insert(VALUE_KEY, qValue);
                                }
                                QString tokenSell = qItem.paramCommand.value(Dap::KeysParam::TOKEN_SELL).toString();
                                if(!tokenSell.isEmpty())
                                {
                                    txHeader.insert(TOKEN_KEY, tokenSell);
                                }
                                txHeader.insert(DIRECTION_KEY, action == "close" ? "from" : "to");
                                break;
                            }
                        }
                    }
                }
            }
            
            // Set fees for DEX
            if(!typesInfo[MemoolTypes::SECTION_FEE].isEmpty() && direction)
            {
                const auto& feeItem = typesInfo[MemoolTypes::SECTION_FEE][0];
                txHeader.insert(FEE_KEY, feeItem.coins);
                txHeader.insert(FEE_TOKEN_KEY, feeItem.token);
            }
            
            // Set status based on action
            if(action == "open")
            {
                txHeader.insert(STATUS_KEY, "Pending");
            }
            else if(action == "close")
            {
                txHeader.insert(STATUS_KEY, "Pending");
            }
            else if(action == "use")
            {
                txHeader.insert(STATUS_KEY, "Pending");
            }
            
            txHeader.insert(ADDRESS_KEY, "DEX");

            // Add mempool DEX transaction to queue for cross-machine pending display
            if (!tx_hash.isEmpty())
            {
                DapTransactionQueueController *ctrl = DapTransactionQueueController::getTransactionController();
                if (ctrl)
                {
                    // Check if this hash is already tracked in any wallet's queue
                    bool alreadyTracked = false;
                    const auto &q = ctrl->getQueue();
                    for (auto qIt = q.begin(); qIt != q.end() && !alreadyTracked; ++qIt)
                    {
                        for (const auto &t : qIt.value())
                        {
                            if (t.hash == tx_hash)
                            {
                                alreadyTracked = true;
                                break;
                            }
                        }
                    }

                    if (!alreadyTracked)
                    {
                        // Map DEX action to command name (must contain "SrvDex" for queue scanner)
                        QString nameCmd;
                        if (action == "open")
                            nameCmd = "DapTxSrvDexOrderCreate";
                        else if (action == "close")
                            nameCmd = "DapTxSrvDexOrderRemove";
                        else if (action == "use")
                            nameCmd = "DapTxSrvDexPurchase";
                        else
                            nameCmd = "DapTxSrvDex_" + action;

                        QVariantMap queueParams;
                        queueParams.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddr);
                        queueParams.insert(Dap::KeysParam::NETWORK_NAME, net);
                        // NODE_URL is required for MempoolCheckCommand cleanup
                        queueParams.insert(Dap::KeysParam::NODE_URL,
                                           params.value(Dap::KeysParam::NODE_URL));
                        // Mark as discovered from mempool (another device) — incomplete data
                        queueParams.insert("FROM_MEMPOOL", true);

                        QString queueHash = "mempool_" + tx_hash;
                        ctrl->addNewTransaction(nameCmd, queueParams, walletAddr, tx_hash, queueHash, true);

                        qDebug() << "[DEX Mempool] Added pending DEX to queue:"
                                 << "hash:" << tx_hash << "action:" << action
                                 << "wallet:" << walletAddr << "cmd:" << nameCmd
                                 << "FROM_MEMPOOL:" << true;
                    }
                }
            }
        }

        txHistory.append(std::move(txHeader));

        hasAddressSelf = false;

        isAnstake = false;
        addressWalletFrom.clear();
        tx_hash.clear();
        timeStamp.clear();
        time.clear();;
        typesInfo.clear();
        service.clear();
        action.clear();
    };

    auto getTypeInfo = [this, &hasAddressSelf, &walletAddr](const QJsonValue& value) -> QList<MempoolItem>
    {
        QList<MempoolItem> result;

        for(const auto& itemValue: value.toArray())
        {
            QJsonObject item = itemValue.toObject();
            MempoolItem itemResult;
            itemResult.addr = item.value(ADDR_MEMPOOL).toString();
            if(itemResult.addr == walletAddr)
            {
                hasAddressSelf = true;
            }

            if(item.contains(MONEY_MEMPOOL))
            {
                item = item[MONEY_MEMPOOL].toObject();
            }
            itemResult.value = item.value(VALUE_MEMPOOL).toString();
            itemResult.coins = item.value(COINS_MEMPOOL).toString();
            itemResult.token = item.value(TOKEN_MEMPOOL).toString();
            result.append(itemResult);
        }
        return result;
    };

    for(const auto& itemValue: std::as_const(datumsArray))
    {
        QJsonObject item = itemValue.toObject();
        QString hash = item.contains(HASH_MEMPOOL) ? item.value(HASH_MEMPOOL).toString() : item.value("hash").toString();
        if(hashSet.contains(hash))
        {
            mempoolTransactionMoved(net, walletName, hash);
            continue;
        }

        tx_hash = hash;
        QString type = item.contains(TYPE_MEMPOOL) ? item.value(TYPE_MEMPOOL).toString() : item.value("type").toString();
        service = item.value(SERVICE_MEMPOOL).toString();
        action = item.value(ACTION_KEY).toString();
        mainTiker = item.value(MAIN_TIKER_MEMPOOL).toString();

        if(type != "DATUM_TX")
        {
            continue;
        }
        if(item.contains(CREATED_MEMPOOL))
        {
            QJsonObject timeObject = item[CREATED_MEMPOOL].toObject();
            if(timeObject.contains(TIME_MEMPOOL))
            {
                QDateTime date = QDateTime::fromString(timeObject.value("str").toString(), Qt::RFC2822Date).toLocalTime();
                date.setTimeSpec(Qt::LocalTime);
                qint64 dateToSecs = date.toSecsSinceEpoch();

                timeStamp = QString::number(dateToSecs);
                time = date.toString("yyyy-MM-dd");
            }
            else
            {
                qWarning() << "The timestamp is not specified";
            }
        }
        else
        {
            qWarning() << "The time of the transaction creation is not specified.";
        }
        addressWalletFrom = item.value(FROM_MEMPOOL).toString();
        if(addressWalletFrom == walletAddr)
        {
            hasAddressSelf = true;
        }
        mempoolTransactionMoved(addressWalletFrom, tx_hash, item.value(LADGER_RC_MEMPOOL).toString());

        for(const auto& key: MATCHING_TYPE_MEMPOOL.keys())
        {
            if(item.contains(key))
            {
                typesInfo.insert(MATCHING_TYPE_MEMPOOL[key], getTypeInfo(item[key]));
            }
        }

        if(hasAddressSelf || (walletAddr.isEmpty() && walletName.isEmpty()))
        {
            setMempoolData();
        }
    }
    if(hasAddressSelf || (walletAddr.isEmpty() && walletName.isEmpty()))
    {
        setMempoolData();
    }
    return QString();
}

DapGetWalletHistoryCommandBase::NetCommissionInfo DapGetWalletHistoryCommandBase::parseNetCommissionInfo(const NetworkSpace::FeeInfoStruct& fee)
{
    NetCommissionInfo result;
    result.value = QString::fromStdString(fee.netCoins);
    result.tokenName = QString::fromStdString(fee.netTicker);
    result.address = QString::fromStdString(fee.netAddr);
    return result;
}
DapGetWalletHistoryCommandBase::HistoryData::HistoryData(const QString& status, const QString& value, const QString& value_datoshi, const QString& token, const QString& direction, const QString& address)
    : status(status), value(value), value_datoshi(value_datoshi), token(token), direction(direction), address(address)
{}

void DapGetWalletHistoryCommandBase::forceStopAllOperations()
{
    // Force stop all background operations immediately during shutdown
    DapAbstractCommand::forceStopAllOperations();
}
