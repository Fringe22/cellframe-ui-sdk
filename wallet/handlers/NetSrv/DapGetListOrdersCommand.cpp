#include "DapGetListOrdersCommand.h"
#include "RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetListOrdersCommand::DapGetListOrdersCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListOrdersCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QJsonObject objOrders;
    QString errMsg;

    QStringList listNetworks;

    if(paramsMap.contains(Dap::KeysParam::NETWORK_NAME))
    {
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        listNetworks.append(net);
    }
    else
    {
        listNetworks = paramsMap.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    }

    for(const QString &net : listNetworks)
    {
        QJsonArray arrOrders;

        QVariantMap request = paramsMap;
        request.insert(Dap::KeysParam::NETWORK_NAME, net);
        auto resultJson = DapNetSrvFindOrderRequest(operationContext()).requestToNode(Dap::toParamMap(request));

        auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetListOrdersCommand");

        QJsonDocument resultDoc = Dap::toQJsonDocument(resultStruct.result);
        if(resultDoc.isNull())
        {
            qWarning() << "Result is null";
            continue;
        }
        QJsonArray level1 = resultDoc.toArray();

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
                // UI format: transform created and srv_uid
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

    QJsonDocument resultDoc;

    if(!errMsg.isEmpty())
        qWarning() << errMsg;

    resultDoc.setObject({{RESULT_KEY, objOrders}});

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListOrdersCommand, "network")
