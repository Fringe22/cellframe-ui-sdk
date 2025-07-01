#pragma once
#include "DapAbstractCommand.h"

class DapTransactionsInfoQueueCommand : public DapAbstractCommand
{
public:

    explicit DapTransactionsInfoQueueCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
