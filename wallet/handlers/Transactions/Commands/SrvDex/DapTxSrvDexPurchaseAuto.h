#ifndef DAPTXSRVDEXPURCHASEAUTO_H
#define DAPTXSRVDEXPURCHASEAUTO_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexPurchaseAuto : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexPurchaseAuto(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXPURCHASEAUTO_H













