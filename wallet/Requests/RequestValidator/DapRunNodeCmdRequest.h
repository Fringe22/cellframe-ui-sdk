#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapRunNodeCmdRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapRunNodeCmdRequest(QObject *parent = nullptr);
    explicit DapRunNodeCmdRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
