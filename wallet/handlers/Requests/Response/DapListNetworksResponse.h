#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Net/DapListNetworksRequest.h"

class DapListNetworksResponse:public DapListNetworksRequest
{
public:
    DapListNetworksResponse(QObject *parent=nullptr);

    QStringList getListNetworks(const QVariantMap& a_params);
};
