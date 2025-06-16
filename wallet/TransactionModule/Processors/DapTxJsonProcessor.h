#pragma once

#include "../DapTransactionProcessor.h"


class DapTxJsonProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxJsonProcessor(QObject* parent = nullptr);
    ~DapTxJsonProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 