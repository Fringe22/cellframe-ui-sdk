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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXSTAKEINVALIDATE_H
