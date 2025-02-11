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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXDEXORDERCREATE_H
