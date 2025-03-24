#ifndef DAPTXDEXORDERCREATE_H
#define DAPTXDEXORDERCREATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderCreate(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;

};

#endif // DAPTXDEXORDERCREATE_H
