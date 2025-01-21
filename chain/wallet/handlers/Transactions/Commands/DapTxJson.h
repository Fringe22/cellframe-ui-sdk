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

    QByteArray preparationJson(QVariant data, QVariant change) override;
    QByteArray createTx(QVariant data, QString nodeMode) override;

};

#endif // DAPTXJSON_H
