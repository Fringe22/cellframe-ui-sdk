#ifndef DAPCREATETXCOMMAND_H
#define DAPCREATETXCOMMAND_H

#include "DapAbstractCommand.h"
#include "Transactions/DapTransactionController.h"
class DapCreateTxCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapCreateTxCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPCREATETXCOMMAND_H
