#ifndef DAPTXCREATE_H
#define DAPTXCREATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCreate(const QString &asServiceName, QObject *parent = nullptr);

protected:
  void extracted();
  QByteArray preparationJson(const QVariant &data,
                             QString &errorMessage) override;
};

#endif // DAPTXCREATE_H
