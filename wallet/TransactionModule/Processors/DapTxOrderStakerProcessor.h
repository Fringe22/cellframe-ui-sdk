#pragma once

#include "../DapTransactionProcessor.h"


class DapTxOrderStakerProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxOrderStakerProcessor(QObject* parent = nullptr);
    ~DapTxOrderStakerProcessor() override;

    QVariantMap formatTransactionInfo() override;

}; 