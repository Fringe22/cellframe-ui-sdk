#ifndef DAPNODEMANAGMENTCOMMAND_H
#define DAPNODEMANAGMENTCOMMAND_H

#include "DapAbstractCommand.h"

class DapNodeManagmentCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapNodeManagmentCommand(const QString &asServicename, QObject *parent, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args) override;

private:
    QString startNode();
    QString stopNode();
    QString toEnable();
    QString toDesable();
    bool getStatus();
#ifdef Q_OS_WIN
    bool isServiceRunning();
#elif defined (Q_OS_MAC)
    QString getUserName();
#endif

signals:
    void isStartNodeChanged(bool isStart);
};

#endif // DAPNODEMANAGMENTCOMMAND_H
