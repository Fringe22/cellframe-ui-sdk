#include "DapGetVpnServerListCommand.h"
#include "Response/DapGetListOrdersResponse.h"
#include "Response/DapGetNodeIPResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetVpnServerListCommand::DapGetVpnServerListCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetVpnServerListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    paramsMap.insert(Dap::KeysParam::SRV_UID, "1");

    QJsonObject resultObj;
    QString errMsg;
    QString nodeErrorMsg;

    OrdersListResult ordersResult = DapGetListOrdersResponse().getOrdersList(Dap::toParamMap(paramsMap));

    // Convert std::vector<std::map<std::string,std::string>> to QJsonArray
    QJsonArray orders;
    for(const auto& orderMap : ordersResult.orders)
    {
        QJsonObject obj;
        for(const auto& [k, v] : orderMap)
            obj.insert(QString::fromStdString(k), QString::fromStdString(v));
        orders.append(obj);
    }

    // Check for node error - add error but continue processing
    if(ordersResult.isNodeError)
    {
        nodeErrorMsg = QString::fromStdString(ordersResult.error);
        qWarning() << "[DapGetVpnServerListCommand] Node error:" << nodeErrorMsg;
    }

    // Empty orders list is not an error - there may simply be no orders available
    if(orders.isEmpty())
    {
        qDebug() << "[DapGetVpnServerListCommand] No orders found";
        // Add error if there was a node error
        if(!nodeErrorMsg.isEmpty())
        {
            resultObj.insert(ERROR_KEY, nodeErrorMsg);
        }
        resultObj.insert(RESULT_KEY, QJsonArray());
        QJsonDocument resultDoc(resultObj);
        return resultDoc.toJson();
    }

    qDebug() << "[DapGetVpnServerListCommand] Received" << orders.size() << "orders";

    QStringList nodeAddresses;
    for(const auto& orderValue : orders)
    {
        QJsonObject order = orderValue.toObject();
        QString nodeAddr = order.value("node_addr").toString();
        if(!nodeAddr.isEmpty() && !nodeAddresses.contains(nodeAddr))
        {
            nodeAddresses.append(nodeAddr);
        }
    }

    if(nodeAddresses.isEmpty())
    {
        errMsg = "No node addresses found in orders";
        resultObj.insert(ERROR_KEY, errMsg);
        QJsonDocument resultDoc(resultObj);
        return resultDoc.toJson();
    }

    qDebug() << "[DapGetVpnServerListCommand] Requesting IPs for" << nodeAddresses.size() << "node addresses";

    auto cppNodeIpMap = DapGetNodeIPResponse().getNodeIPs(Dap::toParamMap(paramsMap));
    QMap<QString, QPair<QString, int>> nodeIpMap;
    for(const auto& [k, v] : cppNodeIpMap)
    {
        qDebug() << "[DapGetVpnServerListCommand] NodeIP entry:" << QString::fromStdString(k)
                 << "->" << QString::fromStdString(v.first) << ":" << v.second;
        nodeIpMap.insert(QString::fromStdString(k), {QString::fromStdString(v.first), v.second});
    }

    if(nodeIpMap.isEmpty())
    {
        errMsg = "Failed to get node IP addresses";
        resultObj.insert(ERROR_KEY, errMsg);
        QJsonDocument resultDoc(resultObj);
        return resultDoc.toJson();
    }

    qDebug() << "[DapGetVpnServerListCommand] Received IP mapping for" << nodeIpMap.size() << "nodes";

    struct ServerData
    {
        QString address;
        int port;
        QString nodeAddr;
        QString pkey;
        QJsonArray prices;
    };

    QMap<QString, ServerData> serversByNodeAddr;
    int skippedCount = 0;

    for(const auto& orderValue : orders)
    {
        QJsonObject order = orderValue.toObject();
        QString nodeAddr = order.value("node_addr").toString();

        if(!nodeIpMap.contains(nodeAddr))
        {
            skippedCount++;
            qDebug() << "[DapGetVpnServerListCommand] Skipping node without IP mapping:" << nodeAddr;
            continue;
        }

        QPair<QString, int> ipPort = nodeIpMap[nodeAddr];
        QString ip = ipPort.first;

        // Skip servers with "unknown ip" or empty IP
        if(ip.isEmpty() || ip.compare("unknown ip", Qt::CaseInsensitive) == 0)
        {
            skippedCount++;
            qDebug() << "[DapGetVpnServerListCommand] Skipping node with unknown IP:" << nodeAddr;
            continue;
        }

        // Create price info from order data
        QJsonObject priceObj;
        priceObj.insert("orderHash", order.value("hash").toString());
        priceObj.insert("priceToken", order.value("price_token").toString());
        priceObj.insert("priceDatoshi", order.value("price_datoshi").toString());
        priceObj.insert("price_coins", order.value("price_coins").toString());
        priceObj.insert("priceUnit", order.value("price_unit").toString());
        priceObj.insert("units", order.value("units").toString());
        priceObj.insert("created", order.value("created").toString());
        priceObj.insert("timestamp", order.value("timestamp").toString());
        priceObj.insert("version", order.value("version").toString());
        priceObj.insert("direction", order.value("direction").toString());
        priceObj.insert("srvUid", order.value("srv_uid").toString());

        // Check if server with this nodeAddr already exists
        if(serversByNodeAddr.contains(nodeAddr))
        {
            // Add additional price to existing server
            serversByNodeAddr[nodeAddr].prices.append(priceObj);
            qDebug() << "[DapGetVpnServerListCommand] Added additional price to node:" << nodeAddr
                     << "total prices:" << serversByNodeAddr[nodeAddr].prices.size();
        }
        else
        {
            // Create new server entry
            ServerData server;
            server.address = ip;
            server.port = ipPort.second;
            server.nodeAddr = nodeAddr;
            server.pkey = order.value("pkey").toString();
            server.prices.append(priceObj);

            serversByNodeAddr[nodeAddr] = server;
        }
    }

    qInfo() << "[DapGetVpnServerListCommand] Grouped" << serversByNodeAddr.size()
            << "unique servers, skipped" << skippedCount << "orders without IPs";

    if(serversByNodeAddr.isEmpty())
    {
        errMsg = "No servers received IP addresses";
        resultObj.insert(ERROR_KEY, errMsg);
        QJsonDocument resultDoc(resultObj);
        return resultDoc.toJson();
    }

    QJsonArray serversArray;
    for(auto it = serversByNodeAddr.constBegin(); it != serversByNodeAddr.constEnd(); ++it)
    {
        const ServerData& server = it.value();

        QJsonObject serverObj;
        serverObj.insert("address", server.address);
        serverObj.insert("port", server.port);
        serverObj.insert("nodeAddr", server.nodeAddr);
        serverObj.insert("pkey", server.pkey);
        serverObj.insert("prices", server.prices);

        serversArray.append(serverObj);
    }

    qInfo() << "[DapGetVpnServerListCommand] Successfully loaded" << serversArray.size() << "servers";

    // Add error if there was a node error
    if(!nodeErrorMsg.isEmpty())
    {
        resultObj.insert(ERROR_KEY, nodeErrorMsg);
    }
    resultObj.insert(RESULT_KEY, serversArray);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}


REGISTER_COMMAND_READ(DapGetVpnServerListCommand, "vpn")
