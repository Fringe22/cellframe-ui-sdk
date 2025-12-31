#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNodeDelRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeDelRequest(QObject *parent = nullptr);
    explicit DapNodeDelRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
