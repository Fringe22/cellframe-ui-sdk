#include "DapGetXchangeTokenPriceHistory.h"

DapGetXchangeTokenPriceHistory::DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPriceHistory::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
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

    qDebug() << "DapGetXchangeTokenPriceHistory::respondToClient";

    QString net = arg1.toString();
    QString token1 = arg2.toString();
    QString token2 = arg3.toString();
    QString time_from = arg4.toString();
    QString time_to = arg5.toString();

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

    QProcess process;

    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());

//    qDebug() << "result:" << result;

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
