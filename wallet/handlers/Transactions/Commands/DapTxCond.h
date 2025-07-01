#ifndef DAPTXCOND_H
#define DAPTXCOND_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxCond : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCond(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXCOND_H
