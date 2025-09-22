#ifndef DAPTXSHAREDHOLDPROCESSOR_H
#define DAPTXSHAREDHOLDPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxSharedHoldProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxSharedHoldProcessor(QObject *parent = nullptr);
    ~DapTxSharedHoldProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXSHAREDHOLDPROCESSOR_H