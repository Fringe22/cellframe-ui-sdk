#ifndef DAPTXDEXORDERREMOVE_H
#define DAPTXDEXORDERREMOVE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderRemove : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderRemove(DapAbstractTransactionCommand *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;
    QByteArray createTx(const QVariant& data, const QString& nodeMode) override;

};

#endif // DAPTXDEXORDERREMOVE_H
