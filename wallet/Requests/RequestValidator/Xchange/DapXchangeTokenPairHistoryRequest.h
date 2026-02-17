#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeTokenPairHistoryRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTokenPairHistoryRequest(QObject *parent = nullptr);
    explicit DapXchangeTokenPairHistoryRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
