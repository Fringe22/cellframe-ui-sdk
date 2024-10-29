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

    auto updateHistoryList = [&arrHistory, this](const QString& result, bool isContrary = false)
    {
        QStringList orderList = result.split("\n");
//        QString time = "";
        QString hash = "";
        QDateTime date;
        qint64 dateToSecs = 0;
        struct Info
        {
            QString rate = "";
            QString time = "";
        };

        QMap<QString, Info> resultArray;

        for(QString& str: orderList)
        {
            str = str.trimmed();
            if(str.isEmpty())
            {
                hash.clear();
                continue;
            }

            if(str.contains("Hash"))
            {
                auto list = str.split(": ");
                if(list.size() != 2)
                {
                    qWarning() << "The output of the node has changed";
                    continue;
                }
                hash = list[1];

                continue;
            }

            auto matchTime = REG_TIME.match(str);
            if(matchTime.hasMatch())
            {
                date = QDateTime::fromString(matchTime.captured(1), Qt::RFC2822Date);
                dateToSecs = date.toMSecsSinceEpoch();
            }

            auto matchRate = REG_RATE.match(str);
            if(matchRate.hasMatch())
            {
                if(!str.contains(m_needOrders))
                {
                    dateToSecs = 0;
                    continue;
                }

                Info item;

                if(!isContrary)
                {

                    dateToSecs = date.toMSecsSinceEpoch();

                    auto list = matchRate.capturedTexts();
                    item.rate = matchRate.captured(3);
                    item.time = QString::number(dateToSecs);
                    if(hash.isEmpty())
                    {
                        qWarning() << "Hash is not defined.";
                        continue;
                    }
                    resultArray.insert(hash, item);
                }
                else
                {
                    dateToSecs = date.toMSecsSinceEpoch();
                    Dap::Coin oneVal = QString("1.0");
                    Dap::Coin priceVal = matchRate.captured(3);
                    QString result = (oneVal/priceVal).toCoinsString();

                    item.rate = result;
                    item.time = QString::number(dateToSecs);
                    if(hash.isEmpty())
                    {
                        qWarning() << "Hash is not defined.";
                        continue;
                    }
                    resultArray.insert(hash, item);
                }
            }
            auto matchReturn = REG_RETURN.match(str);
            if(matchReturn.hasMatch())
            {
                auto list = matchReturn.capturedTexts();
                if(resultArray.contains(matchReturn.captured(2)))
                {
                    resultArray.remove(matchReturn.captured(2));
                }
            }
        }
        for(const auto& item: resultArray)
        {
            QJsonObject rateObject;
            rateObject.insert("rate", item.rate);
            rateObject.insert("time", item.time);
            arrHistory.append(std::move(rateObject));
        }

    };

    // get rate history
    QString result = cmdList->getXchangeHistory(args).toString();
    if(!result.isEmpty())
    {
        updateHistoryList(result);
    }
    QStringList pairCont = {params[0], params[2], params[1]};

    result = cmdList->getXchangeHistory(QVariant(pairCont)).toString();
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
