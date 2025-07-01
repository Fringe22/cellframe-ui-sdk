#ifndef DAPTXVOTING_H
#define DAPTXVOTING_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxVoting : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxVoting(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXVOTING_H
