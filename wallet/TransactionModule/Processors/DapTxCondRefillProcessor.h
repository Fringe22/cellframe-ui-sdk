#ifndef DAPTXCONDREFILLPROCESSOR_H
#define DAPTXCONDREFILLPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxCondRefillProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxCondRefillProcessor(QObject *parent = nullptr);
    ~DapTxCondRefillProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXCONDREFILLPROCESSOR_H
