#ifndef DAPTXSRVDEXPURCHASE_H
#define DAPTXSRVDEXPURCHASE_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchase : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexPurchase(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASE_H













