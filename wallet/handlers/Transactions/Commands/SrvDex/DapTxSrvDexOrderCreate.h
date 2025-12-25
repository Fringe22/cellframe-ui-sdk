#ifndef DAPTXSRVDEXORDERCREATE_H
#define DAPTXSRVDEXORDERCREATE_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexOrderCreate(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERCREATE_H













