#include "DapGetXchangeOrdersList.h"
#include <QRandomGenerator>

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeOrdersList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto params = args.toStringList();
    if(params.isEmpty())
    {
        return QVariant();
    }

    QString token1 = params[0];
    QString token2 = params[1];

    QJsonArray resultArray;

    // get list networks
    QStringList netlist = cmdList->getListNetworks();

#ifdef SIMULATOR_DEX
    int maxCount = 100;
    QMap<bool, QString> tokenMap = {{0, token2}, {1, token1}};
    QMap<bool, QString> statusMap = {{0, "CLOSED"}, {1, "OPENED"}};
    qint64 currentTime = QDateTime::currentDateTime().toMSecsSinceEpoch();

    for (const QString &net : qAsConst(netlist))
    {   
        QJsonArray arrTokens;
        double step = 0.01;

        double temp_price = 2.5;
            for(int i = 0; i < maxCount; i++)
            {
                QJsonObject tokenObject;
                bool key = QRandomGenerator::global()->bounded(0, 2);
                bool keyStatus = QRandomGenerator::global()->bounded(0, 2);
                temp_price +=
                    QRandomGenerator::global()->generateDouble()*step;
                double amountDatoshi = QRandomGenerator::global()->generateDouble()*1500;
                double amount = amountDatoshi / 0.000000000000000001;

                qint64 time = currentTime - static_cast<int>(QRandomGenerator::global()->generateDouble() * 262974300.0f);
                int percent = static_cast<int>(QRandomGenerator::global()->generateDouble() * 100.0f);
//                double total = amount * temp_price;

                tokenObject.insert("orderHash", "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
                tokenObject.insert("sellToken", tokenMap[key]);
                tokenObject.insert("net", net);
                tokenObject.insert("buyToken", tokenMap[!key]);
                tokenObject.insert("amount", QString::number(amount));
                tokenObject.insert("amountDatoshi", QString::number(amountDatoshi));
                tokenObject.insert("rate", QString::number(temp_price));
                tokenObject.insert("time", QString::number(time));
                tokenObject.insert("filled", keyStatus ? QString::number(percent) : "100");
                tokenObject.insert("status", statusMap[keyStatus]);
                arrTokens.append(tokenObject);
            }
//        QJsonObject obj;
//        obj.insert("orders", std::move(arrTokens));
        resultArray.append(std::move(arrTokens));
    }

    QJsonDocument docResult;
    docResult.setArray(std::move(resultArray));

    return docResult.toJson();
#else
    for (const QString &net : netlist)
    {
        QJsonObject obj;
        obj.insert("network", net);
        qDebug()<<net;
        QJsonArray arrTokens;

        // get xchange orders list
        QString result = cmdList->getXchangeOrdersList(net);

        if(!result.contains("No orders found"))
        {
            result.remove("\r");
            QStringList list = result.split("\n", QString::SkipEmptyParts);
            for(auto l : list)
            {
                QJsonObject tokenObject;
                //                QRegularExpression regex("(0x[A-F\\d]+)\\s(\\w+)\\s(\\w+)\\s(\\w+)\\s(\\w+)\\s([\\d\\.]+)\\s([\\d\\.]+)");
                QRegularExpression regex(R"(^orderHash:(.+) tokSel: (.+), net: (.+), tokBuy: (.+), sell: (.+), buy: (.+) buy\/sell: (.+))");
                QRegularExpressionMatch match = regex.match(l);

                tokenObject.insert("order_hash", match.captured(1));
                tokenObject.insert("sell_token", match.captured(2));
                tokenObject.insert("net", match.captured(3));
                tokenObject.insert("buy_token", match.captured(4));
                tokenObject.insert("sell_amount", match.captured(5));
                tokenObject.insert("buy_amount", match.captured(6));
                tokenObject.insert("rate", match.captured(7));

                arrTokens.append(tokenObject);
            }

            obj.insert("orders", arrTokens);
            resultArray.append(obj);
        }
    }

    QJsonDocument docResult;
    docResult.setArray(resultArray);

    return docResult.toJson();

#endif
}
