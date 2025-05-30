#ifndef DAPTXDEXORDERREMOVE_H
#define DAPTXDEXORDERREMOVE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderRemove : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxDexOrderRemove(const QString &asServiceName, QObject *parent = nullptr);

protected:

    QByteArray preparationJson(const QVariant& data,  QString& errorMessage) override;

};

#endif // DAPTXDEXORDERREMOVE_H
