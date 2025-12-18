#ifndef DAPTXCONDREMOVEPROCESSOR_H
#define DAPTXCONDREMOVEPROCESSOR_H

#include "../DapTransactionProcessor.h"

class DapTxCondRemoveProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxCondRemoveProcessor(QObject *parent = nullptr);
    ~DapTxCondRemoveProcessor() override;

    QVariantMap formatTransactionInfo() override;
};

#endif // DAPTXCONDREMOVEPROCESSOR_H
