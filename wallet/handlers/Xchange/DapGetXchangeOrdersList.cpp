#include "DapGetXchangeOrdersList.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrdersRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include <QRandomGenerator>

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetXchangeOrdersList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QStringList netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    if(!net.isEmpty())
    {
        netList.append(net);
    }
    else if(netList.isEmpty())
    {
        netList = DapListNetworksResponse().getListNetworks(paramsMap);
    }

    QJsonObject obj;

    for (const QString &net : std::as_const(netList))
    {
        QJsonArray arrOrders;

        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};
        auto resultJson = DapXchangeOrdersRequest().requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetXchangeOrdersList get orders");

        auto result = resultStruct.result;
        if(!result.isArray())
        {
            qWarning() << "[DapGetXchangeOrdersList] Unknow problem";
            continue;
        }
        auto resaltArray = result.toArray();
        if(resaltArray.isEmpty())
        {
            qWarning() << "[DapGetXchangeOrdersList] resaltArray.isEmpty()";
            continue;
        }
        auto firstObject = resaltArray.first().toObject();
        if(!firstObject.contains("orders"))
        {
<<<<<<< HEAD
            qWarning() << "[DapGetXchangeTokenPriceHistory] !firstObject.contains(orders)";
=======
            qWarning() << "[DapGetXchangeOrdersList] !firstObject.contains(ORDERS)";
>>>>>>> 6c0ac7b5a02e9394cb2cb5513ef97f5ab7ca54c4
            continue;
        }
        auto ordersArray = firstObject.value("orders").toArray();
        for(const auto& itemValue: ordersArray)
        {
            QJsonObject item = itemValue.toObject();
            if(!item.contains("token_buy") || !item.contains("token_sell"))
            {
                continue;
            }
            if(!item.contains("amount_coins") || !item.contains("amount_datoshi") ||
                !item.contains("filled_percent") || !item.contains("net") ||
                !item.contains("order_hash") || !item.contains("rate") ||
                !item.contains("status") || !item.contains("ts_created"))
            {
                qWarning() << "[DapGetXchangeOrdersList] Either the structure or the names of the keys have changed.";
                continue;
            }
            QJsonObject orderObject;
            orderObject.insert("order_hash", item.value("order_hash").toString());
            QDateTime date = QDateTime::fromString(item.value("ts_created").toString(), Qt::RFC2822Date).toLocalTime();
            date.setTimeSpec(Qt::LocalTime);
            orderObject.insert("created", date.toString("yyyy-MM-dd hh:mm:ss")); //D M dd hh:mm:ss YYYY
            orderObject.insert("created_unix", QString::number(date.toSecsSinceEpoch())); //unix
            orderObject.insert("status", item.value("status").toString());
            orderObject.insert("amount", item.value("amount_coins").toString());
            orderObject.insert("amount_datoshi", item.value("amount_datoshi").toString());
            orderObject.insert("amount_token", item.value("token_sell").toString());
            orderObject.insert("sell_token", item.value("token_sell").toString());
            orderObject.insert("buy_token", item.value("token_buy").toString());
            orderObject.insert("filled", QString::number(item.value("filled_percent").toInt()));
            orderObject.insert("rate", item.value("rate").toString());
            orderObject.insert("network", item.value("net").toString());

            arrOrders.append(orderObject);
        }
        obj.insert(net, arrOrders);
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, obj);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}
