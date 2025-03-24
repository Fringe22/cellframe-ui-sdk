#ifndef DAPTXSTAKELOCK_H
#define DAPTXSTAKELOCK_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeLock : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeLock(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;

};

#endif // DAPTXSTAKELOCK_H
