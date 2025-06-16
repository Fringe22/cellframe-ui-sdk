#pragma once

#include "../DapTransactionProcessor.h"


class DapTxCondProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxCondProcessor(QObject* parent = nullptr);
    ~DapTxCondProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 