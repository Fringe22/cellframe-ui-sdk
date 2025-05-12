#include "DapGetXchangeTokenPriceHistory.h"
#include <QRandomGenerator>
#include "../DapTypes/DapCoin.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Xchange/DapXchangeTokenPairHistoryRequest.h"

DapGetXchangeTokenPriceHistory::DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapGetXchangeTokenPriceHistory::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QJsonArray arrHistory;
    auto paramsMap = args.toMap();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token1 = paramsMap.value(Dap::KeysParam::TOKEN_1).toString();
    QString token2 = paramsMap.value(Dap::KeysParam::TOKEN_2).toString();

    auto updateHistoryList = [&arrHistory, &nodeUrl, &network, this](const QString& token1, const QString& token2, bool isContrary = false)
    {
        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, network}
                                ,{Dap::KeysParam::NODE_URL, nodeUrl}
                                ,{Dap::KeysParam::TOKEN_1, token1}
                                ,{Dap::KeysParam::TOKEN_2, token2}};                                                        ///   network    token1    token2     nodeMode
        auto resultJson = DapXchangeTokenPairHistoryRequest().requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetXchangeTokenPair get pair list");

        auto result = resultStruct.result;
        if(result.isNull())
        {
            qWarning() << "[DapGetXchangeTokenPriceHistory] Unknow problem";
            return;
        }
        QJsonArray level1 = result.toArray();

        if(level1.isEmpty())
        {
            return;
        }
        if(!level1[0].isArray())
        {
            qWarning() << "[DapGetXchangeTokenPriceHistory] first element is not array";
            return;
        }

        QJsonArray orderArray = level1[0].toArray();

        for(const auto& itemValue: orderArray)
        {
            QJsonObject itemObject = itemValue.toObject();

            if(itemObject.contains("limit") || !itemObject.contains("changed_coins"))
            {
                continue;
            }
            if(!itemObject.contains("hash") || !itemObject.contains("rate")
                || !itemObject.contains("ts_created") )
            {
                qWarning() << "[DapGetXchangeTokenPriceHistory] Either the structure or the names of the keys have changed.";
                continue;
            }

            QString hash = itemObject["hash"].toString();
            QString rate = "";
            QString dateStr = "";
            QDateTime date;
            qint64 dateToSecs = date.toMSecsSinceEpoch();
            QString time = QString::number(dateToSecs);

            dateStr = itemObject["ts_created"].toString();
            date = QDateTime::fromString(dateStr, Qt::RFC2822Date);
            dateToSecs = date.toMSecsSinceEpoch();
            time = QString::number(dateToSecs);

            if(!isContrary)
            {
                rate = itemObject["rate"].toString();
            }
            else
            {
                Dap::Coin oneVal = QString("1.0");
                Dap::Coin priceVal = itemObject["rate"].toString();
                QString result = (oneVal/priceVal).toCoinsString();
                rate = result;
            }

            QJsonObject rateObject;
            rateObject.insert("rate",  rate);
            rateObject.insert("time",  time);
            rateObject.insert("date",  dateStr);
            rateObject.insert("hash",  hash);
            arrHistory.append(std::move(rateObject));
        }
    };

    // get rate history
    updateHistoryList(token1, token2);
    updateHistoryList(token2, token1, true);

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert("token1", token1);
    resultObject.insert("token2", token2);
    resultObject.insert("network", network);

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetXchangeTokenPriceHistory> reg("DapGetXchangeTokenPriceHistory");
