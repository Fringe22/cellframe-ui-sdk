#pragma once

#include "../DapTransactionProcessor.h"


class DapTxCreateProcessor : public DapTransactionProcessor
{
    Q_OBJECT
public:
    explicit DapTxCreateProcessor(QObject* parent = nullptr);
    ~DapTxCreateProcessor() override;

    QVariantMap formatTransactionInfo() override;

};
