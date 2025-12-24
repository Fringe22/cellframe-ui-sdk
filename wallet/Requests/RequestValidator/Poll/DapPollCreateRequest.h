#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapPollCreateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapPollCreateRequest(QObject *parent = nullptr);
    explicit DapPollCreateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
