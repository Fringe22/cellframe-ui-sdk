#pragma once

#include <QString>
#include <QJsonArray>

#include "RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"

// Result structure for getOrdersList with error handling
struct OrdersListResult
{
    QJsonArray orders;
    QString error;
    bool isNodeError = false; // true if node is unavailable
};

class DapGetListOrdersResponse : public DapNetSrvFindOrderRequest
{
public:
    DapGetListOrdersResponse(QObject *parent = nullptr);
    explicit DapGetListOrdersResponse(const OperationContext& context, QObject *parent = nullptr);

    // Returns OrdersListResult with orders and optional error info
    OrdersListResult getOrdersList(const QVariantMap& a_params);
};

