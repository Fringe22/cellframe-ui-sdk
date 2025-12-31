#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapPollDumpRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapPollDumpRequest(QObject *parent = nullptr);
    explicit DapPollDumpRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
