#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapRemoveChainsRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapRemoveChainsRequest(QObject *parent = nullptr);
    explicit DapRemoveChainsRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
