#pragma once

#include <QString>

#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapTXCondCreateCommand : public DapTransactionBaseCommand
{
public:
    DapTXCondCreateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(hash = (.\S+))");

    const QString SUCCESS = "success";
    const QString MESSAGE = "message";
    const QString HASH = "tx_hash";
};

