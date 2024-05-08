#ifndef DAPNODEMANAGMENTCOMMAND_H
#define DAPNODEMANAGMENTCOMMAND_H

#include "DapAbstractCommand.h"

class DapNodeManagmentCommand : public DapAbstractCommand
{
public:
    explicit DapNodeManagmentCommand(const QString &asServicename, QObject *parent, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args) override;

private:
    QString startNode();
    QString stopNode();
    QString toEnable();
    QString toDesable();
    QString getStatus();

};

#endif // DAPNODEMANAGMENTCOMMAND_H
