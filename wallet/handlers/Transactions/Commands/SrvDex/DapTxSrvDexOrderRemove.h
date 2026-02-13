#ifndef DAPTXSRVDEXORDERREMOVE_H
#define DAPTXSRVDEXORDERREMOVE_H

#include <QObject>

#include "../../base/DapAbstractTransactionCommand.h"

class DapTxSrvDexOrderRemove : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSrvDexOrderRemove(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant& data, QString& errorMessage) override;
};

#endif // DAPTXSRVDEXORDERREMOVE_H













