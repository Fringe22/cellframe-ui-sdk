#ifndef DAPTXDEXORDERREMOVE_H
#define DAPTXDEXORDERREMOVE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderRemove : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderRemove(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant& data, const QVariant& change) override;

};

#endif // DAPTXDEXORDERREMOVE_H
