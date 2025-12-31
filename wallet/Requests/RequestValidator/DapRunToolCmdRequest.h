#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapRunToolCmdRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapRunToolCmdRequest(QObject *parent = nullptr);
    explicit DapRunToolCmdRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
