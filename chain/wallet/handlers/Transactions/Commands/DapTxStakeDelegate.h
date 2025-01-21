#ifndef DAPTXSTAKEDELEGATE_H
#define DAPTXSTAKEDELEGATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeDelegate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeDelegate(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXSTAKEDELEGATE_H
