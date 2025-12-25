#ifndef DAPTXSRVDEXPURCHASEMULTI_H
#define DAPTXSRVDEXPURCHASEMULTI_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchaseMulti : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexPurchaseMulti(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASEMULTI_H













