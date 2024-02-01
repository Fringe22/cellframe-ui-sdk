#include "DapGetWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletHistoryCommand::DapGetWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network.
/// @param arg2 Chain.
/// @param arg3 Wallet address.
/// @param arg4...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QList<DapWalletHistoryEvent> events;

    QString command = QString("%1 tx_history -net %2 -chain %3 -addr %4").arg(m_sCliPath).arg(params[0]).arg(params[1]).arg(params[2]);
    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    result.replace("\t", "");
    if(!result.isEmpty())
    {
        QRegularExpression regular("\\w*\\s+\\w*((\\w{3}\\s+){2}\\d{1,2}\\s+(\\d{1,2}:*){3}\\s+\\d{4})\\s+(\\w+)\\s+(\\d+)\\s(\\w+)\\s+\\w+\\s+([\\w\\d]+)", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

        while (matchItr.hasNext())
        {
            DapWalletHistoryEvent event;
            QRegularExpressionMatch match = matchItr.next();
            QDateTime date = QDateTime::fromString(match.captured(1));
            QLocale setLocale  = QLocale(QLocale::English, QLocale::UnitedStates);
//            event.setDate(setLocale.toDateTime(match.captured(1), "ddd MMM d hh:mm:ss yyyy").toString("yyyy-MM-dd"));
            event.setDate(date.toString("yyyy-MM-dd"));
            event.setStatus(match.captured(4) == "send" ? "Sent" : "Received");
            event.setDatoshi(match.captured(5));
            event.setName(match.captured(6));
            event.setWallet(params[3]);
            event.setNetwork(params[0]);
//            event.setSecsSinceEpoch(setLocale.toDateTime(match.captured(1), "ddd MMM d hh:mm:ss yyyy").toSecsSinceEpoch());
            event.setSecsSinceEpoch(date.toSecsSinceEpoch());

            QStringList s = match.capturedTexts();
            QString txHash = s[0].split(" ")[0].split("\n")[0];
            event.setHash(txHash);

            QString amountWithoutZeros = match.captured(5);

            if (amountWithoutZeros.length() <= 18)
            {
                while (amountWithoutZeros.length() < 18)
                    amountWithoutZeros.prepend('0');
                amountWithoutZeros.prepend("0.");
            }
            else
            {
                amountWithoutZeros.insert(amountWithoutZeros.length()-18, '.');
            }

            while (amountWithoutZeros.back() == '0')
                amountWithoutZeros.remove(amountWithoutZeros.length()-1, 1);
            if (amountWithoutZeros.back() == '.')
                amountWithoutZeros.remove(amountWithoutZeros.length()-1, 1);

            event.setAmountWithoutZeros(amountWithoutZeros);

            events.append(event);
        }
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << events;

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QJsonValue::fromVariant(datas.toHex())}}));
    return resultDoc.toJson();
}

void DapGetWalletHistoryCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}
