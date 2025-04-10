#pragma once

#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapVoitingCreateCommand : public DapTransactionBaseCommand
{
public:
    explicit DapVoitingCreateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(successfully: (.\S+))");
    const QString SUCCESS = "success";
    const QString MESSAGE = "message";
    const QString HASH = "tx_hash";
};
