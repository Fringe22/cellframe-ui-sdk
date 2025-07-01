#ifndef DAPTXDEXORDERCREATE_H
#define DAPTXDEXORDERCREATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderCreate(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXDEXORDERCREATE_H
