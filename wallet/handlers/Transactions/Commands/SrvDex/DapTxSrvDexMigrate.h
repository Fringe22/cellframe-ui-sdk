#ifndef DAPTXSRVDEXMIGRATE_H
#define DAPTXSRVDEXMIGRATE_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexMigrate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexMigrate(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXMIGRATE_H













