#ifndef DAPTXSHAREDSIGNPROCESSOR_H
#define DAPTXSHAREDSIGNPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxSharedSignProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxSharedSignProcessor(QObject *parent = nullptr);
    ~DapTxSharedSignProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXSHAREDSIGNPROCESSOR_H