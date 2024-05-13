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
#ifdef Q_OS_WIN
    bool enableServiceAutoStart(bool isEnable);
    bool startStopService(bool start);
    bool isServiceRunning();
#endif
};

#endif // DAPNODEMANAGMENTCOMMAND_H
