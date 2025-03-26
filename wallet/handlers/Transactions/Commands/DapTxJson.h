#ifndef DAPTXJSON_H
#define DAPTXJSON_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxJson : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxJson(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXJSON_H
