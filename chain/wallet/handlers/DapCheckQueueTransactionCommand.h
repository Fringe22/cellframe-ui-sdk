#pragma once

#include "DapAbstractCommand.h"

class DapCheckQueueTransactionCommand : public DapAbstractCommand
{
public:
    explicit DapCheckQueueTransactionCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

