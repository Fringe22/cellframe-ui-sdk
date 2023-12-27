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

    QStringList netList = cmdList->getListNetworks();
    for (const QString &net : qAsConst(netList))
    {
        QString walletAddr = "";
        if (!walletName.isEmpty())
        {
            auto netInfo = parseNetCommissionInfo(cmdList->getFee(net));

            QString result = cmdList->getTXHistory(net, walletName);

            tempResult.append(result);

            // GET HISTORY
            if(!result.isEmpty())
            {

                QRegularExpression regularAddr(R"(History for addr (\S+):)");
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

                    auto setData = [&txHeader, &dataTransaction, getStatus, this](){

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

                        if(isValidator && !isStateLock && !isEmission && !isNullAddr && !isBase && !isServicePay)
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

                        dataTransaction.clear();
                    };

                    for(int i = 0; i < size; i++)
                    {
                        historyList[i] = historyList[i].trimmed();
                        if(historyList[i].contains(REGULAR_HISTORY_BEGIN))
                        {
                            if(!txHeader.isEmpty())
                            {
                                setData();
                                txHistory.append(txHeader);
                                txHeader = QJsonObject();
                            }
                            QRegularExpressionMatch match = REGULAR_HISTORY_BEGIN.match(historyList[i]);

                            if(hashSet.contains(match.captured(2)))
                            {
                                isHashDouble = true;
                                continue;
                            }
                            else
                            {
                                hashSet.insert(match.captured(2));
                                isHashDouble = false;
                            }
                            if("0x2819BE1267689EACDC3CC60CBACF6FBFCAC085F35F8955AD5D438A6F681901D5" == match.captured(2))
                            {
                                QString str = historyList[i];
                                bool a=0;
                            }
                            txHeader.insert(TX_STATUS_KEY, match.captured(1));
                            txHeader.insert(TX_HASH_KEY, match.captured(2));
                            txHeader.insert(ATOM_KEY, match.captured(3));
                            txHeader.insert(NETWORK_KEY, net);
                            txHeader.insert(WALLET_NAME_KEY, walletName);
                            txHeader.insert("emission_token", "");
                            txHeader.insert("emission_value", "");
                            txHeader.insert(VALUE_KEY, "0.0");
                            txHeader.insert(TOKEN_KEY, netInfo.tokenName);
                            txHeader.insert(FEE_TOKEN_KEY, netInfo.tokenName);
                            txHeader.insert(FEE_KEY, "0.0");
                            txHeader.insert(FEE_NET_KEY, "0.0");
                            txHeader.insert(M_VALUE_KEY, "0.0");

                            // The next line contains the date, so we immediately go there
                            QDateTime date = QDateTime::fromString(historyList[++i]);
                            qint64 dateToSecs = date.toSecsSinceEpoch();
                            txHeader.insert(DATA_KEY, date.toString("yyyy-MM-dd"));
                            txHeader.insert(DATE_TO_SECS_KEY, QString::number(dateToSecs));
                            continue;
                        }
                        if(historyList[i].contains(REGULAR_HISTORY_INFO_TR) && !isHashDouble)
                        {
                            QRegularExpressionMatch match = REGULAR_HISTORY_INFO_TR.match(historyList[i]);
                            if(!match.hasMatch())
                            {
                                continue;
                            }
                            HistoryData data(match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6));
                             // Validator commission
                            if(match.captured(6).contains(REWARD_HISTORY))
                            {
                                if(!dataTransaction.contains(typeHistoryData::REWARD))
                                {
                                    dataTransaction.insert(typeHistoryData::REWARD, data);
                                }
                            }
                            else if(match.captured(6).contains(TYPE_COMMISSION))
                            {
                                if(!dataTransaction.contains(typeHistoryData::VALIDATOR))
                                {
                                    dataTransaction.insert(typeHistoryData::VALIDATOR, data);
                                }
                            }
                            else if (match.captured(6).contains(TYPE_M_TRANSACTION))
                            {
                                if(!dataTransaction.contains(typeHistoryData::STATE_LOCK))
                                {

                                    dataTransaction.insert(typeHistoryData::STATE_LOCK, data);
                                }
                            }
                            else if (match.captured(6).contains(REGULAR_WALLET_ADDRESS))
                            {
                                // Network commission
                                if(match.captured(6) == netInfo.address)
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
                            else if (match.captured(6) == "null")
                            {
                                if(!dataTransaction.contains(typeHistoryData::NULL_ADDR))
                                {
                                    dataTransaction.insert(typeHistoryData::NULL_ADDR, data);
                                }
                            }
                            else if (match.captured(6) == "emission")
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
                                    if(match.captured(6) == key)
                                    {
                                        if(!dataTransaction.contains(typeHistoryData::SOME_SERVICE_PAY))
                                        {
                                            dataTransaction.insert(typeHistoryData::SOME_SERVICE_PAY, data);
                                        }
                                    }
                                }
                            }
                        }
                        else if(historyList[i].contains(REGULAR_HISTORY_PAY) && !isHashDouble)
                        {
                            QRegularExpressionMatch match = REGULAR_HISTORY_PAY.match(historyList[i]);
                            if(!match.hasMatch())
                            {
                                continue;
                            }
                            HistoryData data("", match.captured(2), "", "", "");
                            dataTransaction.insert(typeHistoryData::FEE_REWARD, data);
                        }

                        if(i == size - 1)
                        {
                            setData();
                            txHistory.append(txHeader);
                        }
                    }
                }
            }

            if(walletAddr.isEmpty()) continue;

            // GET MEMPOOL
            QString mempoolStr;
            if(net != "Backbone")
            {
                mempoolStr = cmdList->getListMempool(net);
            }
            else
            {
                mempoolStr = "DATUM_TX hash 0x3B4B038F14FA28A38869AF92B10C83E6DE009C6B1D0BD07AD38E6A28C4F0BB19 Fri, 15 Dec 23 18:36:42 +0300\n        From: Rj7J7MiX2bWy8sNyaLhyKY8Cc6q3DvnxhCm2cuWQ8sa6vfky9KTboCLvXmXKjQ6v6TrMhMR6LQduDSkgFaejMXVTwd3f78S7VxnF1t1V\n        Fee: 0.05 (50000000000000000) CELL\n        To: 0.3 (300000000000000000) (null) Rj7J7MiX2bWy8sNyXpxCHa7WTTmUvzBfXiDXJrrwYd47g5VT9jLezcqd3n6ucTKf9pxUDhXPApXMXUz4RKn3x6qj1b69gkCrXfsWTDx5";

            }
            //QString
           QStringList stringsMempool = mempoolStr.split("\n");

            auto getTicker = [](const QString& tiker) -> QString
            {
               return tiker.contains("null") ? "UNKNOWN" : tiker;
            };

            QJsonObject txHeader;
            bool hasAddressSelf = false;
            // false = from
            bool direction = false;
            bool isAnstake = false;
            for(auto& str: stringsMempool)
            {
                str = str.trimmed();
                auto memBeginMatch = REGULAR_MEMPOOL_BEGIN.match(str);
                if(memBeginMatch.hasMatch())
                {
                    // 1 - hash
                    // 3 - time DDMMYY HHmmSS
                    QStringList list = memBeginMatch.capturedTexts();

                    if(txHeader.contains(TX_HASH_KEY))
                    {
                        if(hasAddressSelf)
                        {
                            direction = false;
                            isAnstake = false;
                            txHistory.append(txHeader);
                        }
                        txHeader = QJsonObject();
                        hasAddressSelf = false;
                    }
                    auto memTime = REGULAR_MEMPOOL_TIME.match(list[3]);
                    if(!memTime.hasMatch())
                    {
                        qWarning() << "The time output from the node has been changed.";
                        continue;
                    }

                    if(hashSet.contains(list[1]))
                    {
                        continue;
                    }

                    int month = 0;
                    for(int index = 0; index < MONTH_LIST.count();index++)
                    {
                        if(memTime.captured(2) == MONTH_LIST.at(index))
                        {
                            month = index+1;
                            break;
                        }
                    }

                    auto memTimeList = memTime.capturedTexts();
                    QDate date(memTimeList[3].toInt() + 2000 ,month, memTimeList[1].toInt());
                    QTime time = QTime::fromString(QString("%1").arg(memTime.captured(4)),"hh:mm:ss");

                    QDateTime resultTime = QDateTime(date, time);
                    qint64 date_to_secs = resultTime.toSecsSinceEpoch();

                    txHeader.insert(DATA_KEY, resultTime.toString("yyyy-MM-dd"));
                    txHeader.insert(DATE_TO_SECS_KEY, QString::number(date_to_secs));
                    txHeader.insert(TX_HASH_KEY, list[1]);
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
                    continue;
                }

                if(!txHeader.contains(TX_HASH_KEY))
                {
                    continue;
                }

                auto fromMatch = REGULAR_MEMPOOL_FROM.match(str);
                if(fromMatch.hasMatch())
                {
                    // 1 - address
                    direction = walletAddr != fromMatch.captured(1);
                    txHeader.insert(DIRECTION_KEY, direction ? "from" : "to");

                    if(walletAddr == fromMatch.captured(1))
                    {
                        hasAddressSelf = true;
                        txHeader.insert(ADDRESS_KEY, walletName);
                        txHeader.insert(WALLET_NAME_KEY, "");
                    }
                    else
                    {
                        txHeader.insert(ADDRESS_KEY, fromMatch.captured(1));
                    }
                    continue;
                }

                auto toMatch = REGULAR_MEMPOOL_TO.match(str);
                if(toMatch.hasMatch())
                {
                    // 1 -coins
                    // 3 - ticker
                    // 4 - address or unknown

                    QString tiker = toMatch.captured(3);
                    if(!tiker.isEmpty() && tiker[0] == "m")
                    {
                        isAnstake = true;
                        txHeader.insert(M_VALUE_KEY, toMatch.captured(1));
                        txHeader.insert(M_TOKEN, tiker);
                        txHeader.insert(M_DIRECTION_KEY, "to");
                        txHeader.insert(DIRECTION_KEY, "from");
                        txHeader.insert(WALLET_NAME_KEY, walletName);
                    }
                    else if(netInfo.address == toMatch.captured(4))
                    {
                        txHeader.insert(FEE_NET_KEY, !direction ? toMatch.captured(1) : "0.0" );
                    }
                    else if(toMatch.captured(4) == walletAddr)
                    {
                        txHeader.insert(WALLET_NAME_KEY, walletName);
                        txHeader.insert(VALUE_KEY, toMatch.captured(1));
                        txHeader.insert(TOKEN_KEY, getTicker(tiker));
                        hasAddressSelf = true;
                    }
                    else
                    {
                        txHeader.insert(WALLET_NAME_KEY, toMatch.captured(4));
                        txHeader.insert(VALUE_KEY, toMatch.captured(1));
                        txHeader.insert(TOKEN_KEY, getTicker(tiker));
                    }

                    continue;
                }

                auto feeMatch = REGULAR_MEMPOOL_FEE.match(str);
                if(feeMatch.hasMatch())
                {
                    // 1 - conins
                    // 3 - ticker
                    if(feeMatch.captured(3) != "(null)")
                    {
                        txHeader.insert(FEE_KEY, !direction ? feeMatch.captured(1) : "0.0");
                        txHeader.insert(FEE_TOKEN_KEY, feeMatch.captured(3));
                    }
                    continue;
                }

                auto changeMatch = REGULAR_MEMPOOL_CHANGE.match(str);
                if(changeMatch.hasMatch())
                {
                    QString tiker = changeMatch.captured(3);
                    if(tiker.isEmpty() || isAnstake)
                    {
                        continue;
                    }
                    if(tiker[0] == "m")
                    {
                        txHeader.insert(M_VALUE_KEY, changeMatch.captured(1));
                        txHeader.insert(M_TOKEN, tiker);
                        txHeader.insert(M_DIRECTION_KEY, "from");
                    }
//                    else if(!txHeader.contains(VALUE_KEY))
//                    {
//                        txHeader.insert(ADDRESS_KEY, walletName);
//                        txHeader.insert(VALUE_KEY, changeMatch.captured(1));
//                        txHeader.insert(TOKEN_KEY, tiker);
//                    }
                    continue;
                }
            }

            if(hasAddressSelf)
            {
                txHistory.append(txHeader);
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

DapGetAllWalletHistoryCommand::NetCommissionInfo DapGetAllWalletHistoryCommand::parseNetCommissionInfo(const QString& str)
{
    auto match = REGULAR_NETWORK.match(str);

    if(!match.hasMatch())
    {
        qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the net commision";
        return NetCommissionInfo();
    }
    NetCommissionInfo result;
    result.value = match.captured(1);
    result.tokenName = match.captured(3);
    result.address = match.captured(4);
    return result;
}

DapGetAllWalletHistoryCommand::HistoryData::HistoryData(const QString& status, const QString& value, const QString& token, const QString& direction, const QString& address)
    : status(status), value(value), token(token), direction(direction), address(address)
{}

QDateTime DapGetAllWalletHistoryCommand::convertTimeFromHistory(const QString& a_string)
{
    QRegExp rxTime("([0-9\\s]+) ([A-Za-z]{3}) ([0-9\\:]{8}) ([0-9]{4})");
    rxTime.indexIn(a_string);

    if(!rxTime.cap(0).isEmpty())
    {
        int month = 0;
        for(int index = 0; index < MONTH_LIST.count();index++)
        {
            if(rxTime.cap(2) == MONTH_LIST.at(index))
            {
                month = index+1;
            }
        }
        QDate date(rxTime.cap(5).toInt(),month,rxTime.cap(3).toInt());
        QTime time = QTime::fromString(QString("%1").arg(rxTime.cap(4)),"hh:mm:ss");

        return QDateTime(date,time);
    }
    else
    {
        return QDateTime();
    }

}
