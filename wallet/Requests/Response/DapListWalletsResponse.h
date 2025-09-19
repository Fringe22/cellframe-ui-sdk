#pragma once

#include <QString>

#include "RequestValidator/Wallet/DapListWalletsRequest.h"

class DapListWalletsResponse:public DapListWalletsRequest
{
public:
    DapListWalletsResponse(QObject *parent=nullptr);
    ///Depricated
    QMap<QString,QString> getListWallets_depricated(const QVariantMap& a_params);

    QJsonArray getListWallets(const QVariantMap& a_params);
};
