#ifndef DAPTXSHAREDSIGN_H
#define DAPTXSHAREDSIGN_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedSign : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxSharedSign(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXSHAREDSIGN_H