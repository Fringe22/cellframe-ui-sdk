#include "DapGetXchangeTokenPriceHistory.h"

DapGetXchangeTokenPriceHistory::DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPriceHistory::respondToClient(const QVariant &args)
{

    QStringList params = args.toStringList();

    qDebug() << "DapGetXchangeTokenPriceHistory::respondToClient";

    QString net = params[0];
    QString token1 = params[1];
    QString token2 = params[2];
    QString time_from = params[3];
    QString time_to = params[4];

    QString command;
    if (time_from.isEmpty() && time_to.isEmpty())
        command = QString("%1 srv_xchange token_pair -net %2 price history"
                          " -token_from %3 -token_to %4")
                .arg(m_sCliPath).arg(net).arg(token1).arg(token2);
    else
        command = QString("%1 srv_xchange token_pair -net %2 price history"
                          " -token_from %3 -token_to %4 -time_from %5 -time_to %6")
                .arg(m_sCliPath).arg(net).arg(token1).arg(token2)
                .arg(time_from).arg(time_to);

    qDebug() << "command:" << command;
    QString result = requestToNode(command);

    qDebug() << "result:" << result.simplified();

    QJsonArray arrHistory;

//    ts_created: (.+)\n(.+) Rate: (.+)

    if(!result.isEmpty() && !result.contains("zero price history"))
    {
        QRegularExpression regular("ts_closed: (.+)\\s+(.+) Price: (.+)",
            QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();
            QJsonObject historyObj;

            QDateTime date = QDateTime::fromString(match.captured(1));

            historyObj.insert("date", QString::number(date.toMSecsSinceEpoch()));
            historyObj.insert("rate", match.captured(3));

            arrHistory.append(historyObj);
        }

        QJsonObject resultObject;
        resultObject.insert("history", arrHistory);
        resultObject.insert("token1", token1);
        resultObject.insert("token2", token2);
        resultObject.insert("network", net);

        QJsonDocument docResult;
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    return "";
}
