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

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXDEXPURCHASE_H
