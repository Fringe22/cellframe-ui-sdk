#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapMempoolListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapMempoolListRequest(QObject *parent = nullptr);
    explicit DapMempoolListRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
