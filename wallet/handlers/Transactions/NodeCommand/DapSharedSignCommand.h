#ifndef DAPSHAREDSIGNCOMMAND_H
#define DAPSHAREDSIGNCOMMAND_H

#include "Transactions/DapTransactionBaseCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSharedSignCommand : public DapTransactionBaseCommand
{
public:
    explicit DapSharedSignCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSHAREDSIGNCOMMAND_H
