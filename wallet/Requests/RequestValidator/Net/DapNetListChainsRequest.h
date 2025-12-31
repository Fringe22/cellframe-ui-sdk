#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetListChainsRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNetListChainsRequest(QObject *parent = nullptr);
    explicit DapNetListChainsRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
