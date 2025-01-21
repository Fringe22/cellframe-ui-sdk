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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXSTAKELOCK_H
