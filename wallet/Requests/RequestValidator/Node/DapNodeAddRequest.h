#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNodeAddRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeAddRequest(QObject *parent = nullptr);
    explicit DapNodeAddRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
