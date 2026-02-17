#include "DapGetXchangeTokenPriceAverage.h"
#include <QRandomGenerator>
#include <QPair>
#include <cmath>
#include "../DapTypes/DapCoin.h"
#include "Response/DapXchangeAverageResponse.h"
#include "Factory/CommandRegistration.h"

DapGetXchangeTokenPriceAverage::DapGetXchangeTokenPriceAverage(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapGetXchangeTokenPriceAverage::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString tokenFrom = paramsMap.value(Dap::KeysParam::TOKEN_FROM).toString();
    QString tokenTo = paramsMap.value(Dap::KeysParam::TOKEN_TO).toString();

    QVariantMap request = paramsMap;
    request.insert(Dap::KeysParam::TOKEN_FROM, tokenTo);
    request.insert(Dap::KeysParam::TOKEN_TO, tokenFrom);
    auto firstData = DapXchangeAverageResponse(operationContext()).getXchangeAverage(paramsMap);
    auto secondData = DapXchangeAverageResponse(operationContext()).getXchangeAverage(request);
    if(firstData.second.isEmpty() ||
       secondData.second.isEmpty())
    {
        return QJsonDocument();
    }

    qint64 firstTime = firstData.first;
    qint64 secondTime = secondData.first;

    QString rate;
    QString time;
    if(firstTime > secondTime)
    {
        rate = firstData.second;
        time = QString::number(firstData.first);
    }
    else
    {
        QString rateStr = secondData.second;
        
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
                qWarning() << "[DapGetXchangeTokenPriceAverage] Invalid rate value: " << rateStr;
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
                    qWarning() << "[DapGetXchangeTokenPriceAverage] Exception in Dap::Coin division with rate:" << rateStr;
                    rate = "0.0";
                }
            }
        }
        time = QString::number(secondData.first);
    }

    QJsonObject obj;
    obj.insert(Dap::KeysParam::TOKEN_FROM, tokenFrom);
    obj.insert(Dap::KeysParam::TOKEN_TO, tokenTo);
    obj.insert(Dap::KeysParam::NETWORK_NAME, network);
    obj.insert("rate", rate);
    obj.insert("time", time);

    QJsonObject resultObj;
    resultObj.insert(RESULT_KEY,obj);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPriceAverage, "exchange")
