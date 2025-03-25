#ifndef DAPTXSTAKETAKE_H
#define DAPTXSTAKETAKE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeTake : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeTake(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXSTAKETAKE_H
