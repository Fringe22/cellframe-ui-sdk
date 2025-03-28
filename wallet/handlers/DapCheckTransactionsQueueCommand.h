#pragma once

#include "DapAbstractCommand.h"

class DapCheckTransactionsQueueCommand : public DapAbstractCommand
{
public:

    explicit DapCheckTransactionsQueueCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
