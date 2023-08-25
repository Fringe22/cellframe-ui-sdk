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
    QVariantList params = args.toList();

    QJsonArray txHistory;
    QString tempResult;

    QString walletName = params[0].toString();
    bool update = params[1].toBool();
    bool isLastActions = params[2].toBool();

    QSet<QString> hashSet;

    QString command = QString("%1 net list").arg(m_sCliPath);

    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qDebug() << "result:" << result.simplified();

    QStringList netList;

    if (!result.contains("Socket connection err") &&
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove('\r');
        result.remove('\t');
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
            netList = result.split('\n', QString::SkipEmptyParts);
    }
    else
        qWarning() << "Net list ERROR! Result:" << result;

    for (const QString &net : qAsConst(netList))
    {
        QString walletAddr = "";
        if (!walletName.isEmpty())
        {
            QString commndNetCommission = QString("%1 net -net %2 get fee ").arg(m_sCliPath).arg(net);
            qInfo() << "command:" << commndNetCommission;
            QString commndNetResult = requestToNode(commndNetCommission);
            auto netInfo = parseNetCommissionInfo(commndNetResult);

            QString command = QString("%1 tx_history -net %2 -w %3").arg(m_sCliPath)
                    .arg(net).arg(walletName);
            qInfo() << "command:" << command;
            QString result = requestToNode(command);

            tempResult.append(result);

// GET HISTORY
            /// date            - date transaction
            /// date_to_secs    - time transaction
            /// tx_hash
            /// tx_status
            /// status
            /// network
            /// wallet_name
            /// atom
            /// fee             - commission
            /// fee_net         - commission for network
            /// fee_token       - token type for fee
            /// m_value
            /// m_token
            /// direction
            /// value
            /// token            - token type
            /// address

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

                auto historyList = result.split("\n");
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

                    struct historyData
                    {
                        QString status = "";
                        QString value = "";
                        QString token = "";
                        QString direction = "";
                        QString address = "";
                    };

                    QMap<typyHistoryData, historyData> dataTransaction;

                    auto setData = [&txHeader, &dataTransaction, getStatus](){
                        bool isStateLock = dataTransaction.contains(typyHistoryData::STATE_LOCK);
                        bool isValidator = dataTransaction.contains(typyHistoryData::VALIDATOR);
                        bool isNet = dataTransaction.contains(typyHistoryData::NET);
                        bool isEmission = dataTransaction.contains(typyHistoryData::EMISSION);
                        bool isNullAddr = dataTransaction.contains(typyHistoryData::NULL_ADDR);
                        bool isBase = dataTransaction.contains(typyHistoryData::BASE);


                        if(isStateLock)
                        {
                            txHeader.insert("value", dataTransaction[typyHistoryData::STATE_LOCK].value);
                            txHeader.insert("address", "Stake lock");
                            txHeader.insert("status", getStatus(dataTransaction[typyHistoryData::STATE_LOCK].status));
                            txHeader.insert("direction", dataTransaction[typyHistoryData::STATE_LOCK].direction);
                        }

                        if(isNet)
                        {
                            txHeader.insert("fee_net", dataTransaction[typyHistoryData::NET].value);
                        }

                        if(isValidator)
                        {
                            txHeader.insert("fee_token", dataTransaction[typyHistoryData::VALIDATOR].token);
                            txHeader.insert("fee", dataTransaction[typyHistoryData::VALIDATOR].value);
                        }

                        if(isEmission && isStateLock)
                        {
                            txHeader.insert("m_value", dataTransaction[typyHistoryData::EMISSION].value);
                            txHeader.insert("m_direction", dataTransaction[typyHistoryData::EMISSION].direction);
                            txHeader.insert("m_token", dataTransaction[typyHistoryData::EMISSION].token);
                        }
                        else if (!isBase && isEmission)
                        {
                            txHeader.insert("value", dataTransaction[typyHistoryData::EMISSION].value);
                            txHeader.insert("direction", dataTransaction[typyHistoryData::EMISSION].direction);
                            txHeader.insert("address", "emission");
                            txHeader.insert("token", dataTransaction[typyHistoryData::EMISSION].token);
                            txHeader.insert("status", getStatus(dataTransaction[typyHistoryData::EMISSION].status));
                        }

                        if(!isBase && !isEmission && !isStateLock && isNullAddr)
                        {
                            txHeader.insert("value", dataTransaction[typyHistoryData::NULL_ADDR].value);
                            txHeader.insert("direction", dataTransaction[typyHistoryData::NULL_ADDR].direction);
                            txHeader.insert("token", dataTransaction[typyHistoryData::NULL_ADDR].token);
                            txHeader.insert("status", getStatus(dataTransaction[typyHistoryData::NULL_ADDR].status));
                        }

                        if(isBase)
                        {
                            txHeader.insert("status", getStatus(dataTransaction[typyHistoryData::BASE].status));
                            txHeader.insert("value", dataTransaction[typyHistoryData::BASE].value);
                            txHeader.insert("address", dataTransaction[typyHistoryData::BASE].address);
                            txHeader.insert("direction", dataTransaction[typyHistoryData::BASE].direction);
                            txHeader.insert("token", dataTransaction[typyHistoryData::BASE].token);
                        }

                        dataTransaction.clear();
                    };

                    for(int i = 0; i < size; i++)
                    {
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

                            txHeader.insert("tx_status", match.captured(1));
                            txHeader.insert("tx_hash", match.captured(2));
                            txHeader.insert("atom", match.captured(3));
                            txHeader.insert("network", net);
                            txHeader.insert("wallet_name", walletName);
                            txHeader.insert("emission_token", "");
                            txHeader.insert("emission_value", "");
                            txHeader.insert("value", "0.0");
                            txHeader.insert("token", netInfo.tokenName);
                            txHeader.insert("fee_token", netInfo.tokenName);
                            txHeader.insert("fee", "0.0");
                            txHeader.insert("fee_net", "0.0");
                            txHeader.insert("m_value", "0.0");

                            // The next line contains the date, so we immediately go there
                            QDateTime date = QDateTime::fromString(historyList[++i]);
                            qint64 dateToSecs = date.toSecsSinceEpoch();
                            txHeader.insert("date", date.toString("yyyy-MM-dd"));
                            txHeader.insert("date_to_secs", QString::number(dateToSecs));
                            continue;
                        }
                        if(historyList[i].contains(REGULAR_HISTORY_INFO_TR) && !isHashDouble)
                        {
                            QRegularExpressionMatch match = REGULAR_HISTORY_INFO_TR.match(historyList[i]);

                             // Validator commission
                            if(match.captured(6).contains(TYPE_COMMISSION))
                            {
                                if(!dataTransaction.contains(typyHistoryData::VALIDATOR))
                                {
                                    dataTransaction.insert(typyHistoryData::VALIDATOR, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                }
                            }
                            else if (match.captured(6).contains(TYPE_M_TRANSACTION))
                            {
                                if(!dataTransaction.contains(typyHistoryData::STATE_LOCK))
                                {
                                    dataTransaction.insert(typyHistoryData::STATE_LOCK, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                }
                            }
                            else if (match.captured(6).contains(REGULAR_WALLET_ADDRESS))
                            {
                                // Network commission
                                if(match.captured(6) == netInfo.address)
                                {
                                    if(!dataTransaction.contains(typyHistoryData::NET))
                                    {
                                        dataTransaction.insert(typyHistoryData::NET, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                    }
 //                                   txHeader.insert("fee_net", match.captured(2));
                                }
                                else
                                {
                                    if(!dataTransaction.contains(typyHistoryData::BASE))
                                    {
                                        dataTransaction.insert(typyHistoryData::BASE, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                    }
                                }
                            }
                            else if (match.captured(6) == "null")
                            {
                                if(!dataTransaction.contains(typyHistoryData::NULL_ADDR))
                                {
                                    dataTransaction.insert(typyHistoryData::NULL_ADDR, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                }
                            }
                            else if (match.captured(6) == "emission")
                            {
                                if(!dataTransaction.contains(typyHistoryData::EMISSION))
                                {
                                    dataTransaction.insert(typyHistoryData::EMISSION, {match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6)});
                                }
                            }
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

            /// date            - date transaction
            /// date_to_secs    - time transaction
            /// tx_hash
            /// tx_status
            /// status
            /// network
            /// wallet_name
            /// atom
            /// fee             - commission
            /// fee_net         - commission for network
            /// fee_token       - token type for fee
            /// m_value
            /// m_token
            /// direction
            /// value
            /// token            - token type
            /// address


            QString commandMempool = QString("%1 mempool_list -net %2 -w %3 -chain main ").arg(m_sCliPath)
                    .arg(net).arg(walletName);

            auto mempoolList = mempoolToActualData(requestToNode(commandMempool));
            for(auto& trans: mempoolList){
                if(hashSet.contains(trans.hash))
                {
                    continue;
                }
                else
                {
                    hashSet.insert(trans.hash);
                }

                QJsonObject txHeader;

                QDateTime date = QDateTime::fromString(trans.ts_created);
                qint64 date_to_secs = date.toSecsSinceEpoch();

                txHeader.insert("date", date.toString("yyyy-MM-dd"));
                txHeader.insert("date_to_secs", QString::number(date_to_secs));
                txHeader.insert("tx_hash", trans.hash);
                txHeader.insert("tx_status", "PROCESSING");
                txHeader.insert("status", "Pending");
                txHeader.insert("network", net);
                txHeader.insert("wallet_name", walletName);
                txHeader.insert("atom", "");
                txHeader.insert("fee", "0.0");
                txHeader.insert("fee_net", "0.0");
                txHeader.insert("token", netInfo.tokenName);
                txHeader.insert("fee_token", netInfo.tokenName);
                txHeader.insert("m_value", "0.0");

                bool isSetValue = false;
                bool hasAddressSelf = false;
                bool isStack = false;

                QString senderAddr;

                /// An additional bypass of the block was made to search for the sender.
                ///  Just in case the output signature changes
                for(auto& item: trans.items){
                    if(item.contains(SENDER_ADDR))
                    {
                        senderAddr = item[SENDER_ADDR];
                        break;
                    }
                }

                txHeader.insert("direction", walletAddr == senderAddr ? "from" : "to");

                for(auto& item: trans.items){

                    QString itemAddress = "";

                    if(item.contains(HEADER_ADDRESS_MEMPOOL)){
                        itemAddress = item[HEADER_ADDRESS_MEMPOOL];
                    }
                    else if(item.contains(HEADER_ADDRESS_MEMPOOL_ALT)){
                        itemAddress = item[HEADER_ADDRESS_MEMPOOL_ALT];
                    }
                    if( walletAddr == itemAddress){
                        hasAddressSelf = true;
                    }

                    if(senderAddr == itemAddress) continue;

                    if(item.contains(SUBTYPE) && item[SUBTYPE] == TYPE_COMMISSION ){
                        txHeader.insert("fee", getNormalValue(item[VALUE]));
                        if(item.contains(TOKEN))
                        {
                            txHeader.insert("fee_token", item[TOKEN]);
                        }
                    }
                    // Network commission
                    else if(netInfo.address == itemAddress){
                        txHeader.insert("fee_net", getNormalValue(item[VALUE]));
                    }
                    else if(item.contains(SUBTYPE) && item[SUBTYPE] == TYPE_M_TRANSACTION){
                        txHeader.insert("address", "Stake lock");
                        txHeader.insert("value", getNormalValue(item[VALUE]));
                        if(item.contains(TOKEN))
                        {
                            txHeader.insert("token", item[TOKEN]);
                        }
                        isSetValue = true;
                        isStack = true;
                    }
                    else if(isStack && item.contains(TOKEN) && "m" + netInfo.tokenName == item[TOKEN]){
                        txHeader.insert("m_value", getNormalValue(item[VALUE]));
                        txHeader.insert("m_direction", "from");
                        txHeader.insert("m_token", item[TOKEN]);
                    }
                    // Target translation
                    else if(!isSetValue && !itemAddress.isEmpty() ) {

                        txHeader.insert("address", itemAddress);
                        txHeader.insert("value", getNormalValue(item[VALUE]));
                        if(item.contains(TOKEN))
                        {
                           txHeader.insert("token", item[TOKEN]);
                        }
                        isSetValue = true;
                    }
                }

                if(hasAddressSelf){
                    if(txHeader.value("direction") == "from")
                    {
                        txHeader.insert("fee", "0.0");
                    }
                    txHistory.append(std::move(txHeader));
                }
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

QList<DapGetAllWalletHistoryCommand::MempoolInfo> DapGetAllWalletHistoryCommand::mempoolToActualData(const QString& mempool)
{
    if(mempool.isEmpty()){
        return {};
    }

    QStringList stringsMempool = mempool.split("\n");
    QList<MempoolInfo> result = {};

    MempoolInfo info;
    bool toFill = false;
    QString nameHeader = "";
    QMap<QString,QString> tmpInfoItem;

    for(int i = 0; i < stringsMempool.size(); i++) {

        if(i == stringsMempool.size() - 1 && !info.hash.isEmpty())
        {
            result.push_back(info);
        }

        if(stringsMempool[i].isEmpty()){
            continue;
        }

        QString str = stringsMempool[i];

        str = str.trimmed();

        // We find the key string,
        // now it is a hash at the beginning of the string.
        // And we continue to fill either to the end or to the next hash
        // FORMAT: 0x9D37C1C7A22297F70000CCC039CFBF6C00C665B30597525E8388FC91ECC8C4AB: type_id=DATUM_TX ticker=CELL data_size=3926 ts_create=Thu Jul 13 18:57:52 2023
        if(str.contains(REGULAR_SPLIT))
        {
            if(!info.hash.isEmpty())
            {
                result.push_back(info);
            }
            info = MempoolInfo();

            auto firstList = str.split(": ");

            if(firstList.size() != 2 )
            {
                qWarning() << "[DapGetAllWalletHistoryCommand] Apparently the signature of the responses to start the transaction has changed";

                QRegularExpressionMatch match = REGULAR_SPLIT.match(str);
                info.hash = match.captured(1);
                continue;
            }

            info.hash = firstList[0];

            auto secondList = firstList[1].split(" ");
            for(QString& strHash: secondList)
            {
                auto strHashList = strHash.split("=");
                if(strHashList.size() != 2)
                {
                    continue;
                }

                if(strHashList[0] == "ts_create")
                {
                    continue;
                }

                info.mainInfo.insert(strHashList[0],strHashList[1]);
            }
            continue;
        }

        if(str.contains(REGULAR_TX_CREATED))
        {
            auto match = REGULAR_TX_CREATED.match(str);
            info.ts_created = match.captured(1);
            continue;
        }

        auto itemList = str.split(":");
        if(itemList.size() == 2){
            if(itemList[1].isEmpty())
            {
                if(_itemLookingFor.contains(itemList[0]))
                {
                    if(toFill){
                        info.items.push_back(tmpInfoItem);
                        tmpInfoItem.clear();
                        nameHeader.clear();
                    }
                    nameHeader = itemList[0];
                    toFill = true;
                }
                else if(!_itemIgnoredLookingFor.contains(itemList[0]))
                {
                    if(toFill)
                    {
                        info.items.push_back(tmpInfoItem);
                        tmpInfoItem.clear();
                        nameHeader.clear();
                        toFill = false;
                    }
                }
                continue;
            }
            else
            {
                if(!toFill)
                {
                    continue;
                }
                tmpInfoItem.insert(itemList[0].trimmed().toLower(), itemList[1].trimmed());
            }
        }
    }

    return result;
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

QString DapGetAllWalletHistoryCommand::getNormalValue(const QString& val)
{
    auto valueList = val.split(" ");
    if(valueList.size() != 2)
    {
        qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the token value";
    }
    return valueList[0].trimmed();
}
