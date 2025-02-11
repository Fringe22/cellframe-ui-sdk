#ifndef DAPTXDEXPURCHASE_H
#define DAPTXDEXPURCHASE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexPurchase : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexPurchase(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXDEXPURCHASE_H
