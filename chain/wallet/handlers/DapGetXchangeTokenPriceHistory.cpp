#include "DapGetXchangeTokenPriceHistory.h"
#include <QRandomGenerator>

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
    DapAbstractCommand::respondToClient(args);
    QJsonArray arrHistory;
     QStringList params = args.toStringList();
    QString net = params[0];
    QString token1 = params[1];
    QString token2 = params[2];

    // get rate history
    QString result = cmdList->getXchangeHistory(args);
    if(result.isEmpty())
    {
        return QJsonDocument().toJson();
    }

    QStringList orderList = result.split("\n");
    QString time = "";

    for(QString& str: orderList)
    {
        str = str.trimmed();
        if(str.isEmpty())
        {
            continue;
        }

        if(str.contains("Hash"))
        {
            continue;
        }

        auto matchTime = REG_TIME.match(str);
        if(matchTime.hasMatch())
        {
            time = matchTime.captured(1);
            continue;
        }

        auto matchRate = REG_RATE.match(str);
        if(matchRate.hasMatch())
        {
            if(!m_listNeedOrders.contains(matchRate.captured(1)))
            {
                time.clear();
                continue;
            }
            if(matchRate.captured(3) == token1 && matchRate.captured(4) == token2)
            {
                QDateTime date = QDateTime::fromString(time);
                qint64 dateToSecs = date.toMSecsSinceEpoch();
                QJsonObject rateObject;
                rateObject.insert("rate", matchRate.captured(5));
                rateObject.insert("time", QString::number(dateToSecs));
                arrHistory.append(std::move(rateObject));
            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert("token1", token1);
    resultObject.insert("token2", token2);
    resultObject.insert("network", net);
    QJsonDocument docResult;
    docResult.setObject(std::move(resultObject));

    return docResult.toJson();
}
