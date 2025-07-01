#pragma once

#include "../DapTransactionProcessor.h"


class DapTxDexOrderRemoveProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxDexOrderRemoveProcessor(QObject* parent = nullptr);
    ~DapTxDexOrderRemoveProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 