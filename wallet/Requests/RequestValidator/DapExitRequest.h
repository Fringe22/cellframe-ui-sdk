#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapExitRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapExitRequest(QObject *parent = nullptr);
    explicit DapExitRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
