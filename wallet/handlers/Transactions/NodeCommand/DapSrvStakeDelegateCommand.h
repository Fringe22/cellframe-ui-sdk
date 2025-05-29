#ifndef DAPSRVSTAKEDELEGATECOMMAND_H
#define DAPSRVSTAKEDELEGATECOMMAND_H

#include "Transactions/DapTransactionBaseCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSrvStakeDelegateCommand : public DapTransactionBaseCommand
{
public:
    explicit DapSrvStakeDelegateCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSRVSTAKEDELEGATECOMMAND_H
