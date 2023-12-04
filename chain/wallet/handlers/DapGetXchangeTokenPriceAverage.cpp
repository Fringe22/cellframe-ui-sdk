#include "DapGetXchangeTokenPriceAverage.h"
#include <QRandomGenerator>

DapGetXchangeTokenPriceAverage::DapGetXchangeTokenPriceAverage(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPriceAverage::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    // get average rate
    QVariant v_result = cmdList->getXchangeAverage(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return QJsonObject();
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return QJsonObject();
    }

    // string
    QString result = objResult["result"].toString();

//  QRegularExpression regex(R"([\d\.]+)");
    QRegularExpression regex(R"(Last price: ([0-9\.]+))");
    QRegularExpressionMatch match = regex.match(result);

    QString rate = match.captured(1);

    if (params[3] == "simulation")
    {
        if (lastPrice.isEmpty())
            currentTokenPrice = 2.5631;
        else
            currentTokenPrice +=
                QRandomGenerator::global()->generateDouble()*0.00004 - 0.00002;

        rate = QString::number(currentTokenPrice, 'f', 7);

        lastPrice = rate;
    }

//    qDebug() << "rate" << rate;

    QJsonObject resultObj;
    resultObj.insert("token1",QJsonValue(params[1]));
    resultObj.insert("token2",QJsonValue(params[2]));
    resultObj.insert("network",QJsonValue(params[0]));
    resultObj.insert("rate",QJsonValue(rate));

    return resultObj;
}
