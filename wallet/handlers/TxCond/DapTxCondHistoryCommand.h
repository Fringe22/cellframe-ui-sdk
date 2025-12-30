#ifndef DAPTXCONDHISTORYCOMMAND_H
#define DAPTXCONDHISTORYCOMMAND_H

#include <QObject>
#include "DapAbstractCommand.h"

class DapTxCondHistoryCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapTxCondHistoryCommand(const QString &asServiceName, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPTXCONDHISTORYCOMMAND_H
