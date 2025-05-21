#pragma once

#include <QObject>
#include <QString>

#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapSrvStakeInvalidate : public DapTransactionBaseCommand
{
public:
    explicit DapSrvStakeInvalidate(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

