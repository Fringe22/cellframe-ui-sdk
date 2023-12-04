#include "DapGetXchangeOrdersList.h"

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

    QJsonArray array;

    // get list networks
    QStringList netlist = cmdList->getListNetworks();
    for (const QString &net : netlist)
    {
        QJsonObject obj;
        obj.insert("network", net);
        qDebug()<<net;
        QJsonArray arrTokens;

        // get xchange orders list
        QVariant v_result = cmdList->getXchangeOrdersList(net);

        // check is it json
        QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
        if(jsonResult.isNull()) break;
        QJsonObject objResult = jsonResult.object();

        // json:
        if(objResult["result"].isObject() || objResult["result"].isArray()) {
            qWarning() << "NEED JSON PARSING";

            break;
        }

        // string:
        QString result = objResult["result"].toString();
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
            array.append(obj);
        }
    }

    QJsonDocument docResult;
    docResult.setArray(array);

    return docResult.toJson();
}
