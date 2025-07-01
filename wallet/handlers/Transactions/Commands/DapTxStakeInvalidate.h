#ifndef DAPTXSTAKEINVALIDATE_H
#define DAPTXSTAKEINVALIDATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeInvalidate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeInvalidate(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXSTAKEINVALIDATE_H
