#ifndef DAPSHAREDTAKECOMMAND_H
#define DAPSHAREDTAKECOMMAND_H

#include "Transactions/DapTransactionBaseCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSharedTakeCommand : public DapTransactionBaseCommand
{
public:
    explicit DapSharedTakeCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSHAREDTAKECOMMAND_H
