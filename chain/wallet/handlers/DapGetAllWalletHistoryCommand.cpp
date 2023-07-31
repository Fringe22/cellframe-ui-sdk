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

//    qDebug() << "DapGetAllWalletHistoryCommand::respondToClient"; // << arg1.toString();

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
            QString command = QString("%1 tx_history -net %2 -w %3").arg(m_sCliPath)
                    .arg(net).arg(walletName);
            qInfo() << "command:" << command;
            QString result = requestToNode(command);

            tempResult.append(result);
//            qDebug() << "result:" << result;

            //----get fee addr
            command = QString("%1 net -net %2 get fee").arg(m_sCliPath)
                                  .arg(net);
            qInfo() << "command:" << command;
            QString getFee = requestToNode(command);

            QRegularExpression regularFeeAddr(
                R"(Addr: (.+))");
            QRegularExpressionMatch matchFeeAddr = regularFeeAddr.match(getFee);
            QString feeAddr = matchFeeAddr.captured(1).simplified();
            _feeFlags.insert(feeAddr);
            //-----

            if(!result.isEmpty())
            {
//                QRegularExpression regular(R"(^(\S+) TX hash (\S+) (.+)\n\t(.+)(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?)", QRegularExpression::MultilineOption);
                QRegularExpression regularAddr(R"(History for addr (\S+):)");
                QRegularExpressionMatch matchAddr = regularAddr.match(result);
                if (!matchAddr.hasMatch()){qWarning() << "Can't parse addr" << result;}
                else walletAddr = matchAddr.captured(1);

                QRegularExpression regular(
                    R"(^(\S+) TX hash (\S+) with atom (.+) (\(.+\)) \r?\n\t(.+)\r?\n\t)", QRegularExpression::MultilineOption);

                QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

                while (matchItr.hasNext())
                {
                    /*
                     * * ---- header block ----
                     * 1 - tx_status (ACCEPTED | DECLINED)
                     * 2 - tx_hash
                     * 3 - atom
                     * 4 - network
                     * 5 - wallet_name
                     * 6 - date
                     * 7 - date_to_secs
                     * 8 - address
                     * 9 - status
                     * 10 - value
                     * 11 - token
                     * 12 - direction
                     * 13 - fee
                     */
                    QRegularExpressionMatch match = matchItr.next();

                    QString tx_hash = match.captured(2);
                    tx_hash = tx_hash.simplified();

                    if (hashSet.contains(tx_hash))
                        continue;
                    else
                        hashSet.insert(tx_hash);

//                    QJsonArray historyObj;
                    QJsonObject txHeader;

                    QDateTime date = QDateTime::fromString(match.captured(5));
                    qint64 date_to_secs = date.toSecsSinceEpoch();

                    txHeader.insert("tx_status", match.captured(1));
                    txHeader.insert("tx_hash", tx_hash);
                    txHeader.insert("atom", match.captured(3));
                    txHeader.insert("network", net);
                    txHeader.insert("wallet_name", walletName);
                    txHeader.insert("date", date.toString("yyyy-MM-dd"));
                    txHeader.insert("date_to_secs", QString::number(date_to_secs));

                    int posDataBegin = match.capturedEnd();
                    int posDataEnd = result.indexOf("TX hash", posDataBegin);

                    if (posDataEnd < 0)
                        posDataEnd = result.length();

                    QString data = result.mid(posDataBegin-2,
                                              posDataEnd - posDataBegin + 2);

                    QRegularExpression regularData(
                    R"(\r?\n\t(recv|send) (\S+) \((\S+)\) (\S+) (\S+) (\S+))", QRegularExpression::MultilineOption);

                    QRegularExpressionMatchIterator matchItrData = regularData.globalMatch(data);

//                    qlonglong fee = 0;

//                    qlonglong value = 0;

                    uint256_t fee = dap_cvt_str_to_uint256("0");
                    uint256_t value = dap_cvt_str_to_uint256("0");
                    QString value_str = "";
                    QString feeToken = "";

                    bool headerFlag = false;

                    txHeader.insert("emission_token", "");
                    txHeader.insert("emission_value", "");

                    while (matchItrData.hasNext())
                    {
                        QRegularExpressionMatch match = matchItrData.next();


                        if (_feeFlags.contains(match.captured(6)))
                        {

                            if(match.captured(1) != "send")
                            {
                                txHeader.insert("address", match.captured(6));
                                txHeader.insert("status", match.captured(1) == "send" ? "Sent" : "Received");
                                //                            txHeader.insert("value", match.captured(2));
                                txHeader.insert("token", match.captured(4));
                                txHeader.insert("direction", match.captured(5));
                                //                            value = match.captured(2).toLongLong();
                                value_str = match.captured(2);
                                QString buff = match.captured(3);
                                value = dap_cvt_str_to_uint256(buff.toStdString().data());
                            }
                            else
                            {
                                QString buff = match.captured(3);
                                SUM_256_256(fee,
                                    dap_cvt_str_to_uint256(buff.toStdString().data()),
                                    &fee);
                                feeToken = match.captured(4);
                            }
                        }
                        else
                        {
                            if(!headerFlag)
                            {
                                txHeader.insert("address", match.captured(6));
                                txHeader.insert("status", match.captured(1) == "send" ? "Sent" : "Received");
    //                            txHeader.insert("value", match.captured(2));
                                txHeader.insert("token", match.captured(4));
                                txHeader.insert("direction", match.captured(5));
    //                            value = match.captured(2).toLongLong();
                                value_str = match.captured(2);
                                QString buff = match.captured(3);
                                value = dap_cvt_str_to_uint256(buff.toStdString().data());
                                headerFlag = true;
                            }
                            else if(match.captured(6) == "emission")
                            {
                                QString buff = match.captured(3);
                                txHeader.insert("emission_token", match.captured(4));
                                txHeader.insert("emission_value", dap_chain_balance_to_coins(
                                                                      dap_cvt_str_to_uint256(buff.toStdString().data()))
                                                                    );
                            }
                            else
                                qDebug()<<"Other tx data: " << match.captured(0).simplified();
                        }
                    }

                    SUM_256_256(value, fee, &value);

                    txHeader.insert("value", dap_chain_balance_to_coins(value));
                    txHeader.insert("fee", dap_chain_balance_to_coins(fee));
                    txHeader.insert("fee_token", feeToken);
//                    txHeader.insert("value", QString::number(value+fee));
//                    txHeader.insert("fee", QString::number(fee));

//                    qDebug() << "txHeader" << txHeader;

//                    historyObj.append(txHeader);

                    txHistory.append(txHeader);
//                    txHistory.prepend(txHeader);
                }
            }


            if(walletAddr.isEmpty()) continue;

            // get mempool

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
            /// m_value
            /// direction
            /// value
            /// token            - token type


            QString commandMempool = QString("%1 mempool_list -net %2 -w %3 -chain main ").arg(m_sCliPath)
                    .arg(net).arg(walletName);

            QString commndNetCommission = QString("%1 net -net %2 get fee ").arg(m_sCliPath).arg(net);
            QString commndNetResult = requestToNode(commndNetCommission);
            auto netInfo = parseNetCommissionInfo(commndNetResult);
            auto mempoolList = mempoolToActualData(requestToNode(commandMempool));

            for(auto& trans: mempoolList){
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
                txHeader.insert("token", netInfo.tokenName);

                bool isSetValue = false;
                bool hasAddressSelf = false;
                bool isStack = false;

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

                    if(item.contains(SUBTYPE) && item[SUBTYPE] == TYPE_COMMISSION ){
                        txHeader.insert("fee", getNormalValue(item[VALUE]));
                    }
                    // Network commission
                    else if(netInfo.address == itemAddress){
                        txHeader.insert("fee_net", getNormalValue(item[VALUE]));
                    }
                    else if(item.contains(SUBTYPE) && item[SUBTYPE] == TYPE_M_TRANSACTION){
                        txHeader.insert("direction", "from");
                        txHeader.insert("value", getNormalValue(item[VALUE]));
                        isSetValue = true;
                        isStack = true;
                    }
                    if(isStack && item.contains(TOKEN) && "m" + netInfo.tokenName == item[TOKEN]){
                        txHeader.insert("m_value", getNormalValue(item[VALUE]));
                    }
                    // Target translation
                    else if(!isSetValue && item.contains(HEADER_ADDRESS_MEMPOOL)) {
                        QString direction = walletAddr == item[HEADER_ADDRESS_MEMPOOL] ?
                                                "from" : "to";
                        txHeader.insert("direction", direction);
                        txHeader.insert("value", getNormalValue(item[VALUE]));

                        isSetValue = true;
                    }
                }

                if(hasAddressSelf){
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

//        qDebug()<<"------------------- UPDATE DATA";

        _lastResult = tempResult;
        _lastHashSet = hashSet;

        QJsonDocument docResult;
//        docResult.setArray(txHistory);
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
        if(stringsMempool[i].isEmpty()){
            continue;
        }

        QString str = stringsMempool[i];

        str = str.trimmed();

        // We find the key string,
        // now it is a hash at the beginning of the string.
        // And we continue to fill either to the end or to the next hash
        if(str.contains(REGULAR_SPLIT)){
            if(!info.hash.isEmpty()){
                result.push_back(info);
            }
            info = MempoolInfo();

            auto firstList = str.split(": ");

            if(firstList.size() != 2 ){

                qWarning() << "[DapGetAllWalletHistoryCommand] Apparently the signature of the responses to start the transaction has changed";

                QRegularExpressionMatch match = REGULAR_SPLIT.match(str);
                info.hash = match.captured(1);
                continue;
            }

            info.hash = firstList[0];

            auto secondList = firstList[1].split(" ");
            for(const QString& strHash: secondList){
                auto strHashList = strHash.split("=");
                if(strHashList.size() != 2){
                    continue;
                }

                if(strHashList[0] == "ts_create"){
                    continue;
                }

                info.mainInfo.insert(strHashList[0],strHashList[1]);
            }
            continue;
        }

        if(str.contains(REGULAR_TX_CREATED)){
            auto listCreated = str.split(": ");
            QString time = "";
            if(listCreated.size() !=2){
                qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the creation time";
            }
            else {
                time = listCreated[1];
            }
            info.ts_created = time;
            continue;
        }

        auto itemList = str.split(":");
        if(itemList.size() == 2){
            if(itemList[1].isEmpty()){
                if(_itemLookingFor.contains(itemList[0])){
                    if(toFill){
                        info.items.insert(nameHeader.trimmed(),tmpInfoItem);
                        tmpInfoItem.clear();
                        nameHeader.clear();
                    }
                    nameHeader = itemList[0];
                    toFill = true;
                }
                else if(!_itemIgnoredLookingFor.contains(itemList[0])){
                    if(toFill){
                        info.items.insert(nameHeader.trimmed(),tmpInfoItem);
                        tmpInfoItem.clear();
                        nameHeader.clear();
                        toFill = false;
                    }
                }
                continue;
            }
            else {
                if(!toFill) {
                    continue;
                }
                tmpInfoItem.insert(itemList[0].trimmed().toLower(), itemList[1].trimmed());
            }
        }

        if(i == stringsMempool.size() - 1 && !info.hash.isEmpty()){
                result.push_back(info);
        }
    }

    return result;
}

DapGetAllWalletHistoryCommand::NetCommissionInfo DapGetAllWalletHistoryCommand::parseNetCommissionInfo(const QString& str)
{
    auto strList = str.split("\n");
    NetCommissionInfo result;
    for(auto& item: strList){
        item = item.trimmed();
        if(item.contains(REGULAR_NETWORK)){
            auto netList = item.split(" ");
            if(netList.size() != 6){
                qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the net commision";
                return NetCommissionInfo();
            }
            result.value = netList[1].trimmed();
            result.tokenName = netList[3].trimmed();
            if(netList[4].trimmed() != HEADER_ADDRESS_FOR_NET){
                qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the address net commision";
                return NetCommissionInfo();
            }
            result.address = netList[5].trimmed();
            return result;
        }
    }
    return NetCommissionInfo();
}

QString DapGetAllWalletHistoryCommand::getNormalValue(const QString& val)
{
    auto valueList = val.split(" ");
    if(valueList.size() != 2){
        qWarning() << "[DapGetAllWalletHistoryCommand] There may have been changes in the signature for the token value";
    }
    return valueList[0].trimmed();
}
