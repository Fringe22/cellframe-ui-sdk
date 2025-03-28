#ifndef DAPTXVOTING_H
#define DAPTXVOTING_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxVoting : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxVoting(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXVOTING_H
