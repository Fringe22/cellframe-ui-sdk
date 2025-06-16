#pragma once

#include "../DapTransactionProcessor.h"


class DapTxStakeDelegateProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxStakeDelegateProcessor(QObject* parent = nullptr);
    ~DapTxStakeDelegateProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 