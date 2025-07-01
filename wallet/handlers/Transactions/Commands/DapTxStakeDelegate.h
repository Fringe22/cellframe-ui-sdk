#ifndef DAPTXSTAKEDELEGATE_H
#define DAPTXSTAKEDELEGATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxStakeDelegate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxStakeDelegate(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXSTAKEDELEGATE_H
