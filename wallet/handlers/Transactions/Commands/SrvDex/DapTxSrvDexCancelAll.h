#ifndef DAPTXSRVDEXCANCELALL_H
#define DAPTXSRVDEXCANCELALL_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexCancelAll : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexCancelAll(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXCANCELALL_H













