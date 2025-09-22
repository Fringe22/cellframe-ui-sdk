#ifndef DAPTXSHAREDREFILLPROCESSOR_H
#define DAPTXSHAREDREFILLPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxSharedRefillProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxSharedRefillProcessor(QObject *parent = nullptr);
    ~DapTxSharedRefillProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXSHAREDREFILLPROCESSOR_H