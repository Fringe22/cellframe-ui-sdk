#pragma once

#include "../DapTransactionProcessor.h"


class DapTxStakeLockProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxStakeLockProcessor(QObject* parent = nullptr);
    ~DapTxStakeLockProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 