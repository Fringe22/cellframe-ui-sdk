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

            // GET HISTORY
            QVariant v_result = cmdList->getTXHistory(net, walletName);

            // check is it json
            QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
            if(jsonResult.isNull()) break;
            QJsonObject objResult = jsonResult.object();

            // json
            if(objResult["result"].isObject() || objResult["result"].isArray()) {
                qWarning() << "NEED JSON PARSING";

                break;
            }

            // string
            QString result = objResult["result"].toString();
            tempResult.append(result);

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

                        if(isStateLock)
                        {
                            txHeader.insert("value", dataTransaction[typeHistoryData::STATE_LOCK].value);
                            txHeader.insert("token", dataTransaction[typeHistoryData::STATE_LOCK].token);
                            txHeader.insert("address", "Stake lock");
                            txHeader.insert("status", getStatus(dataTransaction[typeHistoryData::STATE_LOCK].status));
                            txHeader.insert("direction", dataTransaction[typeHistoryData::STATE_LOCK].direction);
                        }

                        if(isNet)
                        {
                            txHeader.insert("fee_net", dataTransaction[typeHistoryData::NET].value);
                        }

                        if(isValidator)
                        {
                            txHeader.insert("fee_token", dataTransaction[typeHistoryData::VALIDATOR].token);
                            txHeader.insert("fee", dataTransaction[typeHistoryData::VALIDATOR].value);
                        }

                        if(isValidator && !isStateLock && !isEmission && !isNullAddr && !isBase && !isServicePay)
                        {
                            txHeader.insert("status", "Unknown");
                        }
                        else if(isEmission && isStateLock)
                        {
                            txHeader.insert("m_value", dataTransaction[typeHistoryData::EMISSION].value);
                            txHeader.insert("m_direction", dataTransaction[typeHistoryData::EMISSION].direction);
                            txHeader.insert("m_token", dataTransaction[typeHistoryData::EMISSION].token);
                        }
                        else if (!isBase && isEmission)
                        {
                            txHeader.insert("value", dataTransaction[typeHistoryData::EMISSION].value);
                            txHeader.insert("direction", dataTransaction[typeHistoryData::EMISSION].direction);
                            txHeader.insert("address", "emission");
                            txHeader.insert("token", dataTransaction[typeHistoryData::EMISSION].token);
                            txHeader.insert("status", getStatus(dataTransaction[typeHistoryData::EMISSION].status));
                        }

                        if(isServicePay)
                        {
                            txHeader.insert("value", dataTransaction[typeHistoryData::SOME_SERVICE_PAY].value);
                            txHeader.insert("token", dataTransaction[typeHistoryData::SOME_SERVICE_PAY].token);
                            txHeader.insert("address", TYPES_SERVICE_TRANSACTION[dataTransaction[typeHistoryData::SOME_SERVICE_PAY].address]);
                            txHeader.insert("status", getStatus(dataTransaction[typeHistoryData::SOME_SERVICE_PAY].status));
                            txHeader.insert("direction", dataTransaction[typeHistoryData::SOME_SERVICE_PAY].direction);
                        }

                        if(!isBase && !isEmission && !isStateLock && isNullAddr)
                        {
                            txHeader.insert("value", dataTransaction[typeHistoryData::NULL_ADDR].value);
                            txHeader.insert("direction", dataTransaction[typeHistoryData::NULL_ADDR].direction);
                            txHeader.insert("token", dataTransaction[typeHistoryData::NULL_ADDR].token);
                            txHeader.insert("status", getStatus(dataTransaction[typeHistoryData::NULL_ADDR].status));
                        }
                        if(!isBase && !isEmission && isStateLock && isNullAddr)
                        {
                            txHeader.insert("m_value", dataTransaction[typeHistoryData::NULL_ADDR].value);
                            txHeader.insert("m_direction", dataTransaction[typeHistoryData::NULL_ADDR].direction);
                            txHeader.insert("m_token", dataTransaction[typeHistoryData::NULL_ADDR].token);
                        }

                        if(isBase)
                        {
                            txHeader.insert("status", getStatus(dataTransaction[typeHistoryData::BASE].status));
                            txHeader.insert("value", dataTransaction[typeHistoryData::BASE].value);
                            txHeader.insert("address", dataTransaction[typeHistoryData::BASE].address);
                            txHeader.insert("direction", dataTransaction[typeHistoryData::BASE].direction);
                            txHeader.insert("token", dataTransaction[typeHistoryData::BASE].token);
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
                            if(!match.hasMatch())
                            {
                                continue;
                            }
                            HistoryData data(match.captured(1), match.captured(2), match.captured(4), match.captured(5), match.captured(6));
                             // Validator commission
                            if(match.captured(6).contains(TYPE_COMMISSION))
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

            auto mempoolList = mempoolToActualData(cmdList->getListMempool(net, walletName));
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
                    // for service pay
                    else if(item.contains(SUBTYPE) && TYPES_SERVICE_TRANSACTION.keys().contains(item[SUBTYPE]))
                    {
                        txHeader.insert("address", TYPES_SERVICE_TRANSACTION[item[SUBTYPE]]);
                        txHeader.insert("value", getNormalValue(item[VALUE]));
                        if(item.contains(TOKEN))
                        {
                            txHeader.insert("token", item[TOKEN]);
                        }
                        isSetValue = true;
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

QList<DapGetAllWalletHistoryCommand::MempoolInfo> DapGetAllWalletHistoryCommand::mempoolToActualData(const QVariant& v_mempool)
{ 
    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_mempool);
    if(jsonResult.isNull()) return {};
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return {};
    }

    // string
    QString mempool = objResult["result"].toString();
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

DapGetAllWalletHistoryCommand::NetCommissionInfo DapGetAllWalletHistoryCommand::parseNetCommissionInfo(const QVariant& v_str)
{
    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_str);
    if(jsonResult.isNull()) return NetCommissionInfo();
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return NetCommissionInfo();
    }

    // string
    QString str = objResult["result"].toString();
    str.remove("\r"); // need only for cli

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

DapGetAllWalletHistoryCommand::HistoryData::HistoryData(const QString& status, const QString& value, const QString& token, const QString& direction, const QString& address)
    : status(status), value(value), token(token), direction(direction), address(address)
{}
