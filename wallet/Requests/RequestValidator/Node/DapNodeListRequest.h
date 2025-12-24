#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNodeListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeListRequest(QObject *parent = nullptr);
    explicit DapNodeListRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
