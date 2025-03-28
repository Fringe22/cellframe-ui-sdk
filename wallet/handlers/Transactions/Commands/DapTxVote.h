#ifndef DAPTXVOTE_H
#define DAPTXVOTE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxVote : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxVote(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXVOTE_H
