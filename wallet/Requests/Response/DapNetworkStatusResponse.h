#pragma once

#include <QString>

#include "RequestValidator/Net/DapNetworkStatusRequest.h"

class DapNetworkStatusResponse:public DapNetworkStatusRequest
{
public:
    DapNetworkStatusResponse(QObject *parent=nullptr);
    explicit DapNetworkStatusResponse(const OperationContext& context, QObject *parent=nullptr);

    NetworkSpace::NetworkStatus getNetworkStatus(const QVariantMap& a_params, QString* errorMessage = nullptr);
};
