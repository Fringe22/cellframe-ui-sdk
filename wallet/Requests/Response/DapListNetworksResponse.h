#pragma once

#include <QString>

#include "RequestValidator/Net/DapListNetworksRequest.h"

class DapListNetworksResponse:public DapListNetworksRequest
{
public:
    DapListNetworksResponse(QObject *parent=nullptr);
    explicit DapListNetworksResponse(const OperationContext& context, QObject *parent=nullptr);

    QStringList getListNetworks(const QVariantMap& a_params);
};
