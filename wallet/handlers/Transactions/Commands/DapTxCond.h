#ifndef DAPTXCOND_H
#define DAPTXCOND_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxCond : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCond(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXCOND_H
