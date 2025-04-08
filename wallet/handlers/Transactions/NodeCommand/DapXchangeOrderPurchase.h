#ifndef DAPXCHANGEORDERPURCHASE_H
#define DAPXCHANGEORDERPURCHASE_H

#include <QProcess>
#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapXchangeOrderPurchase : public DapAbstractCommand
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
