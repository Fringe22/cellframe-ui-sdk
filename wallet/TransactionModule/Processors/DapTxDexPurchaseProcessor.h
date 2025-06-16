#pragma once

#include "../DapTransactionProcessor.h"


class DapTxDexPurchaseProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxDexPurchaseProcessor(QObject* parent = nullptr);
    ~DapTxDexPurchaseProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 