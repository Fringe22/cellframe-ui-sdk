#ifndef DAPTXDEXORDERCREATE_H
#define DAPTXDEXORDERCREATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderCreate(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXDEXORDERCREATE_H
