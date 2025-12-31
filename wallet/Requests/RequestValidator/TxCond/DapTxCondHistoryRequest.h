#pragma once

#include <QString>
#include "DapRequestBase.h"

class DapTxCondHistoryRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCondHistoryRequest(QObject *parent = nullptr);
    explicit DapTxCondHistoryRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
