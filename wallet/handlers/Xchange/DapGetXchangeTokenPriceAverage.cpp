#include "DapGetXchangeTokenPriceAverage.h"
#include <QRandomGenerator>
#include <QPair>
#include "../DapTypes/DapCoin.h"
#include "Response/DapXchangeAverageResponse.h"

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
    obj.insert(Dap::KeysParam::TOKEN_FROM, tokenFrom);
    obj.insert(Dap::KeysParam::TOKEN_TO, tokenTo);
    obj.insert(Dap::KeysParam::NETWORK_NAME, network);
    obj.insert("rate", rate);
    obj.insert("time", time);

    QJsonObject resultObj;
    resultObj.insert(RESULT_KEY,obj);
    addWeb3Result(resultObj, args);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
