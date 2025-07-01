#pragma once

#include "../DapTransactionProcessor.h"


class DapTxVoteProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxVoteProcessor(QObject* parent = nullptr);
    ~DapTxVoteProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 