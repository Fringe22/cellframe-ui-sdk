#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Wallet/DapWalletInfoRequest.h"

class DapWalletInfoResponse:public DapWalletInfoRequest
{
public:
    DapWalletInfoResponse(QObject *parent=nullptr);

    DapWalletSpace::WalletInfoType getWalletInfo(const QVariantMap& a_params);
};
