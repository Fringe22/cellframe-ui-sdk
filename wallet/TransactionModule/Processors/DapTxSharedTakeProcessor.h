#ifndef DAPTXSHAREDTAKEPROCESSOR_H
#define DAPTXSHAREDTAKEPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxSharedTakeProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxSharedTakeProcessor(QObject *parent = nullptr);
    ~DapTxSharedTakeProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXSHAREDTAKEPROCESSOR_H