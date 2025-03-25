#ifndef DAPTXSTAKEDELEGATE_H
#define DAPTXSTAKEDELEGATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeDelegate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeDelegate(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXSTAKEDELEGATE_H
