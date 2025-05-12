#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Wallet/DapListWalletsRequest.h"

class DapListWalletsResponse:public DapListWalletsRequest
{
public:
    DapListWalletsResponse(QObject *parent=nullptr);

    QMap<QString,QString> getListWallets(const QVariantMap& a_params);
};
