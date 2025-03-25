#ifndef DAPTXDEFAULT_H
#define DAPTXDEFAULT_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDefault : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDefault(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant &data, const QVariant &change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXDEFAULT_H
