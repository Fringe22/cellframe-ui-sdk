#pragma once

#include "../DapTransactionProcessor.h"


class DapTxStakeTakeProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxStakeTakeProcessor(QObject* parent = nullptr);
    ~DapTxStakeTakeProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 