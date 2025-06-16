#pragma once

#include "../DapTransactionProcessor.h"


class DapTxVotingProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxVotingProcessor(QObject* parent = nullptr);
    ~DapTxVotingProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 