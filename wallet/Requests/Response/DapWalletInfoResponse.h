#pragma once

#include <QString>

#include "RequestValidator/Wallet/DapWalletInfoRequest.h"

class DapWalletInfoResponse:public DapWalletInfoRequest
{
public:
    DapWalletInfoResponse(QObject *parent=nullptr);
    explicit DapWalletInfoResponse(const OperationContext& context, QObject *parent=nullptr);

    DapWalletSpace::WalletInfoType getWalletInfo(const QVariantMap& a_params);
};
