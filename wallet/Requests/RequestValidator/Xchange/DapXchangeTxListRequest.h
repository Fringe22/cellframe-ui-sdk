#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeTxListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTxListRequest(QObject *parent = nullptr);
    explicit DapXchangeTxListRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
