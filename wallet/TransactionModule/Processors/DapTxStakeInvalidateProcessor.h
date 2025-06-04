#pragma once

#include "../DapTransactionProcessor.h"


class DapTxStakeInvalidateProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxStakeInvalidateProcessor(QObject* parent = nullptr);
    ~DapTxStakeInvalidateProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 