#pragma once

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxOrderStaker : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxOrderStaker(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};
