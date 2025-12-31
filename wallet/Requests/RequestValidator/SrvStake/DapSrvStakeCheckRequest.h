#pragma once

#include <QObject>
#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeCheckRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeCheckRequest(QObject *parent = nullptr);
    explicit DapSrvStakeCheckRequest(const OperationContext& context, QObject *parent = nullptr);
    virtual ~DapSrvStakeCheckRequest() = default;

    QVariant requestToNode(const QVariantMap& a_params) override;
}; 