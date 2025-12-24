#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapListTokensRequest : public DapRequestBase
{
public:
    DapListTokensRequest(QObject *parent = nullptr);
    explicit DapListTokensRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
