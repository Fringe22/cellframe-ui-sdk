#include "DapGetXchangeOrdersList.h"
#include "DapRequestBoundary.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrdersRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include <QRandomGenerator>
#include "Factory/CommandRegistration.h"

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetXchangeOrdersList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    // Get nodeUrl from operation context
    QString currentNodeUrl = nodeUrl();
    QString ownerAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString status = paramsMap.value("status").toString();
    QStringList netList = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    if(!net.isEmpty())
    {
        netList.append(net);
    }
    else if(netList.isEmpty())
    {
        paramsMap[Dap::KeysParam::NODE_URL] = currentNodeUrl;
        auto networks = DapListNetworksResponse().getListNetworks(Dap::toParamMap(paramsMap));
        for(const auto& n : networks)
            netList.append(QString::fromStdString(n));
    }

    QJsonObject obj;

    for (const QString &net : std::as_const(netList))
    {
        QJsonArray arrOrders;

        QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, net}
                               ,{Dap::KeysParam::NODE_URL, currentNodeUrl}};
        auto resultJson = DapXchangeOrdersRequest(operationContext()).requestToNode(Dap::toParamMap(request));
        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetXchangeOrdersList get orders");

        QJsonDocument resultDoc_ = Dap::toQJsonDocument(resultStruct.result);
        if(!resultDoc_.isArray())
        {
            qWarning() << "[DapGetXchangeOrdersList] Unknown problem";
            continue;
        }
        auto resaltArray = resultDoc_.array();
        if(resaltArray.isEmpty())
        {
            qWarning() << "[DapGetXchangeOrdersList] resaltArray.isEmpty()";
            continue;
        }
        auto firstObject = resaltArray.first().toObject();
        
        // Check for both "orders" (lowercase) and "ORDERS" (uppercase) - srv_xchange returns uppercase
        QJsonArray ordersArray;
        if(firstObject.contains("orders"))
        {
            ordersArray = firstObject.value("orders").toArray();
        }
        else if(firstObject.contains("ORDERS"))
        {
            ordersArray = firstObject.value("ORDERS").toArray();
        }
        else
        {
            qWarning() << "[DapGetXchangeOrdersList] !firstObject.contains(orders/ORDERS)";
            continue;
        }
        for(const auto& itemValue: ordersArray)
        {
            QJsonObject item = itemValue.toObject();
            
            // Check for new format (sell_token/buy_token) or old format (token_sell/token_buy)
            bool isNewFormat = item.contains("sell_token") && item.contains("buy_token");
            bool isOldFormat = item.contains("token_sell") && item.contains("token_buy");
            
            if (!isNewFormat && !isOldFormat)
            {
                qWarning() << "[DapGetXchangeOrdersList] Unknown order format - missing token fields";
                continue;
            }
            
            if (!item.contains("order_hash") || !item.contains("rate"))
            {
                qWarning() << "[DapGetXchangeOrdersList] Missing required fields (order_hash, rate)";
                continue;
            }
            
            QJsonObject orderObject;
            orderObject.insert("order_hash", item.value("order_hash").toString());
            orderObject.insert("order_root", item.value("order_root").toString());
            orderObject.insert("rate", item.value("rate").toVariant().toString());
            orderObject.insert("network", net);
            
            if (isNewFormat)
            {
                // New format: sell_token, buy_token, remain_coins, remain_datoshi, seller_addr, availability, pair
                orderObject.insert("sell_token", item.value("sell_token").toString());
                orderObject.insert("buy_token", item.value("buy_token").toString());
                orderObject.insert("amount", item.value("remain_coins").toString());
                orderObject.insert("amount_datoshi", item.value("remain_datoshi").toString());
                orderObject.insert("owner_addr", item.value("seller_addr").toString());
                orderObject.insert("availability", item.value("availability").toString());
                orderObject.insert("pair", item.value("pair").toString());
                // No proposed amount or filled percent in new format
                orderObject.insert("proposed_amount", item.value("remain_coins").toString());
                orderObject.insert("filled", "0");
            }
            else
            {
                // Old format: token_sell, token_buy, amount_coins, amount_datoshi, owner_addr, status, ts_created
                orderObject.insert("sell_token", item.value("token_sell").toString());
                orderObject.insert("buy_token", item.value("token_buy").toString());
                orderObject.insert("amount", item.value("amount_coins").toVariant().toString());
                orderObject.insert("amount_datoshi", item.value("amount_datoshi").toVariant().toString());
                orderObject.insert("owner_addr", item.value("owner_addr").toString());
                orderObject.insert("availability", item.value("status").toString());
                orderObject.insert("proposed_amount", item.value("proposed_coins").toVariant().toString());
                orderObject.insert("filled", QString::number(item.value("filled_percent").toInt()));
                
                // Parse date for old format
                QDateTime date = QDateTime::fromString(item.value("ts_created").toString(), Qt::RFC2822Date).toLocalTime();
                if (date.isValid())
                {
                    orderObject.insert("created", date.toString("yyyy-MM-dd hh:mm:ss"));
                    orderObject.insert("created_unix", QString::number(date.toSecsSinceEpoch()));
                }
            }

            arrOrders.append(orderObject);
        }
        obj.insert(net, arrOrders);
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, obj);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetXchangeOrdersList, "exchange")
