#pragma once

#include "../DapTransactionProcessor.h"


class DapTxDexOrderCreateProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxDexOrderCreateProcessor(QObject* parent = nullptr);
    ~DapTxDexOrderCreateProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 