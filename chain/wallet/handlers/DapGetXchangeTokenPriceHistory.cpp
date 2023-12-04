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
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();

    // get rate history
    QVariant v_result = cmdList->getXchangeHistory(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return QString();
    QJsonObject objResult = jsonResult.object();

    // json:
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return QString();
    }

    // string:
    QString result = objResult["result"].toString();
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
        resultObject.insert("token1", params[1]);
        resultObject.insert("token2", params[2]);
        resultObject.insert("network", params[0]);

        QJsonDocument docResult;
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    return "";
}
