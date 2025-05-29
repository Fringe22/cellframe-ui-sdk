#ifndef DAPTXDEXPURCHASE_H
#define DAPTXDEXPURCHASE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexPurchase : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexPurchase(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXDEXPURCHASE_H
