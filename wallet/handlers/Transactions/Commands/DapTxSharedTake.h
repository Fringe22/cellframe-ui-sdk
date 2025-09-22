#ifndef DAPTXSHAREDTAKE_H
#define DAPTXSHAREDTAKE_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedTake : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSharedTake(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXSHAREDTAKE_H