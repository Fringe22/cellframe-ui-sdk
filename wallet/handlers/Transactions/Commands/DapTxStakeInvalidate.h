#ifndef DAPTXSTAKEINVALIDATE_H
#define DAPTXSTAKEINVALIDATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeInvalidate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeInvalidate(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXSTAKEINVALIDATE_H
