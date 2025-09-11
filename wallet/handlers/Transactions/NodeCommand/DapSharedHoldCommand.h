#ifndef DAPSHAREDHOLDCOMMAND_H
#define DAPSHAREDHOLDCOMMAND_H

#include "Transactions/DapTransactionBaseCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSharedHoldCommand : public DapTransactionBaseCommand
{
public:
    explicit DapSharedHoldCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSHAREDHOLDCOMMAND_H
