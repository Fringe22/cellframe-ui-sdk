#include "DapGetListOrdersResponse.h"
#include <QDateTime>

DapGetListOrdersResponse::DapGetListOrdersResponse(QObject *parent)
    : DapNetSrvFindOrderRequest(parent)
{}

DapGetListOrdersResponse::DapGetListOrdersResponse(const OperationContext& context, QObject *parent)
    : DapNetSrvFindOrderRequest(context, parent)
{}

OrdersListResult DapGetListOrdersResponse::getOrdersList(const QVariantMap &a_params)
{
    OrdersListResult result;

    auto respondVar = DapNetSrvFindOrderRequest::requestToNode(a_params);
    auto respond = getJsonResult(respondVar, "net_srv order find");

    // Check if node is unavailable (both result and error are empty/null)
    if(respond.result.isNull() && respond.error.toString().isEmpty())
    {
        qWarning() << "[DapGetListOrdersResponse] Empty response - node may not be available";
        result.error = "Node may not be available";
        result.isNodeError = true;
        return result;
    }

    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "[DapGetListOrdersResponse] Get orders list. Error:" << errorMsg;
        result.error = errorMsg;
        return result;
    }

    if(!respond.result.isArray())
    {
        qWarning() << "[DapGetListOrdersResponse] Result is not array";
        return result;
    }

    QJsonArray level1 = respond.result.toArray();
    if(level1.isEmpty())
    {
        qWarning() << "[DapGetListOrdersResponse] Result array is empty";
        return result;
    }

    QJsonObject ordersObject = level1[0].toObject();
    if(ordersObject.contains("errors"))
    {
        QJsonArray errorsList = ordersObject.value("errors").toArray();
        if(!errorsList.isEmpty())
        {
            QJsonObject firstObject = errorsList.first().toObject();
            QString code = QString::number(firstObject.value("code").toInt());
            QString message = firstObject.value("message").toString();
            qWarning() << "[DapGetListOrdersResponse] Code:" << code << "Message:" << message;
            result.error = QString("Code: %1, Message: %2").arg(code, message);
            return result;
        }
    }

    if(!ordersObject.contains("orders"))
    {
        qWarning() << "[DapGetListOrdersResponse] orders field not found";
        return result;
    }

    QJsonArray orders = ordersObject.value("orders").toArray();

    // Universal parsing - iterate all keys like in DapGetListOrdersCommand
    for(const auto& itemValue : orders)
    {
        QJsonObject item = itemValue.toObject();

        if(!item.contains("order") || !item.contains("node_addr"))
        {
            continue;
        }

        QJsonObject resultItem;

        // Copy "order" field as "hash" for compatibility
        QString hash = item.value("order").toString();
        resultItem.insert("hash", hash);

        // Iterate all keys and preserve all data
        for(const auto& key : item.keys())
        {
            if(key == "hash")
            {
                continue;
            }

            if(key == "created")
            {
                // Format date like in DapGetListOrdersCommand
                QString dateStr = item.value(key).toString();
                if(!dateStr.isEmpty())
                {
                    QDateTime date = QDateTime::fromString(dateStr, Qt::RFC2822Date).toLocalTime();
                    date.setTimeSpec(Qt::LocalTime);
                    resultItem.insert("created", date.toString("yyyy-MM-dd hh:mm:ss"));
                }
                else
                {
                    resultItem.insert("created", dateStr);
                }
                continue;
            }

            // All other fields - convert to string if needed
            QJsonValue value = item.value(key);
            if(value.isString())
            {
                resultItem.insert(key, value.toString());
            }
            else if(value.isDouble())
            {
                // Check if it's an integer or double
                double dVal = value.toDouble();
                if(dVal == static_cast<int>(dVal))
                {
                    resultItem.insert(key, QString::number(value.toInt()));
                }
                else
                {
                    resultItem.insert(key, QString::number(dVal, 'f', 6));
                }
            }
            else
            {
                // Keep original value for objects/arrays/etc
                resultItem.insert(key, value);
            }
        }

        result.orders.append(resultItem);
    }

    return result;
}

