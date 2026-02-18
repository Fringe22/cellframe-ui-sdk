#include "DapGetXchangeTokenPriceHistory.h"
#include <QRandomGenerator>
#include <cmath>
#include <QElapsedTimer>
#include "../DapTypes/DapCoin.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Xchange/DapXchangeTokenPairHistoryRequest.h"
#include "DapRequestBoundary.h"

DapGetXchangeTokenPriceHistory::DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapGetXchangeTokenPriceHistory::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QJsonArray arrHistory;
    auto paramsMap = args.toMap();
    // Get nodeUrl from operation context
    QString currentNodeUrl = nodeUrl();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString tokenFrom = paramsMap.value(Dap::KeysParam::TOKEN_FROM).toString();
    QString tokenTo = paramsMap.value(Dap::KeysParam::TOKEN_TO).toString();

    auto updateHistoryList = [&arrHistory, &currentNodeUrl, &network, this](const QString& tokenFrom, const QString& tokenTo, bool isContrary = false)
    {
        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, network}
                                ,{Dap::KeysParam::NODE_URL, currentNodeUrl}
                                ,{Dap::KeysParam::TOKEN_FROM, tokenFrom}
                                ,{Dap::KeysParam::TOKEN_TO, tokenTo}};                                                        ///   network    tokenFrom    tokenTo     nodeMode
        auto resultJson = DapXchangeTokenPairHistoryRequest(operationContext()).requestToNode(Dap::toParamMap(request));
        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetXchangeTokenPair get pair list");

        QJsonDocument resultDoc = Dap::toQJsonDocument(resultStruct.result);
        if(resultDoc.isNull())
        {
            qWarning() << "[DapGetXchangeTokenPriceHistory] Unknow problem";
            return;
        }
        QJsonArray level1 = resultDoc.toArray();

        if(level1.isEmpty())
        {
            return;
        }
        
        // Handle both response formats:
        // LOCAL mode: [[{order1}, {order2}], [{order3}]]  (array of arrays)
        // LIGHT mode: [{order1}, {order2}, {order3}]      (simple array)
        QJsonArray orderArray;
        if(level1[0].isArray())
        {
            // LOCAL mode: nested array format
            orderArray = level1[0].toArray();
        }
        else if(level1[0].isObject())
        {
            // LIGHT mode: flat array format
            orderArray = level1;
        }
        else
        {
            qWarning() << "[DapGetXchangeTokenPriceHistory] unexpected format: first element is neither array nor object";
            return;
        }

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
                QString rateStr = itemObject["rate"].toString();
                
                // Strict validation to prevent heap corruption in Dap::Coin
                // Check for zero, empty, or invalid values
                if(rateStr.isEmpty() || 
                   rateStr == "0.0" || 
                   rateStr == "0" || 
                   rateStr == "nan" || 
                   rateStr == "inf" || 
                   rateStr == "-" ||
                   rateStr.toLower() == "nan" ||
                   rateStr.toLower().contains("inf"))
                {
                    rate = "0.0";
                }
                else
                {
                    // Additional safety: try to convert to double first
                    bool ok = false;
                    double rateValue = rateStr.toDouble(&ok);
                    
                    if(!ok || rateValue <= 0.0 || !std::isfinite(rateValue))
                    {
                        // Invalid number format or negative/infinite value
                        rate = "0.0";
                    }
                    else
                    {
                        // Safe to use Dap::Coin now
                        try
                        {
                            Dap::Coin oneVal("1.0");
                            Dap::Coin priceVal(rateStr.toStdString());
                            rate = QString::fromStdString((oneVal/priceVal).toCoinsString());
                        }
                        catch(...)
                        {
                            // Catch any exception from Dap::Coin operations
                            qWarning() << "[DapGetXchangeTokenPriceHistory] Exception in Dap::Coin division with rate:" << rateStr;
                            rate = "0.0";
                        }
                    }
                }
            }

            QJsonObject rateObject;
            rateObject.insert("rate",  rate);
            rateObject.insert("time",  time);
            rateObject.insert("date",  dateStr);
            rateObject.insert("hash",  hash);
            arrHistory.append(std::move(rateObject));
        }
    };

    QElapsedTimer timer;
    timer.start();
    // get rate history
    updateHistoryList(tokenFrom, tokenTo);
    qint64 elapsedTime = timer.elapsed();
    qDebug() << QString("[TokenPriceHistory] tokenFrom  %1 tokenTo %2: %3 milliseconds").arg(tokenFrom, tokenTo, QString::number(elapsedTime));
    timer.start();

    updateHistoryList(tokenTo, tokenFrom, true);
    elapsedTime = timer.elapsed();
    qDebug() << QString("[TokenPriceHistory] tokenFrom  %1 tokenTo %2: %3 milliseconds").arg(tokenTo, tokenFrom, QString::number(elapsedTime));

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert(Dap::KeysParam::TOKEN_FROM, tokenFrom);
    resultObject.insert(Dap::KeysParam::TOKEN_TO, tokenTo);
    resultObject.insert(Dap::KeysParam::NETWORK_NAME, network);

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPriceHistory, "history")
