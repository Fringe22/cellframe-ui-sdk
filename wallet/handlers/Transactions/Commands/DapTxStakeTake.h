#ifndef DAPTXSTAKETAKE_H
#define DAPTXSTAKETAKE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeTake : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeTake(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXSTAKETAKE_H
