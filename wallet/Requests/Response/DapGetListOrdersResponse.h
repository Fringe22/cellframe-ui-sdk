#pragma once

#include <QString>
#include <QJsonArray>

#include "RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"

class DapGetListOrdersResponse : public DapNetSrvFindOrderRequest
{
public:
    DapGetListOrdersResponse(QObject *parent = nullptr);

    // Returns QJsonArray with all order fields preserved (universal parsing like DapGetListOrdersCommand)
    QJsonArray getOrdersList(const QVariantMap& a_params);
};

