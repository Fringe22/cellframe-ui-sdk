#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapAddWalletRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapAddWalletRequest(QObject *parent = nullptr);
    explicit DapAddWalletRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
