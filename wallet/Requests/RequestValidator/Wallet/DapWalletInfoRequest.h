#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapWalletInfoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapWalletInfoRequest(QObject *parent = nullptr);
    explicit DapWalletInfoRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
