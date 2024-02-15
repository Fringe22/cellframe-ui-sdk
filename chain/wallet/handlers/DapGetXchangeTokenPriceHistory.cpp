#include "DapGetXchangeTokenPriceHistory.h"
#include <QRandomGenerator>
#include "../DapTypes/DapCoin.h"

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

    auto updateHistoryList = [&arrHistory, &params, this](const QString& result, bool isContrary = false)
    {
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

                if(!isContrary)
                {
                    QDateTime date = QDateTime::fromString(time);
                    qint64 dateToSecs = date.toMSecsSinceEpoch();
                    QJsonObject rateObject;
                    rateObject.insert("rate", matchRate.captured(5));
                    rateObject.insert("time", QString::number(dateToSecs));
                    arrHistory.append(std::move(rateObject));

                }
                else
                {
                    QDateTime date = QDateTime::fromString(time);
                    qint64 dateToSecs = date.toMSecsSinceEpoch();
                    QJsonObject rateObject;
                    Dap::Coin oneVal = QString("1.0");
                    Dap::Coin priceVal = matchRate.captured(5);
                    QString result = (oneVal/priceVal).toCoinsString();
                    rateObject.insert("rate", result);
                    rateObject.insert("time", QString::number(dateToSecs));
                    arrHistory.append(std::move(rateObject));

                }
            }
        }
    };

    // get rate history
    QString result = cmdList->getXchangeHistory(args);
    if(!result.isEmpty())
    {
        updateHistoryList(result);
    }
    QStringList pairCont = {params[0], params[2], params[1]};

    result = cmdList->getXchangeHistory(QVariant(pairCont));
    if(!result.isEmpty())
    {
        updateHistoryList(result, true);
    }

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert("token1", params[1]);
    resultObject.insert("token2", params[2]);
    resultObject.insert("network", params[0]);

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

void DapGetXchangeTokenPriceHistory::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    QJsonDocument resultDoc(resultObj);

    emit serviceResponded(resultDoc.toJson());
}
