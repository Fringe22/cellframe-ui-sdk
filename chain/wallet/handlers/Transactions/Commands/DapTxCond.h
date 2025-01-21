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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXCOND_H
