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
QVariant DapGetAllWalletHistoryCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

//    qDebug() << "DapGetAllWalletHistoryCommand::respondToClient"; // << arg1.toString();

    QJsonArray txHistory;

    QStringList networks = arg1.toStringList().first().split("/");

    QString tempResult;

    bool update = arg1.toStringList()[1] == "true";

    bool isLastActions = arg1.toStringList()[2] == "true";

//    qDebug() << "isLastActions" << isLastActions;

/*    qint64 lastTime = 0;
    QString lastDate = "";

    qint64 prevTime = 0;
    QString prevDate = "";*/

    QString walletName = "";

    QSet<QString> hashSet;

    for (QString str : networks)
    {
        QStringList networkinfo = str.split(":");

        if (networkinfo.size() == 2)
        {
            QString command = QString("%1 tx_history -net %2 -w %3").arg(m_sCliPath)
                    .arg(networkinfo.at(0)).arg(networkinfo.at(1));
//            qInfo() << "command:" << command;
            QString result = requestToNode(command);

            tempResult.append(result);

            walletName = networkinfo.at(1);

//            qInfo() << "result:" << result;

            if(!result.isEmpty())
            {
//                QRegularExpression regular(R"(^(\S+) TX hash (\S+) (.+)\n\t(.+)(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+))?)", QRegularExpression::MultilineOption);
                QRegularExpression regular(
                    R"(^(\S+) TX hash (\S+) (.+)\n\t(.+)\n\t)", QRegularExpression::MultilineOption);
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

                    if (hashSet.contains(tx_hash))
                        continue;
                    else
                        hashSet.insert(tx_hash);

//                    QJsonArray historyObj;
                    QJsonObject txHeader;

                    QDateTime date = QDateTime::fromString(match.captured(4));

                    qint64 date_to_secs = date.toSecsSinceEpoch();

                    txHeader.insert("tx_status", match.captured(1));
                    txHeader.insert("tx_hash", tx_hash);
                    txHeader.insert("atom", match.captured(3).split("(")[1].split(")")[0].remove("atom "));
                    txHeader.insert("network", networkinfo.at(0));
                    txHeader.insert("wallet_name", networkinfo.at(1));
                    txHeader.insert("date", date.toString("yyyy-MM-dd"));
                    txHeader.insert("date_to_secs", QString::number(date_to_secs));

/*                    if (lastTime < date_to_secs)
                    {
                        lastTime = date_to_secs;
                        lastDate = date.toString("yyyy-MM-dd");
                    }

                    if (prevTime < date_to_secs
                        && lastTime != date_to_secs
                        && date.toString("yyyy-MM-dd") != lastDate)
                    {
                        prevTime = date_to_secs;
                        prevDate = date.toString("yyyy-MM-dd");
                    }*/

                    int posDataBegin = match.capturedEnd();
                    int posDataEnd = result.indexOf("TX hash", posDataBegin);

                    if (posDataEnd < 0)
                        posDataEnd = result.length();

                    QString data = result.mid(posDataBegin-2,
                                              posDataEnd - posDataBegin + 2);

                    QRegularExpression regularData(
                        R"(\n\t(recv|send) (\S+) (\S+) (\S+) (\S+) (\S+))", QRegularExpression::MultilineOption);
                    QRegularExpressionMatchIterator matchItrData = regularData.globalMatch(data);

//                    qlonglong fee = 0;

//                    qlonglong value = 0;

                    uint256_t fee = dap_cvt_str_to_uint256("0");
                    uint256_t value = dap_cvt_str_to_uint256("0");
                    QString feeToken = "";
                    QString value_str = "";

                    while (matchItrData.hasNext())
                    {
                        QRegularExpressionMatch match = matchItrData.next();

                        if (feeFlags.contains(match.captured(6)))
                        {
                            SUM_256_256(fee,
                                dap_cvt_str_to_uint256(match.captured(3).toStdString().data()),
                                &fee);
                            feeToken = match.captured(4);
//                            fee += match.captured(2).toLongLong();
                        }
                        else
                        {
                            txHeader.insert("address", match.captured(6));
                            txHeader.insert("status", match.captured(1) == "send" ? "Sent" : "Received");
//                            txHeader.insert("value", match.captured(2));
                            txHeader.insert("token", match.captured(4));
                            txHeader.insert("direction", match.captured(5));
//                            value = match.captured(2).toLongLong();
                            value_str = match.captured(2);
                            QString buff = match.captured(3).split("(")[1].split(")")[0];
                            value = dap_cvt_str_to_uint256(buff.toStdString().data());

                        }

//                        qDebug() << match.captured(5) << feeFlags.contains(match.captured(5));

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
        }
    }

/*    if (isLastActions)
    {
//        qDebug() << "txLastActions" << "lastDate" << lastDate
//                 << "prevDate" << prevDate;

        QJsonArray txLastActions;

        for (auto elem : txHistory)
        {
            QJsonObject obj = elem.toObject();

            if (obj["date"] == lastDate || obj["date"] == prevDate)
                txLastActions.append(obj);
        }

        qDebug() << "txLastActions.size()" << txLastActions.size();

        txHistory = txLastActions;
    }*/

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert("walletName", walletName);
    resultObject.insert("isLastActions", isLastActions);

    if (tempResult != lastResult || update)
    {
        lastResult = tempResult;

        QJsonDocument docResult;
//        docResult.setArray(txHistory);
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    else
        return QVariant(QString("isEqual"));
}
