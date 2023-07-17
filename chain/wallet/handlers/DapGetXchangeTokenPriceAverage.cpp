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
    QStringList params = args.toStringList();


    qDebug() << "DapGetXchangeTokenPriceAverage::respondToClient";

    QString net = params[0];
    QString token1 = params[1];
    QString token2 = params[2];
    QString time_from = params[3];
    QString time_to = params[4];

    QString command;
    if (time_from.isEmpty() && time_to.isEmpty())
        command = QString("%1 srv_xchange token_pair -net %2 price average"
                          " -token_from %3 -token_to %4")
                .arg(m_sCliPath).arg(net).arg(token1).arg(token2);
    else
        command = QString("%1 srv_xchange token_pair -net %2 price average"
                          " -token_from %3 -token_to %4 -time_from %5 -time_to %6")
                .arg(m_sCliPath).arg(net).arg(token1).arg(token2)
                .arg(time_from).arg(time_to);

    qDebug() << "command:" << command;
    QString result = requestToNode(command);

    qDebug() << "result:" << result.simplified();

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
    resultObj.insert("token1",QJsonValue(token1));
    resultObj.insert("token2",QJsonValue(token2));
    resultObj.insert("network",QJsonValue(net));
    resultObj.insert("rate",QJsonValue(rate));

    return resultObj;
}
