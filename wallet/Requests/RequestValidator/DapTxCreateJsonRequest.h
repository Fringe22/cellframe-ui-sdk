#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapTxCreateJsonRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCreateJsonRequest(QObject *parent = nullptr);
    explicit DapTxCreateJsonRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
