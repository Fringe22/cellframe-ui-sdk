#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapWalletAcitiveDeactiveRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapWalletAcitiveDeactiveRequest(QObject *parent = nullptr);
    explicit DapWalletAcitiveDeactiveRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
