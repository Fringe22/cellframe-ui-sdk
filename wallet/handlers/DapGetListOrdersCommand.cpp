#include "DapGetListOrdersCommand.h"
#include "handlers/Factory/DapWorkerFactory.h"
#include "handlers/Requests/RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"

DapGetListOrdersCommand::DapGetListOrdersCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListOrdersCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);

    QJsonObject objOrders;
    QString errMsg;

    QStringList listNetworks;

    QStringList results;

    if(paramsMap.contains(Dap::KeysParam::NETWORK_NAME))
    {
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        listNetworks.append(net);  // net
    }
    else
    {
        listNetworks = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    }

    for(const QString &net : listNetworks)
    {
        QVariant resultJson;
        QJsonArray arrOrders;

        if(isWeb3)
        {
            resultJson = DapNetSrvFindOrderRequest().requestToNode(paramsMap);
        }
        else
        {
            QVariantMap request = paramsMap;
            request.insert(Dap::KeysParam::NETWORK_NAME, net);
            resultJson = DapNetSrvFindOrderRequest().requestToNode(request);
        }

        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetListOrdersCommand");

        auto result = resultStruct.result;
        if(result.isNull())
        {
            qWarning() << "Result is null";
            continue;
        }
        QJsonArray level1 = result.toArray();

        if(level1.isEmpty())
        {
            continue;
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
                errMsg = QString("Code: %1 Message: %2").arg(code,message);
            }
        }
        if(!ordersObject.contains("orders"))
        {
            qWarning() << "[DapGetListOrdersCommand] orders not found.";
            continue;
        }
        QJsonArray orders = ordersObject.value("orders").toArray();

        for(const auto& itemValue: orders)
        {
            QJsonObject resultItem;
            QJsonObject item = itemValue.toObject();

            if(!item.contains("order") || !item.contains("node_addr"))
            {
                continue;
            }

            QString hash = item.value("order").toString();
            resultItem.insert("hash", hash);
            for(const auto& key: item.keys())
            {
                if(key == "hash")
                {
                    continue;
                }
                if(!isWeb3)
                {
                    if(key == "created")
                    {
                        QString date_str = item.value(key).toString();

                        QDateTime date = QDateTime::fromString(date_str, Qt::RFC2822Date).toLocalTime();
                        date.setTimeSpec(Qt::LocalTime);

                        resultItem.insert("created", date.toString("yyyy-MM-dd hh:mm:ss"));
                        continue;
                    }
                    else if(key == "srv_uid")
                    {
                        QString value = item.value(key).toString();
                        value = value == uids.vpn   ? "VPN"   :
                                    value == uids.stake ? "Stake" : "Other";
                        resultItem.insert(key, value);
                        continue;
                    }
                }
                QJsonValue value = item.value(key);
                if(value.isString())
                {
                    resultItem.insert(key, value.toString());
                }
                else
                {
                    resultItem.insert(key, QString::number(value.toInt()));
                }
            }

            arrOrders.append(resultItem);
        }
        objOrders.insert(net, arrOrders);
    }

    QJsonObject resultObj;
    QJsonDocument resultDoc;

    if(isWeb3)
    {
        if(!errMsg.isEmpty())
            resultObj.insert(ERROR_KEY, errMsg);
        else if(objOrders.isEmpty())
            resultObj.insert(ERROR_KEY, "The list of orders is empty");

        resultObj.insert(RESULT_KEY, objOrders.value(paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString()).toArray());
        addWeb3Result(resultObj, args);
        resultDoc.setObject(resultObj);
    }
    else
    {
        if(!errMsg.isEmpty())
            qWarning() << errMsg;

        resultDoc.setObject({{RESULT_KEY, objOrders}});
    }

    return resultDoc.toJson();
}
