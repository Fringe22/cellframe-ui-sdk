#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapPollListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapPollListRequest(QObject *parent = nullptr);
    explicit DapPollListRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
