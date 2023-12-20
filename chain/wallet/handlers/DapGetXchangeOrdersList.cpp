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

    QJsonObject obj;

    // get list networks
    QStringList netlist = cmdList->getListNetworks();

#ifdef SIMULATOR_DEX
    auto params = args.toStringList();
    if(params.isEmpty())
    {
        return QVariant();
    }

    QString token1 = params[0];
    QString token2 = params[1];

    QJsonArray resultArray;
    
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
    for (const QString &net : qAsConst(netlist))
    {
        QJsonArray arrOrders;

        // get xchange orders list
        QVariant v_result = cmdList->getXchangeOrdersList(net);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            break;
        }

        // if string :
        QString result = v_result.toString();
        if(!result.contains("No orders found"))
        {
            result.remove("\r");

            QRegularExpression rx(R"(^orderHash: (.+)\n ts_created:(.+) \((\S+)\)\n Status: (\S+), amount: (\S+) \((\S+)\) (\S+), filled: (\S+), rate \((\S+)\): (\S+), net: (\S+))", QRegularExpression::MultilineOption);
            QRegularExpressionMatchIterator itr = rx.globalMatch(result);

            while (itr.hasNext())
            {
                QRegularExpressionMatch match = itr.next();

                QJsonObject orderObject;
                QStringList pair = match.captured(9).split("/");

                if(pair[0].isEmpty() || pair[1].isEmpty())
                    continue;

                orderObject.insert("order_hash", match.captured(1));
                orderObject.insert("created", match.captured(2)); //D M dd hh:mm:ss YYYY
                orderObject.insert("created_unix", match.captured(3)); //unix
                orderObject.insert("status", match.captured(4));
                orderObject.insert("amount", match.captured(5));
                orderObject.insert("amount_datoshi", match.captured(6));
                orderObject.insert("sell_token", match.captured(7));
                orderObject.insert("buy_token", pair[0]);
                orderObject.insert("filled", match.captured(8));
                orderObject.insert("rate", match.captured(10));
                orderObject.insert("network", match.captured(11));

                arrOrders.append(orderObject);
            }
            obj.insert(net, arrOrders);
        }
    }

    QJsonDocument docResult;
    docResult.setObject(obj);

    return docResult.toJson();

#endif
}
