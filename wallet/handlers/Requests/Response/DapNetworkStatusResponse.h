#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Net/DapNetworkStatusRequest.h"

class DapNetworkStatusResponse:public DapNetworkStatusRequest
{
public:
    DapNetworkStatusResponse(QObject *parent=nullptr);

    NetworkSpace::NetworkStatus getNetworkStatus(const QVariantMap& a_params, QString* errorMessage = nullptr);
};
