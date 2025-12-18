#ifndef DAPTXCONDREFILL_H
#define DAPTXCONDREFILL_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxCondRefill : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCondRefill(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXCONDREFILL_H
