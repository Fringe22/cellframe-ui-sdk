#ifndef DAPTXSHAREDREFILL_H
#define DAPTXSHAREDREFILL_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedRefill : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSharedRefill(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXSHAREDREFILL_H