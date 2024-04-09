#include "DapGetAllWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetAllWalletHistoryCommand::DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapGetAllWalletHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantList params = args.toList();
    qInfo() << "Get history for wallet: " << params[0];
    QJsonArray txHistory;
    QString tempResult;

    QString walletName = params[0].toString();
    bool update = params[1].toBool();
    bool isLastActions = params[2].toBool();

    QSet<QString> hashSet;

    QJsonArray arrayQueue = getQueueTransactions(walletName);
    QMap<QString, NetCommissionInfo> comissions;

    if(!arrayQueue.isEmpty())
    {
        for(QJsonValue item: arrayQueue)
        {
            QJsonObject itemObject = item.toObject();
            QString net = itemObject[NETWORK_KEY].toString();
            if(!comissions.contains(net))
            {
                comissions.insert(net,parseNetCommissionInfo(cmdList->getFee(net)));
            }
            itemObject.insert(FEE_NET_KEY, comissions[net].value);

            txHistory.append(std::move(itemObject));
        }
    }
    QString error;
    QStringList netList = cmdList->getListNetworks(error);
    for (const QString &net : qAsConst(netList))
    {
        QString walletAddr = "";
        if (!walletName.isEmpty())
        {
            auto netInfo = parseNetCommissionInfo(cmdList->getFee(net));

            QString result = cmdList->getTXHistory(net, walletName).toString();

            tempResult.append(result);

            // GET HISTORY
            if(!result.isEmpty())
            {

                QRegularExpression regularAddr(R"(address: (\S+))");
                QRegularExpressionMatch matchAddr = regularAddr.match(result);
                if (!matchAddr.hasMatch())
                {
                    qWarning() << "Can't parse addr" << result;
                    break;
                }
                else
                {
                    walletAddr = matchAddr.captured(1);
                }
                QStringList historyList = result.split("\n");
                // empty tx history
                if(!(historyList.size() > 1 && historyList[1].contains("empty")))
                {
                    int size = historyList.size();

                    QJsonObject txHeader;

                    auto getStatus = [](const QString& command) -> QString
                    {
                        return command == "send" ? "Sent" : "Received";
                    };

                    bool isHashDouble = false;

                    QMap<typeHistoryData, HistoryData> dataTransaction;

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

                        if(isValidator && !isStateLock && !isEmission && !isNullAddr && !isBase && !isServicePay && !isReward)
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
                        }
                        if(!isBase && !isEmission && isStateLock && isNullAddr)
                        {
                            txHeader.insert(M_VALUE_KEY, dataTransaction[typeHistoryData::NULL_ADDR].value);
                            txHeader.insert(M_DIRECTION_KEY, dataTransaction[typeHistoryData::NULL_ADDR].direction);
                            txHeader.insert(M_TOKEN, dataTransaction[typeHistoryData::NULL_ADDR].token);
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

                    QVector<QPair<QRegularExpression, MainTypeHistoryData>> mainResultToData = {{QRegularExpression(R"(^hash: (\S+))"), MainTypeHistoryData::HASH}
                                                                                                ,{QRegularExpression(R"(^atom_hash: (\S+))"), MainTypeHistoryData::ATOM_HASH}
                                                                                                ,{QRegularExpression(R"(^tx_created: (.+))"), MainTypeHistoryData::TX_CREATED}};


                    auto getMainData = [&mainResultToData](const QString& str) -> QPair<MainTypeHistoryData, QString>
                    {
                        for(const auto& regular: mainResultToData)
                        {
                            if(str.contains(regular.first))
                            {
                                QRegularExpressionMatch match = regular.first.match(str);
                                return {regular.second, match.captured(1)};
                            }
                        }
                        return {MainTypeHistoryData::NULL_MAIN_DATA, QString()};
                    };

                    enum TypeHistoryData
                    {
                        TX_TYPE = 0,
                        COINS,
                        TOKEN,
                        ADDRESS,
                        NULL_DATA
                    };

                    QVector<QPair<QRegularExpression, TypeHistoryData>> resultToData = {{QRegularExpression(R"(tx_type: (\S+))"), TypeHistoryData::TX_TYPE}
                                                                                        ,{QRegularExpression(R"(coins: (\S+))"), TypeHistoryData::COINS}
                                                                                        ,{QRegularExpression(R"(token: (\S+))"), TypeHistoryData::TOKEN}
                                                                                        ,{QRegularExpression(R"(address: (\S+))"), TypeHistoryData::ADDRESS}};


                    auto getData = [&resultToData](const QString& str) -> QPair<TypeHistoryData, QString>
                    {
                        for(const auto& regular: resultToData)
                        {
                            if(str.contains(regular.first))
                            {
                                QRegularExpressionMatch match = regular.first.match(str);
                                return {regular.second, match.captured(1)};
                            }
                        }
                        return {TypeHistoryData::NULL_DATA, QString()};
                    };

                    auto getHistoryData = [&](const QStringList& list, int& currentIndex) -> HistoryData
                    {
                        bool isStart = false;
                        int size = list.size();

                        HistoryData result;
                        while(size > currentIndex)
                        {
                            QString currStr = list[currentIndex].trimmed();
                            if(currStr.isEmpty() && isStart)
                            {
                                return result;
                            }
                            auto data = getData(currStr);
                            switch (data.first)
                            {
                                case TypeHistoryData::TX_TYPE:
                                {
                                    result.status = data.second;
                                    result.direction = data.second == "send" ? "to" : "from";
                                    isStart = true;
                                }
                                    break;
                                case TypeHistoryData::ADDRESS:
                                    result.address = data.second;
                                    break;
                                case TypeHistoryData::COINS:
                                    result.value = data.second;
                                    break;
                                case TypeHistoryData::TOKEN:
                                    result.token = data.second;
                                    break;
                                default:
                                    break;
                            }

                            currentIndex++;
                        }

                        return result;
                    };


                    bool isMainDataGetting = true;
                    bool isStart = false;
                    for(int i = 0; i < size; i++)
                    {
                        QString currentStr = historyList[i].trimmed();

                        if(currentStr.isEmpty())
                        {
                            continue;
                        }
                        else if(currentStr.contains(REGULAR_HISTORY_BEGIN))
                        {
                            isMainDataGetting = true;
                            isStart = true;
                            if(!txHeader.isEmpty())
                            {
                                setData();
                                txHeader = QJsonObject();
                            }
                            QRegularExpressionMatch match = REGULAR_HISTORY_BEGIN.match(historyList[i]);

                            txHeader.insert(TX_STATUS_KEY, match.captured(1));
                            txHeader.insert(NETWORK_KEY, net);
                            txHeader.insert(WALLET_NAME_KEY, walletName);
                            txHeader.insert(VALUE_KEY, "0.0");
                            txHeader.insert(TOKEN_KEY, netInfo.tokenName);
                            txHeader.insert(FEE_TOKEN_KEY, netInfo.tokenName);
                            txHeader.insert(FEE_KEY, "0.0");
                            txHeader.insert(FEE_NET_KEY, "0.0");
                            txHeader.insert(M_VALUE_KEY, "0.0");

                        }
                        else if(isMainDataGetting && isStart)
                        {
                            if(currentStr.contains("data:") )
                            {
                                isMainDataGetting = false;
                                continue;
                            }
                            auto currentParam = getMainData(currentStr);

                            switch (currentParam.first)
                            {
                            case MainTypeHistoryData::HASH:
                            {
                                txHeader.insert(TX_HASH_KEY, currentParam.second);
                                if(hashSet.contains(currentParam.second))
                                {
                                    isHashDouble = true;
                                    continue;
                                }
                                else
                                {
                                    hashSet.insert(currentParam.second);
                                    isHashDouble = false;
                                }
                            }
                                break;
                            case MainTypeHistoryData::ATOM_HASH:
                                txHeader.insert(ATOM_KEY, currentParam.second);
                                break;
                            case MainTypeHistoryData::TX_CREATED:
                            {
                                QDateTime date = QDateTime::fromString(currentParam.second);
                                qint64 dateToSecs = date.toSecsSinceEpoch();
                                txHeader.insert(DATA_KEY, date.toString("yyyy-MM-dd"));
                                txHeader.insert(DATE_TO_SECS_KEY, QString::number(dateToSecs));
                            }
                                break;
                            default:
                                break;
                            }
                        }
                        else if(!isMainDataGetting && isStart)
                        {
                            HistoryData data = getHistoryData(historyList, i);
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
                            }
                            else if(data.address == SRV_XCHANGE)
                            {
                                if(!dataTransaction.contains(typeHistoryData::XCHANGE))
                                {
                                    dataTransaction.insert(typeHistoryData::XCHANGE, data);
                                }
                            }
                            else if (data.address == TYPE_M_TRANSACTION)
                            {
                                if(!dataTransaction.contains(typeHistoryData::STATE_LOCK))
                                {

                                    dataTransaction.insert(typeHistoryData::STATE_LOCK, data);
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
                    }
                    setData();
                }
            }

            if(walletAddr.isEmpty()) continue;

            // GET MEMPOOL
            QString mempoolStr = cmdList->getListMempool(net).toString();
            //QString
            QStringList stringsMempool = mempoolStr.split("\n");

            bool isStartParce = false;


            bool hasAddressSelf = false;

            bool isAnstake = false;
            bool isStartData = false;
            QString addressWalletFrom, tx_hash, timeStamp, time;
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
                txHeader.insert(TOKEN_KEY, getTicker(netInfo.tokenName));
                txHeader.insert(FEE_TOKEN_KEY, getTicker(netInfo.tokenName));
                txHeader.insert(M_VALUE_KEY, "0.0");
                txHeader.insert(VALUE_KEY, "0.0");

                bool direction = walletAddr == addressWalletFrom;
                txHeader.insert(DIRECTION_KEY, !direction ? "from" : "to");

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

                if(!typesInfo[MemoolTypes::SECTION_SRV_STAKE_LOCK].isEmpty())
                {

                }

                if(!typesInfo[MemoolTypes::SECTION_FROM_EMMISSION].isEmpty())
                {
                    auto& item = typesInfo[MemoolTypes::SECTION_FROM_EMMISSION][0];
                    if(item.token[0] == "m")
                    {
                        txHeader.insert(M_VALUE_KEY, item.coins);
                        txHeader.insert(M_TOKEN, item.token);
                        txHeader.insert(M_DIRECTION_KEY, "from");
                    }
                }
                txHistory.append(std::move(txHeader));

                hasAddressSelf = false;

                isAnstake = false;
                isStartData = false;
                addressWalletFrom.clear();
                tx_hash.clear();
                timeStamp.clear();
                time.clear();;
                typesInfo.clear();
            };

            auto getTypeInfo = [this, &stringsMempool, &hasAddressSelf, &walletAddr](int& currentIndex) -> QList<MempoolItem>
            {
                QList<MempoolItem> result;
                MempoolItem itemResult;

                for(int i = currentIndex; i < stringsMempool.size(); i++)
                {
                    QString currantStr = stringsMempool[i].trimmed();
                    if(currantStr.isEmpty())
                    {
                        continue;
                    }
                    else if(currantStr.contains(MONEY_MEMPOOL))
                    {
                        if(!itemResult.value.isEmpty())
                        {
                            result.append(itemResult);
                            itemResult = MempoolItem();
                        }
                        continue;
                    }
                    else if(currantStr.contains(VALUE_MEMPOOL))
                    {
                        QRegularExpressionMatch match = REGULAR_VALUE_MEMPOOL.match(currantStr);
                        itemResult.value = match.captured(1);
                        continue;
                    }
                    else if(currantStr.contains(COINS_MEMPOOL))
                    {
                        QRegularExpressionMatch match = REGULAR_COINS_MEMPOOL.match(currantStr);
                        itemResult.coins = match.captured(1);
                        continue;
                    }
                    else if(currantStr.contains(TOKEN_MEMPOOL))
                    {
                        QRegularExpressionMatch match = REGULAR_TOKEN_MEMPOOL.match(currantStr);
                        itemResult.token = match.captured(1);
                        continue;
                    }
                    else if(currantStr.contains(ADDR_MEMPOOL))
                    {
                        QRegularExpressionMatch match = REGULAR_ADDR_MEMPOOL.match(currantStr);
                        itemResult.addr = match.captured(1);
                        if(itemResult.addr == walletAddr)
                        {
                            hasAddressSelf = true;
                        }
                        continue;
                    }
                    result.append(itemResult);
                    itemResult = MempoolItem();
                    currentIndex = i - 1;
                    break;
                }
                return result;
            };

            for(int i = 0; i < stringsMempool.size(); i++)
            {
                if(!isStartParce)
                {
                    if(stringsMempool[i].contains("name: main"))
                    {
                        isStartParce = true;
                    }
                }
                else
                {
                    QString currentString = stringsMempool[i].trimmed();
                    if(currentString.contains(REGULAR_MEMPOOL_BEGIN))
                    {
                        if(isStartData)
                        {
                            if(hasAddressSelf)
                            {
                                setMempoolData();
                            }
                            hasAddressSelf = false;
                        }
                        QRegularExpressionMatch match = REGULAR_MEMPOOL_BEGIN.match(currentString);
                        QString hash = match.captured(1);
                        isStartData = hashSet.contains(hash) ? false : true;
                        if(isStartData)
                        {
                            tx_hash = hash;
                            hashSet.insert(hash);
                        }
                    }
                    else if(isStartData)
                    {
                        if(currentString.contains(REGULAR_MEMPOOL_TYPE))
                        {
                            QRegularExpressionMatch match = REGULAR_MEMPOOL_TYPE.match(currentString);
                            if(match.captured(1) != "DATUM_TX")
                            {
                                isStartData = false;
                            }

                        }
                        else if(currentString.contains(REGULAR_MEMPOOL_TIME))
                        {
                            QRegularExpressionMatch match = REGULAR_MEMPOOL_TIME.match(currentString);
                            qint64 timestamp = match.captured(1).toLongLong();
                            QDateTime datetime = QDateTime::fromSecsSinceEpoch(timestamp);

                            qint64 date_to_secs = datetime.toSecsSinceEpoch();

                            timeStamp = QString::number(date_to_secs);
                            time = datetime.toString("yyyy-MM-dd");
                        }
                        else if(currentString.contains(REGULAR_MEMPOOL_FROM))
                        {
                            QRegularExpressionMatch match = REGULAR_MEMPOOL_FROM.match(currentString);
                            addressWalletFrom = match.captured(1);
                            if(addressWalletFrom == walletAddr)
                            {
                                hasAddressSelf = true;
                            }
                        }
                        else if(MATCHING_TYPE_MEMPOOL.contains(currentString))
                        {
                            i++;
                            typesInfo.insert(MATCHING_TYPE_MEMPOOL[currentString], getTypeInfo(i));
                        }
                    }
                }
            }
            if(isStartData && hasAddressSelf)
            {
                setMempoolData();
            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert("walletName", walletName);
    resultObject.insert("isLastActions", isLastActions);

    if ((tempResult != _lastResult) || update || (hashSet != _lastHashSet))
    {
        _lastResult = tempResult;
        _lastHashSet = hashSet;

        QJsonDocument docResult;
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    else
        return QVariant(QString("isEqual"));

}

void DapGetAllWalletHistoryCommand::queueDataUpdate(const QVariant &data)
{
    m_queueObject = data.value<QMap<QString,QJsonArray>>();
}

QJsonArray DapGetAllWalletHistoryCommand::getQueueTransactions(const QString& walletName)
{
    if(m_queueObject.contains(walletName))
    {
        return m_queueObject[walletName];
    }
    return QJsonArray();
}

DapGetAllWalletHistoryCommand::NetCommissionInfo DapGetAllWalletHistoryCommand::parseNetCommissionInfo(const NetworkSpace::FeeInfoStruct& fee)
{
    NetCommissionInfo result;
    result.value = fee.netCoins;
    result.tokenName = fee.netTicker;
    result.address = fee.netAddr;
    return result;
}

DapGetAllWalletHistoryCommand::HistoryData::HistoryData(const QString& status, const QString& value, const QString& token, const QString& direction, const QString& address)
    : status(status), value(value), token(token), direction(direction), address(address)
{}
