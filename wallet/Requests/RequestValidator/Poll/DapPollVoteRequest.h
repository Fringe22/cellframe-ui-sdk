#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapPollVoteRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapPollVoteRequest(QObject *parent = nullptr);
    explicit DapPollVoteRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
