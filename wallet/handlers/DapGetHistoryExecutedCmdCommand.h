#ifndef DAPGETHISTORYEXECUTEDCMDCOMMAND_H
#define DAPGETHISTORYEXECUTEDCMDCOMMAND_H

#include <QProcess>
#include <QFile>
#include <QDir>

#include "DapAbstractCommand.h"
#include "DapPathDefines.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

class DapGetHistoryExecutedCmdCommand : public DapAbstractCommand
{
public:

    DapGetHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETHISTORYEXECUTEDCMDCOMMAND_H
