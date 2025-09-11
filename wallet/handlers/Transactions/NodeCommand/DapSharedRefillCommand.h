#ifndef DAPSHAREDREFILLCOMMAND_H
#define DAPSHAREDREFILLCOMMAND_H

#include "Transactions/DapTransactionBaseCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSharedRefillCommand : public DapTransactionBaseCommand
{
public:
    explicit DapSharedRefillCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSHAREDREFILLCOMMAND_H
