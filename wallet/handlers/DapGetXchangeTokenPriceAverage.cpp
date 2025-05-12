#include "DapGetXchangeTokenPriceAverage.h"
#include <QRandomGenerator>
#include <QPair>
#include "../DapTypes/DapCoin.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapXchangeAverageResponse.h"

DapGetXchangeTokenPriceAverage::DapGetXchangeTokenPriceAverage(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapGetXchangeTokenPriceAverage::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto paramsMap = args.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token1 = paramsMap.value(Dap::KeysParam::TOKEN_1).toString();
    QString token2 = paramsMap.value(Dap::KeysParam::TOKEN_2).toString();

    QVariantMap request = paramsMap;
    request.insert(Dap::KeysParam::TOKEN_1, token2);
    request.insert(Dap::KeysParam::TOKEN_2, token1);
    auto firstData = DapXchangeAverageResponse().getXchangeAverage(paramsMap);
    auto secondData = DapXchangeAverageResponse().getXchangeAverage(request);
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
        if(secondData.second == "0.0")
        {
            rate = secondData.second;
        }
        else
        {
            QRegularExpression regex(R"((\d+\.\d+))");
            QRegularExpressionMatch match = regex.match(secondData.second);

            if(!match.hasMatch())
            {
                qWarning() << "Problems with the number : " << secondData.second;
                rate = "1.0";
            }
            else
            {
                Dap::Coin oneVal = QString("1.0");
                Dap::Coin priceVal = secondData.second;
                rate = (oneVal/priceVal).toCoinsString();
            }
        }
        time = QString::number(secondData.first);
    }

    QJsonObject obj;
    obj.insert("token1", token1);
    obj.insert("token2", token2);
    obj.insert("network", network);
    obj.insert("rate", rate);
    obj.insert("time", time);

    QJsonObject resultObj;
    resultObj.insert(RESULT_KEY,obj);
    addWeb3Result(resultObj, args);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetXchangeTokenPriceAverage> reg("DapGetXchangeTokenPriceAverage");
