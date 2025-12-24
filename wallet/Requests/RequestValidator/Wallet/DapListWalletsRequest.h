#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapListWalletsRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapListWalletsRequest(QObject *parent = nullptr);
    explicit DapListWalletsRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
