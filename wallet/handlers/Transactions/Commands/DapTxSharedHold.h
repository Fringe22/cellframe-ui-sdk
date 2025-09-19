#ifndef DAPTXSHAREDHOLD_H
#define DAPTXSHAREDHOLD_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedHold : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSharedHold(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXSHAREDHOLD_H