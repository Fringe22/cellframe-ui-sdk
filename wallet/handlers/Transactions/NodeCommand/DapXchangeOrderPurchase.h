#ifndef DAPXCHANGEORDERPURCHASE_H
#define DAPXCHANGEORDERPURCHASE_H

#include <QString>

#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapXchangeOrderPurchase : public DapTransactionBaseCommand
{
public:

    static const QString SUCCESS;
    static const QString MESSAGE;

    DapXchangeOrderPurchase(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(tx hash: (.\S+))");

    const QString HASH = "tx_hash";
};

#endif // DAPXCHANGEORDERPURCHASE_H
