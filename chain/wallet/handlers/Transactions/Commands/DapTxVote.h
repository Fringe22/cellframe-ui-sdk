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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXVOTE_H
