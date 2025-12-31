#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetGoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNetGoRequest(QObject *parent = nullptr);
    explicit DapNetGoRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
