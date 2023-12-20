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

#ifdef SIMULATOR_DEX
    auto list = args.toStringList();
    QString net = list[0];
    QString token1 = list[1];
    QString token2 = list[2];


    qint64 currentTime = QDateTime::currentDateTime().toMSecsSinceEpoch();

    int maxCount = 2000;
    int step = 1000;
    qint64 time = currentTime - maxCount * step;
    double currentTokenPrice = 2.5631f;
    for(int i = 0; i < maxCount; i++)
    {
        QJsonObject object;
        time += step;
        currentTokenPrice += QRandomGenerator::global()->generateDouble()*0.00004 - 0.00002;
        object.insert(QString::number(time), QString::number(currentTokenPrice, 'f', 7));
        arrHistory.append(std::move(object));
    }

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert("token1", token1);
    resultObject.insert("token2", token2);
    resultObject.insert("network", net);
    QJsonDocument docResult;
    docResult.setObject(std::move(resultObject));

    return docResult.toJson();
#endif

    QStringList params = args.toStringList();

    // get rate history
    QVariant v_result = cmdList->getXchangeHistory(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return "";
    }

    // if string :
    QString result = v_result.toString();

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
        resultObject.insert("token1", params[1]);
        resultObject.insert("token2", params[2]);
        resultObject.insert("network", params[0]);

        QJsonDocument docResult;
        docResult.setObject(std::move(resultObject));

        return docResult.toJson();
    }
    return "";
}
