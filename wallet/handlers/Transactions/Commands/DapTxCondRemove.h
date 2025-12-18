#ifndef DAPTXCONDREMOVE_H
#define DAPTXCONDREMOVE_H

#include <QObject>
#include "../base/DapAbstractTransactionCommand.h"

class DapTxCondRemove : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCondRemove(const QString &asServiceName, QObject *parent = nullptr);

protected:
    QByteArray preparationJson(const QVariant &data, QString &errorMessage) override;
};

#endif // DAPTXCONDREMOVE_H
