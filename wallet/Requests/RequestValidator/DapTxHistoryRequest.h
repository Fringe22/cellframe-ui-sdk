#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapTxHistoryRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxHistoryRequest(QObject *parent = nullptr);
    explicit DapTxHistoryRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
