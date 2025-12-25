#ifndef DAPTXSRVDEXORDERUPDATE_H
#define DAPTXSRVDEXORDERUPDATE_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderUpdate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexOrderUpdate(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERUPDATE_H













