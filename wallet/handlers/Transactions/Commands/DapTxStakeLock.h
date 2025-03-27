#ifndef DAPTXSTAKELOCK_H
#define DAPTXSTAKELOCK_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeLock : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeLock(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXSTAKELOCK_H
