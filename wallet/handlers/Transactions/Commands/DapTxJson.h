#ifndef DAPTXJSON_H
#define DAPTXJSON_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxJson : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxJson(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXJSON_H
