#ifndef DAPTXCOND_H
#define DAPTXCOND_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxCond : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCond(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;

};

#endif // DAPTXCOND_H
