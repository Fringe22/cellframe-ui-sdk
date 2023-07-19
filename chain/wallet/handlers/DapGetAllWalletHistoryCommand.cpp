#include "DapGetAllWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetAllWalletHistoryCommand::DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    feeFlags = {"DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE",
                "DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE_STAKE"};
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
            feeFlags.insert(feeAddr);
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


                        if (feeFlags.contains(match.captured(6)))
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

            //get mempool
//            QString command_mempool = QString("%1 mempool_list -net %2 -w %3 -chain main ").arg(m_sCliPath)
//                    .arg(net).arg(walletName);
////            QString command_mempool = QString("%1 mempool_list -net %2 -addr %3").arg(m_sCliPath)
////                    .arg(networkinfo.at(0)).arg(networkinfo.at(1));
//            QString mempool_result = requestToNode(command_mempool);

//            QStringList mempoolList = mempool_result.split("hash ");

//            if(mempoolList.first().contains("Removed 0 records"))
//                mempoolList.removeFirst();

//            for(const QString &str : qAsConst(mempoolList))
//            {
//                if(str.contains(walletAddr))
//                {
//                    QRegularExpression regex(R"((.+)\n TS Created: (.+))");
//                    QRegularExpressionMatch match = regex.match(str);

//                    if(!match.hasMatch())
//                        continue;

//                    QString tx_hash = match.captured(1);
//                    tx_hash = tx_hash.simplified();

//                    if (hashSet.contains(tx_hash))
//                        continue;
//                    else
//                        hashSet.insert(tx_hash);

//                    QJsonObject txHeader;


//                    QDateTime date = QDateTime::fromString(match.captured(2));
//                    qint64 date_to_secs = date.toSecsSinceEpoch();

//                    txHeader.insert("date", date.toString("yyyy-MM-dd"));
//                    txHeader.insert("date_to_secs", QString::number(date_to_secs));
//                    txHeader.insert("tx_status", "PROCESSING");
//                    txHeader.insert("status", "Pending");
//                    txHeader.insert("tx_hash", tx_hash);
//                    txHeader.insert("network", net);
//                    txHeader.insert("wallet_name", walletName);
//                    txHeader.insert("atom", "");

////                    qDebug()<<"------------------- TX PROC HASH " << tx_hash;


//                    QString itemData = str.split("Items:")[1].split("Signature:")[0];

//                    if(itemData.contains("OUT COND:")
//                    && itemData.contains("DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK"))
//                    {
//                        //stake without fee
//                        QRegularExpression regex(R"(value: (.+) )");
//                        QRegularExpressionMatch match = regex.match(itemData);

//                        QRegularExpression regexTicker(R"(ticker: (.+))");
//                        QRegularExpressionMatch matchTicker = regexTicker.match(itemData);

//                        txHeader.insert("value", match.captured(1));
//                        txHeader.insert("fee", "");
//                        txHeader.insert("fee_token", "");
//                        txHeader.insert("token", matchTicker.captured(1));
//                        txHeader.insert("address", "Stake lock");
//                        txHeader.insert("direction", "to");

//                        txHistory.append(txHeader);
//                    }
//                    else
//                    if(itemData.contains("OUT COND:")
//                    && itemData.contains("DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE"))
//                    {
//                        //tx with 1 fee
//                        QStringList data = itemData.split("OUT:");

//                        if(data.length() <=1)
//                            continue;

//                        data.removeFirst();
//                        QRegularExpression regexFee1(R"(Value: (.+) )");
//                        QRegularExpression regexFee2(R"(value: (.+) )");
//                        QRegularExpression regexRcvAddr(R"(Address: (.+))");

//                        QRegularExpressionMatch matchFee1, matchFee2, matchRcvAddr;

//                        if(data.length() == 3)
//                        {
//                            //fee 1
//                            matchFee1 = regexFee1.match(data[1]);
//                            //fee 2
//                            matchFee2 = regexFee2.match(itemData);
//                            //rcv addr
//                            matchRcvAddr = regexRcvAddr.match(data[2]);

//                        }
//                        else if (data.length() == 2)
//                        {
//                            //fee 2
//                            matchFee1 = regexFee1.match(itemData);
//                            //rcv addr
//                            matchRcvAddr = regexRcvAddr.match(data[1]);
//                        }

//                            //value
//                        QRegularExpression regex(R"(Value: (.+) )");
//                        QRegularExpressionMatch match = regex.match(data[0]);

//                            //sender
//                        QRegularExpression regexSenderAddr(R"(Address: (.+))");
//                        QRegularExpressionMatch matchSenderAddr = regexSenderAddr.match(data[0]);

//                            //ticker
//                        QRegularExpression regexTicker(R"(ticker: (.+))");
//                        QRegularExpressionMatch matchTicker = regexTicker.match(itemData);

//                        if(matchSenderAddr.captured(1).simplified() == walletAddr)
//                        {
//                            txHeader.insert("direction", "from");
//                            txHeader.insert("address", matchRcvAddr.captured(1));
//                            txHeader.insert("fee", "0.0");
//                            txHeader.insert("fee_token", "");
//                            txHeader.insert("value", match.captured(1));
//                        }
//                        else
//                        {
//                            txHeader.insert("direction", "to");
//                            txHeader.insert("address", matchSenderAddr.captured(1));
//                            uint256_t sumFee;

//                            if(data.length() == 3)
//                            {
//                                uint256_t fee1 = dap_chain_coins_to_balance(matchFee1.captured(1).toStdString().data());
//                                uint256_t fee2 = dap_chain_coins_to_balance(matchFee2.captured(1).toStdString().data());

//                                SUM_256_256(fee1, fee2, &sumFee);
//                                dap_chain_balance_to_coins(sumFee);
//                            }
//                            else
//                            {
//                                sumFee = dap_chain_coins_to_balance(matchFee1.captured(1).toStdString().data());
//                            }

//                            txHeader.insert("fee", dap_chain_balance_to_coins(sumFee));
//                            txHeader.insert("fee_token", "");


//                            uint256_t value = dap_chain_coins_to_balance(match.captured(1).toStdString().data());

//                            SUM_256_256(value, sumFee, &value);

//                            txHeader.insert("value", dap_chain_balance_to_coins(value));
//                        }

////                        txHeader.insert("value", match.captured(1));
////                        txHeader.insert("fee", matchFee.captured(1));
////                        txHeader.insert("fee_token", "");
//                        txHeader.insert("token", matchTicker.captured(1));

//                        txHistory.append(txHeader);

//                    }else
//                    if(itemData.contains("token_emission"))
//                    {
//                        //emit
//                        QRegularExpression regex(R"(Value: (.+) )");
//                        QRegularExpressionMatch match = regex.match(itemData);

//                        QRegularExpression regexTicker(R"(ticker: (.+))");
//                        QRegularExpressionMatch matchTicker = regexTicker.match(itemData);

//                        txHeader.insert("value", match.captured(1));
//                        txHeader.insert("fee", "");
//                        txHeader.insert("fee_token", "");
//                        txHeader.insert("token", matchTicker.captured(1));
//                        txHeader.insert("address", "emission");
//                        txHeader.insert("direction", "from");

//                        txHistory.append(txHeader);
//                    }
//                }
//            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert("walletName", walletName);
    resultObject.insert("isLastActions", isLastActions);

    if ((tempResult != lastResult) || update || (hashSet != lastHashSet))
    {

//        qDebug()<<"------------------- UPDATE DATA";

        lastResult = tempResult;
        lastHashSet = hashSet;

        QJsonDocument docResult;
//        docResult.setArray(txHistory);
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    else
        return QVariant(QString("isEqual"));

}
