#ifndef DAPXCHANGEORDERCREATE_H
#define DAPXCHANGEORDERCREATE_H

#include <QProcess>
#include <QString>

#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapXchangeOrderCreate : public DapTransactionBaseCommand
{
public:
    DapXchangeOrderCreate(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(order (.\S+))");

    const QString SUCCESS = "success";
    const QString MESSAGE = "message";
    const QString HASH = "tx_hash";
};

#endif // DAPXCHANGEORDERCREATE_H
