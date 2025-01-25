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
    auto paramsMap = args.toMap();
    QString nodeMode = paramsMap[Dap::CommandParamKeys::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QString network = paramsMap[Dap::KeysParam::NETWORK_NAME].toString();
    QString token1 = paramsMap[Dap::KeysParam::TOKEN_1].toString();
    QString token2 = paramsMap[Dap::KeysParam::TOKEN_2].toString();

    auto updateHistoryList = [&arrHistory, this](const QString& result, bool isContrary = false)
    {
        QStringList orderList = result.split("\n");
        QString hash = "";
        QString rate = "";
        QString dateStr = "";
        QDateTime date;
        qint64 dateToSecs = date.toMSecsSinceEpoch();
        QString time = QString::number(dateToSecs);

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

            if(hash.isEmpty())
            {
                qWarning() << "Hash is not defined.";
                continue;
            }

            auto matchTime = REG_TIME.match(str);
            if(matchTime.hasMatch())
            {
                dateStr = matchTime.captured(1);
                date = QDateTime::fromString(dateStr, Qt::RFC2822Date);
                dateToSecs = date.toMSecsSinceEpoch();
                time = QString::number(dateToSecs);
            }

            auto matchRate = REG_RATE.match(str);
            if(matchRate.hasMatch())
            {
                if(!str.contains(TYPE_ORDERS))
                {
                    dateStr = "";
                    dateToSecs = 0;
                    time = QString::number(dateToSecs);
                    rate = "";
                    hash = "";
                    continue;
                }

                if(!isContrary)
                {
                    rate = matchRate.captured(3);
                }
                else
                {
                    Dap::Coin oneVal = QString("1.0");
                    Dap::Coin priceVal = matchRate.captured(3);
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
        }
    };

    // get rate history
    QString result = cmdList->getXchangeHistory(QStringList() << network << token1 << token2 << nodeMode).toString();
    if(!result.isEmpty())
    {
        updateHistoryList(result);
    }
    result = cmdList->getXchangeHistory(QStringList() << network << token2 << token1 << nodeMode).toString();
    if(!result.isEmpty())
    {
        updateHistoryList(result, true);
    }

    QJsonObject resultObject;
    resultObject.insert("history", arrHistory);
    resultObject.insert("token1", token1);
    resultObject.insert("token2", token2);
    resultObject.insert("network", network);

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
