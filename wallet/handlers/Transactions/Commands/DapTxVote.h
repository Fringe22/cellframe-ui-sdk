#ifndef DAPTXVOTE_H
#define DAPTXVOTE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxVote : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxVote(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;

};

#endif // DAPTXVOTE_H
