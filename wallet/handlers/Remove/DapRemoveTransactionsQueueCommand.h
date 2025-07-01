#pragma once

#include "DapAbstractCommand.h"

class DapRemoveTransactionsQueueCommand : public DapAbstractCommand
{
public:

    explicit DapRemoveTransactionsQueueCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
