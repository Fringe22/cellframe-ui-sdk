#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapRemoveGDBRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapRemoveGDBRequest(QObject *parent = nullptr);
    explicit DapRemoveGDBRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
